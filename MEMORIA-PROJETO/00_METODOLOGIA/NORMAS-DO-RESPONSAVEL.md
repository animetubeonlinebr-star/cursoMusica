# Normas do responsável (processo)

- **Origem:** mensagem do responsável do projeto em 2026-12-26 (requisitos gerais de processo)
- **Natureza:** norma de processo — **não** é requisito de produto (`REQ-*`), nem
  decisão de arquitetura (`ADR-*`). Vale para toda IA que trabalhar no projeto.
- **Status:** VIGENTE

| ID | Norma (texto do responsável) | Como foi implementada |
|---|---|---|
| NORMA-001 | "A cada etapa, atualize a memória conforme o arquivo `memoria.md` na branch `memoria`." | `06_PROCEDIMENTOS/PROC-0006`; este item + `CHANGELOG.md` a cada etapa |
| NORMA-002 | "Utilize a branch `memoria` exclusivamente para controle de memória." | `PROC-0006` §"O que pode entrar na branch `memoria`": só `MEMORIA-PROJETO/**`, `memoria.md` e a linha de registro do `AGENTS.md` |
| NORMA-003 | "Ao iniciar algum novo agente ou orientar um novo usuário, busque os dados do projeto na branch `memoria`." | `AI_HANDOFF.md` e `08_TRANSMISSAO/` passam a ser a fonte de onboarding; `PROC-0006` §"Onboarding" |
| NORMA-004 | "A cada novo push atualize a memória, considerando as atualizações efetuadas." | `PROC-0006` §"Ciclo de push": etapa 9 do ciclo mínimo de `teste/teste.md` |
| NORMA-005 | "A cada etapa, verifique se devem ser atualizados os testes." | `PROC-0004` (testes) + `teste/teste.md` §9 (ciclo mínimo) |
| NORMA-006 | "Crie um arquivo md, `teste/teste.md`, com a rotina completa de teste no `main`." | `teste/teste.md` criado na branch `feat/rotina-de-testes` (base `test`); chega a `main` pelo PR de release — **push ainda pendente** |
| NORMA-007 | "A cada erro, atualize o arquivo. Podem ser erros verificados nos testes." | `teste/teste.md` §6 (registro de erros E-nnn) |
| NORMA-008 | "A cada resultado não esperado, atualize os testes." | `teste/teste.md` §7 (resultado não esperado → vira caso de teste TC-nnn) |
| NORMA-009 | "Ao entender o projeto, já estruture uma rotina de testes." | `06_PROCEDIMENTOS/PROC-0007` (processo de equipe) + `teste/teste.md` |
| NORMA-010 | "Antes de iniciar um ciclo de testes, verifique testes possíveis e atualize o arquivo de teste." | `teste/teste.md` §3 (pré-ciclo por ambiente) |
| NORMA-011 | "Leia o arquivo `equipe.md` e estruture internamente uma rotina de processos simulando uma equipe de desenvolvimento completa." | `06_PROCEDIMENTOS/PROC-0008` — **`equipe.md` NÃO ENCONTRADO** (ver pendência P-12); rotina montada a partir do elenco real em `.agents/agents/` e do pipeline do `AGENTS.md` §4.1 |

## Consequências práticas

1. A branch `memoria` deixa de ser só documentação histórica: ela é **a fonte de
   onboarding** e precisa estar sempre coerente com a branch `test`.
2. `teste/teste.md` passa a ser **documento vivo**: erro novo e resultado inesperado
   alteram o arquivo, não só a conversa.
3. Toda etapa termina com dois artefatos: (a) o código/teste na branch de trabalho e
   (b) a memória atualizada na branch `memoria`.

## O que continua fora desta norma

- Nada aqui autoriza push direto em `main` (§11 do `AGENTS.md`).
- Nada aqui autoriza gravar segredo na memória (§10 do SMPP).
