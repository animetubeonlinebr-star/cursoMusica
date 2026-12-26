# EQUIPE — elenco, etapas e gates

- **Origem:** anexo `equipecurso_musica.md` (entregue pelo responsável em 2026-12-26, 1.245 linhas).
- **Adotado do anexo:** a estrutura de papéis, as etapas com gate, os artefatos
  obrigatórios, as regras operacionais e a Definição de Pronto.
- **Adaptado:** o anexo descreve um **software de masterização automática** (JUCE/VST3).
  O produto deste repositório é o **CursoMusica** (app de estudo de guitarra). Cada
  papel foi traduzido para o domínio do curso; o que não tem equivalente foi mapeado
  em outro papel em vez de virar cargo vazio (ver §3).

## 1. Elenco (17 papéis do anexo → como existem aqui)

| # | Papel no anexo | Arquivo do agente | Situação |
|---|---|---|---|
| 3.1 | Músico / Produtor Musical (cliente) | `.agents/agents/musician.md` | já existia |
| 3.2 | Product Manager | `.agents/agents/pm.md` | já existia |
| 3.3 | Product Owner | `.agents/agents/po.md` | já existia |
| 3.4 | Project Manager | `.agents/agents/engineering-manager.md` | já existia (nome do projeto) |
| 3.5 | Arquiteto de Software | `.agents/agents/architect.md` | já existia |
| 3.6 | Engenheiro de Áudio Digital | `.agents/agents/audio-analyst.md` | **novo** |
| 3.7 | Especialista em Masterização (SME) | `.agents/agents/audio-quality-sme.md` | **novo** (adaptado: qualidade sonora do curso) |
| 3.8 | Engenheiro DSP | `.agents/agents/dsp-engineer.md` | **novo** |
| 3.9 | Engenheiro de Análise e Decisão Automática | `.agents/agents/auto-decision-engineer.md` | **novo** |
| 3.10 | Especialista em Perfis de Entrega e Conformidade | `.agents/agents/profiles-specialist.md` | **novo** (adaptado: alvos de entrega do app) |
| 3.11 | UX/UI Designer | `.agents/agents/ux-ui-designer.md` | já existia |
| 3.12 | Desenvolvedor / Integração JUCE | `.agents/agents/developer.md` | já existia |
| 3.13 | Integração de Hosts e Compatibilidade | `.agents/agents/host-integration.md` | **novo** |
| 3.14 | QA Engineer | `.agents/agents/qa.md` | já existia (dono de `teste/teste.md`) |
| 3.15 | Validador de Qualidade Musical | `.agents/agents/musical-validator.md` | **novo** |
| 3.16 | DevOps / Build e Distribuição | `.agents/agents/devops.md` | já existia |
| 3.17 | Data Engineer | `.agents/agents/data-engineer.md` | já existia |

Papéis anteriores que continuam válidos e não vêm do anexo: `tech-lead.md`,
`scrum-master.md`, `business-analyst.md`, `ux-researcher.md`, `security-engineer.md`,
`set.md`, `module-author.md`, `module-reviewer.md`, `release-reviewer.md`.

## 2. Etapas (ETAPA 0–13) aplicadas a este projeto

| Etapa | O que entrega | Papéis | Gate |
|---|---|---|---|
| 0 Registro da necessidade | pedido do responsável registrado (`docs/inbox/`, memória) | Músico + BA | G0 |
| 1 Descoberta e avaliação | necessidade entendida, valor | PM + UX Researcher | G1 |
| 2 Requisitos e critérios | `REQ-nnn` + critério verificável | PO + Músico + QA | G2 |
| 3 Viabilidade e arquitetura | parecer + `ADR-nnn` | Tech Lead + Arquiteto | G3 |
| 4 Especificações especializadas | análise musical, medição, decisão, conteúdo | Áudio + DSP + Decisão + Músico | G4 |
| 5 UX/UI | fluxo dos três painéis, overlays, estados | UX/UI + Músico | G5 |
| 6 Provas técnicas | protótipo do caminho crítico (ex.: YIN, grade) | DSP + Arquiteto + QA | G6 |
| 7 Desenvolvimento por módulos | código + teste unitário por módulo | Developer + módulos | G7 |
| 8 Integração | módulos juntos (curso + áudio + dados) | Arquiteto + QA | G8 |
| 9 QA técnico e funcional | `teste/teste.md` executado, `TEST-nnn` | QA + SET | G9 |
| 10 Validação musical | escuta crítica dos exemplos e do áudio | Músico + SME | G10 |
| 11 Release candidate | instalação e regressão em ambiente limpo | QA + DevOps | G11 |
| 12 Publicação | instalador + hashes + notas | PM + PO + DevOps | G12 |
| 13 Monitoramento e evolução | feedback, melhorias, novos módulos | PM + PO | — |

