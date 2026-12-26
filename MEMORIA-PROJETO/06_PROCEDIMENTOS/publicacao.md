# PROC-0005 — Publicação

- **Status:** vigente
- **Fonte:** `.github/workflows/release.yml`, `AGENTS.md` §11

## Regra

O instalador Windows **só** é produzido pelo CI (`windows-2022`); a máquina de
desenvolvimento é Linux e não gera o `.exe`.

## Fluxo

1. Merge da branch em `test` (PR com CI verde).
2. Push em `test` dispara `release.yml` → gera o instalador como **artifact**.
3. Para gravar o artefato no repositório, rodar `workflow_dispatch` com
   `commit_installer=true` → o CI commita `instalador/Instalador CursoMusica.exe`.
4. Conferir tamanho/sha256 e registrar em `docs/RELEASE.md` e no `AGENTS.md` §7.

## Estado atual do artefato

| Campo | Valor |
|---|---|
| Arquivo | `instalador/Instalador CursoMusica.exe` |
| Data | 2026-12-08 |
| Tamanho | 17.635.385 bytes |
| SHA-256 (início) | `d43a3eb4f88074eb22a4…` |
| Migrador | `instalador/CursoMusicaMigrator.exe` (264.192 bytes) |

> Proveniência do artefato: commitado pelo CI. Não foi gerado nesta máquina.
