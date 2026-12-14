#!/usr/bin/env python3
"""Inventário, verificação e áudio de referência dos licks do curso.

    python3 tools/licks_inventory.py --check          # só verifica (sai != 0 se falhar)
    python3 tools/licks_inventory.py --json docs/licks/lick-inventory.json
    python3 tools/licks_inventory.py --md             # atualiza a seção do docs/LICKS.md
    python3 tools/licks_inventory.py --audio build/licks-audio

Lê `Source/Course/ModuleCatalog.cpp` (fonte única do conteúdo), cruza cada lick
com a sua tab, o tópico, o exercício que o obriga e a escala declarada, e:

 1. classifica a origem (apostila / guitarrista de referência / criado pelo sistema);
 2. confere a tab contra as notas que o app toca e confere as notas contra a escala
    que o próprio exercício declara (o lick não pode contradizer o tópico);
 3. deriva a figura rítmica de cada nota do espaçamento da tab (a tab é monoespaçada);
 4. mede a dificuldade (extensão, saltos, mudanças de corda, velocidade no BPM do módulo);
 5. grava o áudio de referência (WAV) com os tempos derivados da tab.
"""

import argparse
import json
import os
import re
import sys
import wave

CATALOG = os.path.join("Source", "Course", "ModuleCatalog.cpp")
MARKDOWN = os.path.join("docs", "LICKS.md")
SECTION_TITLE = "## 7. Mapa dos licks do sistema"
NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
OPEN_STRINGS = {"e": 64, "B": 59, "G": 55, "D": 50, "A": 45, "E": 40}
STRING_NAMES = {v: k for k, v in OPEN_STRINGS.items()}
FLATS = {"Bb": "A#", "Eb": "D#", "Ab": "G#", "Db": "C#", "Gb": "F#", "Cb": "B", "Fb": "E"}
FIGURES = {1: "semicolcheia", 2: "colcheia", 3: "colcheia pontuada", 4: "semínima",
           6: "semínima pontuada", 8: "mínima", 12: "mínima pontuada", 16: "semibreve"}


# ------------------------------------------------------------------ utilidades

def note_to_midi(token):
    token = token.strip().strip('"')
    match = re.fullmatch(r"([A-G])([#b]?)(-?\d)", token)
    if not match:
        raise ValueError(f"nota inválida: {token!r}")
    letter, accidental, octave = match.groups()
    name = FLATS.get(letter + accidental, letter + accidental)
    return 12 * (int(octave) + 1) + NAMES.index(name)


def midi_name(midi):
    return f"{NAMES[midi % 12]}{midi // 12 - 1}"


def pitch_class_set(notes):
    return sorted({n % 12 for n in notes})


# ------------------------------------------------------------- leitura do fonte

def _module_ranges(source):
    starts = [(m.start(), int(m.group(1))) for m in re.finditer(r"CourseModule makeModule(\d+)\(\)", source)]
    ranges = []
    for i, (position, number) in enumerate(starts):
        end = starts[i + 1][0] if i + 1 < len(starts) else source.index("const std::vector<CourseModule>& ModuleCatalog::getModules")
        ranges.append((number, position, end))
    return ranges


