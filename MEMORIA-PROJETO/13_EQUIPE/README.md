# Equipe do projeto (a partir do anexo `equipecurso_musica.md`)

- **Fonte:** `equipecurso_musica.md` (anexo do responsável, 2026-12-26, 1.245 linhas) —
  versionado na raiz do repositório.
- **Aplicação no repositório:** `.agents/EQUIPE.md` (elenco, etapas, gates, artefatos,
  regras operacionais e Definição de Pronto) + 7 agentes novos em `.agents/agents/`.
- **Branch:** `feat/equipe` (commit `3fbe20d`), base `test`.
- **Status:** criada; **publicação pendente** (sem credencial).

## O que foi adotado do anexo

| Bloco do anexo | Adotado |
|---|---|
| §3 Estrutura da equipe (17 papéis) | sim — cada papel tem arquivo de agente |
| §4 Artefatos obrigatórios (16) | sim — mapeados para `docs/`, `MEMORIA-PROJETO/` e `teste/teste.md` |
| §5 Fluxo em 14 etapas (ETAPA 0–13) | sim — mapeado ao pipeline do `AGENTS.md` §4.1 e ao `PROC-0008` |
| §6 Fluxos de retorno (6 tipos de problema) | sim — via painel de revisão e `12_CONFLITOS/` |
| §7 Classificação de problemas | sim — `BUG-nnn` na memória + `E-nnn` em `teste/teste.md` |
| §8 Controle de mudança de escopo | sim — aprovação do responsável antes de implementar |
| §9 Gates G0–G12 | sim — tabela no `.agents/EQUIPE.md`, e espelhados no `PROC-0008` |
| §11 Regras operacionais (15) | sim — copiadas e ajustadas ao domínio |
| §12 Definição de Pronto | sim — somada ao DoD do `AGENTS.md` §6 |

## Adaptação declarada (divergência de produto)

O anexo descreve um **software de masterização automática multiplataforma**
(JUCE/VST3): EQ, compressão, saturação, limiter, perfis de streaming (LUFS/true peak).
**Este repositório é o CursoMusica** (app de estudo de guitarra). A **estrutura** de
equipe e de processo foi adotada; o **conteúdo** foi traduzido:

| Anexo (masterização) | CursoMusica |
|---|---|
| Engenheiro DSP (EQ, compressor, limiter) | metrônomo, `TonePlayer`, `BackingTrack`, `PluginChain`, filtros de análise |
| Decisão automática de parâmetros | `ExerciseEvaluator` + `ProgressionRule` (veredito e gate de 90%) |
| Perfis de entrega (plataformas de streaming) | alvos de entrega do app: Windows/ASIO/WASAPI, schema do banco, versões do instalador |
| SME de masterização | SME de qualidade sonora do curso (`audio-quality-sme`) |
| Validador musical da master | validador musical do áudio do curso (`musical-validator`) |
| Relatório de decisões da master | orientação do exercício + placar + último aproveitamento |

Isto é um **conflito de fonte registrado**, não uma correção silenciosa: ver
`12_CONFLITOS/CONFLITO-0005-anexo-descreve-outro-produto.md`.

## Os 17 papéis

| # | Papel | Arquivo | Situação |
|---|---|---|---|
| 3.1 | Músico / Produtor | `musician.md` | existente |
| 3.2 | Product Manager | `pm.md` | existente |
| 3.3 | Product Owner | `po.md` | existente |
| 3.4 | Project Manager | `engineering-manager.md` | existente |
| 3.5 | Arquiteto | `architect.md` | existente |
| 3.6 | Engenheiro de Áudio Digital | `audio-analyst.md` | **novo** |
| 3.7 | Especialista (SME) sonoro | `audio-quality-sme.md` | **novo** (adaptado) |
| 3.8 | Engenheiro DSP | `dsp-engineer.md` | **novo** |
| 3.9 | Análise e Decisão Automática | `auto-decision-engineer.md` | **novo** |
| 3.10 | Perfis de Entrega e Conformidade | `profiles-specialist.md` | **novo** (adaptado) |
| 3.11 | UX/UI | `ux-ui-designer.md` | existente |
| 3.12 | Desenvolvedor JUCE | `developer.md` | existente |
| 3.13 | Integração de Hosts | `host-integration.md` | **novo** |
| 3.14 | QA | `qa.md` | existente |
| 3.15 | Validador de Qualidade Musical | `musical-validator.md` | **novo** |
| 3.16 | DevOps | `devops.md` | existente |
| 3.17 | Data Engineer | `data-engineer.md` | existente |

Papéis do projeto fora do anexo e mantidos: `tech-lead`, `scrum-master`,
`business-analyst`, `ux-researcher`, `security-engineer`, `set`, `module-author`,
`module-reviewer`, `release-reviewer`.

## Como a equipe entra na rotina

- `.agents/EQUIPE.md` é o **elenco oficial**; `06_PROCEDIMENTOS/PROC-0008` é a
  **rotina** que diz qual papel é vestido em cada fase.
- Gate sem aprovador disponível fica **aberto** — nunca "aprovado por omissão".
- Tarefa que toca som, medição, veredito, alvo de entrega ou host **obriga** acionar,
  respectivamente: `audio-quality-sme`/`musical-validator`, `audio-analyst`,
  `auto-decision-engineer`, `profiles-specialist`, `host-integration`.
