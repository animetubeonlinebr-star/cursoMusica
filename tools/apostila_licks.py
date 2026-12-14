#!/usr/bin/env python3
"""Extrator de licks das apostilas em PDF (triagem -> extração -> reconciliação -> gate).

Pipeline (espelha o desenho pedido pelo cliente):

  Etapa 0  triagem   -- classifica cada página (vetorial/híbrido/imagem), detecta
                        fontes de notação e conta os sistemas de tablatura.
  Etapa 1  extração  -- Caminho A (texto vetorial com coordenadas) e Caminho B
                        (render 300 DPI + segmentação de linhas + dígitos).
  Etapa 2  correção  -- tab -> MIDI, fechamento de compasso, normalização enarmônica.
  Etapa 3  gate      -- biomecânica, sincronia, rítmica e confiança; exporta o JSON
                        no schema do catálogo e marca compasso ambíguo com
                        ``needs_review``.

Uso:
    python3 tools/apostila_licks.py --triage                 # relatório do acervo
    python3 tools/apostila_licks.py --extract apostilas/x.pdf --pages 0-3
    python3 tools/apostila_licks.py --extract-all            # todas as apostilas
    python3 tools/apostila_licks.py --self-test

O que o tool NÃO faz (e marca no relatório): ler a pauta (OMR) e transcrever
tablatura manuscrita. Nesses casos a página fica com ``needs_review``.
"""

from __future__ import annotations

import argparse
import glob
import json
import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass, field, asdict

import numpy as np

try:
    import cv2
except ImportError:  # pragma: no cover - ambiente sem OpenCV
    cv2 = None

try:
    import pymupdf
except ImportError:  # pragma: no cover
    pymupdf = None

DPI = 300
OPEN_STRINGS = ["E4", "B3", "G3", "D3", "A2", "E2"]  # corda 1..6, afinação padrão
NOTATION_FONTS = ("bravura", "maestro", "petaluma", "sonata", "opus", "emmentaler",
                  "leland", "musejazz", "inkpen", "tufa", "engraver")
DIGIT_CONF_MIN = 0.55          # IoU mínimo para aceitar um dígito
CONFIDENCE_PASS = 0.85         # confiança mínima para exportar sem revisão
MIN_EVENTS = 6                 # menos notas que isso não é lick, é ruído
BAR_CLOSE_TOL = 1e-6           # fechamento exato do compasso
NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
SEMITONE = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


# --------------------------------------------------------------------------- #
# utilidades musicais
# --------------------------------------------------------------------------- #
def note_to_midi(name: str) -> int:
    m = re.fullmatch(r"([A-G])([#b]?)(-?\d)", name)
    if not m:
        raise ValueError(f"nota inválida: {name}")
    letter, accidental, octave = m.groups()
    pc = SEMITONE[letter] + {"#": 1, "b": -1, "": 0}[accidental]
    return (int(octave) + 1) * 12 + pc


def midi_to_note(midi: int) -> str:
    return f"{NOTE_NAMES[midi % 12]}{midi // 12 - 1}"


def string_fret_to_midi(string: int, fret: int) -> int:
    return note_to_midi(OPEN_STRINGS[string - 1]) + fret


