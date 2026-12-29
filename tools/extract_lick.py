#!/usr/bin/env python3
"""Extrai um lick do Guitar Pro e confere contra a gravação de referência.

    python3 tools/extract_lick.py --gp docs/inbox/wst.gp5 \
        --audio docs/inbox/wst.mp3 --phrase 0:25-0:31 --out docs/licks/lk.json

    # quando o compasso já é conhecido, não dependa da busca por tempo:
    python3 tools/extract_lick.py --gp mp3/glasgow_kiss.gp3 --bars 116-118:1 \
        --audio "mp3/Glasgow Kiss.mp3" --out docs/licks/lk.json

Etapas:
 1. lê o Guitar Pro (.gp3/.gp4/.gp5 via pyguitarpro; .gpx/.gp via zipfile +
    score.gpif), pegando a trilha de guitarra: corda, casa, MIDI, figura,
    ligadura, pausa, acorde, BPM, fórmula de compasso e **repetições**;
 2. monta a linha do tempo de **execução** (`playback_timeline`): expande
    `repeatOpen`/`repeatClose`/`repeatAlternative` e aplica as mudanças de
    andamento. É essa linha do tempo — não a leitura linear da partitura — que
    traduz um instante do áudio para o compasso do GP;
 3. localiza o trecho por `--phrase mm:ss-mm:ss` (linha do tempo de execução) ou
    por `--bars A-B[:n]` (compasso direto, sem depender do áudio);
 4. confere altura e ataque de cada nota contra o áudio e exporta o JSON no
    schema do catálogo Lick. A conferência tem **gate**: se o pico do
    alinhamento for ambíguo ou a altura não casar, o JSON sai com
    `validation.audio_conferido = false` e o motivo — nunca com um acerto falso.
"""

import argparse
import json
import os
import sys
import zipfile
import xml.etree.ElementTree as ET

import numpy as np
from scipy import signal

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import analyze_reference as ar  # noqa: E402  (ferramentas irmãs)

NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
STANDARD_TUNING = [64, 59, 55, 50, 45, 40]  # corda 1 (mi agudo) .. 6 (mi grave)
GP_EXTENSIONS = (".gp3", ".gp4", ".gp5", ".gpx", ".gp")
NOTE_VALUES = {"Whole": 4.0, "Half": 2.0, "Quarter": 1.0, "Eighth": 0.5, "8th": 0.5,
               "16th": 0.25, "Sixteenth": 0.25, "32nd": 0.125, "ThirtySecond": 0.125,
               "64th": 0.0625, "SixtyFourth": 0.0625}
FIGURES = {0.0625: "semifusa", 0.0833: "tercina de semicolcheia",
           0.125: "fusa", 0.1667: "tercina de colcheia", 0.3333: "tercina de colcheia",
           0.25: "semicolcheia",
           0.5: "colcheia", 0.75: "colcheia pontuada", 1.0: "semínima",
           1.5: "semínima pontuada", 2.0: "mínima", 3.0: "mínima pontuada",
           4.0: "semibreve"}


def midi_name(m):
    return f"{NAMES[int(m) % 12]}{int(m) // 12 - 1}"


# ---------------------------------------------------------------- leitura do GP

def _duration_quarters(duration):
    value = getattr(duration, "value", 4) or 4
    quarters = 4.0 / float(value)
    if getattr(duration, "isDotted", False):
        quarters *= 1.5
    tuplet = getattr(duration, "tuplet", None)
    if tuplet is not None and getattr(tuplet, "enters", 1) and getattr(tuplet, "times", 1):
        quarters *= tuplet.times / tuplet.enters
    return quarters


def read_score(path, track_index=0):
    ext = os.path.splitext(path)[1].lower()
    if ext in (".gp3", ".gp4", ".gp5"):
        return _read_pyguitarpro(path, track_index)
    if ext in (".gpx", ".gp"):
        return _read_gpif(path, track_index)
    raise SystemExit(f"formato não suportado: {ext} (aceito: {', '.join(GP_EXTENSIONS)})")


def _read_pyguitarpro(path, track_index):
    import guitarpro

    song = guitarpro.parse(path)
    if track_index >= len(song.tracks):
        raise SystemExit(f"o arquivo tem {len(song.tracks)} trilhas; pedido índice {track_index}")
    track = song.tracks[track_index]
    tuning = [s.value for s in sorted(track.strings, key=lambda s: s.number)]
    tempo_map = [(0.0, float(song.tempo))]
    notes, measures, chords = [], [], []
    q = 0.0
    for measure in track.measures:
        header = measure.header
        num = header.timeSignature.numerator
        den = header.timeSignature.denominator.value
        measures.append({"index": header.number, "start_q": round(q, 4), "num": num, "den": den,
                         "repeat_open": bool(getattr(header, "isRepeatOpen", False)),
                         "repeat_close": int(getattr(header, "repeatClose", -1) or -1),
                         "repeat_alternative": int(getattr(header, "repeatAlternative", 0) or 0)})
        beats_q = 0.0
        measure_start_ticks = getattr(header, "start", 0) or 0
        voice = measure.voices[0] if measure.voices else None
        for beat in (voice.beats if voice else []):
            dq = _duration_quarters(beat.duration)
            if getattr(beat, "start", None) is not None:
                beats_q = (beat.start - measure_start_ticks) / 960.0
            effect = getattr(beat, "effect", None)
            mtc = getattr(effect, "mixTableChange", None) if effect else None
            if mtc is not None and getattr(mtc, "tempo", None) is not None and mtc.tempo.value:
                tempo_map.append((q + beats_q, float(mtc.tempo.value)))
            chord = getattr(effect, "chord", None) if effect else None
            if chord is not None and getattr(chord, "name", ""):
                chords.append({"onset_q": round(q + beats_q, 4), "name": chord.name})
            played = [n for n in beat.notes if n.type != guitarpro.NoteType.rest]
            if not played:
                notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": True,
                              "string": None, "fret": None, "midi": None, "tie": False})
            for n in played:
                string = int(n.string)
                # No PyGuitarPro, Note.value é a CASA (fret), não o MIDI.
                fret = int(n.value)
                midi = tuning[string - 1] + fret
                notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": False,
                              "string": string, "fret": fret, "midi": midi,
                              "tie": n.type == guitarpro.NoteType.tie,
                              "hammer": bool(getattr(n.effect, "hammer", False)),
                              "slide": bool(getattr(n.effect, "slides", None)),
                              "bend": bool(getattr(n.effect, "bend", None)
                                           and getattr(n.effect.bend, "points", None)),
                              "vibrato": bool(getattr(n.effect, "vibrato", False))})
            beats_q += dq
        q += max(4.0 * num / den, beats_q)
    return {"file": path, "format": "guitarpro", "title": song.title, "artist": song.artist,
            "track": track.name, "tuning": tuning, "tempo_map": sorted(tempo_map),
            "measures": measures, "notes": notes, "chords": chords}


def _text(element, path, default=None):
    found = element.find(path) if element is not None else None
    if found is None or found.text is None:
        return default
    return found.text.strip()


def _note_property(note, name):
    for prop in note.findall("./Properties/Property"):
        if prop.get("name") == name:
            for child in prop:
                if child.text and child.text.strip():
                    return child.text.strip()
            return "flag"
    return None


def _tempo_value(text):
    # GPIF grava o andamento como "120 2" (BPM + unidade); vale o primeiro número.
    return float(str(text).split()[0])


