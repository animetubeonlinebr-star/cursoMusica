# AI_HANDOFF — primeira leitura de qualquer IA

> Repositório `animetubeonlinebr-star/cursoMusica`, branch `memoria`. Esta pasta (`MEMORIA-PROJETO/`) é a memória externa do projeto.

## Normas do responsável (a partir de 2026-12-26)

1. **A memória mora na branch `memoria`** e essa branch é **exclusiva** para memória
   (`MEMORIA-PROJETO/**`, `memoria.md` e a linha do `AGENTS.md` §7).
2. **A cada etapa**, atualizar a memória segundo `00_METODOLOGIA/memoria.md`.
3. **A cada push**, atualizar a memória com o que o push entrega.
4. **Onboarding de agente/usuário** sai desta branch (`AI_HANDOFF` + `08_TRANSMISSAO/`).
5. **Toda etapa** verifica se os testes precisam de atualização.
6. **`teste/teste.md`** é a rotina completa de testes: atualizar **a cada erro** (§6) e
   **a cada resultado não esperado** (§7, que vira caso de teste).
7. **Antes de um ciclo de testes**, conferir em `teste/teste.md` §3 o que é possível no
   ambiente e atualizar o arquivo.

Detalhe em `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` (NORMA-001…011) e
`06_PROCEDIMENTOS/PROC-0006` (memória), `PROC-0007` (testes) e `PROC-0008` (equipe).

## Regras de trabalho (resumo do §13 do SMPP)

1. Leia `INDEX.md` e `PROJECT_STATE.md` antes de agir.
2. Consulte `02_REQUISITOS/` e `04_DECISOES/ADR/` do que for tocar.
3. **Verifique o projeto real** (código, testes, artefatos) — a memória não é a realidade.
4. Diferencie **fato**, **requisito**, **decisão**, **proposta**, **hipótese**, **pendência**, **evidência** e **histórico** (§2.3).
5. Nunca declare teste aprovado sem evidência de execução (§7.3).
6. Não invente: use `INFORMAÇÃO NÃO ENCONTRADA`, `NÃO VERIFICADO` ou `AGUARDANDO CONFIRMAÇÃO`.
7. Mudança de requisito/escopo/arquitetura: pare, apresente alternativas e peça aprovação ao responsável.
8. Ao encerrar, atualize `PROJECT_STATE.md`, `CHANGELOG.md` e produza o relatório em `11_CONTEXTO_DE_SESSAO/encerramentos/`.

## O produto em uma frase

App desktop Windows (C++17 + JUCE 8.0.4) que ensina guitarra: explica o tópico, demonstra com áudio, gera desafios, mede a execução e libera o próximo módulo só com **≥90% de acerto**; afinador transversal; cadeia de VST3; progresso em PostgreSQL.

## Estado em uma olhada (detalhe em `PROJECT_STATE.md`)

- **13 de 20 módulos** implementados (`makeModule1`…`makeModule13`); **432 exercícios** (`EX-<módulo>.<tópico>.<n>`).
- **26 requisitos** (REQ-001…REQ-026) e **10 ADRs** (ADR-0001…ADR-0010).
- Login por usuário+senha (REQ-025) e dados centralizados no PostgreSQL (REQ-026).
- Instalador Windows em `instalador/` (2026-12-08; 17.635.385 bytes; sha256 `d43a3eb4…`), gerado **só** pelo CI (`release.yml`, `windows-2022`).
- Suíte de testes: **declarada** em `AGENTS.md` (~12.097 checagens); **não executou** nesta sessão (`libpq.so.5` ausente) → `BLOQUEADO` (`09_EVIDENCIAS/testes/TEST-0001.md`).

## Armadilhas conhecidas (não repita)

- `docs/STATUS.md` está **parado em 2026-11-07** e não descreve o projeto de hoje (CONFLITO-0001).
- O `mp3/Glasgow Kiss.mp3` do repositório é **outra versão** (7:48) do `.gp3` (5:23): não alinhe os dois (TENT-0002).
- `.gitattributes` marca PDFs em **Git LFS**; sem `git-lfs` o push falha e os PDFs aparecem como modificados (falso positivo).
- `.github/workflows/ci.yml` só dispara em **PR** e push em `main`; push em `test` roda `release.yml`.
- O binário de teste ligado ao PostgreSQL não abre sem `libpq.so.5`.

## Próxima atividade recomendada

1. **Credencial do repositório** para publicar as branches `memoria` e
   `feat/rotina-de-testes` (`GITHUB_TOKEN` vazio nesta sessão).
2. **Enviar o `equipe.md`** (pedido na norma NORMA-011 e não encontrado no repositório)
   para reconciliar `PROC-0008`.
3. Rodar o ciclo mínimo de `teste/teste.md` §9 num ambiente com `libpq`/PostgreSQL.
4. Fechar os licks de artista pendentes (5 músicas sem arquivo).