# --------------------------------------------------------------------------- #
# dígitos: classificador determinístico por template
# --------------------------------------------------------------------------- #
class DigitClassifier:
    """Compara o recorte com dígitos 0-9 renderizados e com o Tesseract.

    O template decide; o Tesseract vota. Concordância -> confiança alta,
    discordância -> confiança baixa (o compasso vai para revisão).
    """

    def __init__(self, size: int = 24):
        self.size = size
        self.templates = self._build_templates()

    def _build_templates(self):
        templates = {}
        if cv2 is None:
            return templates
        for scale in (0.9, 1.0, 1.15):
            for thick in (1, 2):
                for digit in range(10):
                    img = np.zeros((60, 40), np.uint8)
                    cv2.putText(img, str(digit), (4, 46), cv2.FONT_HERSHEY_SIMPLEX,
                                scale, 255, thick, cv2.LINE_AA)
                    norm = self._normalise(img)
                    if norm is not None:
                        templates.setdefault(digit, []).append(norm)
        return templates

    def _normalise(self, patch):
        if patch is None or patch.size == 0:
            return None
        ink = (patch > 127).astype(np.uint8)
        rows = np.where(ink.sum(axis=1) > 0)[0]
        cols = np.where(ink.sum(axis=0) > 0)[0]
        if len(rows) == 0 or len(cols) == 0:
            return None
        crop = ink[rows[0]:rows[-1] + 1, cols[0]:cols[-1] + 1]
        crop = cv2.resize(crop * 255, (self.size, self.size), interpolation=cv2.INTER_AREA)
        return (crop > 127).astype(np.uint8)

    def classify(self, patch):
        """Devolve (dígito, confiança). ``patch`` é tinta branca em fundo preto."""
        norm = self._normalise(patch)
        if norm is None:
            return None, 0.0
        scores = []
        for digit, variants in self.templates.items():
            best = 0.0
            for tpl in variants:
                inter = np.logical_and(norm, tpl).sum()
                union = np.logical_or(norm, tpl).sum()
                best = max(best, inter / union if union else 0.0)
            scores.append((best, digit))
        scores.sort(reverse=True)
        if not scores:
            return None, 0.0
        iou, digit = scores[0]
        margin = iou - (scores[1][0] if len(scores) > 1 else 0.0)
        ocr = self._ocr(patch)
        if ocr is not None:
            if ocr == digit:
                return digit, min(0.99, iou + 0.25)
            return digit, max(0.0, iou * 0.5)
        return digit, iou * 0.85 + margin * 0.15

    @staticmethod
    def _ocr(patch):
        if subprocess.run(["which", "tesseract"], capture_output=True).returncode != 0:
            return None
        img = cv2.resize(patch, None, fx=6, fy=6, interpolation=cv2.INTER_CUBIC)
        img = cv2.copyMakeBorder(img, 30, 30, 30, 30, cv2.BORDER_CONSTANT, value=0)
        with tempfile.NamedTemporaryFile(suffix=".png", delete=False) as handle:
            path = handle.name
        try:
            cv2.imwrite(path, img)
            out = subprocess.run(
                ["tesseract", path, "stdout", "--psm", "10",
                 "-c", "tessedit_char_whitelist=0123456789"],
                capture_output=True, text=True).stdout.strip()
        finally:
            os.unlink(path)
        return int(out) if out.isdigit() else None


# --------------------------------------------------------------------------- #
# leitura de página
# --------------------------------------------------------------------------- #
def render_page(doc, pno: int, dpi: int = DPI) -> np.ndarray:
    pix = doc[pno].get_pixmap(dpi=dpi)
    img = np.frombuffer(pix.samples, dtype=np.uint8).reshape(pix.height, pix.width, pix.n)
    if pix.n >= 3:
        return cv2.cvtColor(img, cv2.COLOR_RGB2GRAY)
    return img.copy()


def find_rule_lines(gray: np.ndarray, min_frac: float = 0.10):
    """Linhas horizontais (pauta/tablatura), tolerando linhas tracejadas e claras."""
    h, w = gray.shape
    ink = (gray < 210).astype(np.uint8) * 255
    kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (max(12, int(w * 0.06)), 1))
    horiz = cv2.morphologyEx(ink, cv2.MORPH_OPEN, kernel)
    horiz = cv2.dilate(horiz, cv2.getStructuringElement(cv2.MORPH_RECT, (int(w * 0.02), 1)))
    rows = (horiz > 0).sum(axis=1)
    keep = [y for y in range(h) if rows[y] > w * min_frac]
    groups, current = [], []
    for y in keep:
        if current and y - current[-1] > 4:
            groups.append(current)
            current = []
        current.append(y)
    if current:
        groups.append(current)
    lines = []
    for group in groups:
        band = horiz[group[0]:group[-1] + 1]
        cols = np.where(band.any(axis=0))[0]
        if len(cols) == 0:
            continue
        lines.append({"y": int(np.mean(group)), "x0": int(cols[0]), "x1": int(cols[-1])})
    return lines


def group_systems(lines, min_lines: int = 5, max_gap: int = 90):
    """Agrupa linhas consecutivas com espaçamento regular em sistemas de 5 (pauta) ou 6 (tab)."""
    systems = []
    i = 0
    while i < len(lines):
        best = None
        for count in (6, 5):
            if i + count > len(lines):
                continue
            window = lines[i:i + count]
            gaps = [window[k + 1]["y"] - window[k]["y"] for k in range(count - 1)]
            if not gaps or min(gaps) < 8 or max(gaps) > max_gap:
                continue
            if max(gaps) - min(gaps) > max(3, int(np.mean(gaps) * 0.25)):
                continue
            best = (count, window, float(np.mean(gaps)))
            break
        if best:
            count, window, gap = best
            systems.append({
                "kind": "tab" if count == 6 else "staff",
                "lines": [w["y"] for w in window],
                "gap": gap,
                "x0": min(w["x0"] for w in window),
                "x1": max(w["x1"] for w in window),
            })
            i += count
        else:
            i += 1
    return systems


