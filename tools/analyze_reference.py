#!/usr/bin/env python3
"""Analisa uma gravação de referência e alinha a tablatura a ela.

Uso:
    python3 tools/analyze_reference.py docs/inbox/wst.mp3 --phrase 0:04-0:06 --phrase 0:25-0:31
    python3 tools/analyze_reference.py --self-test

Saída: JSON no stdout (tempo, compasso, frases com onset/duração/figura/tempo).
Requer ffmpeg no PATH; numpy e scipy.
"""

import argparse
import json
import shutil
import subprocess
import sys

import numpy as np
from scipy import signal

SR = 22050
HOP = 128
FRAME = 1024

NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]


def note_name(midi):
    return f"{NOTE_NAMES[midi % 12]}{midi // 12 - 1}"


def load_audio(path):
    if shutil.which("ffmpeg") is None:
        import librosa
        y, _ = librosa.load(path, sr=SR, mono=True)
        return y.astype(np.float64)
    cmd = ["ffmpeg", "-v", "quiet", "-i", path, "-ac", "1", "-ar", str(SR),
           "-f", "f32le", "-"]
    raw = subprocess.run(cmd, capture_output=True, check=True).stdout
    return np.frombuffer(raw, dtype=np.float32).astype(np.float64)


def onset_envelope(x):
    f, t, z = signal.stft(x, fs=SR, nperseg=FRAME, noverlap=FRAME - HOP)
    mag = np.abs(z)
    # Compressao logaritmica: onsets fracos (legato) deixam de sumir no ruido.
    logmag = np.log1p(1000.0 * mag)
    flux = np.diff(logmag, axis=1, prepend=logmag[:, :1])
    env = np.maximum(flux, 0.0).sum(axis=0)
    env -= env.mean()
    env = np.maximum(env, 0.0)
    peak = env.max()
    return env / peak if peak > 0 else env


def tempo_candidates(env, lo=40.0, hi=220.0, top=5):
    env = env - env.mean()
    ac = np.correlate(env, env, mode="full")[len(env) - 1:]
    fps = SR / HOP
    min_lag = int(fps * 60.0 / hi)
    max_lag = int(fps * 60.0 / lo)
    lags = np.arange(min_lag, max_lag + 1)
    scores = ac[lags]
    # Picos locais, do mais forte para o mais fraco.
    idx, _ = signal.find_peaks(scores)
    order = idx[np.argsort(scores[idx])[::-1]]
    picked = []
    for i in order:
        bpm = 60.0 * fps / lags[i]
        if all(abs(bpm - p["bpm"]) > 3.0 for p in picked):
            picked.append({"bpm": round(float(bpm), 2), "score": float(scores[i])})
        if len(picked) >= top:
            break
    return picked


def beat_phase(env, bpm):
    fps = SR / HOP
    period = 60.0 * fps / bpm
    best_phase, best = 0.0, -1.0
    for phase in np.arange(0.0, period, 0.5):
        positions = np.arange(phase, len(env), period).astype(int)
        positions = positions[positions < len(env)]
        score = env[positions].sum()
        if score > best:
            best, best_phase = score, phase
    return best_phase / fps, best / max(len(env), 1)


def meter_confidence(env, bpm, downbeat, numerator, denominator=4):
    fps = SR / HOP
    beat = 60.0 / bpm
    bar = beat * numerator * (4.0 / denominator)
    inside, outside = [], []
    t = downbeat
    while t < len(env) / fps:
        b = int(t * fps)
        if b < len(env):
            inside.append(env[b])
            nxt = int((t + bar) * fps)
            if nxt < len(env):
                outside.append(env[nxt])
        t += bar
    if not inside or not outside:
        return 0.0
    inside, outside = np.array(inside), np.array(outside)
    spread = env.std() + 1e-9
    return float((inside.mean() - outside.mean()) / spread)


def pick_onsets(env, bpm=0.0, threshold=0.10):
    """Picos do envelope com distancia minima ligada ao tempo.

    Sem o BPM, usa 45 ms (rapido o bastante para semicolcheias ate ~330 BPM);
    com o BPM, metade da menor figura plausivel, que evita pegar o mesmo ataque
    duas vezes (o fluxo espectral oscila dentro da nota).
    """
    fps = SR / HOP
    gap = 0.08 if not bpm else max(0.08, 0.45 * (60.0 / bpm) / 4.0)
    smooth = np.convolve(env, np.ones(3) / 3.0, mode="same")
    peaks, _ = signal.find_peaks(smooth, height=threshold,
                                 prominence=0.05,
                                 distance=max(1, int(gap * fps)))
    return [(float(p / fps), float(smooth[p])) for p in peaks]