def _read_gpif(path, track_index):
    with zipfile.ZipFile(path) as z:
        target = next((n for n in z.namelist() if n.lower().endswith("score.gpif")), None)
        if target is None:
            raise SystemExit(f"{path}: não achei score.gpif dentro do pacote")
        root = ET.fromstring(z.read(target))

    rhythms = {}
    for rhythm in root.iter("Rhythm"):
        quarters = NOTE_VALUES.get(_text(rhythm, "NoteValue", "Quarter"), 1.0)
        dot = rhythm.find("AugmentationDot")
        if dot is not None:
            quarters *= 1.5 ** int(dot.get("count", "1") or 1)
        tuplet = rhythm.find("PrimaryTuplet")
        if tuplet is not None:
            quarters *= float(tuplet.get("den", "2")) / float(tuplet.get("num", "3"))
        rhythms[rhythm.get("id")] = quarters

    master_bars = []
    for bar in root.findall(".//MasterBars/MasterBar"):
        time_text = _text(bar, "Time", "")
        if time_text and "/" in time_text:
            try:
                num, den = (int(x) for x in time_text.split("/"))
            except ValueError:
                num, den = 4, 4
        else:
            num = int(_text(bar, "Time/Signature/Num", 4) or 4)
            den = int(_text(bar, "Time/Signature/Den", 4) or 4)
        repeat = bar.find("Repeat")
        repeat_open = bool(repeat is not None and (repeat.get("start") or "").lower() == "true")
        repeat_close = -1
        if repeat is not None and (repeat.get("end") or "").lower() == "true":
            count = repeat.get("count")
            repeat_close = max(1, int(count) - 1) if count else 1
        alternate = _text(bar, "AlternateEndings", "") or ""
        master_bars.append({
            "num": num, "den": den, "tempo": _text(bar, "Tempo"),
            "bars": (_text(bar, "Bars", "") or "").split(),
            "repeat_open": repeat_open, "repeat_close": repeat_close,
            "repeat_alternative": int(alternate.split()[0]) if alternate.split() else 0,
        })

    tempo_map = []
    for automation in root.iter("Automation"):
        if _text(automation, "Type") != "Tempo":
            continue
        value = _text(automation, "Value")
        if not value:
            continue
        bar_index = int(_text(automation, "Bar", "0") or 0)
        position = float(_text(automation, "Position", "0") or 0)
        pos_q = sum(4.0 * mb["num"] / mb["den"] for mb in master_bars[:bar_index]) + position / 960.0
        tempo_map.append((pos_q, _tempo_value(value)))
    master_tempo = _text(root, ".//MasterTrack/Tempo")
    if master_tempo:
        tempo_map.append((0.0, _tempo_value(master_tempo)))

    tracks = root.findall(".//Tracks/Track")
    if track_index >= len(tracks):
        raise SystemExit(f"o arquivo tem {len(tracks)} trilhas; pedido índice {track_index}")
    track = tracks[track_index]
    name = _text(track, "Name", f"Track {track_index + 1}")
    tuning_text = _text(track, ".//Property[@name='Tuning']/Pitches")
    tuning = [int(x) for x in tuning_text.split()] if tuning_text else list(STANDARD_TUNING)
    if len(tuning) != 6:
        tuning = list(STANDARD_TUNING)
    tuning = tuning[::-1]  # GPIF lista do grave para o agudo

    # GP7/8 guarda vozes, beats e notas em listas globais; fixtures antigas
    # aninham tudo dentro de Bar/Voice/Beat. Aceitamos os dois formatos.
    global_layout = (root.find("Voices") is not None and root.find("Beats") is not None
                     and root.find("Notes") is not None)
    bars_by_id = {bar.get("id"): bar for bar in root.findall("Bars/Bar")}
    voices_by_id = {voice.get("id"): voice for voice in root.findall("Voices/Voice")}
    beats_by_id = {beat.get("id"): beat for beat in root.findall("Beats/Beat")}
    notes_by_id = {note.get("id"): note for note in root.findall("Notes/Note")}
    staff_bars = track.findall(".//Staff/Bars/Bar")

    notes, chords, measures = [], [], []
    q = 0.0
    for i, master in enumerate(master_bars):
        num, den = master["num"], master["den"]
        measures.append({"index": i + 1, "start_q": round(q, 4), "num": num, "den": den,
                         "repeat_open": master["repeat_open"],
                         "repeat_close": master["repeat_close"],
                         "repeat_alternative": master["repeat_alternative"]})
        if master["tempo"]:
            tempo_map.append((q, _tempo_value(master["tempo"])))
        bar = None
        if master["bars"] and track_index < len(master["bars"]):
            bar = bars_by_id.get(master["bars"][track_index])
        if bar is None and i < len(staff_bars):
            bar = bars_by_id.get(staff_bars[i].get("id"))
        voice_end_q = 0.0
        voice_ids = (bar.findtext("Voices") or "").split() if bar is not None else []
        voices = ([voices_by_id.get(v) for v in voice_ids if v != "-1"]
                  if voice_ids else (bar.findall("./Voices/Voice") if bar is not None else []))
        for voice in voices:
            if voice is None:
                continue
            beat_ids = (voice.findtext("Beats") or "").split()
            beats = ([beats_by_id.get(b) for b in beat_ids]
                     if beat_ids else voice.findall("./Beats/Beat"))
            beats_q = 0.0
            for beat in beats:
                if beat is None:
                    continue
                rhythm = beat.find("Rhythm")
                dq = rhythms.get(rhythm.get("ref") if rhythm is not None else None, 1.0)
                chord = beat.find("Chord")
                if chord is not None:
                    chord_name = _text(chord, "Name") or chord.get("Name")
                    if chord_name:
                        chords.append({"onset_q": round(q + beats_q, 4), "name": chord_name})
                note_ids = (beat.findtext("Notes") or "").split()
                note_elems = ([notes_by_id.get(n) for n in note_ids]
                              if note_ids else beat.findall("./Notes/Note"))
                if not note_elems:
                    notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": True,
                                  "string": None, "fret": None, "midi": None, "tie": False})
                for note in note_elems:
                    if note is None:
                        continue
                    string_raw = _note_property(note, "String")
                    if string_raw is None or string_raw == "flag":
                        continue
                    string = (6 - int(string_raw)) if global_layout else int(string_raw)
                    fret_raw = _note_property(note, "Fret")
                    fret = int(fret_raw) if fret_raw and fret_raw != "flag" else 0
                    midi_raw = _note_property(note, "Midi")
                    midi = int(midi_raw) if midi_raw and midi_raw != "flag" else tuning[string - 1] + fret
                    notes.append({
                        "onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": False,
                        "string": string, "fret": fret, "midi": midi,
                        "tie": _note_property(note, "TieDestination") is not None,
                        "hammer": _note_property(note, "HopoDestination") is not None,
                        "slide": _note_property(note, "Slide") is not None,
                        "bend": _note_property(note, "Bend") is not None,
                        "vibrato": _note_property(note, "Vibrato") is not None,
                    })
                beats_q += dq
            voice_end_q = max(voice_end_q, beats_q)
        q += max(4.0 * num / den, voice_end_q)

    return {"file": path, "format": "gpif", "title": _text(root, ".//Score/Title", ""),
            "artist": _text(root, ".//Score/Artist", ""), "track": name, "tuning": tuning,
            "tempo_map": sorted(tempo_map) or [(0.0, 120.0)], "measures": measures,
            "notes": notes, "chords": chords}


# ------------------------------------------------------------ linha do tempo

