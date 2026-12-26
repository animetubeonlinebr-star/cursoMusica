# Conformidade com o SMPP

Cada ordem do `00_METODOLOGIA/memoria.md` e onde ela foi cumprida. Data: 2026-12-26.

## Fases e passos

### Fase 1 — Criar a memória inicial

| Passo | Onde foi cumprido |
|---|---|
| 1.1 Identificar o projeto | 01_IDENTIDADE/objetivo.md, escopo.md, publico-alvo.md |
| 1.2 Inventariar as fontes | 10_METADADOS/fontes.json (14 fontes com caminho, tipo e finalidade) |
| 1.3 Avaliar as fontes | 10_METADADOS/fontes.json (campo `classificacao`); CONFLITO-0001/0002/0003/0004 |
| 1.4 Criar a identidade | 01_IDENTIDADE/ (objetivo, escopo, público, glossário com 24 termos) |
| 1.5 Consolidar os requisitos | 02_REQUISITOS/funcionais/REQ-001…REQ-026 (id, descrição, origem, prioridade, critério, dependências, estado) |
| 1.6 Registrar a arquitetura | 03_ARQUITETURA/ (visão geral, componentes, dados/integrações, diagramas) e separação desejado × atual |
| 1.7 Registrar decisões existentes | 04_DECISOES/ADR/ADR-0001…ADR-0010 + INDICE.md; ADR-0002 marcado PROPOSTA |
| 1.8 Criar o estado inicial | PROJECT_STATE.md (módulos, implementado, testado, bugs, pendências, próxima atividade, última verificação) |
| 1.9 Criar índice e handoff | INDEX.md e AI_HANDOFF.md |
| 1.10 Validar a memória inicial | 09_EVIDENCIAS/validacoes/validacao-inicial.md + validar_memoria.py (0 avisos / 0 erros) |

### Fase 2 — Inicializar sessão de IA

| Passo | Onde foi cumprido |
|---|---|
| 2.1 Localizar a memória | AI_HANDOFF.md (identifica projeto, branch e base) |
| 2.2 Ler instruções obrigatórias | AI_HANDOFF.md define a ordem de leitura (handoff → index → estado → procedimentos) |
| 2.3 Identificar a tarefa | 11_CONTEXTO_DE_SESSAO/tarefa-atual.md |
| 2.4 Recuperar contexto relevante | 11_CONTEXTO_DE_SESSAO/tarefa-atual.md (campo 'contexto mínimo consultado') |
| 2.5 Conferir a realidade do projeto | PROJECT_STATE.md 'Última verificação do estado real'; divergências em 12_CONFLITOS/ |
| 2.6 Diagnóstico de entrada | 11_CONTEXTO_DE_SESSAO/encerramentos/REL-0001-2026-12-26.md (Solicitação/Resultado) |
| 2.7 Contexto operacional | 11_CONTEXTO_DE_SESSAO/tarefa-atual.md |

### Fase 3 — Executar a tarefa

| Passo | Onde foi cumprido |
|---|---|
| 3.1 Planejar antes de alterar | TASK-0001 em 07_ESTADO/tarefas.md (arquivos, restrições, critérios) |
| 3.2 Respeitar o estado das informações | ADR-0002 como PROPOSTA; requisitos com estado de código × matriz (CONFLITO-0002); testes com estado BLOQUEADO |
| 3.3 Registrar descobertas relevantes | 05_HISTORICO/eventos/EVT-0001…EVT-0008 |
| 3.4 Tratar novas decisões | nenhuma decisão nova tomada; divergências levadas a 12_CONFLITOS/ para decisão do responsável |
| 3.5 Registrar tentativas malsucedidas | 05_HISTORICO/tentativas/TENT-0001 (apostilas) e TENT-0002 (Glasgow Kiss), com causa confirmada × hipótese |

### Fase 4 — Validar o resultado

| Passo | Onde foi cumprido |
|---|---|
| 4.1 Critérios de aceitação | 07_ESTADO/tarefas.md (TASK-0001) e REL-0001 |
| 4.2 Executar os testes | 09_EVIDENCIAS/testes/TEST-0001.md — **BLOQUEADO** (`libpq.so.5` ausente), com log em 09_EVIDENCIAS/logs/ |
| 4.3 Verificar regressões | não aplicável: nenhum arquivo de código foi alterado (`git diff --stat` só em MEMORIA-PROJETO/, memoria.md e AGENTS.md) |
| 4.4 Revisão independente | NÃO REALIZADA — não houve segunda IA/pessoa nesta sessão; declarado como pendência |
| 4.5 Classificar o resultado | REL-0001: IMPLEMENTADA_AGUARDANDO_PUBLICACAO |

