# CHANGELOG da memória

## 2026-12-26 (5) — PRs abertos

- **PR #41** `docs/rotina-de-testes-main` → `main`: `teste/teste.md` (+279 / −0).
- **PR #42** `docs/agents-mapa-memoria-testes` → `test`: `AGENTS.md` §1.1 (+84 / −0).
- **PR #43** `feat/equipe` → `test`: equipe do anexo (+1770 / −0, 10 arquivos).
- Todos **MERGEABLE**, sem sobreposição de arquivos; CI Linux disparado em #42 e #43.
- **Responsável:** agente openhands.

## 2026-12-26 (4) — publicação das branches e mapa de memória/testes no `AGENTS.md`

- **Push realizado** (via credential helper do git; `$GITHUB_TOKEN` do ambiente estava vazio):
  `memoria`, `feat/equipe`, `docs/rotina-de-testes-main` e
  `docs/agents-mapa-memoria-testes` — todas publicadas em `origin`.
- **`AGENTS.md` §1.1 (novo):** "Memória e testes — existência, local e utilidade",
  com três tabelas (arquivos de memória, arquivos de teste, comandos rápidos) e as
  regras de cada um. Branch `docs/agents-mapa-memoria-testes` (base `test`).
- **Pendências P-13 e P-15:** resolvidas (branches publicadas).
- **Nota:** o commit `28fd694` (`feat/rotina-de-testes`) **não** foi publicado porque foi
  substituído por `905a07e` quando o `teste/teste.md` passou para a base `main`
  (NORMA-012); o conteúdo é o mesmo.
- **Responsável:** agente openhands.

## 2026-12-26 (3) — equipe a partir do anexo e `teste/teste.md` movido para a base `main`

- **Arquivos afetados:** `13_EQUIPE/README.md` e `13_EQUIPE/ETAPAS-E-GATES.md` (novos),
  `12_CONFLITOS/CONFLITO-0005-anexo-descreve-outro-produto.md` (novo),
  `PROC-0008` (revisado), `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` (NORMA-011 atendida,
  NORMA-012 acrescentada), `05_HISTORICO/eventos/EVT-0010.md`, `07_ESTADO/` e metadados.
- **Resumo:** equipe criada a partir de `equipecurso_musica.md` (`.agents/EQUIPE.md` +
  7 agentes novos, branch `feat/equipe`); `teste/teste.md` movido para a branch
  `docs/rotina-de-testes-main` (base `main`), e a branch antiga removida.
- **Motivo:** pedido do responsável.
- **Responsável:** agente openhands.
- **Tarefas:** `TASK-0006` (equipe) e `TASK-0005` (rotina de testes, agora em `main`).
- **Não realizado:** push das branches (sem credencial).

## 2026-12-26 (2) — normas de processo, rotina de testes e processo de equipe

- **Arquivos afetados:** `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` (novo),
  `06_PROCEDIMENTOS/PROC-0006-rotina-de-memoria.md`, `PROC-0007-rotina-de-testes.md`,
  `PROC-0008-processo-de-equipe.md` (novos), `05_HISTORICO/eventos/EVT-0009.md`,
  `AI_HANDOFF.md`, `INDEX.md`, `PROJECT_STATE.md`, `07_ESTADO/`, `10_METADADOS/fontes.json`.
- **Resumo:** registro das 11 normas de processo do responsável e criação dos
  procedimentos de memória, testes e equipe. `teste/teste.md` criado na branch
  `docs/rotina-de-testes-main` (commit `905a07e`).
- **Motivo:** requisitos gerais definidos pelo responsável.
- **Responsável:** agente openhands.
- **Tarefas:** `TASK-0004` (normas + memória) e `TASK-0005` (rotina de testes).
- **Não realizado:** push das branches (sem credencial); `equipe.md` não encontrado.

## 2026-12-26 — criação da memória v1.0

- **Arquivos afetados:** toda a árvore `MEMORIA-PROJETO/` (novo).
- **Resumo:** memória inicial pelas Fases 1–5 do SMPP sobre a branch `test` (commit `923e08d`): identidade, 26 requisitos, 4 não-funcionais, 3 restrições, 10 ADRs espelhados, arquitetura, 5 procedimentos, histórico (eventos, problemas, soluções, tentativas), estado, transmissão, evidências, metadados e conflitos.
- **Motivo:** pedido do responsável do projeto (branch `memoria`).
- **Responsável:** agente openhands.
- **Tarefa:** `TASK-0001`.
- **Desvios do §4:** `00_METODOLOGIA/` e `12_CONFLITOS/` (declarados em `00_METODOLOGIA/README.md`).
- **Validação:** `validar_memoria.py` → `09_EVIDENCIAS/validacoes/validacao-inicial.md`.
- **Não realizado:** push (credencial ausente) e execução da suíte (`libpq.so.5` ausente).