def seconds_function(score):
    tempo_map = sorted(score["tempo_map"]) or [(0.0, 120.0)]
    points = []
    seconds = 0.0
    prev_q, prev_bpm = tempo_map[0]
    if prev_q > 0:
        points.append((0.0, 0.0))
        seconds = prev_q * 60.0 / prev_bpm
    points.append((prev_q, seconds))
    for q, bpm in tempo_map[1:]:
        seconds += (q - prev_q) * 60.0 / prev_bpm
        points.append((q, seconds))
        prev_q, prev_bpm = q, bpm

    def to_seconds(q):
        last_q, last_s = points[0]
        bpm = tempo_map[0][1]
        for pq, ps in points:
            if q >= pq:
                last_q, last_s = pq, ps
                bpm = next((b for qq, b in tempo_map if qq == pq), bpm)
            else:
                break
        return last_s + (q - last_q) * 60.0 / bpm

    return to_seconds, prev_bpm


# ------------------------------------------------- linha do tempo de execução

def measure_duration_s(score, measure, to_seconds=None):
    to_seconds = to_seconds or seconds_function(score)[0]
    start = measure["start_q"]
    return to_seconds(start + 4.0 * measure["num"] / measure["den"]) - to_seconds(start)


def repeat_blocks(measures):
    """Blocos de repetição (posições 0-based) com passes e casas alternativas.

    `repeat_close` é o número de repetições *além* da primeira (o "x2" do GP
    grava 1); por isso `passes = repeat_close + 1`.
    """
    blocks = []
    i = 0
    while i < len(measures):
        if measures[i].get("repeat_open"):
            close_at, passes = None, 2
            for j in range(i, len(measures)):
                close = measures[j].get("repeat_close", -1)
                if close not in (None, 0, -1):
                    close_at = j
                    passes = int(close) + 1
                    break
            if close_at is None:
                i += 1
                continue
            alt1 = [k for k in range(i, close_at + 1)
                    if measures[k].get("repeat_alternative") == 1]
            alt2 = []
            k = close_at + 1
            while k < len(measures) and measures[k].get("repeat_alternative") == 2:
                alt2.append(k)
                k += 1
            blocks.append((i, close_at, passes, alt1, alt2))
            i = (alt2[-1] + 1) if alt2 else close_at + 1
        else:
            i += 1
    return blocks


def playback_timeline(score):
    """Ordem de execução dos compassos: repete, pula casas e soma o tempo real.

    A partitura é lida linearmente em `seconds_function`; um arquivo com
    repetições, porém, não é executado linearmente. Esta é a linha do tempo que
    traduz o instante do áudio para o compasso que está soando.
    """
    measures = score["measures"]
    to_seconds, _ = seconds_function(score)
    by_open = {block[0]: block for block in repeat_blocks(measures)}
    sequence = []
    i = 0
    while i < len(measures):
        if i in by_open:
            open_at, close_at, passes, alt1, alt2 = by_open[i]
            if alt1:
                body = list(range(open_at, alt1[0]))
                first_ending = list(range(alt1[0], close_at + 1))
                second_ending = alt2 if alt2 else [close_at]
                sequence += body + first_ending
                for _ in range(passes - 1):
                    sequence += body + second_ending
                i = second_ending[-1] + 1
            else:
                sequence += list(range(open_at, close_at + 1)) * passes
                i = close_at + 1
        else:
            sequence.append(i)
            i += 1

    occurrences, seen = [], {}
    t = 0.0
    for position in sequence:
        measure = measures[position]
        duration = measure_duration_s(score, measure, to_seconds)
        seen[measure["index"]] = seen.get(measure["index"], 0) + 1
        occurrences.append({"bar": measure["index"], "position": position,
                            "pass": seen[measure["index"]],
                            "start_s": round(t, 4), "end_s": round(t + duration, 4),
                            "dur_s": round(duration, 4)})
        t += duration

    by_bar = {}
    for occurrence in occurrences:
        by_bar.setdefault(occurrence["bar"], []).append(occurrence)
    return {"occurrences": occurrences, "by_bar": by_bar, "duration_s": round(t, 4),
            "blocks": repeat_blocks(measures)}


def playback_notes(score, timeline=None):
    """Notas com o instante em que soam na execução (não na leitura linear)."""
    timeline = timeline or playback_timeline(score)
    to_seconds, _ = seconds_function(score)
    by_measure = {}
    for measure in score["measures"]:
        by_measure[measure["index"]] = measure
    out = []
    for occurrence in timeline["occurrences"]:
        measure = by_measure[occurrence["bar"]]
        start_q = measure["start_q"]
        end_q = start_q + 4.0 * measure["num"] / measure["den"]
        base_s = to_seconds(start_q)
        for note in score["notes"]:
            if start_q <= note["onset_q"] < end_q:
                played = dict(note)
                played["bar"] = measure["index"]
                played["pass"] = occurrence["pass"]
                played["playback_s"] = round(occurrence["start_s"] + to_seconds(note["onset_q"]) - base_s, 4)
                out.append(played)
    out.sort(key=lambda n: (n["playback_s"], n["string"] or 0))
    return out


def locate_playback_window(score, window, timeline=None):
    """Compassos e notas que soam em [t0, t1] segundo a linha do tempo real."""
    timeline = timeline or playback_timeline(score)
    t0, t1 = window
    occurrences = [o for o in timeline["occurrences"]
                   if o["end_s"] > t0 and o["start_s"] < t1]
    notes = [n for n in playback_notes(score, timeline) if t0 <= n["playback_s"] <= t1]
    return {"occurrences": occurrences, "notes": notes,
            "bars": [o["bar"] for o in occurrences], "window": [t0, t1]}


def notes_in_bars(score, start_bar, end_bar, end_notes=None):
    """Notas dos compassos `start_bar..end_bar` (1-based), na partitura.

    `end_notes` limita a quantidade de notas do último compasso — útil para
    "do compasso 116 até a 1ª nota do 118" (`--bars 116-118:1`).
    """
    measures = [m for m in score["measures"] if start_bar <= m["index"] <= end_bar]
    if not measures:
        raise SystemExit(f"compassos {start_bar}-{end_bar} não existem na trilha")
    first, last = measures[0], measures[-1]
    start_q = first["start_q"]
    end_q = last["start_q"] + 4.0 * last["num"] / last["den"]
    selected = [n for n in score["notes"] if start_q <= n["onset_q"] < end_q]
    selected.sort(key=lambda n: (n["onset_q"], n["string"] or 0))
    if end_notes is not None:
        before = [n for n in selected if n["onset_q"] < last["start_q"]]
        final = [n for n in selected if n["onset_q"] >= last["start_q"]][:end_notes]
        selected = before + final
        measures = measures[:-1] + ([last] if final else [])
    return selected, measures


def _occurrence_after(timeline, bar, after_s=0.0):
    for occurrence in timeline["occurrences"]:
        if occurrence["bar"] == bar and occurrence["start_s"] >= after_s - 1e-9:
            return occurrence
    return None


