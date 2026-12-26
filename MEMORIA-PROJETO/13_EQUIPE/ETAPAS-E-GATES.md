# Etapas e gates (anexo §5 e §9) aplicados ao CursoMusica

Fonte: `equipecurso_musica.md` §5 e §9. Aplicação no `.agents/EQUIPE.md` §2 e §5.

## As 14 etapas

| Etapa | Atividade | Entrega | Aprovador do gate |
|---|---|---|---|
| 0 | registro da necessidade | pedido documentado | Músico + PM (G0) |
| 1 | descoberta e avaliação estratégica | necessidade e valor | PM (G1) |
| 2 | requisitos e critérios de aceite | `REQ-nnn` + critério | PO + Músico + QA (G2) |
| 3 | viabilidade, arquitetura e planejamento | parecer + `ADR-nnn` | Arquiteto + especialistas (G3) |
| 4 | especificações especializadas | medição, decisão, perfis, conteúdo | Especialistas + PO (G4) |
| 5 | UX/UI e validação de fluxo | protótipo do fluxo | Músico + PO (G5) |
| 6 | provas de conceito | caminho crítico demonstrado | Arquiteto + QA (G6) |
| 7 | desenvolvimento por módulos | código + teste unitário | responsáveis técnicos (G7) |
| 8 | integração | módulos funcionando juntos | Arquiteto + QA (G8) |
| 9 | QA técnico e funcional | `teste/teste.md` executado | QA (G9) |
| 10 | validação musical | escuta crítica aprovada | Músico + SME (G10) |
| 11 | release candidate | instalação e regressão | QA + DevOps (G11) |
| 12 | publicação | pacotes + hashes + notas | PM + PO + DevOps (G12) |
| 13 | monitoramento e evolução | melhorias e novos módulos | — |

## Correspondência com o processo já existente

| Etapa do anexo | No projeto |
|---|---|
| 0–2 | `docs/inbox/` → `docs/REQUIREMENTS.md` → `docs/BACKLOG.md` |
| 3 | `docs/adr/**` + veredito do `tech-lead` |
| 4 | `docs/MUSIC.md` (conteúdo) + `MEMORIA-PROJETO/03_ARQUITETURA/` (medição/decisão) |
| 5–6 | `Source/UI/Design/` + protótipos; testes de fumaça |
| 7 | `AGENTS.md` §4.1 (autor de módulo) + PR |
| 8 | painel de 11 revisores (`module-reviewer`) |
| 9 | `teste/teste.md` §9 (ciclo mínimo) + `09_EVIDENCIAS/` |
| 10 | `docs/MUSIC.md` + `musical-validator` + `audio-quality-sme` |
| 11–12 | `release-reviewer` + `release.yml` (instalador) |
| 13 | backlog e roadmap |

## Regra de retorno (anexo §6)

Qualquer gate reprovado **devolve à etapa responsável pela causa** e as validações
seguintes são repetidas — no caso dos módulos, o painel **reinicia do começo**
(`AGENTS.md` §4.1).