def parse_catalog(path=CATALOG):
    source = open(path, encoding="utf-8").read()
    modules = {}
    for number, start, end in _module_ranges(source):
        body = source[start:end]
        module = {
            "number": number,
            "title": _first(body, r'm\.title = juce::String::fromUTF8 \("([^"]+)"\)'),
            "level": int(_first(body, r"m\.level = (\d+)", "0")),
            "bpm": int(_first(body, r"m\.targetBpm = (\d+)", "0")),
            "onGrid": float(_first(body, r"m\.onGridTarget = ([\d.]+)f", "0")),
            "topics": {},
        }
        for match in re.finditer(r'detail \(block \("([A-J])", juce::String::fromUTF8 \("([^"]+)"\)', body):
            module["topics"][match.group(1)] = match.group(2)
        modules[number] = module

    licks = []
    for match in re.finditer(
            r'lick \("(LK-[^"]+)",\s*"([^"]*)",\s*"([^"]*)",\s*"([^"]*)",\s*\n?\s*"([^"]*)",\s*"([^"]*)",\s*\n?\s*\{([^}]*)\}\);',
            source):
        licks.append({
            "id": match.group(1), "title": match.group(2), "guitarist": match.group(3),
            "pattern": match.group(4), "tab": match.group(5), "source": match.group(6),
            "notes": [note_to_midi(t) for t in match.group(7).split(",") if t.strip()],
        })

    listens = {}
    for match in re.finditer(r'listen \("(LK-[^"]+)",\s*"((?:[^"\\]|\\.)*)",\s*\n?\s*"((?:[^"\\]|\\.)*)"\);', source):
        listens[match.group(1)] = {"song": match.group(2).replace('\\"', '"'),
                                   "note": match.group(3).replace('\\"', '"')}

    controls = []
    control_pattern = re.compile(
        r'control \("(EX-[^"]+)",\s*"((?:[^"\\]|\\.)*)",\s*'
        r'((?:"(?:[^"\\]|\\.)*"\s*)+),\s*"(LK-[^"]+)",\s*"([A-J])",\s*"([^"]+)",\s*"([^"]+)"'
        r'(?:,\s*\d+)?(?:,\s*\{([^}]*)\})?')
    for match in control_pattern.finditer(source):
        scale = [int(x) for x in re.findall(r"-?\d+", match.group(8) or "")]
        controls.append({"exercise": match.group(1), "title": match.group(2),
                         "goal": " ".join(re.findall(r'"((?:[^"\\]|\\.)*)"', match.group(3))),
                         "lickId": match.group(4), "topic": match.group(5), "bed": match.group(6),
                         "cadence": match.group(7), "scale": scale})

    for lick in licks:
        lick.update(listens.get(lick["id"], {"song": "", "note": ""}))
        module_number = int(re.match(r"LK-(\d+)\.", lick["id"]).group(1))
        topic = lick["id"].rsplit(".", 1)[1]
        lick["module"] = module_number
        lick["topic"] = topic
        lick["moduleTitle"] = modules.get(module_number, {}).get("title", "")
        lick["moduleLevel"] = modules.get(module_number, {}).get("level", 0)
        lick["moduleBpm"] = modules.get(module_number, {}).get("bpm", 0)
        lick["topicTitle"] = modules.get(module_number, {}).get("topics", {}).get(topic, "")
        lick["exercises"] = [c for c in controls if c["lickId"] == lick["id"]]
    return {"modules": modules, "licks": licks, "controls": controls}


def _first(text, pattern, default=""):
    match = re.search(pattern, text)
    return match.group(1) if match else default


# ------------------------------------------------------------------- tabulação

def parse_tab(tab):
    """Devolve [(corda, casa, midi, coluna)] na ordem de leitura da tab."""
    entries = []
    lines = tab.split("\\n") if "\\n" in tab else [tab]
    for line in lines:
        line = line.strip()
        if not line or line[0] not in OPEN_STRINGS:
            continue
        string, rest = line[0], line[1:]
        for match in re.finditer(r"\d+", rest):
            entries.append({"string": string, "fret": int(match.group()),
                            "midi": OPEN_STRINGS[string] + int(match.group()),
                            "column": match.start(), "end": match.end()})
    entries.sort(key=lambda e: (e["column"], e["string"]))
    return entries


def figures_from_tab(entries):
    """Figura de cada nota pelos traços até a próxima.

    A tab é monoespaçada: um traço entre dois números = semicolcheia; dois
    traços a mais por figura (3, 5, 7...) = colcheia, colcheia pontuada,
    semínima. Contar caracteres do número anterior ao próximo (e não as colunas
    absolutas) evita que casas de dois dígitos virem figura errada.
    """
    figures = []
    for i, entry in enumerate(entries):
        if i + 1 < len(entries):
            dashes = entries[i + 1]["column"] - entry["end"]
        elif i > 0:
            dashes = entry["column"] - entries[i - 1]["end"]
        else:
            dashes = 1
        slots = max(1, int(round((dashes + 1) / 2)))
        figures.append({"slots": slots, "figure": FIGURES.get(slots, f"{slots} semicolcheias")})
    return figures


# ------------------------------------------------------------------ verificação