def playback_span_for_bars(score, timeline, start_bar, end_bar, notes):
    """Instante de execução do primeiro compasso e do fim das notas escolhidas."""
    to_seconds, _ = seconds_function(score)
    first = _occurrence_after(timeline, start_bar)
    if first is None:
        return None
    by_bar = {m["index"]: m for m in score["measures"]}
    starts = {}
    for bar in {n["bar"] for n in notes}:
        occurrence = _occurrence_after(timeline, bar, first["start_s"])
        if occurrence is not None:
            starts[bar] = occurrence
    times = []
    for note in notes:
        occurrence = starts.get(note["bar"])
        if occurrence is None:
            continue
        measure = by_bar[note["bar"]]
        offset = to_seconds(note["onset_q"]) - to_seconds(measure["start_q"])
        onset = occurrence["start_s"] + offset
        duration = to_seconds(note["onset_q"] + note["dur_q"]) - to_seconds(note["onset_q"])
        times.append((onset, onset + duration))
    if not times:
        return None
    return {"start_s": round(min(t[0] for t in times), 3),
            "end_s": round(max(t[1] for t in times), 3),
            "bars": sorted({n["bar"] for n in notes})}


# -------------------------------------------------------------- sincronização

def audio_profile(path):
    import librosa

    samples = ar.load_audio(path)
    env = ar.onset_envelope(samples)
    candidates = ar.tempo_candidates(env)
    chroma = librosa.feature.chroma_stft(y=samples.astype(np.float32), sr=ar.SR, hop_length=ar.HOP)
    return {"file": path, "samples": samples, "env": env, "chroma": chroma, "fps": ar.SR / ar.HOP,
            "duration_s": len(samples) / ar.SR,
            "bpm": candidates[0]["bpm"] if candidates else 0.0,
            "bpm_alternatives": [c["bpm"] for c in candidates[1:4]]}


def sync(score, audio, max_offset=30.0, step=0.01):
    """Acha (offset, razão de tempo) que alinham as notas do GP aos ataques do áudio.

    O escore soma o envelope de onsets e a presença da classe de altura esperada
    no chroma: só o envelope confunde a grade de bateria com as notas (qualquer
    múltiplo da semicolcheia pontua), o termo de altura desempata.

    Use isto para trechos curtos, com o lick perto do início do arquivo. Para um
    instante no meio da música, a posição vem da linha do tempo de execução
    (`locate_playback_window`), não de uma varredura global de offset.

    O retorno traz `located`: quando o melhor pico não se separa do segundo
    colocado, o alinhamento é ambíguo e não deve ser usado como prova.
    """
    to_seconds, _ = seconds_function(score)
    played = [n for n in score["notes"] if not n["rest"] and not n["tie"]]
    times = np.array([to_seconds(n["onset_q"]) for n in played])
    if len(times) == 0:
        return {"offset_s": 0.0, "tempo_ratio": 1.0, "score": 0.0, "gp_bpm": 120.0,
                "audio_bpm": audio["bpm"], "located": False, "reason": "partitura sem notas"}
    gp_bpm = tempo_at(score, played[0]["onset_q"])
    env, chroma, fps = audio["env"], audio["chroma"], audio["fps"]
    pitch_classes = np.array([n["midi"] % 12 for n in played])
    ratio0 = audio["bpm"] / gp_bpm if audio["bpm"] and gp_bpm else 1.0
    ratios = {1.0, round(ratio0, 4)}
    ratios |= {round(ratio0 * (1 + d), 4) for d in (-0.01, 0.0, 0.01)}
    ratios = sorted(r for r in ratios if 0.4 <= r <= 2.5)

    def evaluate(ratio, offsets):
        base = ratio * times * fps
        index = np.round(base[None, :] + (offsets * fps)[:, None]).astype(int)
        valid = (index >= 0) & (index < min(len(env), chroma.shape[1]))
        clipped = np.clip(index, 0, min(len(env), chroma.shape[1]) - 1)
        onset_term = env[clipped] * valid
        pitch_term = chroma[pitch_classes[None, :], clipped] * valid
        return (onset_term + 0.5 * pitch_term).sum(axis=1) / len(times)

    best = None
    coarse = np.arange(0.0, max_offset, step)
    for ratio in ratios:
        scores = evaluate(ratio, coarse)
        k = int(np.argmax(scores))
        if best is None or scores[k] > best[0]:
            best = (float(scores[k]), float(ratio), float(coarse[k]))
    _, ratio, offset = best
    fine = offset + np.arange(-step, step + 1e-9, 0.001)
    scores = evaluate(ratio, fine)
    k = int(np.argmax(scores))
    peak = float(scores[k])
    separation = max(1.0, 4.0 * 60.0 / max(gp_bpm, 1.0))
    others = scores[np.abs(fine - fine[k]) > separation]
    second = float(others.max()) if others.size else 0.0
    margin = peak - second
    located = peak > 0 and margin >= max(0.005, 0.02 * abs(peak))
    reason = None if located else (
        "pico ambíguo (%.4f contra %.4f do segundo colocado): não use este "
        "alinhamento como prova" % (peak, second))
    return {"offset_s": round(float(fine[k]), 3), "tempo_ratio": round(ratio, 4),
            "score": round(peak, 4), "peak_score": round(peak, 4),
            "second_score": round(second, 4), "margin": round(margin, 4),
            "located": located, "reason": reason,
            "gp_bpm": gp_bpm, "audio_bpm": audio["bpm"]}


# ---------------------------------------------------------------- extração

def notes_in_window(score, window, timeline=None):
    """Notas que soam na janela, pela linha do tempo de execução."""
    located = locate_playback_window(score, window, timeline)
    return located["notes"], located["occurrences"]


def pitch_at(samples, t, duration=0.10):
    sr = ar.SR
    segment = samples[int(t * sr):int((t + duration) * sr)]
    if len(segment) < 512:
        return None
    spectrum = np.abs(np.fft.rfft(segment * np.hanning(len(segment)), n=8192))
    freqs = np.fft.rfftfreq(8192, 1 / sr)
    band = (freqs >= 130) & (freqs <= 1000)
    if not band.any():
        return None
    peak = freqs[band][int(np.argmax(spectrum[band]))]
    return int(round(69 + 12 * np.log2(peak / 440.0))), float(peak)


def _pitch_matches(notes, samples, offset):
    details, hits = [], 0
    for note in notes:
        if note["rest"] or note["tie"]:
            continue
        onset = offset + note["playback_s"]
        found = pitch_at(samples, onset)
        ok = False
        if found:
            midi, _ = found
            delta = abs(midi - note["midi"])
            ok = delta in (0, 12, 1)
        hits += 1 if ok else 0
        details.append({"midi": note["midi"], "audio_midi": found[0] if found else None,
                        "audio_hz": round(found[1], 1) if found else None, "match": ok})
    return details, hits


def onset_alignment(notes, audio, offset=0.0):
    """Similaridade entre o envelope de ataques e a grade de notas do lick."""
    played = [n for n in notes if not n["rest"] and not n["tie"]]
    if not played:
        return 0.0
    fps = audio["fps"]
    env = audio["env"]
    times = [n["playback_s"] + offset for n in played]
    start_s, end_s = min(times), max(times)
    length = int(round((end_s - start_s) * fps)) + 8
    if length < 4:
        return 0.0
    pulse = np.zeros(length)
    for value in times:
        index = int(round((value - start_s) * fps))
        if 0 <= index < length:
            pulse[index] = 1.0
    kernel = np.exp(-np.linspace(0.0, 1.5, 4))
    kernel /= kernel.sum()
    pulse = np.convolve(pulse, kernel, "same")
    pulse -= pulse.mean()
    pulse /= np.linalg.norm(pulse) + 1e-9
    start = int(round(start_s * fps))
    segment = env[start:start + length]
    if len(segment) < length:
        return 0.0
    segment = segment - segment.mean()
    segment /= np.linalg.norm(segment) + 1e-9
    return float(np.dot(segment, pulse))