No projeto, as Etapas 0–8 já são executadas pelo pipeline do `AGENTS.md` §4.1
(autor de módulo → painel de 11 revisores → merge em `test`) e pelas Fases do
`PROC-0008`; as Etapas 9–12 correspondem ao ciclo de `teste/teste.md` §9 e ao
`release-reviewer`.

## 3. Adaptações declaradas (o que mudou em relação ao anexo)

| Item do anexo | No CursoMusica |
|---|---|
| Masterização automática de faixas | Ensino de guitarra com medição da execução |
| EQ, compressão, saturação, limiter | Metrônomo, `TonePlayer`/`BackingTrack`, `PluginChain`, YIN |
| Decisão automática de parâmetros DSP | `ExerciseEvaluator` + `ProgressionRule` (veredito e gate) |
| Perfis de destino de streaming (LUFS, true peak) | Alvos de entrega do app: Windows/ASIO/WASAPI, schema do banco, versões de instalador |
| Relatório de decisões da masterização | Orientação do exercício + placar + "Último aproveitamento" |
| Músico reprova qualidade sonora da master | Músico reprova exemplo/áudio/partitura musicalmente errada |
| G10 validação auditiva da master | G10 validação auditiva do **áudio do curso** (exemplos, backing, partitura↔áudio) |

## 4. Artefatos obrigatórios (anexo §4 → onde ficam aqui)

| Artefato | Dono | Onde |
|---|---|---|
| Visão do produto / roadmap | PM | `docs/ROADMAP.md` |
| Backlog e histórias | PO | `docs/BACKLOG.md`, `docs/stories/**` |
| Critérios de aceite | PO + QA | `docs/REQUIREMENTS.md`, `docs/stories/**` |
| Arquitetura | Arquiteto | `docs/` + `MEMORIA-PROJETO/03_ARQUITETURA/` |
| ADRs | Arquiteto | `docs/adr/**` (+ espelho na memória) |
| Especificação de medição/análise | Áudio | `MEMORIA-PROJETO/03_ARQUITETURA/` + código |
| Regras de decisão (avaliação/gate) | Decisão | `Source/Course/ExerciseEvaluator.*`, `ProgressionRule.h` |
| Catálogo de perfis/alvos | Perfis | `MEMORIA-PROJETO/02_REQUISITOS/restricoes/` |
| Protótipos de UI | UX/UI | `Source/UI/Design/`, `design-references/` |
| Plano e casos de teste | QA | **`teste/teste.md`** (branch `main`) |
| Relatórios de teste | QA/SET | `MEMORIA-PROJETO/09_EVIDENCIAS/` |
| Validação musical | Músico/SME | `docs/MUSIC.md`, `docs/licks/` |
| Notas de versão e pacotes | DevOps | `docs/RELEASE.md`, `instalador/` |

## 5. Regras operacionais (anexo §11, aplicadas)

1. Nada começa sem requisito e critério de aceite.
2. Decisão arquitetural relevante não fica só na conversa → ADR.
3. DSP/análise não é aprovado por compilar.
4. Resultado não é aprovado só por atingir número (vale para o gate: 90% com execução
   musicalmente errada continua reprovado pelo músico).
5. Nenhuma automação sobrescreve escolha do aluno/usuário em silêncio.
6. Toda decisão automática é explicável na tela (por que passou/reprovou).
7. Toda informação de perfil/alvo tem fonte e versão.
8. Todo defeito tem evidência e responsável.
9. Toda correção é seguida de reteste e regressão.
10. QA não aprova requisito ambíguo por conta própria — devolve ao PO.
11. O músico pode reprovar entrega musicalmente inadequada.
12. PM = prioridade; PO = comportamento; Arquiteto = estrutura técnica.
13. Project Manager (aqui, Engineering Manager) controla execução, não substitui aprovação.
14. Mudança de escopo é avaliada antes de entrar no desenvolvimento.
15. Release só sai depois dos gates.

## 6. Definição de Pronto (anexo §12, aplicada)

Uma funcionalidade só está pronta com: requisito e critério documentados; arquitetura
respeitada; código revisado; testes unitários e de integração pertinentes passando;
comportamento verificado (na UI: estados de módulo/tópico/exercício); medições
correspondendo ao que foi tocado; QA aprovado; validação musical quando afeta som;
documentação e memória atualizadas; nenhum defeito bloqueador aberto.

Uma **versão** só está publicável com o release candidate instalado e testado nos
ambientes definidos, integridade dos pacotes verificada (SHA-256) e notas de versão
completas.

## 7. Como usar

- Ao iniciar uma tarefa, diga qual papel você está exercendo (ex.: "*(QA)*: …").
- Papéis novos (áudio, DSP, decisão, perfis, host, validação musical, SME) devem ser
  acionados sempre que a tarefa tocar medição, processamento, veredito, alvo de
  entrega, compatibilidade de host ou qualidade sonora.
- O gate que não tem aprovador disponível fica **aberto**, não "aprovado por omissão".
