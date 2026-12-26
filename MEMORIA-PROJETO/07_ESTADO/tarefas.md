# Tarefas

- **Atualizado em:** 2026-12-26

## TASK-0001 — Construir a memória persistente (esta árvore)

- **Status:** CONCLUIDA_E_VALIDADA (documento); publicação **BLOQUEADA**
- **Responsável:** agente openhands
- **Prioridade:** alta
- **Objetivo:** criar `MEMORIA-PROJETO/` conforme o SMPP e subir para a branch `memoria`.
- **Critérios de aceitação:** árvore do §4 criada; requisitos, decisões, estado e
  procedimentos preenchidos com fonte; validador sem erro; relatório de encerramento.
- **Restrições:** sem credenciais na memória; sem inventar informação.
- **Resultado:** árvore criada; validador executado; push **não realizado**
  (`GITHUB_TOKEN` vazio).
- **Evidências:** `09_EVIDENCIAS/validacoes/validacao-inicial.md`, `11_CONTEXTO_DE_SESSAO/encerramentos/REL-0001-*.md`.

## TASK-0002 — Fechar os licks de artista

- **Status:** PARCIALMENTE_CONCLUIDA
- **Responsável:** agente openhands + responsável (arquivos)
- **Objetivo:** transcrever e catalogar os licks pedidos pelo cliente.
- **Feito:** `LK-REAL-01`…`LK-REAL-07` (ver `docs/LICKS.md`); Erotomania/This Is the
  Life com articulações; Another Day e Glasgow Kiss transcritos.
- **Falta:** 5 músicas do Kotzen/Winery Dogs **sem arquivo**; verificação de áudio do
  Glasgow Kiss (versão diferente — CONFLITO-0004).
- **Pendência de publicação:** commits locais na branch `docs/licks-artista-referencia`.

## TASK-0003 — Módulos 14 a 20

- **Status:** NAO_INICIADA
- **Responsável:** module-author + painel de revisão
- **Objetivo:** implementar as etapas 14–20 de `docs/MUSIC.md` no padrão dos módulos 1–13.
- **Dependências:** `docs/MUSIC.md` §etapas 14–20; pipeline (autor → painel → merge).

## TASK-0004 — Registrar as normas de processo e a rotina de memória

- **Status:** CONCLUIDA_E_VALIDADA (documento) / publicação **BLOQUEADA**
- **Responsável:** agente openhands
- **Objetivo:** registrar as normas do responsável (NORMA-001…011) e o procedimento de
  memória por etapa/push.
- **Feito:** `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md`, `PROC-0006`, `PROC-0008`,
  `EVT-0009`, atualização de `AI_HANDOFF`/`INDEX`/`PROJECT_STATE`.
- **Evidência:** este registro + validador da memória (0 erros).

## TASK-0005 — Criar a rotina completa de testes (`teste/teste.md`)

- **Status:** IMPLEMENTADA_AGUARDANDO_PUBLICACAO
- **Responsável:** agente openhands (dono final: `qa` + `set`)
- **Objetivo:** rotina de teste completa, viva, atualizada a cada erro e a cada
  resultado não esperado.
- **Feito:** `teste/teste.md` (branch `docs/rotina-de-testes-main`, commit `905a07e`) com
  11 grupos de teste, `TC-001…TC-013`, `E-001…E-003`, `R-001…R-003`, pré-ciclo por
  ambiente e ciclo mínimo antes de push.
- **Falta:** publicar a branch e rodar o ciclo mínimo (bloqueado por `libpq`/PostgreSQL).

## TASK-0006 — Criar a equipe a partir do anexo `equipecurso_musica.md`

- **Status:** IMPLEMENTADA_AGUARDANDO_PUBLICACAO
- **Responsável:** agente openhands
- **Objetivo:** criar a equipe do projeto a partir do anexo do responsável.
- **Feito:** `.agents/EQUIPE.md` (17 papéis mapeados, ETAPA 0–13, gates G0–G12,
  artefatos, 15 regras, DoD), 7 agentes novos, `.agents/README.md` atualizado,
  `13_EQUIPE/` na memória, `CONFLITO-0005` e `PROC-0008` revisado.
- **Branch:** `feat/equipe` (commit `3fbe20d`).
- **Falta:** publicar a branch (sem credencial).