def yin_pitch(x, sr, tau_min, tau_max, threshold=0.15):
    """YIN simples; devolve f0 em Hz (0 quando nao ha periodicidade)."""
    w = x[: 2 * tau_max]
    if len(w) < tau_max + 2:
        return 0.0
    d = np.zeros(tau_max + 1)
    for tau in range(1, tau_max + 1):
        diff = w[:-tau] - w[tau:]
        d[tau] = np.dot(diff, diff)
    cmnd = np.ones_like(d)
    run = 0.0
    for tau in range(1, tau_max + 1):
        run += d[tau]
        cmnd[tau] = d[tau] * tau / run if run > 0 else 1.0
    for tau in range(tau_min, tau_max + 1):
        if cmnd[tau] < threshold:
            while tau + 1 <= tau_max and cmnd[tau + 1] < cmnd[tau]:
                tau += 1
            return sr / tau
    return 0.0


def freq_to_midi(f):
    return int(round(69 + 12 * np.log2(f / 440.0))) if f > 0 else None


def analyse_note(x, onset_s, duration_s):
    start = int(onset_s * SR)
    win = x[start: start + max(int(0.05 * SR), int(duration_s * SR))]
    if len(win) < 512:
        return None
    f0 = yin_pitch(win, SR, int(SR / 1400), int(SR / 70))
    midi = freq_to_midi(f0)
    return {"f0_hz": round(float(f0), 2), "midi": midi,
            "note": note_name(midi) if midi else None}


def figure_for(gap_s, beat_s):
    """Classifica o intervalo entre ataques contra a grade do compasso."""
    if beat_s <= 0:
        return "indefinida"
    ratio = gap_s / beat_s
    table = [
        (0.25, "semicolcheia"),
        (1.0 / 3.0, "tercina de colcheia"),
        (0.5, "colcheia"),
        (2.0 / 3.0, "tercina de semínima"),
        (1.0, "semínima"),
        (1.5, "semínima pontuada"),
        (2.0, "mínima"),
        (4.0, "semibreve"),
    ]
    best = min(table, key=lambda kv: abs(ratio - kv[0]))
    if abs(ratio - best[0]) / best[0] <= 0.18:
        return best[1]
    return f"irregular (~{ratio:.2f} tempos)"


def beat_position(onset_s, downbeat_s, beat_s):
    if beat_s <= 0:
        return None
    pos = (onset_s - downbeat_s) / beat_s
    beat = int(np.floor(pos)) + 1
    frac = pos - np.floor(pos)
    grid = [(0.0, "tempo"), (0.25, "e"), (0.5, "contratempo"), (0.75, "a")]
    name = min(grid, key=lambda kv: abs(frac - kv[0]))[1]
    if pos < 0:
        return f"anacruse ({abs(pos):.2f} tempos antes do 1)"
    return f"{beat} ({name})" if name != "tempo" else str(beat)


def parse_mmss(text):
    parts = text.split(":")
    if len(parts) == 2:
        return int(parts[0]) * 60 + float(parts[1])
    if len(parts) == 3:
        return int(parts[0]) * 3600 + int(parts[1]) * 60 + float(parts[2])
    return float(text)