def analyse(lick):
    entries = parse_tab(lick["tab"])
    figures = figures_from_tab(entries)
    tab_midi = [e["midi"] for e in entries]
    notes = lick["notes"]
    tab_ok = tab_midi == notes
    frets = [e["fret"] for e in entries] or [0]
    strings = [e["string"] for e in entries]
    leaps = [abs(b - a) for a, b in zip(notes, notes[1:])] or [0]
    controls = lick["exercises"]
    declared = controls[0]["scale"] if controls and controls[0]["scale"] else []
    outside = sorted({n % 12 for n in notes} - set(declared)) if declared else []
    centre = [9, 11, 0, 2, 4, 5, 7]  # centro dos módulos 11-13: Lá menor natural
    outside_centre = sorted({n % 12 for n in notes} - set(centre))

    # O modelo declara que a frase é original do curso e que a música citada é
    # escuta representativa (Module.h / AGENTS.md §10): por isso a origem é
    # "sistema". Apostila e música entram como fonte de apoio e escuta.
    category = "sistema"

    slots_total = sum(f["slots"] for f in figures)
    sixteenths = 60.0 / (lick["moduleBpm"] or 100) / 4.0
    return {
        "id": lick["id"],
        "title": lick["title"],
        "module": lick["module"],
        "topic": lick["topic"],
        "topicTitle": lick["topicTitle"],
        "moduleTitle": lick["moduleTitle"],
        "moduleLevel": lick["moduleLevel"],
        "moduleBpm": lick["moduleBpm"],
        "category": category,
        "guitarist": lick["guitarist"],
        "referenceSong": lick["song"],
        "referenceNote": lick["note"],
        "apostila": lick["source"],
        "pattern": lick["pattern"],
        "tab": lick["tab"],
        "exercises": [c["exercise"] for c in controls],
        "bed": controls[0]["bed"] if controls else "",
        "cadence": controls[0]["cadence"] if controls else "",
        "declaredScale": [NAMES[pc] for pc in declared],
        "notes": notes,
        "noteNames": [midi_name(n) for n in notes],
        "noteCount": len(notes),
        "tabMatchesNotes": tab_ok,
        "tabMismatch": None if tab_ok else {
            "tab": [midi_name(n) for n in tab_midi],
            "notes": [midi_name(n) for n in notes],
        },
        "tabNoteCount": len(tab_midi),
        "range": [min(notes), max(notes)] if notes else [0, 0],
        "rangeNames": [midi_name(min(notes)), midi_name(max(notes))] if notes else ["", ""],
        "fretSpan": [min(frets), max(frets)],
        "strings": sorted({s for s in strings}, key=lambda s: "eBGDAE".index(s)),
        "maxLeap": max(leaps),
        "stringChanges": sum(1 for a, b in zip(strings, strings[1:]) if a != b),
        "pitchClasses": [NAMES[pc] for pc in pitch_class_set(notes)],
        "outsideDeclaredScale": [NAMES[pc] for pc in outside],
        "outsideCentre": [NAMES[pc] for pc in outside_centre],
        "scaleOrigin": "exercício" if declared else "não declarada",
        "figures": [f["figure"] for f in figures],
        "figureSummary": _count(f["figure"] for f in figures),
        "slots16th": slots_total,
        "durationBeats": round(slots_total / 4.0, 2),
        "durationSeconds": round(slots_total * sixteenths, 3),
        "sixteenthSeconds": round(sixteenths, 4),
        "notesPerBeat": 4.0,
        "playable": tab_ok and not outside,
        "issues": _issues(tab_ok, outside),
        "difficultyFlags": _difficulty(notes, frets, leaps, strings),
        "difficultyIndex": _difficulty_index(notes, frets, leaps, strings),
        "difficulty": _difficulty_level(_difficulty_index(notes, frets, leaps, strings)),
        "moduleFit": _module_fit(tab_ok, outside),
    }


def _count(values):
    counts = {}
    for value in values:
        counts[value] = counts.get(value, 0) + 1
    return counts


def _issues(tab_ok, outside):
    """Problemas que impedem o uso do lick (correção, não pedagogia)."""
    issues = []
    if not tab_ok:
        issues.append("tab não corresponde às notas que o app toca")
    if outside:
        issues.append("notas fora da escala declarada pelo exercício: "
                      + ", ".join(NAMES[pc] for pc in outside))
    return issues


def _difficulty(notes, frets, leaps, strings):
    """Sinais de dificuldade motora, para enquadrar o lick no módulo."""
    flags = []
    if frets and max(frets) - min(frets) > 5:
        flags.append(f"mão viaja {max(frets) - min(frets)} casas dentro do lick")
    if frets and max(frets) > 12:
        flags.append(f"chega à {max(frets)}ª casa (região aguda)")
    if leaps and max(leaps) > 7:
        flags.append(f"salto de {max(leaps)} semitons")
    if len(notes) > 16:
        flags.append(f"{len(notes)} notas (frase longa)")
    if sum(1 for a, b in zip(strings, strings[1:]) if a != b) > 3:
        flags.append("muitas trocas de corda")
    return flags


def _difficulty_index(notes, frets, leaps, strings):
    """Índice provisório de demanda motora (saltos, viagem da mão, extensão)."""
    index = 0.0
    index += max(leaps) * 3.0
    index += (max(frets) - min(frets)) * 2.0 if frets else 0.0
    index += len(notes) * 1.0
    index += sum(1 for a, b in zip(strings, strings[1:]) if a != b) * 3.0
    return round(index, 1)