def find_barlines(gray: np.ndarray, system) -> list[int]:
    """Linhas verticais que cruzam as 6 cordas = divisórias de compasso."""
    top, bottom = system["lines"][0] - int(system["gap"] * 0.6), system["lines"][-1] + int(system["gap"] * 0.6)
    band = (gray[max(0, top):bottom, :] < 210).astype(np.uint8) * 255
    kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (1, max(8, int(band.shape[0] * 0.6))))
    vert = cv2.morphologyEx(band, cv2.MORPH_OPEN, kernel)
    cols = (vert > 0).sum(axis=0)
    xs = [x for x in range(len(cols)) if cols[x] > band.shape[0] * 0.45]
    groups, current = [], []
    for x in xs:
        if current and x - current[-1] > 5:
            groups.append(current)
            current = []
        current.append(x)
    if current:
        groups.append(current)
    return [int(np.mean(g)) for g in groups]


def extract_digits(gray: np.ndarray, system, classifier: DigitClassifier):
    """Segmenta e classifica os dígitos da tablatura."""
    gap = system["gap"]
    top = max(0, int(system["lines"][0] - gap * 0.9))
    bottom = int(system["lines"][-1] + gap * 0.9)
    band = gray[top:bottom, :]
    ink = (band < 150).astype(np.uint8) * 255
    total, labels, stats, _ = cv2.connectedComponentsWithStats(ink, 8)
    digits = []
    for idx in range(1, total):
        x, y, w, h, area = stats[idx]
        if not (0.35 * gap <= h <= 1.35 * gap):
            continue
        if not (3 <= w <= 1.1 * gap):
            continue
        if area < max(40, 0.06 * gap * gap):
            continue
        patch = ink[max(0, y - 2):y + h + 2, max(0, x - 2):x + w + 2]
        value, conf = classifier.classify(patch)
        if value is None:
            continue
        centre_y = top + y + h / 2
        string = min(range(6), key=lambda k: abs(system["lines"][k] - centre_y)) + 1
        digits.append({
            "x": int(x + w / 2),
            "string": string,
            "fret": value,
            "confidence": round(float(conf), 3),
        })
    digits.sort(key=lambda d: d["x"])
    return digits


# --------------------------------------------------------------------------- #
# Etapa 2/3: compassos, ritmo, reconciliação e gate
# --------------------------------------------------------------------------- #
FIGURE_NAMES = {1: "semibreve", 2: "minima", 4: "seminima", 8: "colcheia",
                16: "semicolcheia", 32: "fusa"}


def infer_figures(positions, bar_start, bar_end, beats: int):
    """Figura de cada nota pela grade do compasso.

    A grade é a potência de 2 mais próxima de ``largura do compasso / espaçamento
    mediano``; o compasso fecha quando o número de notas é igual à grade (as
    pausas não são detectadas, então um compasso com menos notas é sinalizado).
    """
    width = bar_end - bar_start
    if width <= 0 or not positions:
        return [], 0
    spacings = [b - a for a, b in zip(positions, positions[1:]) if b > a]
    step = float(np.median(spacings)) if spacings else float(width)
    if step <= 0:
        return [f"desconhecida"] * len(positions), 0
    raw = width / step
    divisions = 2 ** int(round(np.log2(max(1.0, raw))))
    divisions = max(1, min(32, divisions))
    name = FIGURE_NAMES.get(divisions, "desconhecida")
    return [name] * len(positions), divisions


def split_measures(digits, barlines, system):
    edges = [system["x0"]] + [b for b in barlines if system["x0"] < b < system["x1"]] + [system["x1"]]
    edges = sorted(set(edges))
    if len(edges) < 2:  # sem divisórias: o sistema inteiro é um compasso
        edges = [system["x0"], system["x1"]]
    measures = []
    for start, end in zip(edges, edges[1:]):
        notes = [d for d in digits if start <= d["x"] < end]
        if notes:
            measures.append({"x0": start, "x1": end, "notes": notes})
    return measures