def verify(notes, audio, center=0.0, search_offset=0.5):
    """Confere as alturas no áudio, procurando o melhor deslocamento local.

    O deslocamento é procurado só perto do previsto pela partitura
    (`center ± search_offset`): procurar o alinhamento global num arquivo inteiro
    é o que fazia a busca antiga aceitar um lugar errado com pontuação ambígua.
    """
    played = [n for n in notes if not n["rest"] and not n["tie"]]
    if not played:
        return {"pitch_match_rate": 0.0, "onset_score": 0.0, "offset_s": 0.0,
                "per_note": [], "audio_conferido": False,
                "motivo": "sem notas tocadas para conferir"}
    candidates = center + np.arange(-search_offset, search_offset + 1e-9, 0.02)
    results = []
    for offset in candidates:
        details, hits = _pitch_matches(played, audio["samples"], float(offset))
        results.append((hits / len(played), float(offset), details))
    best_rate = max(result[0] for result in results)
    tied = [result for result in results if result[0] >= best_rate - 1e-9]
    rate, offset, details = max(tied, key=lambda result: onset_alignment(played, audio, result[1]))
    onset = onset_alignment(played, audio, offset)
    conferido = rate >= 0.6 and onset >= 0.15
    if conferido:
        motivo = "altura e ataques conferem nota a nota"
    elif rate < 0.6:
        motivo = ("altura não confere (%.0f%%): áudio de outra versão ou lick ausente "
                  "neste trecho" % (100 * rate))
    else:
        motivo = ("ataques não conferem (correlação %.2f): o trecho não tem a mesma "
                  "grade rítmica do lick" % onset)
    return {"pitch_match_rate": round(rate, 3), "onset_score": round(onset, 3),
            "offset_s": round(offset, 3), "per_note": details,
            "audio_conferido": conferido, "motivo": motivo}


def tab_lines(notes, measures):
    labels = ["e", "B", "G", "D", "A", "E"]
    grids = {string: [] for string in range(1, 7)}
    for measure in measures:
        slots = max(1, int(round(4.0 * measure["num"] / measure["den"] * 8)))
        start, end = measure["start_q"], measure["start_q"] + 4.0 * measure["num"] / measure["den"]
        cells = {string: ["-  "] * slots for string in range(1, 7)}
        for note in notes:
            if note["rest"] or note["string"] is None or not (start <= note["onset_q"] < end):
                continue
            column = min(slots - 1, int(round((note["onset_q"] - start) * 8)))
            fret = str(note["fret"])
            cells[note["string"]][column] = f"{fret:>2} " if len(fret) <= 2 else fret[:2] + " "
        for string in range(1, 7):
            grids[string].append("".join(cells[string]))
    return [f"{labels[string - 1]}|" + "|".join(grids[string]) + "|" for string in range(1, 7)]


def tempo_at(score, q):
    tempo_map = sorted(score["tempo_map"]) or [(0.0, 120.0)]
    bpm = tempo_map[0][1]
    for position, value in tempo_map:
        if position <= q + 1e-9:
            bpm = value
        else:
            break
    return bpm


def build_lick(score, notes, measures, span, audio_info=None, mapping="playback_timeline",
               window=None, timeline=None, audio_offset=0.0):
    played = [n for n in notes if not n["rest"] and not n["tie"]]
    time_sig = {"numerator": measures[0]["num"], "denominator": measures[0]["den"]} \
        if measures else {"numerator": 4, "denominator": 4}
    first, last = measures[0], measures[-1]
    measure_start = {m["index"]: m["start_q"] for m in measures}
    chord_start = first["start_q"]
    chord_end = last["start_q"] + 4.0 * last["num"] / last["den"]
    to_seconds, _ = seconds_function(score)
    # No Guitar Pro o flag `hammer` fica na nota de destino; a direção vem da
    # nota anterior (mais grave = pull-off, mais aguda = hammer-on).
    legato = {}
    previous = None
    for i, note in enumerate(notes):
        if note["rest"]:
            continue
        if note.get("hammer") and previous is not None and previous["onset_q"] < note["onset_q"]:
            legato[i] = "h" if note["midi"] > previous["midi"] else "p"
        previous = note
    lick = {
        "schema": "cursomusica.lick/1",
        "id": None,
        "title": score["title"] or None,
        "guitarist": score["artist"] or None,
        "patternId": None,
        "bpm": round(tempo_at(score, first["start_q"]), 2),
        "time_signature": time_sig,
        "chords": [c["name"] for c in score["chords"] if chord_start <= c["onset_q"] < chord_end],
        "notes": [n["midi"] for n in played],
        "tabLines": tab_lines(notes, measures),
        "referenceExcerptStart": round(span["start_s"] + audio_offset, 3),
        "referenceExcerptEnd": round(span["end_s"] + audio_offset, 3),
        "source": {
            "gp": score["file"], "format": score["format"], "track": score["track"],
            "measures": [m["index"] for m in measures],
            "mapping": mapping,
            "gp_bpm": round(tempo_at(score, first["start_q"]), 2),
            "repeats_expanded": bool(timeline and timeline["blocks"]),
            "playback_start_s": round(span["start_s"], 3),
            "playback_end_s": round(span["end_s"], 3),
            "window_requested": [round(window[0], 3), round(window[1], 3)] if window else None,
            "audio": audio_info["file"] if audio_info else None,
            "audio_bpm": audio_info["bpm"] if audio_info else None,
        },
        "note_details": [{
            "i": i + 1, "note": midi_name(n["midi"]), "midi": n["midi"],
            "string": n["string"], "fret": n["fret"], "bar": n["bar"], "pass": n["pass"],
            "ticks_in_bar": round((n["onset_q"] - measure_start[n["bar"]]) * 960),
            "onset_s": round(n["playback_s"] + audio_offset, 3),
            "onset_ms": int(round((n["playback_s"] + audio_offset) * 1000)),
            "duration_s": round(to_seconds(n["onset_q"] + n["dur_q"]) - to_seconds(n["onset_q"]), 3),
            "figure": FIGURES.get(round(n["dur_q"], 4), f"{n['dur_q']:g} tempos"),
            "tie": n["tie"], "rest": n["rest"],
            "hammer": bool(n.get("hammer")), "slide": bool(n.get("slide")),
            "bend": bool(n.get("bend")), "vibrato": bool(n.get("vibrato")),
            "hammer_direction": legato.get(i),
        } for i, n in enumerate(notes) if not n["rest"]],
    }
    return lick


def annotate_playback(score, timeline, notes, start_bar):
    """Dá a cada nota o compasso, o passe e o instante em que soa na execução."""
    to_seconds, _ = seconds_function(score)
    by_bar = {m["index"]: m for m in score["measures"]}
    first = _occurrence_after(timeline, start_bar)
    if first is None:
        return notes
    starts = {}
    for bar in {next(m["index"] for m in score["measures"]
                      if m["start_q"] <= n["onset_q"] < m["start_q"] + 4.0 * m["num"] / m["den"])
                for n in notes}:
        occurrence = _occurrence_after(timeline, bar, first["start_s"])
        if occurrence is not None:
            starts[bar] = occurrence
    for note in notes:
        measure = next(m for m in score["measures"]
                       if m["start_q"] <= note["onset_q"] < m["start_q"] + 4.0 * m["num"] / m["den"])
        occurrence = starts.get(measure["index"])
        if occurrence is None:
            continue
        note["bar"] = measure["index"]
        note["pass"] = occurrence["pass"]
        note["playback_s"] = round(occurrence["start_s"] + to_seconds(note["onset_q"])
                                   - to_seconds(measure["start_q"]), 4)
    return notes


