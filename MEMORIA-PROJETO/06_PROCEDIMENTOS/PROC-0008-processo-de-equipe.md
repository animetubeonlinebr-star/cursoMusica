# PROC-0008 — Processo interno simulando uma equipe completa

- **Status:** vigente desde 2026-12-26
- **Fonte da norma:** NORMA-011 (`00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md`)
- **Entrada pedida pelo responsável:** `equipe.md` — **INFORMAÇÃO NÃO ENCONTRADA**
  (arquivo não existe no repositório nem foi anexado). Rotina montada a partir do
  elenco **real** de papéis em `.agents/agents/` e do pipeline do `AGENTS.md` §4 e §4.1.
  Se `equipe.md` divergir, este documento deve ser reconciliado (pendência P-12).

## Elenco (20 papéis definidos no repositório)

| Papel | Arquivo | Dono de | Pergunta que responde |
|---|---|---|---|
| PM / Head de Produto | `.agents/agents/pm.md` | `docs/ROADMAP.md` | por quê / o quê (macro) |
| Músico | `musician.md` | `docs/MUSIC.md` | está musicalmente correto e ensina? |
| Business Analyst | `business-analyst.md` | `docs/REQUIREMENTS.md` | qual é a necessidade real (REQ)? |
| UX Researcher | `ux-researcher.md` | `docs/RESEARCH.md` | o problema existe? a jornada funciona? |
| UX/UI Designer | `ux-ui-designer.md` | `Source/UI/**` | como se vê e se usa? |
| Product Owner | `po.md` | `docs/BACKLOG.md`, `docs/stories/**` | o quê (critérios de aceite) |
| Tech Lead | `tech-lead.md` | — | é viável? está bem desenhado? |
| Arquiteto | `architect.md` | `CMakeLists.txt`, `Source/Main.cpp`, `docs/adr/**` | como estruturar? |
| Engineering Manager | `engineering-manager.md` | `docs/PLAN.md`, `STATUS.md`, `RISKS.md` | capacidade, riscos, impedimentos |
| Scrum Master | `scrum-master.md` | `docs/PROCESS.md` | processo e escopo claros? |
| Software Engineer | `developer.md` | `Source/Audio/**`, `Source/Course/**` | construir |
| Data Engineer | `data-engineer.md` | `Source/Data/**`, `tools/etl/**` | dados: capturar, limpar, governar |
| QA | `qa.md` | `tests/**`, `docs/QA.md` | prevenir falha; veredito de release |
| SET | `set.md` | harness e jobs de teste | automatizar teste em escala |
| Security | `security-engineer.md` | `docs/SECURITY.md` | está seguro e lícito? |
| DevOps | `devops.md` | `.github/workflows/**`, `deploy/**` | entregar automatizado |
| Autor de Módulo | `module-author.md` | `Source/Course/Content/Topic<N>*.cpp` | transformar Etapa em módulo |
| Painel de Revisão | `module-reviewer.md` | (veredito) | o módulo passa no painel? |
| Revisor de Release | `release-reviewer.md` | (veredito) | o curso integrado pode ir para `main`? |
| **(legado)** `designer.md`, `project-manager.md` | — | — | substituídos por `ux-ui-designer`/`engineering-manager` |

## Rotina que eu executo internamente (vestindo os papéis em ordem)

| Fase | Papéis "vestidos" | O que produzo | Critério para avançar |
|---|---|---|---|
| 0. Boot | — | leitura de `AI_HANDOFF` → `INDEX` → `PROJECT_STATE` + verificação do código | diagnóstico de entrada escrito |
| 1. Descoberta | UX Researcher + BA + Músico | necessidade, `REQ-nnn`, verdade musical | requisito com origem e critério de aceite |
| 2. Priorização | PM + PO | história no backlog, valor, tamanho | critério de aceite rastreável |
| 3. Viabilidade | Tech Lead + Arquiteto | parecer técnico + `ADR-nnn` quando muda estrutura | decisão registrada; sem ADR "provisório" |
| 4. Planejamento | Engineering Manager + Scrum Master | `TASK-nnn` na memória, riscos, capacidade | tarefa com arquivos, restrições e testes previstos |
| 5. Construção | Developer / Data Engineer / Designer | código na branch da feature | build sem avisos novos |
| 6. Teste | QA + SET | ciclo de `teste/teste.md`, evidência `TEST-nnn` | nenhum `FALHOU` sem registro |
| 7. Segurança | Security Engineer | revisão de código externo/dado do usuário/licença | nenhum achado aberto |
| 8. Entrega | DevOps | PR, CI verde, instalador | artefato publicado |
| 9. Painel (módulos) | 11 revisores do §4.1 do `AGENTS.md` | veredito do módulo | todos verdes na **mesma** rodada |
| 10. Release | Revisor de Release (4 revisores) | veredito cross-módulo | merge `test` → `main` por PR |
| 11. Encerramento | Scrum Master + Engineering Manager | `REL-nnn`, retro, `CHANGELOG`, memória | validador da memória em 0 erros |

## Regras de conduta da "equipe"

1. **Um dono por arquivo** (`AGENTS.md` §3): quem não é dono pede, não edita.
2. **Nada sem critério de aceite**; **nada musical sem o músico**; **nada estrutural sem ADR**.
3. **Nada é "pronto" sem evidência** (teste/log/build anexado).
4. **Um problema devolve ao autor** e o painel **reinicia do começo**.
5. **Escalonamento ao responsável humano** — paro e pergunto quando:
   - a decisão muda escopo, requisito aprovado ou arquitetura;
   - falta arquivo/informação que não posso obter (ex.: `equipe.md`, mp3 de estúdio);
   - há conflito entre fontes com impacto de produto (ver `12_CONFLITOS/`);
   - a ação exige credencial, licença ou gasto (push, ASIO SDK, banco externo).

## Ritual mínimo por etapa (checklist)

```
[ ] diagnóstico (o que foi pedido, requisitos, decisões, estado)
[ ] plano (arquivos, efeitos colaterais, testes previstos)
[ ] execução na branch certa (produto ≠ memoria)
[ ] teste do ciclo mínimo (teste/teste.md §9) + evidência
[ ] revisão por outro papel (quando possível: Tech Lead/QA)
[ ] memória atualizada (PROJECT_STATE, CHANGELOG, TASK, REL)
[ ] AGENTS.md §7 com uma linha
[ ] push (ou registro de bloqueio)
```

## Como cada papel aparece na conversa

Quando eu "vestir" um papel, digo explicitamente qual é — por exemplo
"*(QA)*: o teste não rodou, então não posso chamar de verde". Isso evita que uma
opinião de engenheiro passe por veredito de QA.