### Fase 5 — Consolidar a memória

| Passo | Onde foi cumprido |
|---|---|
| 5.1 Relatório de encerramento | 11_CONTEXTO_DE_SESSAO/encerramentos/REL-0001-2026-12-26.md (modelo do §5.1 completo) |
| 5.2 Extrair conhecimento duradouro | eventos, problemas, soluções e tentativas promovidos; conversa descartada |
| 5.3 Atualizar a memória correta | cada informação no diretório do quadro do §5.3 |
| 5.4 Atualizar relacionamentos | campos `relacionamentos` dos registros (REQ↔ADR↔RNF↔BUG) |
| 5.5 Atualizar o índice | INDEX.md cobre todos os diretórios e arquivos centrais |
| 5.6 Registrar a alteração | CHANGELOG.md (entrada de 2026-12-26) |
| 5.7 Validar a consistência | validar_memoria.py — 104 arquivos, 44 registros com metadados, 0 avisos, 0 erros |
| 5.8 Versionar | commit 53b74d7 na branch `memoria` |

### Fase 6 — Encerrar a sessão

| Passo | Onde foi cumprido |
|---|---|
| Confirmar o que foi e o que não foi feito | REL-0001 ('Resultado', 'Pendências', 'Classificação') |

### Fase 7 — Transferir para outra IA

| Passo | Onde foi cumprido |
|---|---|
| 7.1 Pacote de transferência | AI_HANDOFF + INDEX + PROJECT_STATE + requisitos + arquitetura + ADRs + procedimentos + pendências + evidências |
| 7.2 Orientar a nova IA | 08_TRANSMISSAO/onboarding-ia.md |
| 7.3 Não presumir continuidade | AI_HANDOFF 'Armadilhas conhecidas' + CONFLITOs declarados |

### Fase 8 — Conhecimento para novos usuários

| Passo | Onde foi cumprido |
|---|---|
| 8.1 Público | 08_TRANSMISSAO/ (4 perfis) |
| 8.2 Selecionar informação adequada | cada onboarding trata só do seu público |
| 8.3 Gerar documentação | onboarding-usuario / onboarding-desenvolvedor / visao-gerencial / onboarding-ia |
| 8.4 Validar documentação | nenhuma funcionalidade planejada descrita como existente (módulos 14–20 e playback aparecem como fora do escopo atual) |

## Critérios de aceitação do sistema de memória (§11)

| ID | Critério | Onde | Situação |
|---|---|---|---|
| MEM-001 | Uma nova IA identifica o projeto | AI_HANDOFF.md + README.md | PARCIAL — validado por leitura, não por outra IA |
| MEM-002 | A IA recupera requisitos vigentes | 02_REQUISITOS/funcionais/ | SIM |
| MEM-003 | Diferencia proposta de aprovação | ADR-0002 = PROPOSTA; ADR-0001/0003–0010 = ACEITA | SIM |
| MEM-004 | Recupera decisões anteriores | 04_DECISOES/ADR/ com justificativa no arquivo canônico | SIM |
| MEM-005 | Identifica contradições | 12_CONFLITOS/CONFLITO-0001…0004 | SIM |
| MEM-006 | Não declara teste não executado como aprovado | TEST-0001 = BLOQUEADO | SIM |
| MEM-007 | Preserva o histórico | EVT/BUG/SOL/TENT; ADR-0006 parcialmente substituído por ADR-0010 (ambos preservados) | SIM |
| MEM-008 | A memória pode ser exportada | 100% Markdown/JSON; ARQUIVO único de manifest com sha256 | SIM |
| MEM-009 | Novo usuário recebe orientação coerente | 08_TRANSMISSAO/ | SIM |
| MEM-010 | Estado documentado corresponde ao projeto | PROJECT_STATE.md verificado no código; divergências em CONFLITOS | PARCIAL — suíte não executada |
| MEM-011 | Alterações com rastreabilidade | CHANGELOG + git (commit 53b74d7) | SIM |
| MEM-012 | Memória pode ser restaurada | `git checkout memoria`; manifest com sha256 por arquivo | SIM |

## §12 Checklist operacional

| Bloco | Situação |
|---|---|
| Criação inicial | completo (12 itens) |
| Início de sessão | completo — ver `11_CONTEXTO_DE_SESSAO/tarefa-atual.md` |
| Execução | completo — ver `05_HISTORICO/` |
| Encerramento | completo, exceto 'versionar no remoto' (push bloqueado) |
| Transferência | preparada (`AI_HANDOFF.md` + `08_TRANSMISSAO/onboarding-ia.md`) |