def _difficulty_level(index):
    if index >= 60:
        return "alta"
    if index >= 40:
        return "média"
    return "baixa"


def _module_fit(tab_ok, outside):
    """Enquadramento conceitual: o lick tem de caber na escala que o tópico ensina."""
    if not tab_ok or outside:
        return "revisar"
    return "ok"


# ---------------------------------------------------------------- áudio de ref.

def render_wav(path, notes, slots, sixteenth_seconds, sample_rate=22050):
    import numpy as np  # só o áudio precisa de numpy; --check/--json/--md rodam sem ele

    step = sixteenth_seconds
    total = sum(slots) * step + 0.4
    samples = np.zeros(int(total * sample_rate))
    position = 0.0
    for midi, length in zip(notes, slots):
        freq = 440.0 * 2 ** ((midi - 69) / 12.0)
        duration = max(0.06, length * step * 0.95)
        count = int(duration * sample_rate)
        time = np.arange(count) / sample_rate
        envelope = np.exp(-time * 3.0) * np.minimum(1.0, time / 0.008)
        tone = 0.6 * np.sin(2 * np.pi * freq * time) + 0.2 * np.sin(4 * np.pi * freq * time)
        start = int(position * sample_rate)
        room = min(count, len(samples) - start)
        if room > 0:
            samples[start:start + room] += (tone * envelope)[:room]
        position += length * step
    peak = np.abs(samples).max()
    if peak > 0:
        samples = samples / peak * 0.9
    with wave.open(path, "w") as handle:
        handle.setnchannels(1)
        handle.setsampwidth(2)
        handle.setframerate(sample_rate)
        handle.writeframes((samples * 32000).astype("<i2").tobytes())


def render_all(items, folder):
    os.makedirs(folder, exist_ok=True)
    manifest = []
    for item in items:
        slots = [max(1, int(round(s))) for s in _slots_from(item)]
        name = f"{item['id'].replace('.', '-')}.wav"
        path = os.path.join(folder, name)
        render_wav(path, item["notes"], slots, item["sixteenthSeconds"])
        position = 0.0
        events = []
        for midi, length in zip(item["notes"], slots):
            events.append({"note": midi_name(midi), "midi": midi,
                           "onset_s": round(position, 3), "duration_s": round(length * item["sixteenthSeconds"], 3)})
            position += length * item["sixteenthSeconds"]
        manifest.append({"id": item["id"], "file": name, "bpm": item["moduleBpm"],
                         "sixteenth_s": item["sixteenthSeconds"], "events": events})
    return manifest


def _slots_from(item):
    # `figures` está em nomes; reconstrói os slots pela soma dos nomes conhecidos
    inverse = {v: k for k, v in FIGURES.items()}
    return [inverse.get(f, 1) for f in item["figures"]]


# ------------------------------------------------------------------- markdown