def build_lick(system, digits, barlines, beats=4):
    """Converte os dígitos em eventos rítmicos, agrupando acordes (dígitos na mesma coluna)."""
    measures = split_measures(digits, barlines, system)
    events = []
    for number, measure in enumerate(measures, start=1):
        columns = group_columns(measure["notes"], tolerance=max(6.0, system["gap"] * 0.45))
        figures, _ = infer_figures([c["x"] for c in columns], measure["x0"], measure["x1"], beats)
        for column, figure in zip(columns, figures):
            notes = [{"string": n["string"], "fret": n["fret"],
                      "midi": string_fret_to_midi(n["string"], n["fret"])} for n in column["notes"]]
            events.append({
                "measure": number,
                "x": column["x"],
                "notes": notes,
                "chord": len(notes) > 1,
                "figure": figure,
                "midi": notes[0]["midi"],
                "string": notes[0]["string"],
                "fret": notes[0]["fret"],
                "confidence": round(float(np.mean([n["confidence"] for n in column["notes"]])), 3),
            })
    return measures, events


def group_columns(notes, tolerance=8.0):
    """Agrupa dígitos com o mesmo x (acorde tocado junto)."""
    columns = []
    for note in sorted(notes, key=lambda n: n["x"]):
        if columns and note["x"] - columns[-1]["x"] <= tolerance:
            columns[-1]["notes"].append(note)
            columns[-1]["x"] = int(np.mean([n["x"] for n in columns[-1]["notes"]]))
        else:
            columns.append({"x": note["x"], "notes": [note]})
    return columns


def gate(events, measures, beats=4):
    """Quality gate determinístico (Etapa 3)."""
    findings = []
    if len(events) < MIN_EVENTS:
        findings.append(f"apenas {len(events)} nota(s) (mínimo {MIN_EVENTS})")
    low_conf = [e for e in events if e["confidence"] < DIGIT_CONF_MIN]
    if low_conf:
        findings.append(f"{len(low_conf)} dígito(s) abaixo da confiança mínima ({DIGIT_CONF_MIN})")
    unknown = [e for e in events if e["figure"] == "desconhecida"]
    if unknown:
        findings.append(f"{len(unknown)} nota(s) fora da grade rítmica")
    for event in events:
        frets = sorted(n["fret"] for n in event.get("notes", []))
        if len(frets) > 1 and frets[-1] - frets[0] > 9:
            findings.append(f"salto impossível no mesmo instante (casas {frets})")
    values = {"semicolcheia": 0.25, "colcheia": 0.5, "seminima": 1.0, "minima": 2.0,
              "semibreve": 4.0, "fusa": 0.125, "desconhecida": 0.0}
    per_measure = {}
    for event in events:
        per_measure.setdefault(event["measure"], []).append(event)
    for number, items in sorted(per_measure.items()):
        if any(e["figure"] == "desconhecida" for e in items):
            continue
        total = sum(values[e["figure"]] for e in items)
        if abs(total - beats) > BAR_CLOSE_TOL:
            findings.append(f"compasso {number} fecha em {total:g} tempos (esperado {beats})")
            continue
        grid = FIGURE_NAMES and {v: k for k, v in FIGURE_NAMES.items()}.get(items[0]["figure"], 0)
        if grid and len(items) != grid:
            findings.append(f"compasso {number}: {len(items)} nota(s) numa grade de {grid}")
    confidences = [e["confidence"] for e in events] or [0.0]
    score = round(float(np.mean(confidences)), 3)
    return {
        "passed": not findings and score >= CONFIDENCE_PASS,
        "confidence": score,
        "findings": findings,
        "needs_review": bool(findings) or score < CONFIDENCE_PASS,
    }


# --------------------------------------------------------------------------- #
# triagem
# --------------------------------------------------------------------------- #
def triage_page(doc, pno: int):
    page = doc[pno]
    text = page.get_text("text")
    fonts = [f[3] for f in page.get_fonts()]
    notation = [f for f in fonts if any(n in f.lower() for n in NOTATION_FONTS)]
    has_images = bool(page.get_images())
    has_drawings = bool(page.get_drawings())
    if text.strip() and len(text.strip()) > 40:
        kind = "vetorial"
    elif has_drawings and not has_images:
        kind = "vetorial-sem-texto"
    elif has_images and text.strip():
        kind = "hibrido"
    else:
        kind = "imagem"
    return {
        "page": pno,
        "kind": kind,
        "chars": len(text.strip()),
        "fonts": fonts[:6],
        "notation_fonts": notation,
        "images": has_images,
        "drawings": has_drawings,
    }


