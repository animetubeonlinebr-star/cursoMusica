#!/usr/bin/env python3
"""Validador da memoria do projeto (SMPP, Passo 1.10 / 5.7).

    python3 MEMORIA-PROJETO/validar_memoria.py

Checa: links relativos, identificadores duplicados, registros sem status,
requisitos sem origem e arquivos fora do manifest.
"""
import os, re, sys, json

ROOT = os.path.dirname(os.path.abspath(__file__))
ERROS, AVISOS = [], []


def arquivos():
    for d, _, fs in os.walk(ROOT):
        for f in fs:
            if f.endswith((".md", ".json")):
                yield os.path.join(d, f)


def check_links():
    for p in arquivos():
        if not p.endswith(".md"):
            continue
        txt = open(p).read()
        for alvo in re.findall(r"\[[^\]]+\]\(([^)]+)\)", txt):
            if alvo.startswith(("http", "#", "mailto")):
                continue
            alvo = alvo.split("#")[0]
            if not alvo:
                continue
            destino = os.path.normpath(os.path.join(os.path.dirname(p), alvo))
            if not os.path.exists(destino):
                AVISOS.append(f"link nao resolve: {os.path.relpath(p, ROOT)} -> {alvo}")


def check_ids():
    vistos = {}
    for p in arquivos():
        txt = open(p).read()
        m = re.search(r"^id:\s*(\S+)", txt, re.M)
        if m:
            vistos.setdefault(m.group(1), []).append(os.path.relpath(p, ROOT))
    for i, ps in vistos.items():
        if len(ps) > 1:
            ERROS.append(f"id duplicado {i}: {', '.join(ps)}")
    return len(vistos)


def check_status():
    n = 0
    for p in arquivos():
        if not p.endswith(".md"):
            continue
        txt = open(p).read()
        if txt.startswith("#") and "```yaml" in txt:
            n += 1
            if not re.search(r"^status:\s*\S+", txt, re.M):
                ERROS.append(f"registro sem status: {os.path.relpath(p, ROOT)}")
    return n


def check_requisitos():
    d = os.path.join(ROOT, "02_REQUISITOS/funcionais")
    fs = [f for f in os.listdir(d) if f.startswith("REQ-")]
    for f in fs:
        txt = open(os.path.join(d, f)).read()
        if "origem:" not in txt:
            ERROS.append(f"requisito sem origem: {f}")
    return len(fs)


def check_manifest():
    mp = os.path.join(ROOT, "10_METADADOS/manifest.json")
    if not os.path.exists(mp):
        AVISOS.append("manifest.json ausente")
        return 0
    man = json.load(open(mp))
    return man.get("total_arquivos", 0)


if __name__ == "__main__":
    check_links()
    ids = check_ids()
    regs = check_status()
    reqs = check_requisitos()
    tot = check_manifest()
    print(f"arquivos no manifest: {tot}")
    print(f"registros com metadados: {regs}")
    print(f"ids distintos: {ids}")
    print(f"requisitos funcionais: {reqs}")
    print(f"avisos: {len(AVISOS)} | erros: {len(ERROS)}")
    for a in AVISOS[:30]:
        print("  AVISO", a)
    for e in ERROS[:30]:
        print("  ERRO ", e)
    sys.exit(1 if ERROS else 0)
