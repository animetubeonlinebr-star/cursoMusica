#!/usr/bin/env python3
"""Extrai um lick do Guitar Pro e sincroniza com a gravação de referência.

    python3 tools/extract_lick.py --gp docs/inbox/wst.gp5 \
        --audio docs/inbox/wst.mp3 --phrase 0:25-0:31 --out docs/licks/lk.json

Etapas:
 1. lê o Guitar Pro (.gp3/.gp4/.gp5 via pyguitarpro; .gpx/.gp via zipfile +
    score.gpif), pegando a trilha de guitarra: corda, casa, MIDI, figura,
    ligadura, pausa, acorde, BPM e compassos;
 2. mede o áudio (BPM e envelope de onsets de `analyze_reference.py`) e acha o
    deslocamento (offset) e a razão de tempo que alinham a linha do tempo do GP
    à gravação;
 3. mapeia o intervalo pedido para os compassos do GP, confere altura e ataque
    de cada nota contra o áudio e exporta o JSON no schema do catálogo Lick.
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
NOTE_VALUES = {"Whole": 4.0, "Half": 2.0, "Quarter": 1.0, "Eighth": 0.5,
               "Sixteenth": 0.25, "ThirtySecond": 0.125, "SixtyFourth": 0.0625}
FIGURES = {1: "semicolcheia", 2: "colcheia", 3: "colcheia pontuada", 4: "semínima",
           6: "semínima pontuada", 8: "mínima", 12: "mínima pontuada", 16: "semibreve"}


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
        measures.append({"index": header.number, "start_q": round(q, 4), "num": num, "den": den})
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
                midi = int(n.value) if n.value else tuning[string - 1]
                notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": False,
                              "string": string, "fret": midi - tuning[string - 1], "midi": midi,
                              "tie": n.type == guitarpro.NoteType.tie,
                              "hammer": bool(getattr(n.effect, "hammer", False))})
            beats_q += dq
        q += max(4.0 * num / den, beats_q)
    return {"file": path, "format": "guitarpro", "title": song.title, "artist": song.artist,
            "track": track.name, "tuning": tuning, "tempo_map": tempo_map,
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


def _read_gpif(path, track_index):
    with zipfile.ZipFile(path) as z:
        target = next((n for n in z.namelist() if n.lower().endswith("score.gpif")), None)
        if target is None:
            raise SystemExit(f"{path}: não achei score.gpif dentro do pacote")
        root = ET.fromstring(z.read(target))

    rhythms = {}
    for rhythm in root.iter("Rhythm"):
        quarters = NOTE_VALUES.get(_text(rhythm, "NoteValue", "Quarter"), 1.0)
        if _text(rhythm, "Dot"):
            quarters *= 1.5
        tuplet_num, tuplet_den = _text(rhythm, "TupletNum"), _text(rhythm, "TupletDen")
        if tuplet_num and tuplet_den:
            quarters *= float(tuplet_den) / float(tuplet_num)
        rhythms[rhythm.get("id")] = quarters

    master_bars = []
    for bar in root.findall(".//MasterBars/MasterBar"):
        master_bars.append({
            "num": int(_text(bar, "Time/Signature/Num", 4)),
            "den": int(_text(bar, "Time/Signature/Den", 4)),
            "tempo": _text(bar, "Tempo"),
        })

    tempo_map = []
    for automation in root.iter("Automation"):
        if _text(automation, "Type") == "Tempo":
            value = _text(automation, "Value")
            position = _text(automation, "Position", "0")
            if value:
                pos = float(position)
                if pos > 500:  # posições em ticks (960 por semínima)
                    pos /= 960.0
                tempo_map.append((pos, float(value)))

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

    bars_by_id = {bar.get("id"): bar for bar in root.findall("Bars/Bar")}
    notes, chords = [], []
    measures = []
    q = 0.0
    staff_bars = track.findall(".//Staff/Bars/Bar")
    for i, reference in enumerate(staff_bars):
        master = master_bars[i] if i < len(master_bars) else {"num": 4, "den": 4, "tempo": None}
        num, den = master["num"], master["den"]
        measures.append({"index": i + 1, "start_q": round(q, 4), "num": num, "den": den})
        if master["tempo"]:
            tempo_map.append((q, float(master["tempo"])))
        bar = bars_by_id.get(reference.get("id"))
        beats_q = 0.0
        for beat in (bar.findall("./Voices/Voice/Beats/Beat") if bar is not None else []):
            rhythm = beat.find("Rhythm")
            dq = rhythms.get(rhythm.get("ref") if rhythm is not None else None, 1.0)
            chord = beat.find("Chord")
            if chord is not None:
                chord_name = _text(chord, "Name") or chord.get("Name")
                if chord_name:
                    chords.append({"onset_q": round(q + beats_q, 4), "name": chord_name})
            note_elems = beat.findall("./Notes/Note")
            if not note_elems:
                notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": True,
                              "string": None, "fret": None, "midi": None, "tie": False})
            for note in note_elems:
                string = _note_property(note, "String")
                midi = _note_property(note, "Midi")
                fret = _note_property(note, "Fret")
                if string is None or string == "flag":
                    continue
                string = int(string)
                midi = int(midi) if midi and midi != "flag" else tuning[string - 1] + int(fret or 0)
                fret = int(fret) if fret and fret != "flag" else midi - tuning[string - 1]
                tied = _note_property(note, "TieDestination") is not None
                notes.append({"onset_q": round(q + beats_q, 4), "dur_q": dq, "rest": False,
                              "string": string, "fret": fret, "midi": midi, "tie": tied})
            beats_q += dq
        q += max(4.0 * num / den, beats_q)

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


# -------------------------------------------------------------- sincronização

def audio_profile(path):
    import librosa

    samples = ar.load_audio(path)
    env = ar.onset_envelope(samples)
    candidates = ar.tempo_candidates(env)
    chroma = librosa.feature.chroma_stft(y=samples.astype(np.float32), sr=ar.SR, hop_length=ar.HOP)
    return {"samples": samples, "env": env, "chroma": chroma, "fps": ar.SR / ar.HOP,
            "duration_s": len(samples) / ar.SR,
            "bpm": candidates[0]["bpm"] if candidates else 0.0,
            "bpm_alternatives": [c["bpm"] for c in candidates[1:4]]}


def sync(score, audio, max_offset=30.0, step=0.01):
    """Acha (offset, razão de tempo) que alinham as notas do GP aos ataques do áudio.

    O escore soma o envelope de onsets e a presença da classe de altura esperada
    no chroma: só o envelope confunde a grade de bateria com as notas (qualquer
    múltiplo da semicolcheia pontua), o termo de altura desempata.
    """
    to_seconds, gp_bpm = seconds_function(score)
    played = [n for n in score["notes"] if not n["rest"] and not n["tie"]]
    times = np.array([to_seconds(n["onset_q"]) for n in played])
    if len(times) == 0:
        return {"offset_s": 0.0, "tempo_ratio": 1.0, "score": 0.0, "gp_bpm": gp_bpm,
                "audio_bpm": audio["bpm"]}
    env, chroma, fps = audio["env"], audio["chroma"], audio["fps"]
    pitch_classes = np.array([n["midi"] % 12 for n in played])
    ratio0 = audio["bpm"] / gp_bpm if audio["bpm"] and gp_bpm else 1.0
    ratios = [1.0] if abs(ratio0 - 1.0) > 0.15 else \
        [ratio0 * (1 + d) for d in np.arange(-0.02, 0.021, 0.005)]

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
    return {"offset_s": round(float(fine[k]), 3), "tempo_ratio": round(ratio, 4),
            "score": round(float(scores[k]), 4), "gp_bpm": gp_bpm, "audio_bpm": audio["bpm"]}


# ---------------------------------------------------------------- extração

def notes_in_window(score, sync_info, window):
    to_seconds, _ = seconds_function(score)
    ratio, offset = sync_info["tempo_ratio"], sync_info["offset_s"]
    t0, t1 = window
    g0, g1 = (t0 - offset) / ratio, (t1 - offset) / ratio
    selected = [n for n in score["notes"] if g0 <= to_seconds(n["onset_q"]) <= g1]
    first_q = min((n["onset_q"] for n in selected), default=0.0)
    last_q = max((n["onset_q"] + n["dur_q"] for n in selected), default=0.0)
    touched = [m for m in score["measures"]
               if m["start_q"] < last_q and m["start_q"] + 4.0 * m["num"] / m["den"] > first_q]
    return selected, touched, g0, g1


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


def validate(notes, sync_info, audio):
    ratio, offset = sync_info["tempo_ratio"], sync_info["offset_s"]
    details, hits = [], 0
    total = 0
    for n in notes:
        if n["rest"] or n["tie"]:
            continue
        total += 1
        onset = offset + ratio * n["seconds"]
        found = pitch_at(audio["samples"], onset)
        ok = False
        if found:
            midi, _ = found
            delta = abs(midi - n["midi"])
            ok = delta == 0 or delta == 12 or delta == 1
        hits += 1 if ok else 0
        details.append({"midi": n["midi"], "audio_midi": found[0] if found else None,
                        "audio_hz": round(found[1], 1) if found else None, "match": ok})
    return details, (hits / total if total else 0.0)


def tab_lines(notes, measures):
    labels = ["e", "B", "G", "D", "A", "E"]
    grids = {string: [] for string in range(1, 7)}
    for measure in measures:
        slots = max(1, int(round(4.0 * measure["num"] / measure["den"] * 4)))
        start, end = measure["start_q"], measure["start_q"] + 4.0 * measure["num"] / measure["den"]
        cells = {string: ["- "] * slots for string in range(1, 7)}
        for note in notes:
            if note["rest"] or note["string"] is None or not (start <= note["onset_q"] < end):
                continue
            column = min(slots - 1, int(round((note["onset_q"] - start) * 4)))
            fret = str(note["fret"])
            cells[note["string"]][column] = f"{fret:>2}" if len(fret) <= 2 else fret[:2]
        for string in range(1, 7):
            grids[string].append("".join(cells[string]))
    return [f"{labels[string - 1]}|" + "|".join(grids[string]) + "|" for string in range(1, 7)]


def build_lick(score, sync_info, window, notes, measures, start_q, end_q, gp_window):
    to_seconds, _ = seconds_function(score)
    for n in notes:
        n["seconds"] = to_seconds(n["onset_q"])
    played = [n for n in notes if not n["rest"] and not n["tie"]]
    start_s = min((n["seconds"] for n in played), default=window[0])
    end_s = max((to_seconds(n["onset_q"] + n["dur_q"]) for n in played), default=window[1])
    ratio, offset = sync_info["tempo_ratio"], sync_info["offset_s"]
    time_sig = {"numerator": measures[0]["num"], "denominator": measures[0]["den"]} if measures else {"numerator": 4, "denominator": 4}
    return {
        "schema": "cursomusica.lick/1",
        "id": None,
        "title": score["title"] or None,
        "guitarist": score["artist"] or None,
        "patternId": None,
        "bpm": round(sync_info.get("audio_bpm") or sync_info["gp_bpm"], 2),
        "time_signature": time_sig,
        "chords": [c["name"] for c in score["chords"]
                   if gp_window[0] <= to_seconds(c["onset_q"]) <= gp_window[1]],
        "notes": [n["midi"] for n in played],
        "tabLines": tab_lines(notes, measures),
        "referenceExcerptStart": round(offset + ratio * start_s, 3),
        "referenceExcerptEnd": round(offset + ratio * end_s, 3),
        "source": {
            "gp": score["file"], "format": score["format"], "track": score["track"],
            "measures": [m["index"] for m in measures],
            "gp_bpm": sync_info["gp_bpm"], "audio_bpm": sync_info.get("audio_bpm"),
            "offset_s": offset, "tempo_ratio": ratio, "sync_score": sync_info.get("score"),
            "window_requested": [round(window[0], 3), round(window[1], 3)],
        },
        "note_details": [{
            "i": i + 1, "note": midi_name(n["midi"]), "midi": n["midi"],
            "string": n["string"], "fret": n["fret"],
            "onset_s": round(offset + ratio * n["seconds"], 3),
            "onset_ms": int(round((offset + ratio * n["seconds"]) * 1000)),
            "figure": FIGURES.get(int(round(n["dur_q"] * 4)), f"{n['dur_q']:g} tempos"),
            "tie": n["tie"], "rest": n["rest"],
        } for i, n in enumerate(notes)],
    }


def extract(gp_path, audio_path, window, track_index=0):
    score = read_score(gp_path, track_index)
    audio = audio_profile(audio_path)
    sync_info = sync(score, audio)
    notes, measures, g0, g1 = notes_in_window(score, sync_info, window)
    to_seconds, _ = seconds_function(score)
    for n in notes:
        n["seconds"] = to_seconds(n["onset_q"])
    details, match_rate = validate(notes, sync_info, audio)
    start_q = measures[0]["start_q"] if measures else 0.0
    end_q = (measures[-1]["start_q"] + 4.0 * measures[-1]["num"] / measures[-1]["den"]) if measures else start_q
    lick = build_lick(score, sync_info, window, notes, measures, start_q, end_q, (g0, g1))
    lick["validation"] = {"notes": sum(1 for n in notes if not n["rest"] and not n["tie"]),
                          "pitch_match_rate": round(match_rate, 3),
                          "per_note": details}
    return lick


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
    track = song.tracks[0]
    track.name = "Guitarra"
    measures = []
    for index in range(spec["measures"]):
        measure = gp.Measure(track, headers[index])
        voice = measure.voices[0]
        beats = []
        for i, (string, fret) in enumerate(spec["notes"][index]):
            midi = STANDARD_TUNING[string - 1] + fret
            beat = gp.Beat(voice, status=gp.BeatStatus.normal)
            beat.notes = [gp.Note(beat, value=midi, string=string, type=gp.NoteType.normal)]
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

    lick = extract(gpx, wav, (offset - 0.1, offset + 4 * 60.0 / bpm - 0.1))
    if len(lick["notes"]) != len(spec["notes"][0]):
        failures.append(f"extraiu {len(lick['notes'])} notas, esperado {len(spec['notes'][0])}")
    if lick["validation"]["pitch_match_rate"] < 0.9:
        failures.append(f"aderência de altura {lick['validation']['pitch_match_rate']} < 0.9")
    if not all(line.startswith(("e|", "B|", "G|", "D|", "A|", "E|")) for line in lick["tabLines"]):
        failures.append("tabLines mal formadas")
    if lick["chords"] != ["Bm7"]:
        failures.append(f"acordes do lick {lick['chords']} != ['Bm7']")
    for key in ("tabLines", "notes", "chords", "bpm", "time_signature",
                "referenceExcerptStart", "referenceExcerptEnd"):
        if key not in lick:
            failures.append(f"campo {key} ausente no JSON do catálogo")

    print(f"gp5 e gpx lidos: {len(s5['notes'])} e {len(sx['notes'])} notas")
    print(f"offset medido: {info['offset_s']} s (esperado {offset})")
    print(f"razão de tempo: {info['tempo_ratio']} | BPM do áudio: {info['audio_bpm']}")
    print(f"notas extraídas: {len(lick['notes'])} | aderência de altura: {lick['validation']['pitch_match_rate']}")
    print(f"tab:\n" + "\n".join(lick["tabLines"]))
    if failures:
        print("\nFALHOU:")
        for f in failures:
            print("  -", f)
        return 1
    print("\nOK — pipeline completo validado (GP5, GPX, sincronização, extração e tab)")
    return 0


# ---------------------------------------------------------------------- CLI

def main(argv):
    parser = argparse.ArgumentParser(description="Extrai um lick do Guitar Pro e alinha com o áudio")
    parser.add_argument("--gp", help="arquivo .gp3/.gp4/.gp5/.gpx/.gp (padrão: o único de docs/inbox)")
    parser.add_argument("--audio", help="arquivo .mp3/.wav (padrão: o único de docs/inbox)")
    parser.add_argument("--phrase", help="intervalo no áudio, ex. 0:25-0:31")
    parser.add_argument("--track", type=int, default=0, help="índice da trilha (0 = primeira)")
    parser.add_argument("--out", help="grava o JSON neste arquivo")
    parser.add_argument("--self-test", action="store_true", help="valida o pipeline com fixtures sintéticas")
    args = parser.parse_args(argv)

    if args.self_test:
        return self_test()

    gp_path = args.gp or _single_file(os.path.join("docs", "inbox"), GP_EXTENSIONS)
    audio_path = args.audio or _single_file(os.path.join("docs", "inbox"), (".mp3", ".wav", ".flac", ".m4a", ".ogg"))
    if not gp_path or not audio_path:
        parser.error("informe --gp e --audio (ou deixe um único arquivo de cada tipo em docs/inbox)")
    if not args.phrase:
        parser.error("informe --phrase, ex. 0:25-0:31")

    start, end = (ar.parse_mmss(part) for part in args.phrase.split("-"))
    lick = extract(gp_path, audio_path, (start, end), args.track)
    text = json.dumps(lick, indent=2, ensure_ascii=False)
    if args.out:
        open(args.out, "w").write(text + "\n")
        print(f"gravado em {args.out}")
        print(f"  trecho: {lick['referenceExcerptStart']}s – {lick['referenceExcerptEnd']}s | "
              f"{len(lick['notes'])} notas | altura conferida em {lick['validation']['pitch_match_rate']:.0%}")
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