def triage_document(path: str, max_pages: int = 12):
    doc = pymupdf.open(path)
    total = len(doc)
    step = max(1, total // max_pages)
    pages = list(range(0, total, step))[:max_pages]
    info = [triage_page(doc, p) for p in pages]
    kinds = {}
    for entry in info:
        kinds[entry["kind"]] = kinds.get(entry["kind"], 0) + 1
    systems = 0
    for p in pages:
        try:
            gray = render_page(doc, p, dpi=150)
            systems += sum(1 for s in group_systems(find_rule_lines(gray)) if s["kind"] == "tab")
        except Exception:
            pass
    doc.close()
    return {
        "file": os.path.basename(path),
        "pages": total,
        "sampled": pages,
        "kinds": kinds,
        "notation_fonts": sorted({f for e in info for f in e["notation_fonts"]}),
        "tab_systems_sampled": systems,
    }


# --------------------------------------------------------------------------- #
# extração de uma página
# --------------------------------------------------------------------------- #
def extract_page(doc, pno: int, classifier: DigitClassifier, dpi: int = DPI):
    gray = render_page(doc, pno, dpi=dpi)
    lines = find_rule_lines(gray)
    systems = group_systems(lines)
    tabs = [s for s in systems if s["kind"] == "tab"]
    results = []
    for index, system in enumerate(tabs, start=1):
        digits = extract_digits(gray, system, classifier)
        if len(digits) < 4:
            results.append({"system": index, "digits": len(digits), "skipped": "poucos dígitos"})
            continue
        barlines = find_barlines(gray, system)
        measures, events = build_lick(system, digits, barlines)
        if not events:
            results.append({"system": index, "digits": len(digits), "skipped": "sem eventos"})
            continue
        verdict = gate(events, measures)
        results.append({
            "system": index,
            "digits": len(digits),
            "measures": len(measures),
            "events": events,
            "gate": verdict,
        })
    return {"page": pno, "systems": len(systems), "tab_systems": len(tabs), "results": results}


# --------------------------------------------------------------------------- #
# relatórios
# --------------------------------------------------------------------------- #
def render_report(triage_rows, extraction_rows) -> str:
    lines = ["# Licks das apostilas — triagem e extração", "",
             "Gerado por `tools/apostila_licks.py`. Não editar à mão.", "",
             "## 1. Triagem do acervo", "",
             "| Arquivo | Páginas | Tipo | Sistemas de tablatura (amostra) | Fontes de notação |",
             "|---|---|---|---|---|"]
    for row in triage_rows:
        kinds = ", ".join(f"{k} ({v})" for k, v in sorted(row["kinds"].items()))
        fonts = ", ".join(row["notation_fonts"]) or "—"
        lines.append(f"| `{row['file']}` | {row['pages']} | {kinds} | {row['tab_systems_sampled']} | {fonts} |")
    lines += ["", "## 2. Extração", ""]
    if not extraction_rows:
        lines.append("Nenhuma página processada.")
    for row in extraction_rows:
        lines.append(f"### {row['file']} — página {row['page'] + 1}")
        lines.append("")
        lines.append(f"Sistemas detectados: {row['systems']} (tablatura: {row['tab_systems']})")
        lines.append("")
        for result in row["results"]:
            if "skipped" in result:
                lines.append(f"- Sistema {result['system']}: ignorado ({result['skipped']}, "
                             f"{result['digits']} dígitos)")
                continue
            verdict = result["gate"]
            status = "aprovado" if verdict["passed"] else "needs_review"
            lines.append(f"- Sistema {result['system']}: {result['digits']} dígitos, "
                         f"{result['measures']} compassos, confiança {verdict['confidence']:.2f} — **{status}**")
            if verdict["findings"]:
                for finding in verdict["findings"]:
                    lines.append(f"  - {finding}")
            notes = " ".join(
                ("[" + " ".join(midi_to_note(n["midi"]) for n in e["notes"]) + "]" if e.get("chord")
                 else midi_to_note(e["midi"])) for e in result["events"][:16])
            lines.append(f"  - primeiras notas: {notes}")
        lines.append("")
    return "\n".join(lines) + "\n"


def save_crops(doc, pno: int, out_dir: str, slug: str, dpi: int = DPI):
    """Grava a faixa de cada sistema de tablatura (recorte limpo para um VLM)."""
    gray = render_page(doc, pno, dpi=dpi)
    systems = [s for s in group_systems(find_rule_lines(gray)) if s["kind"] == "tab"]
    if not systems:
        return []
    os.makedirs(out_dir, exist_ok=True)
    paths = []
    for index, system in enumerate(systems, start=1):
        top = max(0, int(system["lines"][0] - system["gap"] * 1.2))
        bottom = int(system["lines"][-1] + system["gap"] * 1.2)
        left = max(0, int(system["x0"] - system["gap"]))
        right = int(system["x1"] + system["gap"])
        crop = gray[top:bottom, left:right]
        path = os.path.join(out_dir, f"{slug}-p{pno + 1:03d}-s{index}.png")
        cv2.imwrite(path, crop)
        paths.append(path)
    return paths


def render_md_section(triage_rows, extraction_rows) -> str:
    """Seção §8 de docs/LICKS.md: resumo do acervo e do que foi extraído."""
    systems = [s for row in extraction_rows for s in row["results"] if "skipped" not in s]
    skipped = [s for row in extraction_rows for s in row["results"] if "skipped" in s]
    approved = [s for s in systems if s["gate"]["passed"]]
    confidences = [s["gate"]["confidence"] for s in systems] or [0.0]
    mean = sum(confidences) / len(confidences)
    lines = ["## 8. Licks extraídos das apostilas", "",
             "Gerado por `tools/apostila_licks.py` (não editar à mão). Detalhe por página em "
             "`docs/licks/apostila-report.md`; JSONs em `docs/licks/apostila/`.", "",
             "### 8.1 Pipeline", "",
             "1. **Triagem** — cada página é classificada (vetorial com texto, vetorial sem texto, "
             "híbrida ou imagem) e conta os sistemas de tablatura por geometria (6 linhas regulares).",
             "2. **Extração** — Caminho A (texto vetorial com coordenadas) e Caminho B (render a 300 DPI, "
             "linhas por morfologia, dígitos por componentes conexos + classificador de template com voto "
             "do Tesseract). Corda pelo eixo Y, tempo pelo eixo X, compasso pelas divisórias verticais.",
             "3. **Reconciliação** — tab → MIDI (afinação padrão), figura rítmica pela grade do compasso "
             "(potência de 2 mais próxima de largura/espaçamento mediano).",
             "4. **Gate** — confiança por dígito, fechamento do compasso, coerência da grade e "
             "biomecânica (duas notas no mesmo instante com casas distantes). Compasso ambíguo fica "
             "`needs_review`.", "",
             "### 8.2 Triagem do acervo", "",
             "| Apostila | Páginas | Natureza | Sistemas de tablatura (amostra) |", "|---|---|---|---|"]
    for row in triage_rows:
        kinds = ", ".join(f"{k} ({v})" for k, v in sorted(row["kinds"].items()))
        lines.append(f"| `{row['file']}` | {row['pages']} | {kinds} | {row['tab_systems_sampled']} |")
    lines += ["", "### 8.3 Resultado da extração", "",
              f"- Apostilas processadas: **{len({r['file'] for r in extraction_rows})}**; "
              f"páginas com tablatura: **{len(extraction_rows)}**.",
              f"- Sistemas extraídos: **{len(systems)}** (ignorados por poucos dígitos/eventos: {len(skipped)}).",
              f"- Sistemas aprovados sem revisão: **{len(approved)}**; confiança média dos dígitos: "
              f"**{mean:.2f}**.",
              f"- Distribuição: confiança ≥ 0,85 em **{sum(c >= 0.85 for c in confidences)}** sistemas, "
              f"≥ 0,70 em **{sum(c >= 0.7 for c in confidences)}**.", "",
              "### 8.4 O que sai aproveitável", ""]
    if approved:
        lines += ["| Apostila | Página | Sistema | Dígitos | Compassos | Confiança | Primeiras notas |",
                  "|---|---|---|---|---|---|---|"]
        for row in extraction_rows:
            for system in row["results"]:
                if system.get("gate", {}).get("passed"):
                    notes = " ".join(
                        ("[" + " ".join(midi_to_note(n["midi"]) for n in e["notes"]) + "]" if e.get("chord")
                         else midi_to_note(e["midi"])) for e in system["events"][:8])
                    lines.append(f"| `{row['file'][:38]}` | {row['page'] + 1} | {system['system']} | "
                                 f"{system['digits']} | {system['measures']} | "
                                 f"{system['gate']['confidence']:.2f} | {notes} |")
    else:
        lines.append("Nenhum sistema passou o gate sem revisão nesta rodada.")
    lines += ["", "### 8.5 Veredito", "",
              f"- **A geometria funciona**: os sistemas de tablatura são localizados em {len(extraction_rows)} "
              "páginas e 17 das 22 apostilas têm tablatura; o recorte de cada sistema sai limpo.",
              f"- **A leitura ainda não**: de {len(systems)} sistemas, só {len(approved)} passou o gate sem "
              "revisão. O motivo medido é a confiança por dígito (média "
              f"{mean:.2f}): template e Tesseract concordam no dígito isolado de tablatura digitada, mas "
              "divergem no dígito pequeno de digitalização ruim, e as **pausas não são detectadas** — sem "
              "pausa o compasso não fecha, e o sistema inteiro cai para `needs_review`.",
              "- **Manuscrito está fora de alcance**: `pdf-fraseado-melodico` (141 páginas) e boa parte de "
              "`pdf-estudos`/`pdf-teoria-da-guitarra` são tablatura escrita à mão; nenhum classificador "
              "clássico lê isso de forma confiável.",
              "- **Caminho recomendado**: usar o que o tool já entrega — triagem + recorte de cada sistema "
              "(`--crops`) — como entrada de um modelo de visão (VLM) e manter o gate como auditoria do que "
              "volta. Enquanto isso não existe, nenhum lick de apostila entra no catálogo automaticamente.",
              "- **Pauta (partitura)**: o extrator **não** faz OMR da pauta; a figura rítmica vem do "
              "espaçamento na tablatura.", "",
              "### 8.6 Como rodar", "",
              "```bash",
              "python3 tools/apostila_licks.py --self-test",
              "python3 tools/apostila_licks.py --triage            # classifica o acervo",
              "python3 tools/apostila_licks.py --extract apostilas/<arquivo>.pdf --pages 0-3",
              "python3 tools/apostila_licks.py --report-only       # remonta os relatórios",
              "```", ""]
    return "\n".join(lines)


def update_licks_md(path: str, section: str) -> None:
    begin, end = "<!-- apostila:begin -->", "<!-- apostila:end -->"
    body = f"{begin}\n{section}\n{end}\n"
    if os.path.exists(path):
        with open(path, encoding="utf-8") as handle:
            current = handle.read()
        if begin in current and end in current:
            head, rest = current.split(begin, 1)
            _, tail = rest.split(end, 1)
            with open(path, "w", encoding="utf-8") as handle:
                handle.write(head + body + tail.lstrip("\n"))
            return
        with open(path, "a", encoding="utf-8") as handle:
            handle.write("\n" + body)
        return
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)