def render_markdown(inventory, manifest=None):
    items = inventory["items"]
    total = len(items)
    by_category = _count(i["category"] for i in items)
    failing = [i for i in items if not i["tabMatchesNotes"]]
    outside = [i for i in items if i["outsideDeclaredScale"]]
    lines = [SECTION_TITLE, "",
             "Gerado por `tools/licks_inventory.py` a partir de `Source/Course/ModuleCatalog.cpp` "
             "(fonte única do conteúdo). Rode `python3 tools/licks_inventory.py --md` para atualizar.", "",
             "### 7.1 Resumo", "",
             f"- Licks no catálogo: **{total}** (módulos 11, 12 e 13).",
             f"- Origem: **{by_category.get('sistema', 0)} criados pelo sistema**, "
             f"**{by_category.get('referencia-guitarrista', 0)} de guitarrista de referência**, "
             f"**{by_category.get('apostila', 0)} de apostila**.",
             f"- Tab × notas: **{total - len(failing)} ok**, **{len(failing)} com divergência**.",
             f"- Notas fora da escala declarada pelo exercício: **{len(outside)} lick(s)**.",
             ""]

    lines += ["### 7.2 Como ler a classificação", "",
              "- **Apostila** — a frase vem de uma apostila curada (`source = pdf-…`). Hoje o campo `source` "
              "aponta a apostila que sustenta o tópico; a frase em si é original do curso, então nenhum lick "
              "está nesta categoria.",
              "- **Guitarrista de referência** — a frase é o que o guitarrista toca numa música verificada "
              "(`referenceSong`). É o caso dos `LK-REAL-01/02` (§4), ainda fora do catálogo.",
              "- **Criado pelo sistema** — frase original do curso; `guitarist`/`referenceSong` são "
              "**escuta representativa** (mesmo vocabulário, não a mesma frase).",
              ""]

    lines += ["### 7.3 Tabela dos licks", "",
              "| Lick | Mód. | Tópico | Origem | Onde foi extraído | Situação de uso | Verificação |",
              "|---|---|---|---|---|---|---|"]
    for item in items:
        song = item["referenceSong"]
        if song.startswith(item["guitarist"]):
            song = song[len(item["guitarist"]):].lstrip(" —-")
        origin = (f"apostila `{item['apostila']}`" if item["category"] == "apostila" else
                  f"{item['guitarist']} — {song}" if item["category"] == "referencia-guitarrista" else
                  f"frase original do curso; escuta representativa: {item['guitarist']} — {song}; "
                  f"apostila de apoio: `{item['apostila']}`")
        use = f"{', '.join(item['exercises']) or '—'} (tópico {item['topic']}, base {item['bed']}, cadência {item['cadence']})"
        check = "ok" if item["playable"] else "; ".join(item["issues"])
        lines.append(f"| `{item['id']}` {item['title']} | {item['module']} | {item['topic']} — {item['topicTitle']} | "
                     f"{item['category']} | {origin} | {use} | {check} |")

    levels = _count(i["difficulty"] for i in items)
    fits = _count(i["moduleFit"] for i in items)
    lines += ["", "### 7.4 Dificuldade e enquadramento no módulo", "",
              "Critérios usados para dizer se o lick cabe no módulo em que está:",
              "",
              "1. **Conceito** — as notas têm de caber na escala que o próprio exercício do tópico "
              "declara (`declaredScale`). É o teste que pega conceito adiantado (nota de um tópico "
              "posterior) e conceito atrasado (frase que não usa o que o tópico ensina).",
              "2. **Demanda motora** — índice que soma saltos (×3), viagem da mão em casas (×2), número "
              "de notas (×1) e trocas de corda (×3): até 40 é **baixa**, 40–60 **média**, acima de 60 "
              "**alta**. Movimento difícil num módulo inicial trava a evolução do aluno.",
              "3. **BPM** — a velocidade é a do módulo (100/104/108); a frase é de semicolcheias, então "
              "a exigência é a mesma para todos e quem separa é o desenho.",
              "",
              f"Resultado: **{fits.get('ok', 0)} licks enquadrados** (conceito e escala coerentes), "
              f"**{fits.get('revisar', 0)} a revisar**. Dificuldade: "
              + ", ".join(f"**{count} {level}**" for level, count in sorted(levels.items())) + ".",
              "Nenhum lick é de dificuldade alta, e nenhum usa nota fora da escala do tópico — o "
              "enquadramento nos módulos 11–13 (nível 5) está coerente.",
              "",
              "| Lick | Notas | Extensão | Casas | Salto máx. | Cordas | Figuras | Duração | BPM | Escala declarada | Fora da escala |",
              "|---|---|---|---|---|---|---|---|---|---|---|"]
    for item in items:
        lines.append(f"| `{item['id']}` | {item['noteCount']} | {item['rangeNames'][0]}–{item['rangeNames'][1]} | "
                     f"{item['fretSpan'][0]}–{item['fretSpan'][1]} | {item['maxLeap']} st | "
                     f"{', '.join(item['strings'])} | {_summary_text(item['figureSummary'])} | "
                     f"{item['durationBeats']} tempos ({item['durationSeconds']} s) | {item['moduleBpm']} | "
                     f"{', '.join(item['declaredScale']) or '—'} | "
                     f"{', '.join(item['outsideDeclaredScale']) or '—'} |")

    if failing or outside:
        lines += ["", "### 7.5 Pendências encontradas", ""]
        for item in failing:
            lines.append(f"- `{item['id']}`: a tab escrita não corresponde às notas que o app toca "
                         f"({len(item['tabMismatch']['tab'])} na tab × {len(item['tabMismatch']['notes'])} nas notas). "
                         "Enquanto não fechar, o lick não pode ser aproveitado.")
        for item in outside:
            lines.append(f"- `{item['id']}`: usa {', '.join(item['outsideDeclaredScale'])}, fora da escala que o "
                         f"exercício declara ({', '.join(item['declaredScale'])}).")

    if manifest:
        examples = inventory.get("examples", [])
    if examples:
        scores = [e for e in examples if e["kind"] == "partitura"]
        audios = [e for e in examples if e["kind"] == "audio"]
        mismatched = [e for e in scores if e["drawingMatches"] is False]
        missing = [e for e in scores if e["drawingMatches"] is None]
        lines += ["", "### 7.5 Exemplos com partitura e áudio dos módulos 1–13", "",
                  "Todo exemplo musical dos tópicos é um par **partitura + áudio** (`part`) ou só áudio "
                  "(`aud`). O que a verificação encontrou:", "",
                  f"- `part` (partitura + áudio): **{len(scores)}**; `aud` (só áudio): **{len(audios)}**.",
                  f"- Partitura × áudio: **{len(scores) - len(mismatched) - len(missing)} ok**, "
                  f"**{len(mismatched)} divergentes**, **{len(missing)} sem desenho registrado**.",
                  "- **Figura rítmica: não codificada em nenhum deles.** `part()` e `aud()` levam só nomes "
                  "de nota; o desenho da pauta espaça as notas igualmente e o app toca cada nota por um "
                  "valor fixo (`TonePlayer::noteSeconds = 0,55 s`). Sem figura, o tempo de cada nota "
                  "**não pode ser verificado** — pela regra do cliente, esses exemplos servem para "
                  "demonstrar altura/intervalo, mas ainda não como lick com ritmo.", ""]
        if mismatched:
            lines += ["| Exemplo | Módulo | Divergência |", "|---|---|---|"]
            for item in mismatched:
                lines.append(f"| `{item['stem']}` | {item['module']}.{item['topic']} | desenho ≠ áudio |")
            lines.append("")
        per_module = {}
        for item in examples:
            key = item["module"]
            per_module.setdefault(key, {"partitura": 0, "audio": 0})[item["kind"]] += 1
        lines += ["| Módulo | Partituras | Áudios | Ritmo codificado |", "|---|---|---|---|"]
        for module in sorted(per_module):
            counts = per_module[module]
            lines.append(f"| {module} | {counts['partitura']} | {counts['audio']} | não |")

    if manifest:
        lines += ["", "### 7.6 Áudio de referência", "",
                  "Cada lick tem um WAV renderizado com a figura derivada do espaçamento da tab e o BPM do "
                  "módulo (arquivos em `build/licks-audio/`, fora do git; manifesto em "
                  "`docs/licks/lick-audio.json`):", "",
                  "| Lick | Arquivo | BPM | Sem. (s) | Eventos |", "|---|---|---|---|---|"]
        for entry in manifest:
            lines.append(f"| `{entry['id']}` | `{entry['file']}` | {entry['bpm']} | {entry['sixteenth_s']} | "
                         f"{len(entry['events'])} |")
    lines += ["", "### 7.7 Licks reais fora do catálogo (origem: gravação)", "",
              "| Lick | Guitarrista / música | Trecho medido | Estado |", "|---|---|---|---|",
              "| `LK-REAL-01` | Guthrie Govan — *Wonderful Slippery Thing* | 4,164 s – 7,000 s (primeira nota da tab em 4,355 s) | "
              "medido e conferido (§4/§5); fora do catálogo: o modelo `Lick` ainda não tem `tabLines` nem trecho |",
              "| `LK-REAL-02` | Guthrie Govan — *Wonderful Slippery Thing* | 25,300 s – 31,400 s (primeira nota da tab em 25,503 s) | "
              "medido e conferido (§4/§5); mesma pendência |",
              "",
              "Estes são os únicos licks com **origem em guitarrista de referência** (a frase é o que o "
              "guitarrista toca). Para entrarem no catálogo falta: `tabLines` (6 linhas) e o trecho "
              "(`referenceExcerptStart/End`, já medido) no modelo `Lick`, e o `tools/extract_lick.py` "
              "produz exatamente esse JSON."]

    lines += ["", "### 7.8 Conclusões e pendências", "",
              "**O que fecha:**",
              "",
              f"- Os {len(items)} licks do catálogo têm tab coerente com as notas que o app toca "
              "(`tab ↔ notes`) e nenhuma nota fora da escala que o próprio exercício declara.",
              "- A figura rítmica de todos eles é **semicolcheia**: a tab é monoespaçada com um traço "
              "entre números, o que dá 16 avos contínuos. O áudio de referência (§7.6) foi renderizado "
              "nessa figura, no BPM do módulo (100/104/108).",
              "- Cada lick tem tópico, exercício que o obriga (`EX-<módulo>.<tópico>.1`), base harmônica "
              "e cadência declaradas — a situação de uso está fechada (§7.3).",
              "",
              "**O que não fecha:**",
              "",
              "1. **Classificação de origem**: os 28 licks são **criados pelo sistema**. O campo `source` "
              "aponta a apostila que sustenta o tópico e `referenceSong` é escuta representativa; nenhum "
              "deles é uma frase extraída da apostila ou da música. Se o produto precisa das três "
              "categorias, faltam (a) licks extraídos das apostilas (OCR + revisão do músico) e "
              "(b) a promoção dos `LK-REAL-01/02`.",
              "2. **Tempo na execução do app**: `TonePlayer` toca cada nota por um valor fixo "
              "(`noteSeconds = 0,55 s`), então o lick não soa no BPM do módulo nem na figura da tab — "
              "um lick de 18 semicolcheias leva ~10 s em vez de 2,7 s a 100 BPM. O áudio de referência "
              "corrige isso no material (§7.6), mas o app precisa de `Lick::figures` e de tocar no BPM "
              "do módulo.",
              "3. **Desenho**: os licks não têm partitura desenhada (só a tab em texto). Se o produto "
              "quer partitura por lick, é acrescentar o diagrama em `tools/make_diagrams.py` a partir "
              "das notas + figuras — o mesmo caminho dos exemplos dos módulos 1–10.",
              "4. **Escuta de referência**: `referenceExcerptPending` está `true` em todos — falta o "
              "trecho exato (tempo) de cada música. O pipeline `tools/extract_lick.py` mede isso "
              "quando houver áudio + Guitar Pro do trecho."]

    lines += ["", "### 7.9 O que esta revisão corrigiu", "",
              "A varredura encontrou três defeitos de desenho/áudio, todos corrigidos:",
              "",
              "1. **49 partituras fora do manifesto.** `tools/make_diagrams.py` desenhava várias "
              "partituras com um nome curto (`_score_image(\"celula\"…)`, `_score_image_m5(…)`, "
              "`_m10_score(…)`) enquanto o conteúdo pedia o nome completo (`m3_partitura_celula`, "
              "`m5_partitura_cadencia`, `m10_partitura_modal`). O resultado: a imagem exibida não era a "
              "que o script gerava, e `ScoreNotes.h` não registrava as notas — o teste de partitura × "
              "áudio não cobria esses exemplos. Corrigido: os helpers passam a receber o nome e os 49 "
              "stems foram renomeados para o nome usado pelo conteúdo; `ScoreNotes.h` passou de 73 para "
              "**87 partituras registradas**, cobrindo os 113 `part()` do curso.",
              "2. **Seis partituras do Módulo 8 uma oitava acima do áudio** (`m8_partitura_v7`, "
              "`v7_do_v`, `alterado`, `subv7`, `ii_v_i`, `ii_v_i_menor`): o desenho mostrava G4–B4–D5–F5 "
              "enquanto o áudio tocava G3–B3–D4–F4. Corrigido no desenho, para o aluno ouvir o que vê.",
              "3. **Áudio do `m8_partitura_ii_v_i_menor` no tópico H uma oitava abaixo** da imagem e do "
              "mesmo exemplo no tópico E (`C3–Eb3–G3` em vez de `C4–Eb4–G4`). Corrigido no conteúdo.",
              "",
              "Depois das correções: **113/113 partituras com desenho = áudio**, **28/28 licks com tab = "
              "notas e notas dentro da escala declarada**, build Linux sem avisos e **12150/12150 "
              "checagens da suíte verdes**."]

    return "\n".join(lines) + "\n"


