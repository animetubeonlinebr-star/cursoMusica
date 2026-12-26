# CHANGELOG da memória

## 2026-12-26 (2) — normas de processo, rotina de testes e processo de equipe

- **Arquivos afetados:** `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` (novo),
  `06_PROCEDIMENTOS/PROC-0006-rotina-de-memoria.md`, `PROC-0007-rotina-de-testes.md`,
  `PROC-0008-processo-de-equipe.md` (novos), `05_HISTORICO/eventos/EVT-0009.md`,
  `AI_HANDOFF.md`, `INDEX.md`, `PROJECT_STATE.md`, `07_ESTADO/`, `10_METADADOS/fontes.json`.
- **Resumo:** registro das 11 normas de processo do responsável e criação dos
  procedimentos de memória, testes e equipe. `teste/teste.md` criado na branch
  `feat/rotina-de-testes` (commit `28fd694`).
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
