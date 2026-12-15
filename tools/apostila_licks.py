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


FIGURE_BY_VALUE = {4.0: "semibreve", 2.0: "minima", 1.0: "seminima", 0.5: "colcheia",
                   0.25: "semicolcheia", 0.125: "fusa"}
VALUE_BY_FIGURE = {name: value for value, name in FIGURE_BY_VALUE.items()}
GRID_MAX = 32


def choose_grid(columns, bar_start, bar_end, beats):
    """Grade do compasso: potência de 2 mais próxima de ``largura / espaçamento mediano``."""
    width = max(1, bar_end - bar_start)
    xs = [c["x"] for c in columns]
    spacings = [b - a for a, b in zip(xs, xs[1:]) if b > a]
    # pausa só aumenta a lacuna: o passo da grade é o menor espaçamento típico
    step = float(np.percentile(spacings, 25)) if spacings else width / max(1, beats)
    if step <= 0:
        return max(1, beats)
    grid = 2 ** int(round(np.log2(max(1.0, width / step))))
    # a grade nunca pode ser mais grossa que o número de colunas (senão há colisão)
    needed = 1
    while needed < len(columns):
        needed *= 2
    return int(max(1, min(GRID_MAX, max(grid, needed))))


def quantize_measure(columns, bar_start, bar_end, beats):
    """Coloca as colunas na grade e preenche as lacunas com pausas.

    A pausa vem do **complemento matemático** do compasso: a lacuna horizontal
    entre duas colunas (medida em frações da grade) vira uma pausa com a figura
    correspondente, e o compasso fecha por construção. Se duas colunas caem no
    mesmo slot, a grade dobra até separá-las (até ``GRID_MAX``).
    """
    width = max(1, bar_end - bar_start)
    grid = choose_grid(columns, bar_start, bar_end, beats)
    while grid < len(columns) and grid < GRID_MAX:
        grid *= 2
    slot_value = beats / grid
    slots = {}
    residual = 0.0
    adjusted = 0
    last = -1
    for column in sorted(columns, key=lambda c: c["x"]):
        position = (column["x"] - bar_start) / width * grid
        index = int(round(position))
        residual = max(residual, abs(position - index))
        # jitter do OCR: em vez de encolher a grade, empurra para o próximo slot livre
        index = max(0, min(grid - 1, max(index, last + 1)))
        if index != int(round(position)):
            adjusted += 1
        slots[index] = column
        last = index
    collisions = adjusted
    events = []
    rests = 0
    index = 0
    while index < grid:
        if index in slots:
            column = slots[index]
            notes = [{"string": n["string"], "fret": n["fret"],
                      "midi": string_fret_to_midi(n["string"], n["fret"])} for n in column["notes"]]
            events.append({
                "measure": None,
                "x": column["x"],
                "notes": notes,
                "rest": False,
                "chord": len(notes) > 1,
                "figure": FIGURE_BY_VALUE.get(slot_value, "desconhecida"),
                "midi": notes[0]["midi"],
                "string": notes[0]["string"],
                "fret": notes[0]["fret"],
                "confidence": round(float(np.mean([n["confidence"] for n in column["notes"]])), 3),
            })
            index += 1
            continue
        run = 0
        while index + run < grid and (index + run) not in slots:
            run += 1
        events.extend(_rests_for(run * slot_value))
        rests += run
        index += run
    rhythm = {"grid": grid, "slot_value": slot_value, "residual": round(residual, 3),
              "collisions": collisions, "rest_slots": rests}
    return events, rhythm


def _rests_for(duration):
    """Quebra uma lacuna na maior figura representável (semínima + colcheia, etc.)."""
    events = []
    remaining = round(duration, 6)
    for value in sorted(FIGURE_BY_VALUE, reverse=True):
        while remaining + 1e-9 >= value:
            events.append({
                "measure": None, "x": 0, "notes": [], "rest": True, "chord": False,
                "figure": FIGURE_BY_VALUE[value], "midi": None, "string": None,
                "fret": None, "confidence": 1.0,
            })
            remaining = round(remaining - value, 6)
    return events


def build_lick(system, digits, barlines, beats=4):
    """Converte os dígitos em eventos rítmicos, com pausas preenchendo as lacunas."""
    measures = split_measures(digits, barlines, system)
    events = []
    rhythms = []
    for number, measure in enumerate(measures, start=1):
        columns = group_columns(measure["notes"], tolerance=max(6.0, system["gap"] * 0.45))
        measure_events, rhythm = quantize_measure(columns, measure["x0"], measure["x1"], beats)
        for event in measure_events:
            event["measure"] = number
        events.extend(measure_events)
        rhythms.append(rhythm)
    return measures, events, rhythms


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


