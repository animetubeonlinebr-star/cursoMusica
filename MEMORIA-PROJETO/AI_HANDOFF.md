# AI_HANDOFF — primeira leitura de qualquer IA

> Repositório `animetubeonlinebr-star/cursoMusica`, branch `memoria`. Esta pasta (`MEMORIA-PROJETO/`) é a memória externa do projeto.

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

1. Credencial do repositório para publicar a branch (`GITHUB_TOKEN` vazio nesta sessão).
2. Fechar os licks de artista pendentes (5 músicas do Kotzen/Winery Dogs sem arquivo).
3. Atualizar `docs/STATUS.md` ou marcá-lo como histórico (CONFLITO-0001).
