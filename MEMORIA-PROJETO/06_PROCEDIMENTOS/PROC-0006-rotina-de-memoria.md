# PROC-0006 — Rotina de memória (norma do responsável)

- **Status:** vigente desde 2026-12-26
- **Fonte:** `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` (NORMA-001…004)
- **Executa:** toda IA, a cada etapa e a cada push

## O que pode entrar na branch `memoria`

| Permitido | Proibido |
|---|---|
| `MEMORIA-PROJETO/**` | código do produto (`Source/`, `CMakeLists.txt`) |
| `memoria.md` (a norma) | conteúdo do curso (`docs/MUSIC.md`, apostilas) |
| uma linha no `AGENTS.md` §7 (registro de decisões) | testes (`tests/`, `teste/`) |
| | qualquer segredo (§10 do SMPP) |

> A branch `memoria` é **exclusivamente** controle de memória (NORMA-002). Trabalho de
> produto/teste vive em branch própria e chega a `test` por PR.

## Ciclo por etapa

1. **Antes:** ler `AI_HANDOFF.md` → `INDEX.md` → `PROJECT_STATE.md` (NORMA-003).
2. **Durante:** registrar descoberta relevante em `05_HISTORICO/` (evento, problema,
   solução ou tentativa) — não deixar só na conversa.
3. **Depois (a cada etapa):**
   - `PROJECT_STATE.md` atualizado (módulos, testado, pendências, próxima atividade);
   - `CHANGELOG.md` com uma entrada (data, arquivos, resumo, motivo, tarefa);
   - `07_ESTADO/tarefas.md` com o `TASK-nnn` e a classificação final;
   - `11_CONTEXTO_DE_SESSAO/encerramentos/REL-nnn-<data>.md`;
   - `python3 MEMORIA-PROJETO/validar_memoria.py` → 0 erros;
   - `10_METADADOS/manifest.json` regerado.
4. **A cada push (NORMA-004):** antes de publicar, atualizar a memória com o que o
   push entrega; depois do push, registrar o commit/branch no `CHANGELOG.md` e em
   `PROJECT_STATE.md` ("última verificação").

## Regra de honestidade

Se a memória contradizer o código, **não** "ajuste o texto para combinar": registre o
conflito em `12_CONFLITOS/` e siga §7.2 do SMPP (para estado de implementação vale o
código).

## Quando o push não é possível

Registrar em `PROJECT_STATE.md` (pendência) e no `REL` da sessão o hash do commit
local. A memória **não** pode afirmar que algo foi publicado se só existe localmente.