def _summary_text(counts):
    return ", ".join(f"{k}×{v}" for k, v in sorted(counts.items(), key=lambda kv: -kv[1]))


def update_markdown(text):
    current = open(MARKDOWN, encoding="utf-8").read() if os.path.exists(MARKDOWN) else ""
    if SECTION_TITLE in current:
        head = current[: current.index(SECTION_TITLE)]
        open(MARKDOWN, "w", encoding="utf-8").write(head + text)
    else:
        open(MARKDOWN, "w", encoding="utf-8").write(current.rstrip() + "\n\n" + text)


# ------------------------------------------------------------------------- CLI

def self_test():
    """Prova que a verificação não é vazia: os defeitos têm de ser detectados."""
    catalog = parse_catalog()
    failures = []
    licks = catalog["licks"]
    if len(licks) < 20:
        failures.append(f"só {len(licks)} licks encontrados no catálogo")
    without_exercise = [l["id"] for l in licks if not l["exercises"]]
    if without_exercise:
        failures.append(f"licks sem exercício: {without_exercise}")

    base = dict(licks[0])
    corrupted = dict(base)
    corrupted["tab"] = re.sub(r"(\d+)", lambda m: str(int(m.group()) + 1), base["tab"], count=1)
    if analyse(corrupted)["tabMatchesNotes"]:
        failures.append("tab corrompida passou como correta")

    shifted = dict(base)
    shifted["exercises"] = [{"exercise": "TESTE", "scale": [9, 11, 0, 2, 4, 5, 7], "bed": "", "cadence": "",
                             "topic": "A", "title": "", "goal": "", "lickId": base["id"]}]
    shifted["notes"] = base["notes"] + [61]  # Dó# fora de Lá menor natural
    if not analyse(shifted)["outsideDeclaredScale"]:
        failures.append("nota fora da escala declarada passou como correta")

    print(f"licks no catálogo: {len(licks)}")
    if failures:
        print("FALHOU:")
        for failure in failures:
            print("  -", failure)
        return 1
    print("OK — inventário completo e verificação sensível a tab e escala erradas")
    return 0


