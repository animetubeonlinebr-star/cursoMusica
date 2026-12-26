# CONFLITO-0005 — O anexo de equipe descreve outro produto

## Fonte A

`equipecurso_musica.md` (anexo do responsável): "Projeto: **Software de Masterização
Automática Multiplataforma (JUCE / VST3)**" — papéis e critérios voltados a EQ,
compressão, saturação, limiter, LUFS/true peak e perfis de streaming.

## Fonte B

Repositório (branch `test` @ `923e08d`): produto é o **CursoMusica** — app de estudo de
guitarra (afinador, metrônomo, módulos didáticos, gate de 90%, licks, VST3 na entrada,
progresso em PostgreSQL).

## Divergência

O documento normativo descreve um produto diferente do repositório.

## Impacto

Se aplicado literalmente, cria cargos e gates sem objeto (ex.: aprovar "masterização"
que não existe) e ignora validações que o produto realmente precisa.

## Situação

RESOLVIDO (por decisão de adaptação, não por descarte)

## Resolução

A **estrutura** (17 papéis, ETAPA 0–13, gates G0–G12, artefatos, regras, DoD) foi
adotada integralmente; o **conteúdo** foi traduzido para o domínio do curso, com a
tabela de adaptação em `13_EQUIPE/README.md` §"Adaptação declarada" e em
`.agents/EQUIPE.md` §3.

## Evidência

`.agents/EQUIPE.md` (commit `3fbe20d`, branch `feat/equipe`); `13_EQUIPE/README.md`.
