# INDEX — onde está cada coisa

## Documentos centrais

| Arquivo | Para que serve |
|---|---|
| `AI_HANDOFF.md` | primeira leitura de uma IA |
| `PROJECT_STATE.md` | estado atual (módulos, bugs, pendências, próxima atividade) |
| `CHANGELOG.md` | o que mudou na memória, quando e por quê |
| `README.md` | o que é esta memória e como usá-la |
| `validar_memoria.py` | validador (IDs duplicados, links, estados) |
| `CONFORMIDADE-SMPP.md` | passo a passo do SMPP × onde foi cumprido |
| `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` | normas de processo dadas pelo responsável (NORMA-001…011) |

## Categorias

| Diretório | Conteúdo | IDs |
|---|---|---|
| `00_METODOLOGIA/` | o SMPP que rege a memória + desvios declarados | — |
| `01_IDENTIDADE/` | objetivo, escopo, público-alvo, glossário | — |
| `02_REQUISITOS/funcionais/` | um registro por requisito | `REQ-001`…`REQ-026` |
| `02_REQUISITOS/nao-funcionais/` | qualidade, latência, segurança (sem REQ numerado) | `RNF-0001`…`RNF-0004` |
| `02_REQUISITOS/restricoes/` | plataforma, licença, ambiente | `RES-0001`…`RES-0003` |
| `03_ARQUITETURA/` | visão geral, componentes, dados/integrações, diagramas | — |
| `04_DECISOES/ADR/` | decisões arquiteturais (espelho dos `docs/adr/`) | `ADR-0001`…`ADR-0010` |
| `05_HISTORICO/eventos/` | acontecimentos relevantes | `EVT-0001`… |
| `05_HISTORICO/problemas/` | defeitos encontrados | `BUG-0001`… |
| `05_HISTORICO/solucoes/` | soluções reutilizáveis | `SOL-0001`… |
| `05_HISTORICO/tentativas/` | tentativas malsucedidas (causa confirmada × hipótese) | `TENT-0001`… |
| `06_PROCEDIMENTOS/` | desenvolvimento, instalação, compilação, testes, publicação, memória, rotina de testes e processo de equipe | `PROC-0001`…`PROC-0008` |
| `07_ESTADO/` | módulos, tarefas, bugs, pendências | `TASK-*`, `BUG-*` |
| `08_TRANSMISSAO/` | onboarding de IA, usuário, desenvolvedor e visão gerencial | — |
| `09_EVIDENCIAS/` | testes executados, logs, validações, capturas | `TEST-0001`… |
| `10_METADADOS/` | `manifest.json`, `schema.json`, `fontes.json` | — |
| `11_CONTEXTO_DE_SESSAO/` | tarefa atual e relatórios de encerramento | `REL-0001`… |
| `12_CONFLITOS/` | divergências entre fontes, preservadas | `CONFLITO-0001`…`CONFLITO-0005` |
| `13_EQUIPE/` | equipe, etapas e gates (a partir do anexo `equipecurso_musica.md`) | — |

## Fontes externas (fora da memória)

| Caminho | Natureza |
|---|---|
| `docs/REQUIREMENTS.md` | fonte dos requisitos (26) + status de implementação |
| `docs/MUSIC.md` | verdade musical (etapas, módulos, patterns) |
| `docs/adr/0001…0010` | ADRs canônicos |
| `docs/DATA.md`, `docs/DATA-MODEL.md` | modelo de dados e medição |
| `docs/QA.md` | defeitos (QA-001…QA-005) e estratégia de teste |
| `docs/LICKS.md`, `docs/licks/` | catálogo de licks e relatórios |
| `AGENTS.md` | memória histórica do time de agentes (append-only) |
| `Source/**` | implementação (verdade sobre o estado) |
| `tests/**` | suíte unitária e teste de uso |
| `teste/teste.md` | rotina completa de testes (branch `feat/rotina-de-testes`, base `test`) |
| `equipecurso_musica.md` | anexo do responsável: equipe, etapas, gates, DoD (fonte do `13_EQUIPE/`) |
| `.agents/EQUIPE.md` | elenco oficial aplicado ao repositório (branch `feat/equipe`) |
| `.agents/agents/*.md` | 20 papéis do time (fonte do `PROC-0008`) |