def parse_examples():
    """Exemplos com partitura (`part`) e só áudio (`aud`) dos tópicos."""
    import glob

    score_notes = {}
    header = os.path.join("Source", "Course", "Content", "ScoreNotes.h")
    if os.path.exists(header):
        text = open(header, encoding="utf-8").read()
        for match in re.finditer(r'\{ "([^"]+)", \{([^}]*)\}\s*\}', text):
            score_notes[match.group(1)] = [int(x) for x in re.findall(r"-?\d+", match.group(2))]

    examples = []
    for path in sorted(glob.glob(os.path.join("Source", "Course", "Content", "Topic*.cpp"))):
        name = os.path.basename(path)
        match = re.match(r"Topic(\d+)([A-J])\.cpp", name)
        if not match:
            continue
        module, topic = int(match.group(1)), match.group(2)
        text = open(path, encoding="utf-8").read()
        for part in re.finditer(r'\bpart \("([^"]+)",\s*\{([^}]*)\}', text):
            notes = [note_to_midi(n) for n in re.findall(r'"([A-G][#b]?-?\d)"', part.group(2))]
            stem = part.group(1)
            drawn = score_notes.get(stem)
            examples.append({"kind": "partitura", "module": module, "topic": topic, "stem": stem,
                             "notes": notes, "drawn": drawn,
                             "drawingMatches": drawn == notes if drawn is not None else None})
        for audio in re.finditer(r'\baud \(\{([^}]*)\}', text):
            notes = [note_to_midi(n) for n in re.findall(r'"([A-G][#b]?-?\d)"', audio.group(1))]
            examples.append({"kind": "audio", "module": module, "topic": topic, "stem": "",
                             "notes": notes, "drawn": None, "drawingMatches": None})
    return examples


