#!/usr/bin/env python3
"""Alinha uma tablatura a uma gravação: BPM, compasso, frases, figuras e tempos.

    python3 tools/align_lick.py AUDIO --phrase 4.35-6.45 --phrase 25.45-31.30 \
        --expected 54,55,62,... --expected 58,59,62,...

Cada `--phrase` é inicio-fim em segundos; cada `--expected` (na mesma ordem) é a
sequência MIDI da tab. A saída é um JSON com o tempo medido, a fórmula de
compasso, e por nota: onset, duração, figura, posição no compasso, desvio da
grade e o alinhamento com a nota correspondente da tab.
"""

import argparse
import json
import sys

import librosa
import numpy as np
from scipy.signal import butter, sosfiltfilt

SR = 22050
HOP = 128
NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
FIGURES = {1: "semicolcheia", 2: "colcheia", 3: "colcheia pontuada", 4: "semínima",
           6: "semínima pontuada", 8: "mínima", 12: "mínima pontuada", 16: "semibreve"}
SUB = ["tempo", "e", "contratempo", "a"]


def name(m):
    return f"{NAMES[int(m) % 12]}{int(m) // 12 - 1}"


def band(x, lo, hi):
    return sosfiltfilt(butter(4, [lo, hi], btype="bandpass", fs=SR, output="sos"), x)


def tempo_and_meter(y):
    # O rastreador com a propria analise espectral do librosa e o mais estavel
    # (desvio de 25 ms entre batidas, contra 69 ms usando um envelope externo).
    _, beats = librosa.beat.beat_track(y=y, sr=SR, units="time")
    idx = np.arange(len(beats))
    slope, intercept = np.linalg.lstsq(np.vstack([idx, np.ones(len(idx))]).T, beats, rcond=None)[0]
    period = float(slope)
    grid = intercept + idx * period
    fps = SR / HOP

    kick = librosa.onset.onset_strength(y=band(y, 30, 110), sr=SR, hop_length=HOP)
    kval = np.array([kick[min(int(b * fps), len(kick) - 1)] for b in grid])
    best = None
    for phase in range(4):
        pos = (idx + phase) % 4
        means = [kval[pos == k].mean() for k in range(4)]
        score = means[0] - np.mean(means[1:])
        if best is None or score > best[0]:
            best = (score, phase)
    downbeat = float(intercept + best[1] * period)

    env = librosa.onset.onset_strength(y=y, sr=SR, hop_length=HOP)
    accent = np.array([env[min(int(b * fps), len(env) - 1)] for b in grid])
    contrast = {}
    for bar in (4, 3):
        means = [accent[idx % bar == k].mean() for k in range(bar)]
        contrast[bar] = float(max(means) - min(means))

    return {
        "bpm": round(60.0 / period, 2),
        "bpm_double_time": round(120.0 / period, 2),
        "beat_s": round(period, 4),
        "beats_tracked": int(len(beats)),
        "beat_jitter_ms": round(float(np.std(np.diff(beats)) * 1000), 1),
        "downbeat_s": round(downbeat, 3),
        "time_signature": {"numerator": 4 if contrast[4] >= contrast[3] else 3, "denominator": 4,
                           "accent_contrast": {f"{k}/4": round(v, 4) for k, v in contrast.items()}},
    }


def note_events(y_band, t0, t1, min_dur=0.055):
    seg = y_band[int(t0 * SR):int(t1 * SR)]
    f0, _, _ = librosa.pyin(seg, fmin=140, fmax=900, sr=SR, frame_length=2048, hop_length=HOP)
    times = librosa.times_like(f0, sr=SR, hop_length=HOP) + t0
    midi = librosa.hz_to_midi(f0)
    events, prev, start = [], None, None
    for t, m in zip(times, midi):
        cur = int(round(m)) if np.isfinite(m) else None
        if cur != prev:
            if prev is not None and start is not None and t - start >= min_dur:
                events.append([float(start), float(t), prev])
            prev, start = cur, t
    if prev is not None and start is not None:
        events.append([float(start), float(times[-1]), prev])
    return events


def align(expected, detected):
    n, m = len(expected), len(detected)
    score = np.full((n + 1, m + 1), -1e9)
    back = np.zeros((n + 1, m + 1), dtype=int)
    score[0, 0] = 0.0
    for i in range(1, n + 1):
        score[i, 0], back[i, 0] = score[i - 1, 0] - 1.0, 1
    for j in range(1, m + 1):
        score[0, j], back[0, j] = score[0, j - 1] - 1.0, 2
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            d = abs(expected[i - 1] - detected[j - 1])
            cost = 2.0 if d == 0 else (0.8 if d == 12 else -1.5)
            options = [(score[i - 1, j - 1] + cost, 0), (score[i - 1, j] - 1.0, 1),
                       (score[i, j - 1] - 1.0, 2)]
            score[i, j], back[i, j] = max(options, key=lambda kv: kv[0])
    pairs, i, j = [], n, m
    while i > 0 or j > 0:
        step = back[i, j]
        if step == 0:
            pairs.append((i - 1, j - 1)); i, j = i - 1, j - 1
        elif step == 1:
            pairs.append((i - 1, None)); i -= 1
        else:
            pairs.append((None, j - 1)); j -= 1
    pairs.reverse()
    return pairs


