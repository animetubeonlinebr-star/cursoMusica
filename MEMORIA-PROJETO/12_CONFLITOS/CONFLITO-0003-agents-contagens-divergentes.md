# CONFLITO-0003 — `AGENTS.md` cita contagens de teste e builds diferentes

## Fonte A

`AGENTS.md` §2 e §7 citam, em pontos diferentes, "7.209", "7.238", "8.671", "11.178" e
"12.097 checagens verdes", e descrevem um instalador de 3.154.601 bytes (2026-11-13).

## Fonte B

`instalador/Instalador CursoMusica.exe` no repositório: **17.635.385 bytes**, de
2026-12-08 (e um migrador de 264.192 bytes).

## Divergência

Como o `AGENTS.md` é **append-only** (registro de decisões), cada linha reflete a data
em que foi escrita — não o estado atual. O texto é histórico legítimo, mas a leitura
ingênua confunde "histórico" com "estado".

## Impacto

Médio: leva a subestimar o tamanho do app e a duvidar da suíte.

## Situação

ABERTO (é uma característica do documento, não um defeito do código)

## Resolução sugerida

Manter `AGENTS.md` como histórico e usar `PROJECT_STATE.md` como estado. Registrar a
distinção no topo do `AGENTS.md` §2 na próxima alteração.

## Evidência

`ls -la instalador/`; `grep "checagens verdes" AGENTS.md`.