def analyse(path, phrases, expected=None):
    x = load_audio(path)
    env = onset_envelope(x)
    cands = tempo_candidates(env)
    bpm = cands[0]["bpm"] if cands else 0.0
    downbeat, beat_strength = beat_phase(env, bpm) if bpm else (0.0, 0.0)
    meter_scores = {m: meter_confidence(env, bpm, downbeat, m) for m in (4, 3)}
    numerator = max(meter_scores, key=meter_scores.get) if bpm else 4
    beat_s = 60.0 / bpm if bpm else 0.0
    onsets = pick_onsets(env, bpm)

    result = {
        "file": path,
        "duration_s": round(len(x) / SR, 3),
        "sample_rate_hz": SR,
        "tempo": {
            "bpm": bpm,
            "confidence": round(float(cands[0]["score"] / (np.abs(np.correlate(
                env - env.mean(), env - env.mean(), mode="full")[len(env) - 1]) + 1e-9)), 4)
            if cands else 0.0,
            "alternatives": [c["bpm"] for c in cands[1:]],
        },
        "time_signature": {
            "numerator": int(numerator), "denominator": 4,
            "scores": {f"{m}/4": round(float(s), 4) for m, s in meter_scores.items()},
        },
        "downbeat_s": round(float(downbeat), 3),
        "phrases": [],
    }

    for idx, (start_s, end_s) in enumerate(phrases):
        inside = [(t, e) for t, e in onsets if start_s <= t <= end_s]
        notes = []
        for i, (t, e) in enumerate(inside):
            nxt = inside[i + 1][0] if i + 1 < len(inside) else end_s
            gap = nxt - t
            entry = {
                "i": i + 1,
                "onset_s": round(t, 3),
                "onset_ms": int(round(t * 1000)),
                "duration_ms": int(round(gap * 1000)),
                "figure": figure_for(gap, beat_s),
                "beat": beat_position(t, downbeat, beat_s),
                "onset_strength": round(e, 4),
            }
            entry.update(analyse_note(x, t, gap))
            if expected and idx < len(expected) and i < len(expected[idx]):
                exp = expected[idx][i]
                entry["expected"] = exp
                entry["match"] = (entry.get("midi") == exp) if exp else None
            notes.append(entry)
        result["phrases"].append({
            "index": idx + 1,
            "start_s": round(start_s, 3),
            "end_s": round(end_s, 3),
            "start_ms": int(round(start_s * 1000)),
            "end_ms": int(round(end_s * 1000)),
            "note_count": len(notes),
            "notes": notes,
        })
    return result


def self_test():
    """Click track sintetico em 120 BPM, 4/4, semicolcheias: valida a deteccao."""
    dur = 8.0
    t = np.arange(int(dur * SR)) / SR
    x = 0.001 * np.random.default_rng(7).standard_normal(len(t))
    bpm = 120.0
    beat = 60.0 / bpm
    clicks = np.arange(0.0, dur, beat / 4.0)
    midi_scale = [54, 55, 62, 58, 62, 57, 59, 61]
    for i, c in enumerate(clicks):
        m = midi_scale[i % len(midi_scale)]
        f = 440.0 * 2 ** ((m - 69) / 12.0)
        n = int(0.06 * SR)
        idx = int(c * SR)
        seg = np.arange(n) / SR
        tone = 0.6 * np.sin(2 * np.pi * f * seg) * np.exp(-seg * 40)
        x[idx:idx + n] += tone[: len(x[idx:idx + n])]
    env = onset_envelope(x)
    cands = tempo_candidates(env)
    downbeat, _ = beat_phase(env, cands[0]["bpm"])
    ok = abs(cands[0]["bpm"] - bpm) < 2.0
    onsets = pick_onsets(env, cands[0]['bpm'])
    detected = len(onsets)
    print(f"bpm detectado: {cands[0]['bpm']:.2f} (esperado {bpm}) -> {'OK' if ok else 'FALHOU'}")
    print(f"downbeat: {downbeat:.3f}s")
    print(f"onsets: {detected} (esperado {len(clicks)})")
    print(f"primeiras figuras: "
          f"{[figure_for(onsets[i+1][0]-onsets[i][0], 60.0/cands[0]['bpm']) for i in range(min(4, len(onsets)-1))]}")
    return 0 if ok else 1


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("audio", nargs="?")
    ap.add_argument("--phrase", action="append", default=[],
                    help="intervalo mm:ss- mm:ss, repetivel")
    ap.add_argument("--expected", help="arquivo JSON com a sequencia MIDI esperada por frase")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args(argv)

    if args.self_test:
        return self_test()
    if not args.audio:
        ap.error("informe o arquivo de audio")

    phrases = []
    for spec in args.phrase:
        a, b = spec.split("-")
        phrases.append((parse_mmss(a), parse_mmss(b)))
    expected = json.load(open(args.expected)) if args.expected else None
    json.dump(analyse(args.audio, phrases, expected), sys.stdout, indent=2, ensure_ascii=False)
    print()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