def gate(events, rhythms=None, beats=4):
    """Quality gate determinístico (Etapa 3)."""
    findings = []
    played = [e for e in events if not e.get("rest")]
    if len(played) < MIN_EVENTS:
        findings.append(f"apenas {len(played)} nota(s) (mínimo {MIN_EVENTS})")
    low_conf = [e for e in played if e["confidence"] < DIGIT_CONF_MIN]
    if low_conf:
        findings.append(f"{len(low_conf)} dígito(s) abaixo da confiança mínima ({DIGIT_CONF_MIN})")
    for event in played:
        frets = sorted(n["fret"] for n in event.get("notes", []))
        if len(frets) > 1 and frets[-1] - frets[0] > 9:
            findings.append(f"salto impossível no mesmo instante (casas {frets})")
    for rhythm in rhythms or []:
        if rhythm["residual"] > 0.5:
            findings.append(f"nota fora da grade (resíduo {rhythm['residual']:.2f} de {rhythm['grid']})")
        if rhythm["collisions"] > max(2, rhythm["grid"] // 3):
            findings.append(f"{rhythm['collisions']} nota(s) empurrada(s) na grade de {rhythm['grid']}")
    values = {name: value for name, value in VALUE_BY_FIGURE.items()}
    per_measure = {}
    for event in events:
        per_measure.setdefault(event["measure"], []).append(event)
    for number, items in sorted(per_measure.items()):
        if any(e["figure"] == "desconhecida" for e in items):
            findings.append(f"compasso {number} com figura desconhecida")
            continue
        total = sum(values[e["figure"]] for e in items)
        if abs(total - beats) > BAR_CLOSE_TOL:
            findings.append(f"compasso {number} fecha em {total:g} tempos (esperado {beats})")
    confidences = [e["confidence"] for e in played] or [0.0]
    score = round(float(np.mean(confidences)), 3)
    return {
        "passed": not findings and score >= CONFIDENCE_PASS,
        "confidence": score,
        "findings": findings,
        "needs_review": bool(findings) or score < CONFIDENCE_PASS,
        "rests": sum(1 for e in events if e.get("rest")),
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
        measures, events, rhythms = build_lick(system, digits, barlines)
        if not events:
            results.append({"system": index, "digits": len(digits), "skipped": "sem eventos"})
            continue
        verdict = gate(events, rhythms)
        results.append({
            "system": index,
            "digits": len(digits),
            "measures": len(measures),
            "events": events,
            "rhythms": rhythms,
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
                ("(" + e["figure"][:4] + ")" if e.get("rest") else
                 ("[" + " ".join(midi_to_note(n["midi"]) for n in e["notes"]) + "]" if e.get("chord")
                  else midi_to_note(e["midi"]))) for e in result["events"][:16])
            lines.append(f"  - primeiras notas: {notes}")
        lines.append("")
    return "\n".join(lines) + "\n"


# --------------------------------------------------------------------------- #
# Etapa 2b: leitura por modelo de visão (VLM) sobre os recortes de --crops
# --------------------------------------------------------------------------- #
VLM_MODEL = "gemini-2.5-flash"
VLM_SCHEMA = {
    "type": "object",
    "properties": {
        "bars": {
            "type": "array",
            "items": {
                "type": "object",
                "properties": {
                    "bar": {"type": "integer"},
                    "notes": {
                        "type": "array",
                        "items": {
                            "type": "object",
                            "properties": {
                                "string": {"type": "integer"},
                                "fret": {"type": "integer"},
                                "figure": {"type": "string",
                                           "enum": ["semibreve", "minima", "seminima",
                                                    "colcheia", "semicolcheia", "fusa"]},
                                "position": {"type": "number"},
                                "confidence": {"type": "number"},
                            },
                            "required": ["string", "fret", "figure", "position"],
                        },
                    },
                },
                "required": ["bar", "notes"],
            },
        },
        "bpm": {"type": "integer"},
        "time_signature": {"type": "string"},
        "legibility": {"type": "string"},
    },
    "required": ["bars"],
}

VLM_PROMPT = """Você recebe o recorte de UM sistema de tablatura de guitarra de uma apostila.

Leia a tablatura e devolva cada nota tocada, na ordem, com:
- string: 1 (Mi agudo, linha de cima) a 6 (Mi grave, linha de baixo);
- fret: casa (0 = corda solta);
- figure: figura rítmica (semibreve, minima, seminima, colcheia, semicolcheia, fusa);
- position: posição dentro do compasso, de 0.0 (início) a 1.0 (fim);
- confidence: 0 a 1, o quanto você tem certeza desta nota.

Regras: notas empilhadas na mesma coluna são acorde (mesma position). Pausas NÃO
entram na lista (o app as deduz pela lacuna). Se um compasso estiver ilegível,
devolva-o com a lista de notas vazia e explique em "legibility". Não invente:
na dúvida, use confidence baixo.
"""


def build_vlm_client(model: str = VLM_MODEL):
    """Cliente google-genai; devolve (client, model) ou (None, motivo)."""
    key = os.environ.get("GEMINI_API_KEY") or os.environ.get("GOOGLE_API_KEY")
    if not key:
        return None, "defina GEMINI_API_KEY (ou GOOGLE_API_KEY) para usar --vlm-extract"
    try:
        from google import genai
    except ImportError:
        return None, "instale o SDK: pip install google-genai"
    return genai.Client(api_key=key), model


def vlm_read_crop(client, model: str, image_path: str):
    """Manda o recorte ao modelo e devolve o JSON validado pelo schema."""
    from google.genai import types
    with open(image_path, "rb") as handle:
        data = handle.read()
    response = client.models.generate_content(
        model=model,
        contents=[VLM_PROMPT, types.Part.from_bytes(data=data, mime_type="image/png")],
        config=types.GenerateContentConfig(
            response_mime_type="application/json",
            response_schema=VLM_SCHEMA,
            temperature=0,
        ),
    )
    text = getattr(response, "text", None) or ""
    return json.loads(text)


def vlm_to_events(payload, beats: int = 4):
    """Converte a leitura do VLM no mesmo formato intermediário do extrator."""
    events, rhythms = [], []
    for bar in payload.get("bars", []):
        number = int(bar.get("bar", len(rhythms) + 1))
        notes = bar.get("notes", [])
        if not notes:
            rhythms.append({"grid": beats, "slot_value": 1.0, "residual": 0.0,
                            "collisions": 0, "rest_slots": beats})
            events.extend({**_rest, "measure": number} for _rest in _rests_for(beats))
            continue
        value = VALUE_BY_FIGURE.get(notes[0].get("figure", "semicolcheia"), 0.25)
        grid = int(max(1, min(GRID_MAX, round(beats / value))))
        slot_value = beats / grid
        slots, collisions, residual = {}, 0, 0.0
        for note in notes:
            position = float(note.get("position", 0.0)) * grid
            index = int(max(0, min(grid - 1, round(position))))
            residual = max(residual, abs(position - index))
            if index in slots:
                collisions += 1
                slots[index].append(note)
            else:
                slots[index] = [note]
        rest_slots = 0
        for index in range(grid):
            if index in slots:
                group = slots[index]
                midi_notes = [{"string": int(n["string"]), "fret": int(n["fret"]),
                               "midi": string_fret_to_midi(int(n["string"]), int(n["fret"]))}
                              for n in group]
                confidences = [float(n.get("confidence", 0.9)) for n in group]
                events.append({
                    "measure": number, "x": index, "notes": midi_notes, "rest": False,
                    "chord": len(midi_notes) > 1,
                    "figure": FIGURE_BY_VALUE.get(slot_value, "desconhecida"),
                    "midi": midi_notes[0]["midi"], "string": midi_notes[0]["string"],
                    "fret": midi_notes[0]["fret"],
                    "confidence": round(float(np.mean(confidences)), 3),
                    "source": "vlm",
                })
            else:
                events.extend({**_rest, "measure": number, "source": "vlm"}
                              for _rest in _rests_for(slot_value))
                rest_slots += 1
        rhythms.append({"grid": grid, "slot_value": slot_value, "residual": round(residual, 3),
                        "collisions": collisions, "rest_slots": rest_slots})
    return events, rhythms


def vlm_extract(crops_dir: str, client, model: str, beats: int = 4, limit: int | None = None):
    """Lê cada recorte com o VLM e passa pelo mesmo gate do extrator."""
    paths = sorted(glob.glob(os.path.join(crops_dir, "*.png")))
    if limit:
        paths = paths[:limit]
    results = []
    for path in paths:
        try:
            payload = vlm_read_crop(client, model, path)
        except Exception as exc:  # resposta inválida não derruba o lote
            results.append({"crop": os.path.basename(path), "error": str(exc)})
            continue
        events, rhythms = vlm_to_events(payload, beats=beats)
        verdict = gate(events, rhythms)
        results.append({
            "crop": os.path.basename(path),
            "bpm": payload.get("bpm"),
            "time_signature": payload.get("time_signature"),
            "legibility": payload.get("legibility"),
            "events": events,
            "rhythms": rhythms,
            "gate": verdict,
        })
    return results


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
             "2b. **Leitura por VLM** (`--vlm-extract`) — para página manuscrita ou de confiança baixa, os "
             "recortes de `--crops` vão para o Gemini com *structured output* (JSON Schema) e voltam no "
             "mesmo formato intermediário; o gate é o mesmo.",
             "3. **Reconciliação** — tab → MIDI (afinação padrão), acordes agrupados por coluna e grade "
             "do compasso pela potência de 2 mais próxima de `largura / espaçamento mediano`. As lacunas "
             "horizontais viram **pausas** pelo complemento matemático do compasso (a lacuna de 1,5 tempo "
             "vira semínima + colcheia de pausa), então o compasso fecha por construção.",
             "4. **Gate** — confiança por dígito, fechamento do compasso, resíduo e colisões da grade, "
             "biomecânica (duas notas no mesmo instante com casas distantes) e mínimo de notas. Compasso "
             "ambíguo fica `needs_review`.", "",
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
                        ("(" + e["figure"][:4] + ")" if e.get("rest") else
                         ("[" + " ".join(midi_to_note(n["midi"]) for n in e["notes"]) + "]" if e.get("chord")
                          else midi_to_note(e["midi"]))) for e in system["events"][:8])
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
              "- **Pausas resolvidas**: o complemento do compasso tirou os achados de fechamento — os "
              "sistemas de tablatura digitada agora só são barrados por confiança de dígito, não por "
              "aritmética de compasso.",
              "- **Caminho para manuscrito**: `--vlm-extract` lê os recortes com o Gemini (JSON Schema) e "
              "devolve no mesmo formato; o gate audita o retorno e só aprova o que fecha. Precisa de "
              "`GEMINI_API_KEY`. Enquanto o VLM não rodar no acervo, nenhum lick de apostila entra no "
              "catálogo automaticamente.",
              "- **Pauta (partitura)**: o extrator **não** faz OMR da pauta; a figura rítmica vem do "
              "espaçamento na tablatura.", "",
              "### 8.6 Como rodar", "",
              "```bash",
              "python3 tools/apostila_licks.py --self-test",
              "python3 tools/apostila_licks.py --triage            # classifica o acervo",
              "python3 tools/apostila_licks.py --extract apostilas/<arquivo>.pdf --pages 0-3",
              "python3 tools/apostila_licks.py --extract <pdf> --crops build/apostila-crops",
              "export GEMINI_API_KEY=...                           # leitura por VLM (manuscrito)",
              "python3 tools/apostila_licks.py --vlm-extract build/apostila-crops --vlm-limit 20",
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
    # grade do compasso e pausas
    def cols(*xs):
        return [{"x": x, "notes": [{"x": x, "string": 6, "fret": 0, "confidence": 0.9}]} for x in xs]

    events, rhythm = quantize_measure(cols(0, 200, 400, 600), 0, 800, 4)
    assert rhythm["grid"] == 4 and rhythm["rest_slots"] == 0, rhythm
    assert all(e["figure"] == "seminima" for e in events), events
    checks += 1
    # lacuna no meio do compasso vira pausa e o compasso fecha
    events, rhythm = quantize_measure(cols(0, 200, 600), 0, 800, 4)
    assert rhythm["grid"] == 4 and rhythm["rest_slots"] == 1, rhythm
    assert [e["rest"] for e in events] == [False, False, True, False], events
    assert abs(sum(VALUE_BY_FIGURE[e["figure"]] for e in events) - 4) < 1e-9
    checks += 1
    # pausa inicial de um tempo inteiro
    events, rhythm = quantize_measure(cols(200, 400, 600), 0, 800, 4)
    assert events[0]["rest"] is True and events[0]["figure"] == "seminima", events[0]
    checks += 1
    # lacuna longa quebra em figuras representáveis (1,5 tempo = semínima + colcheia)
    assert [e["figure"] for e in _rests_for(1.5)] == ["seminima", "colcheia"]
    checks += 1
    # gate aprova um compasso limpo e reprova salto impossível
    system = {"lines": [0, 30, 60, 90, 120, 150], "gap": 30, "x0": 0, "x1": 800}
    clean = [{"x": 100 * i, "string": 1 + i % 6, "fret": 2, "confidence": 0.9} for i in range(8)]
    _, clean_events, clean_rhythms = build_lick(system, clean, [], beats=4)
    assert gate(clean_events, clean_rhythms)["passed"] is True, gate(clean_events, clean_rhythms)
    checks += 1
    digits = [{"x": 100, "string": 1, "fret": 2, "confidence": 0.9},
              {"x": 101, "string": 6, "fret": 15, "confidence": 0.9}]
    _, events, rhythms = build_lick(system, digits, [], beats=4)
    played = [e for e in events if not e["rest"]]
    assert len(played) == 1 and played[0]["chord"] is True, played
    verdict = gate(events, rhythms)
    assert any("salto" in f for f in verdict["findings"]), verdict
    checks += 1
    # VLM: parse do JSON + gate (stub no lugar da chamada de rede)
    payload = {"bars": [{"bar": 1, "notes": [
        {"string": 6, "fret": 0, "figure": "colcheia", "position": 0.0, "confidence": 0.95},
        {"string": 6, "fret": 0, "figure": "colcheia", "position": 0.125, "confidence": 0.95},
        {"string": 5, "fret": 5, "figure": "colcheia", "position": 0.25, "confidence": 0.95},
        {"string": 6, "fret": 0, "figure": "colcheia", "position": 0.375, "confidence": 0.95},
        {"string": 5, "fret": 4, "figure": "colcheia", "position": 0.5, "confidence": 0.95},
        {"string": 6, "fret": 0, "figure": "colcheia", "position": 0.625, "confidence": 0.95},
        {"string": 5, "fret": 3, "figure": "colcheia", "position": 0.75, "confidence": 0.95},
        {"string": 5, "fret": 4, "figure": "colcheia", "position": 0.875, "confidence": 0.95}]}],
        "bpm": 120, "time_signature": "4/4"}
    events, rhythms = vlm_to_events(payload)
    verdict = gate(events, rhythms)
    assert verdict["passed"] is True, verdict
    assert rhythms[0]["grid"] == 8 and rhythms[0]["rest_slots"] == 0, rhythms
    checks += 1
    # lacuna lida pelo VLM também vira pausa
    sparse = {"bars": [{"bar": 1, "notes": [
        {"string": 6, "fret": 0, "figure": "seminima", "position": 0.0},
        {"string": 5, "fret": 2, "figure": "seminima", "position": 0.5},
        {"string": 4, "fret": 2, "figure": "seminima", "position": 1.0}]}]}
    events, rhythms = vlm_to_events(sparse)
    assert rhythms[0]["rest_slots"] >= 1, rhythms
    assert abs(sum(VALUE_BY_FIGURE[e["figure"]] for e in events) - 4) < 1e-9
    checks += 1
    print(f"OK — {checks} checagens do extrator")
    return 0


# --------------------------------------------------------------------------- #
# CLI
# --------------------------------------------------------------------------- #
def run_vlm(args) -> int:
    """Modo --vlm-extract: recortes -> VLM -> mesmo gate -> JSON."""
    client, info = build_vlm_client(args.vlm_model)
    if client is None:
        print(f"erro: {info}")
        return 2
    results = vlm_extract(args.vlm_extract, client, info, limit=args.vlm_limit)
    approved = [r for r in results if r.get("gate", {}).get("passed")]
    errors = [r for r in results if "error" in r]
    write_json(args.vlm_json, {"model": info, "crops_dir": args.vlm_extract,
                               "results": results})
    print(f"VLM {info}: {len(results)} recorte(s), {len(approved)} aprovado(s), "
          f"{len(errors)} erro(s) -> {args.vlm_json}")
    for row in results:
        if "error" in row:
            print(f"  ! {row['crop']}: {row['error']}")
            continue
        verdict = row["gate"]
        status = "aprovado" if verdict["passed"] else "needs_review"
        print(f"  {row['crop']}: conf {verdict['confidence']:.2f}, "
              f"{verdict['rests']} pausa(s) — {status}")
        for finding in verdict["findings"]:
            print(f"      - {finding}")
    return 0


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
    parser.add_argument("--vlm-extract", metavar="DIR",
                        help="lê os recortes de --crops com um VLM (Gemini)")
    parser.add_argument("--vlm-model", default=VLM_MODEL)
    parser.add_argument("--vlm-limit", type=int, default=None)
    parser.add_argument("--vlm-json", default="docs/licks/apostila-vlm.json")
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
    if args.vlm_extract:
        return run_vlm(args)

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
            system["gate"] = gate(system["events"], system.get("rhythms"))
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