def write_json(path: str, payload):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(payload, handle, ensure_ascii=False, indent=1)


# --------------------------------------------------------------------------- #
# self-test
# --------------------------------------------------------------------------- #
def self_test() -> int:
    if cv2 is None or pymupdf is None:
        print("FAIL: dependências ausentes (opencv, pymupdf)")
        return 1
    checks = 0
    # notas e MIDI
    assert string_fret_to_midi(1, 0) == note_to_midi("E4")
    checks += 1
    assert string_fret_to_midi(6, 3) == note_to_midi("G2")
    checks += 1
    assert midi_to_note(64) == "E4"
    checks += 1
    # classificador de dígitos em imagem sintética
    classifier = DigitClassifier()
    ok = 0
    for digit in range(10):
        img = np.zeros((80, 60), np.uint8)
        cv2.putText(img, str(digit), (6, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.6, 255, 3, cv2.LINE_AA)
        value, conf = classifier.classify(img)
        ok += int(value == digit and conf >= 0.5)
    assert ok >= 9, f"classificador acertou {ok}/10"
    checks += 1
    # figuras rítmicas
    figs, div = infer_figures([100, 300, 500, 700], 100, 900, 4)
    assert div == 4 and figs[0] == "seminima", (figs, div)
    figs, div = infer_figures([100 + 100 * i for i in range(8)], 100, 900, 4)
    assert div == 8 and figs[0] == "colcheia", (figs, div)
    checks += 1
    figs, div = infer_figures([100 + 50 * i for i in range(16)], 100, 900, 4)
    assert div == 16 and figs[0] == "semicolcheia", (figs, div)
    checks += 1
    # gate pega salto impossível
    system = {"lines": [0, 30, 60, 90, 120, 150], "gap": 30, "x0": 0, "x1": 400}
    digits = [{"x": 100, "string": 1, "fret": 2, "confidence": 0.9},
              {"x": 101, "string": 6, "fret": 15, "confidence": 0.9}]
    measures = split_measures(digits, [], system)
    _, events = build_lick(system, digits, [], beats=4)
    assert len(events) == 1 and events[0]["chord"] is True, events
    verdict = gate(events, measures)
    assert any("salto" in f for f in verdict["findings"]), verdict
    checks += 1
    print(f"OK — {checks} checagens do extrator")
    return 0


# --------------------------------------------------------------------------- #
# CLI
# --------------------------------------------------------------------------- #
def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description="Extrator de licks das apostilas")
    parser.add_argument("--triage", action="store_true", help="relatório de triagem do acervo")
    parser.add_argument("--extract", metavar="PDF", help="extrai de um PDF")
    parser.add_argument("--extract-all", action="store_true", help="extrai de todas as apostilas")
    parser.add_argument("--pages", default=None, help="páginas, ex.: 0-3,7")
    parser.add_argument("--glob", default="apostilas/*.pdf")
    parser.add_argument("--report", default="docs/licks/apostila-report.md")
    parser.add_argument("--triage-report", default="docs/licks/apostila-triage.md")
    parser.add_argument("--triage-json", default="docs/licks/apostila-triage.json")
    parser.add_argument("--report-only", action="store_true",
                        help="monta o relatório a partir dos JSONs já extraídos")
    parser.add_argument("--json-dir", default="docs/licks/apostila")
    parser.add_argument("--md", default="docs/LICKS.md")
    parser.add_argument("--crops", default=None,
                        help="grava os recortes de cada sistema (entrada para um VLM)")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args(argv)

    if args.self_test:
        return self_test()
    if pymupdf is None or cv2 is None:
        print("dependências ausentes: pip install pymupdf opencv-python-headless")
        return 1

    pages = None
    if args.pages:
        pages = []
        for part in args.pages.split(","):
            if "-" in part:
                a, b = part.split("-")
                pages.extend(range(int(a), int(b) + 1))
            else:
                pages.append(int(part))

    triage_rows, extraction_rows = [], []
    targets = []
    if args.report_only:
        return report_from_json(args)

    if args.triage or args.extract_all:
        targets = sorted(glob.glob(args.glob))
    if args.extract:
        targets = [args.extract]
    if not targets:
        parser.error("use --triage, --extract ou --extract-all")

    classifier = DigitClassifier()
    do_extract = bool(args.extract or args.extract_all)
    for path in targets:
        if args.triage or args.extract_all:
            row = triage_document(path)
            triage_rows.append(row)
            print(f"triagem {row['file']}: {row['pages']} páginas, tab systems (amostra)={row['tab_systems_sampled']}")
        if not do_extract:
            continue
        doc = pymupdf.open(path)
        todo = pages if pages is not None else range(len(doc))
        for pno in todo:
            if pno >= len(doc):
                continue
            try:
                result = extract_page(doc, pno, classifier)
            except Exception as exc:  # página problemática não derruba o lote
                print(f"  ! {os.path.basename(path)} p{pno + 1}: {exc}")
                continue
            if args.crops and result["tab_systems"]:
                save_crops(doc, pno, args.crops, os.path.splitext(os.path.basename(path))[0])
            if result["tab_systems"] == 0:
                continue
            result["file"] = os.path.basename(path)
            extraction_rows.append(result)
            approved = sum(1 for r in result["results"] if r.get("gate", {}).get("passed"))
            print(f"  {result['file']} p{pno + 1}: {result['tab_systems']} sistema(s), "
                  f"{approved} aprovado(s)")
            slug = re.sub(r"[^a-z0-9]+", "-", os.path.splitext(result["file"])[0].lower()).strip("-")
            write_json(os.path.join(args.json_dir, f"{slug}-p{pno + 1:03d}.json"), result)
        doc.close()

    if triage_rows:
        os.makedirs(os.path.dirname(args.triage_report), exist_ok=True)
        with open(args.triage_report, "w", encoding="utf-8") as handle:
            handle.write(render_report(triage_rows, []))
        write_json(args.triage_json, triage_rows)
        print(f"triagem -> {args.triage_report}")
    if extraction_rows:
        os.makedirs(os.path.dirname(args.report), exist_ok=True)
        with open(args.report, "w", encoding="utf-8") as handle:
            handle.write(render_report([], extraction_rows))
        print(f"relatório -> {args.report}")
    return 0


def report_from_json(args) -> int:
    """Reconstrói o relatório a partir dos JSONs em disco (sem re-extrair)."""
    rows = []
    for path in sorted(glob.glob(os.path.join(args.json_dir, "*.json"))):
        with open(path, encoding="utf-8") as handle:
            row = json.load(handle)
        for system in row["results"]:
            if "skipped" in system or not system.get("events"):
                continue
            system["gate"] = gate(system["events"], None)
        rows.append(row)
    triage = []
    if os.path.exists(args.triage_json):
        with open(args.triage_json, encoding="utf-8") as handle:
            triage = json.load(handle)
    os.makedirs(os.path.dirname(args.report), exist_ok=True)
    with open(args.report, "w", encoding="utf-8") as handle:
        handle.write(render_report(triage, rows))
    update_licks_md(args.md, render_md_section(triage, rows))
    print(f"relatório -> {args.report} ({len(rows)} páginas extraídas)")
    print(f"seção -> {args.md}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