def extract_bars(gp_path, start_bar, end_bar, end_notes=None, audio_path=None, track_index=0,
                 audio_offset=0.0):
    """Extrai por compasso (1-based), sem depender de busca por tempo no áudio."""
    score = read_score(gp_path, track_index)
    timeline = playback_timeline(score)
    notes, measures = notes_in_bars(score, start_bar, end_bar, end_notes)
    annotate_playback(score, timeline, notes, start_bar)
    span = playback_span_for_bars(score, timeline, start_bar, end_bar, notes)
    if span is not None and end_notes is not None:
        # "até a 1ª nota do compasso final" recorta no ataque dessa nota, não no
        # fim da duração dela (que pode passar do trecho pedido pelo cliente).
        tail = [n for n in notes if n["bar"] == end_bar and not n["rest"]]
        if tail:
            span["end_s"] = round(max(n["playback_s"] for n in tail), 3)
    if span is None:
        to_seconds, _ = seconds_function(score)
        span = {"start_s": to_seconds(measures[0]["start_q"]),
                "end_s": to_seconds(measures[-1]["start_q"] + 4.0 * measures[-1]["num"] / measures[-1]["den"]),
                "bars": [m["index"] for m in measures]}
    audio_info = audio_profile(audio_path) if audio_path else None
    lick = build_lick(score, notes, measures, span, audio_info=audio_info, mapping="bars",
                      timeline=timeline, audio_offset=audio_offset)
    if audio_info:
        result = verify(notes, audio_info, center=audio_offset)
        lick["validation"] = {
            "notes": sum(1 for n in notes if not n["rest"] and not n["tie"]),
            "pitch_match_rate": result["pitch_match_rate"],
            "onset_score": result["onset_score"],
            "audio_offset_s": result["offset_s"],
            "audio_conferido": result["audio_conferido"],
            "motivo": result["motivo"],
            "per_note": result["per_note"],
        }
        lick["source"]["audio_offset_s"] = result["offset_s"]
    else:
        lick["validation"] = {"notes": sum(1 for n in notes if not n["rest"] and not n["tie"]),
                              "audio_conferido": False,
                              "motivo": "sem áudio: extraído apenas da partitura"}
    return lick


def extract_phrase(gp_path, audio_path, window, track_index=0, audio_offset=None):
    """Localiza a frase pela linha do tempo de execução e confere contra o áudio."""
    score = read_score(gp_path, track_index)
    timeline = playback_timeline(score)
    audio_info = audio_profile(audio_path)
    center = float(audio_offset) if audio_offset is not None else 0.0
    score_window = (window[0] - center, window[1] - center) if audio_offset is not None else window
    if audio_offset is None and window[0] < 10.0:
        # Trecho curto: aí sim vale procurar o deslocamento global da gravação.
        info = sync(score, audio_info, max_offset=min(10.0, window[0] + 5.0))
        if info.get("located"):
            center = info["offset_s"]
            score_window = (window[0] - center, window[1] - center)
    notes, occurrences = notes_in_window(score, score_window, timeline)
    if not notes:
        raise SystemExit(f"nenhuma nota entre {window[0]:.3f}s e {window[1]:.3f}s "
                         f"na linha do tempo de execução do GP")
    bars = sorted({o["bar"] for o in occurrences})
    measures = [m for m in score["measures"] if m["index"] in bars]
    span = {"start_s": min(n["playback_s"] for n in notes),
            "end_s": max(n["playback_s"] for n in notes),
            "bars": bars}
    lick = build_lick(score, notes, measures, span, audio_info=audio_info,
                      mapping="playback_timeline", window=window, timeline=timeline,
                      audio_offset=center)
    result = verify(notes, audio_info, center=center)
    lick["validation"] = {
        "notes": sum(1 for n in notes if not n["rest"] and not n["tie"]),
        "pitch_match_rate": result["pitch_match_rate"],
        "onset_score": result["onset_score"],
        "audio_offset_s": result["offset_s"],
        "audio_conferido": result["audio_conferido"],
        "motivo": result["motivo"],
        "per_note": result["per_note"],
    }
    lick["source"]["audio_offset_s"] = result["offset_s"]
    return lick


def note_duration(score, note):
    to_seconds, _ = seconds_function(score)
    return to_seconds(note["onset_q"] + note["dur_q"]) - to_seconds(note["onset_q"])


def extract(gp_path, audio_path, window, track_index=0):
    """Compatibilidade: extração por intervalo de áudio (linha do tempo real)."""
    return extract_phrase(gp_path, audio_path, window, track_index)


# ------------------------------------------------------------------ self-test

def _build_gp5(path, spec, bpm, title="Fixture", artist="Teste"):
    import guitarpro as gp

    song = gp.Song(title=title, artist=artist, tempo=bpm)
    headers = [song.measureHeaders[0]]
    headers[0].start = 960
    for _ in range(spec["measures"] - 1):
        header = gp.MeasureHeader(number=len(headers) + 1)
        header.start = headers[-1].start + 4 * 960
        headers.append(header)
    song.measureHeaders = headers
    if spec.get("repeat_open") is not None:
        headers[spec["repeat_open"]].isRepeatOpen = True
    if spec.get("repeat_close") is not None:
        headers[spec["repeat_close"]].repeatClose = 1
    track = song.tracks[0]
    track.name = "Guitarra"
    for string in track.strings:
        string.value = STANDARD_TUNING[string.number - 1]
    measures = []
    for index in range(spec["measures"]):
        measure = gp.Measure(track, headers[index])
        voice = measure.voices[0]
        beats = []
        for i, (string, fret) in enumerate(spec["notes"][index]):
            beat = gp.Beat(voice, status=gp.BeatStatus.normal)
            beat.notes = [gp.Note(beat, value=fret, string=string, type=gp.NoteType.normal)]
            beat.duration = gp.Duration(value=16)
            beat.start = headers[index].start + int(i * 0.25 * 960)
            beats.append(beat)
        voice.beats = beats
        measures.append(measure)
    track.measures = measures
    gp.write(song, path, version=(5, 1, 0))


def _build_gpx(path, spec, bpm, title="Fixture", artist="Teste"):
    def note_xml(nid, string, fret):
        midi = STANDARD_TUNING[string - 1] + fret
        return (f'<Note id="{nid}"><Properties>'
                f'<Property name="String"><Number>{string}</Number></Property>'
                f'<Property name="Fret"><Number>{fret}</Number></Property>'
                f'<Property name="Midi"><Number>{midi}</Number></Property>'
                f'</Properties></Note>')

    bars, refs = [], []
    nid = 0
    for bar_index, notes in enumerate(spec["notes"]):
        beats = []
        for beat_index, (string, fret) in enumerate(notes):
            chord_xml = ""
            if beat_index == 0 and spec.get("chords") and bar_index < len(spec["chords"]):
                chord_xml = f'<Chord><Name>{spec["chords"][bar_index]}</Name></Chord>'
            beats.append(f'<Beat id="{bar_index}_{beat_index}"><Rhythm ref="0"/>{chord_xml}'
                         f'<Notes>{note_xml(nid, string, fret)}</Notes></Beat>')
            nid += 1
        bars.append(f'<Bar id="{bar_index}"><Voices><Voice id="0"><Beats>{"".join(beats)}</Beats></Voice></Voices></Bar>')
        refs.append(f'<Bar id="{bar_index}"/>')
    master_bars = "".join(
        '<MasterBar><Time><Signature><Num>4</Num><Den>4</Den></Signature></Time></MasterBar>'
        for _ in range(spec["measures"]))
    xml = (
        '<?xml version="1.0" encoding="UTF-8"?>'
        '<GPIF><GPVersion>7.0</GPVersion>'
        f'<Score><Title>{title}</Title><Artist>{artist}</Artist></Score>'
        f'<MasterTrack><Tempo>{bpm}</Tempo><Automations>'
        f'<Automation><Type>Tempo</Type><Value>{bpm}</Value><Position>0</Position></Automation>'
        '</Automations></MasterTrack>'
        f'<Tracks><Track id="0"><Name>Guitarra</Name><Staves><Staff id="0"><Bars>{"".join(refs)}</Bars></Staff></Staves></Track></Tracks>'
        f'<MasterBars>{master_bars}</MasterBars>'
        f'<Bars>{"".join(bars)}</Bars>'
        '<Rhythms><Rhythm id="0"><NoteValue>Sixteenth</NoteValue></Rhythm></Rhythms>'
        '</GPIF>')
    with zipfile.ZipFile(path, "w") as z:
        z.writestr("Content/score.gpif", xml)