def analyse(path, windows, expected):
    y, _ = librosa.load(path, sr=SR, mono=True)
    yb = band(y, 175, 3000)
    grid = tempo_and_meter(y)
    beat = grid["beat_s"]
    sixteenth = beat / 4.0
    down = grid["downbeat_s"]
    result = {"file": path, "duration_s": round(len(y) / SR, 3), "tempo": grid,
              "grid": {"sixteenth_s": round(sixteenth, 4), "bar_s": round(beat * 4, 3),
                       "downbeat_s": down}, "phrases": []}

    for k, (t0, t1) in enumerate(windows):
        events = note_events(yb, t0, t1)
        notes = []
        for i, (start, end, midi) in enumerate(events):
            nxt = events[i + 1][0] if i + 1 < len(events) else t1
            slot = int(round((start - down) / sixteenth))
            dev = (start - (down + slot * sixteenth)) * 1000
            pos = {"bar": slot // 16 + 1, "beat": (slot % 16) // 4 + 1, "subdivision": SUB[slot % 4]}
            notes.append({
                "i": i + 1, "note": name(midi), "midi": midi,
                "onset_s": round(start, 3), "onset_ms": int(round(start * 1000)),
                "duration_ms": int(round((nxt - start) * 1000)),
                "slot_16th": slot, "grid_deviation_ms": int(round(dev)),
                "in_tune": abs(dev) <= 0.35 * sixteenth * 1000,
                "position": pos,
            })
        for i, n in enumerate(notes):
            if i == 0:
                n["figure"], n["figure_slots"] = "—", None
                continue
            slots = n["slot_16th"] - notes[i - 1]["slot_16th"]
            n["figure_slots"] = slots
            if slots == 0:
                n["figure"] = "nota de passagem (mesma semicolcheia)"
            else:
                n["figure"] = FIGURES.get(slots, f"irregular ({slots} semicolcheias)")
        phrase = {
            "index": k + 1, "window_s": [t0, t1],
            "start_ms": notes[0]["onset_ms"] if notes else None,
            "end_ms": int(round((notes[-1]["onset_s"] + notes[-1]["duration_ms"] / 1000.0) * 1000)) if notes else None,
            "start_on_grid": f"compasso {notes[0]['position']['bar']}, tempo {notes[0]['position']['beat']} "
                             f"({notes[0]['position']['subdivision']})" if notes else None,
            "detected_notes": len(notes), "notes": notes,
        }
        if k < len(expected) and expected[k]:
            mapping = []
            for tab_i, det_i in align(expected[k], [n["midi"] for n in notes]):
                if tab_i is None:
                    continue
                mapping.append({
                    "tab_i": tab_i + 1, "tab_note": name(expected[k][tab_i]),
                    "detected_i": None if det_i is None else det_i + 1,
                    "detected_note": None if det_i is None else notes[det_i]["note"],
                    "onset_ms": None if det_i is None else notes[det_i]["onset_ms"],
                    "match": bool(det_i is not None and expected[k][tab_i] == notes[det_i]["midi"]),
                })
            phrase["alignment"] = mapping
            phrase["match_rate"] = round(sum(1 for m in mapping if m["match"]) / max(1, len(mapping)), 3)
            phrase["tab_notes"] = len(expected[k])
            # Visão por nota da tab (é o que o aluno lê): cada nota recebe o onset,
            # a figura e o tempo do compasso medidos na gravação.
            per_tab = []
            for m in mapping:
                entry = {"i": m["tab_i"], "note": m["tab_note"], "midi": expected[k][m["tab_i"] - 1],
                         "onset_ms": m["onset_ms"], "match": m["match"]}
                if m["detected_i"]:
                    det = notes[m["detected_i"] - 1]
                    entry.update({"figure": det["figure"], "duration_ms": det["duration_ms"],
                                  "position": det["position"],
                                  "grid_deviation_ms": det["grid_deviation_ms"],
                                  "detected_note": det["note"]})
                else:
                    entry.update({"figure": None, "duration_ms": None, "position": None,
                                  "grid_deviation_ms": None, "detected_note": None,
                                  "reason": "não detectada na gravação (legato rápido, nota curta ou fora da faixa)"})
                per_tab.append(entry)
            phrase["by_tab_note"] = per_tab
            counts = {}
            for n in per_tab:
                key = n["figure"] or "sem detecção"
                counts[key] = counts.get(key, 0) + 1
            phrase["figure_summary"] = counts
        result["phrases"].append(phrase)
    return result


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("audio")
    ap.add_argument("--phrase", action="append", required=True, help="inicio-fim em segundos")
    ap.add_argument("--expected", action="append", default=[], help="sequência MIDI por vírgula")
    ap.add_argument("--out", help="grava o JSON neste arquivo")
    args = ap.parse_args(argv)
    windows = [tuple(float(x) for x in spec.split("-")) for spec in args.phrase]
    expected = [[int(x) for x in spec.split(",") if x.strip()] for spec in args.expected]
    data = analyse(args.audio, windows, expected)
    text = json.dumps(data, indent=2, ensure_ascii=False)
    if args.out:
        open(args.out, "w").write(text + "\n")
        print(f"gravado em {args.out}")
    else:
        print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