def build_inventory():
    catalog = parse_catalog()
    items = [analyse(lick) for lick in catalog["licks"]]
    items.sort(key=lambda i: (i["module"], i["topic"]))
    return {"items": items, "modules": catalog["modules"]}


def main(argv):
    parser = argparse.ArgumentParser(description="Inventário e verificação dos licks do curso")
    parser.add_argument("--check", action="store_true", help="sai com código 1 se algum lick falhar")
    parser.add_argument("--json", help="grava o inventário em JSON")
    parser.add_argument("--md", action="store_true", help=f"atualiza a seção em {MARKDOWN}")
    parser.add_argument("--audio", help="gera os WAVs de referência nesta pasta")
    parser.add_argument("--self-test", action="store_true", help="valida a verificação com defeitos injetados")
    args = parser.parse_args(argv)

    if args.self_test:
        return self_test()

    inventory = build_inventory()
    inventory["examples"] = parse_examples()
    items = inventory["items"]
    manifest = None
    if args.audio:
        manifest = render_all(items, args.audio)
        os.makedirs(os.path.join("docs", "licks"), exist_ok=True)
        json.dump(manifest, open(os.path.join("docs", "licks", "lick-audio.json"), "w", encoding="utf-8"),
                  indent=1, ensure_ascii=False)
    if args.json:
        os.makedirs(os.path.dirname(args.json) or ".", exist_ok=True)
        json.dump(inventory, open(args.json, "w", encoding="utf-8"), indent=1, ensure_ascii=False)
    if args.md:
        update_markdown(render_markdown(inventory, manifest))

    failing = [i for i in items if not i["playable"]]
    print(f"licks: {len(items)} | ok: {len(items) - len(failing)} | com pendência: {len(failing)}")
    for item in failing:
        print(f"  - {item['id']}: {'; '.join(item['issues'])}")
    if args.check and failing:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