def _build_wav(path, spec, bpm, offset_s, sr=22050):
    import wave

    beat = 60.0 / bpm
    total = offset_s + spec["measures"] * 4 * beat + 1.0
    samples = np.zeros(int(total * sr))
    step = beat / 4.0
    index = 0
    for measure_notes in spec["notes"]:
        for string, fret in measure_notes:
            midi = STANDARD_TUNING[string - 1] + fret
            freq = 440.0 * 2 ** ((midi - 69) / 12.0)
            start = offset_s + index * step
            n = int(0.9 * step * sr)
            t = np.arange(n) / sr
            tone = 0.5 * np.sin(2 * np.pi * freq * t) * np.exp(-t * 12)
            i0 = int(start * sr)
            room = min(n, len(samples) - i0)
            if room > 0:
                samples[i0:i0 + room] += tone[:room]
            index += 1
    for k in range(int(total / beat)):
        i0 = int((offset_s + k * beat) * sr)
        n = min(int(0.03 * sr), len(samples) - i0)
        if n <= 0:
            continue
        click = np.random.default_rng(k).standard_normal(n) * np.exp(-np.arange(n) / (0.008 * sr))
        samples[i0:i0 + n] += 0.25 * click
    samples /= max(1e-9, np.abs(samples).max())
    with wave.open(path, "w") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(sr)
        w.writeframes((samples * 32000).astype("<i2").tobytes())


def self_test():
    import tempfile

    spec = {"measures": 2,
            "chords": ["Bm7", "D9"],
            "notes": [[(4, 10), (3, 9), (4, 8), (3, 7), (4, 10), (3, 9), (4, 8), (3, 7)],
                      [(3, 7), (3, 5), (2, 8), (2, 7), (2, 6), (2, 5), (2, 6), (2, 5)]]}
    bpm, offset = 96, 1.25
    tmp = tempfile.mkdtemp(prefix="extract_lick_")
    gp5 = os.path.join(tmp, "fixture.gp5")
    gpx = os.path.join(tmp, "fixture.gpx")
    wav = os.path.join(tmp, "fixture.wav")
    _build_gp5(gp5, spec, bpm)
    _build_gpx(gpx, spec, bpm)
    _build_wav(wav, spec, bpm, offset)

    failures = []
    s5 = read_score(gp5)
    sx = read_score(gpx)
    for label, score in (("gp5", s5), ("gpx", sx)):
        played = [(n["midi"], n["onset_q"]) for n in score["notes"] if not n["rest"]]
        expected = []
        q = 0.0
        for measure in spec["notes"]:
            for i, (string, fret) in enumerate(measure):
                expected.append((STANDARD_TUNING[string - 1] + fret, round(q + i * 0.25, 4)))
            q += 4.0
        if played != expected:
            failures.append(f"{label}: notas {played[:4]}... != {expected[:4]}...")
        if score["measures"][0]["num"] != 4:
            failures.append(f"{label}: fórmula de compasso errada")
        if label == "gpx" and [c["name"] for c in score["chords"]] != ["Bm7", "D9"]:
            failures.append(f"{label}: acordes {[c['name'] for c in score['chords']]} != ['Bm7', 'D9']")

    audio = audio_profile(wav)
    info = sync(s5, audio)
    if abs(info["offset_s"] - offset) > 0.06:
        failures.append(f"offset {info['offset_s']} != {offset}")
    if abs(info["tempo_ratio"] - 1.0) > 0.02:
        failures.append(f"razão de tempo {info['tempo_ratio']} != 1.0")
    if not info["located"]:
        failures.append("sync não marcou o alinhamento como localizado")

    lick = extract(gpx, wav, (offset - 0.1, offset + 4 * 60.0 / bpm - 0.1))
    if len(lick["notes"]) != len(spec["notes"][0]):
        failures.append(f"extraiu {len(lick['notes'])} notas, esperado {len(spec['notes'][0])}")
    if lick["validation"]["pitch_match_rate"] < 0.9:
        failures.append(f"aderência de altura {lick['validation']['pitch_match_rate']} < 0.9")
    if not lick["validation"]["audio_conferido"]:
        failures.append("extração não marcou o áudio como conferido")
    if not all(line.startswith(("e|", "B|", "G|", "D|", "A|", "E|")) for line in lick["tabLines"]):
        failures.append("tabLines mal formadas")
    if lick["chords"] != ["Bm7"]:
        failures.append(f"acordes do lick {lick['chords']} != ['Bm7']")
    for key in ("tabLines", "notes", "chords", "bpm", "time_signature",
                "referenceExcerptStart", "referenceExcerptEnd"):
        if key not in lick:
            failures.append(f"campo {key} ausente no JSON do catálogo")

    # Repetição + extração por compasso: a linha do tempo de execução precisa
    # repetir os compassos e o modo --bars não pode depender do áudio.
    rep_spec = {"measures": 4, "repeat_open": 0, "repeat_close": 1,
                "notes": [[(1, 0)], [(1, 2)], [(1, 4)], [(1, 5)]]}
    rep_gp5 = os.path.join(tmp, "repeat.gp5")
    _build_gp5(rep_gp5, rep_spec, bpm)
    rep_score = read_score(rep_gp5)
    timeline = playback_timeline(rep_score)
    order = [occurrence["bar"] for occurrence in timeline["occurrences"]]
    if order != [1, 2, 1, 2, 3, 4]:
        failures.append(f"ordem de execução {order} != [1, 2, 1, 2, 3, 4]")
    expected_duration = 6 * 4 * 60.0 / bpm
    if abs(timeline["duration_s"] - expected_duration) > 0.05:
        failures.append(f"duração da execução {timeline['duration_s']} != {expected_duration:.2f}")
    located = locate_playback_window(rep_score, (2.6, 5.1), timeline)
    if located["bars"] != [2, 1]:
        failures.append(f"janela do segundo passe caiu em {located['bars']}, esperado [2, 1]")
    bars_lick = extract_bars(rep_gp5, 1, 2, end_notes=1)
    if bars_lick["source"]["measures"] != [1, 2] or bars_lick["notes"] != [64, 66]:
        failures.append(f"extração por compasso errada: {bars_lick['source']['measures']} "
                        f"{bars_lick['notes']}")
    if bars_lick["source"]["mapping"] != "bars":
        failures.append("extração por compasso não marcou mapping=bars")

    print(f"gp5 e gpx lidos: {len(s5['notes'])} e {len(sx['notes'])} notas")
    print(f"offset medido: {info['offset_s']} s (esperado {offset})")
    print(f"razão de tempo: {info['tempo_ratio']} | BPM do áudio: {info['audio_bpm']}")
    print(f"notas extraídas: {len(lick['notes'])} | aderência de altura: {lick['validation']['pitch_match_rate']}"
          f" | ataques: {lick['validation'].get('onset_score')}")
    print(f"tab:\n" + "\n".join(lick["tabLines"]))
    if failures:
        print("\nFALHOU:")
        for f in failures:
            print("  -", f)
        return 1
    print("\nOK — pipeline completo validado (GP5, GPX, sincronização, extração e tab)")
    return 0


# ---------------------------------------------------------------------- CLI

def _varlen(value):
    out = [value & 0x7F]
    value >>= 7
    while value:
        out.append((value & 0x7F) | 0x80)
        value >>= 7
    return bytes(reversed(out))


def write_midi(lick, path, bpm=None):
    """Grava um SMF tipo 0 com as notas do lick (ligaduras viram uma nota só)."""
    bpm = float(bpm or lick.get("bpm") or 120.0)
    ticks_per_quarter = 960
    scale = ticks_per_quarter * bpm / 60.0

    merged = []
    for note in lick["note_details"]:
        if note["rest"] or note["midi"] is None:
            continue
        end = note["onset_s"] + note.get("duration_s", 0.0)
        if note["tie"] and merged and merged[-1]["midi"] == note["midi"]:
            merged[-1]["end"] = max(merged[-1]["end"], end)
            continue
        merged.append({"midi": note["midi"], "start": note["onset_s"], "end": end})
    if not merged:
        raise SystemExit("nada para gravar no MIDI")
    merged.sort(key=lambda note: (note["start"], note["midi"]))
    # Notas sequenciais não devem se sobrepor: o ataque da próxima corta a
    # duração da anterior, deixando uma pequena separação. Acordes (mesmo
    # ataque) são preservados.
    for i, note in enumerate(merged[:-1]):
        nxt = merged[i + 1]
        if nxt["start"] > note["start"] + 1e-6:
            gap = max(0.010, (nxt["start"] - note["start"]) * 0.20)
            limit = nxt["start"] - gap
            if note["end"] > limit:
                note["end"] = max(note["start"] + 0.001, limit)
    base = min(note["start"] for note in merged)

    events = []
    for note in merged:
        events.append((round((note["start"] - base) * scale), 1, 0x90, note["midi"], 100))
        events.append((round((note["end"] - base) * scale), 0, 0x80, note["midi"], 0))
    events.sort(key=lambda event: (event[0], event[1]))

    track = bytearray()
    track += _varlen(0) + b"\xff\x51\x03" + int(round(60_000_000 / bpm)).to_bytes(3, "big")
    track += _varlen(0) + b"\xff\x58\x04\x04\x02\x18\x08"
    track += _varlen(0) + bytes([0xC0, 27])  # GM 27: Electric Guitar (clean)
    last = 0
    for tick, _, status, note, velocity in events:
        track += _varlen(max(0, tick - last)) + bytes([status, note, velocity])
        last = tick
    track += _varlen(0) + b"\xff\x2f\x00"
    header = (b"MThd" + (6).to_bytes(4, "big") + (0).to_bytes(2, "big")
              + (1).to_bytes(2, "big") + ticks_per_quarter.to_bytes(2, "big"))
    with open(path, "wb") as handle:
        handle.write(header + b"MTrk" + len(track).to_bytes(4, "big") + bytes(track))


def parse_bars(text):
    """`116`, `116-118` ou `116-118:1` (primeira nota do último compasso)."""
    spec, _, tail = text.partition(":")
    end_notes = int(tail) if tail.strip() else None
    if end_notes is not None and end_notes < 1:
        raise argparse.ArgumentTypeError("a quantidade de notas do último compasso deve ser ≥ 1")
    if "-" in spec:
        first, last = spec.split("-", 1)
        start, end = int(first), int(last)
    else:
        start = end = int(spec)
    if start < 1 or end < start:
        raise argparse.ArgumentTypeError(f"intervalo de compassos inválido: {text}")
    return start, end, end_notes


def main(argv):
    parser = argparse.ArgumentParser(description="Extrai um lick do Guitar Pro e confere com o áudio")
    parser.add_argument("--gp", help="arquivo .gp3/.gp4/.gp5/.gpx/.gp (padrão: o único de docs/inbox)")
    parser.add_argument("--audio", help="arquivo .mp3/.wav (opcional no modo --bars)")
    parser.add_argument("--phrase", help="intervalo no áudio, ex. 0:25-0:31")
    parser.add_argument("--bars", help="compassos, ex. 116-118:1 (até a 1ª nota do 118)")
    parser.add_argument("--track", type=int, default=0, help="índice da trilha (0 = primeira)")
    parser.add_argument("--audio-offset", type=float, default=None,
                        help="deslocamento áudio-GP em segundos; quando o arranjo e a gravação divergem")
    parser.add_argument("--out", help="grava o JSON neste arquivo")
    parser.add_argument("--midi", help="grava também um .mid com as notas do lick")
    parser.add_argument("--self-test", action="store_true", help="valida o pipeline com fixtures sintéticas")
    args = parser.parse_args(argv)

    if args.self_test:
        return self_test()

    gp_path = args.gp or _single_file(os.path.join("docs", "inbox"), GP_EXTENSIONS)
    if not gp_path:
        parser.error("informe --gp (ou deixe um único arquivo de Guitar Pro em docs/inbox)")
    if not args.phrase and not args.bars:
        parser.error("informe --phrase (ex. 0:25-0:31) ou --bars (ex. 116-118:1)")
    if args.phrase and args.bars:
        parser.error("use --phrase ou --bars, não os dois")

    audio_path = args.audio or _single_file(
        os.path.join("docs", "inbox"), (".mp3", ".wav", ".flac", ".m4a", ".ogg"))
    if args.phrase and not audio_path:
        parser.error("--phrase exige --audio")

    if args.bars:
        start_bar, end_bar, end_notes = parse_bars(args.bars)
        lick = extract_bars(gp_path, start_bar, end_bar, end_notes,
                            audio_path=audio_path, track_index=args.track)
    else:
        start, end = (ar.parse_mmss(part) for part in args.phrase.split("-"))
        lick = extract_phrase(gp_path, audio_path, (start, end), args.track, args.audio_offset)

    text = json.dumps(lick, indent=2, ensure_ascii=False)
    if args.midi:
        write_midi(lick, args.midi)
    if args.out:
        open(args.out, "w").write(text + "\n")
        validation = lick["validation"]
        print(f"gravado em {args.out}")
        print(f"  compassos: {lick['source']['measures']} | "
              f"trecho: {lick['referenceExcerptStart']}s – {lick['referenceExcerptEnd']}s | "
              f"{len(lick['notes'])} notas")
        if validation.get("pitch_match_rate") is not None:
            print(f"  altura: {validation['pitch_match_rate']:.0%} | "
                  f"áudio conferido: {'sim' if validation.get('audio_conferido') else 'NÃO'} "
                  f"({validation.get('motivo')})")
    else:
        print(text)
    return 0


def _single_file(folder, extensions):
    if not os.path.isdir(folder):
        return None
    found = [os.path.join(folder, name) for name in sorted(os.listdir(folder))
             if name.lower().endswith(extensions)]
    return found[0] if len(found) == 1 else None


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
