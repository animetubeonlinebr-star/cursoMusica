# Glossário do projeto

- **Fonte:** `AGENTS.md`, `docs/MUSIC.md`, `docs/DATA.md`, código
- **Classificação:** confirmado no código quando indicado
- **Atualizado em:** 2026-12-26

| Termo | Significado no projeto | Fonte |
|---|---|---|
| **Módulo** | unidade do curso com tópicos, exercícios e gate (`CourseModule`) | `Source/Course/Module.h` |
| **Tópico** | assunto dentro do módulo, letra `A`…`J` (`LessonBlock`) | `Module.h` |
| **Exercício** | item avaliável, id `EX-<módulo>.<tópico>.<n>` | `ModuleCatalog.cpp` |
| **Gate** | exercício de aprovação; ≥90% libera o próximo módulo | `ProgressionRule.h`, REQ-009 |
| **BPM meta** | andamento exigido no gate | ADR-0004, REQ-015 |
| **`on_grid_ratio`** | fração mínima de notas na grade | ADR-0004 |
| **`usesTempo`** | módulo em que o BPM meta não se aplica (módulo 1) | `Module.h` |
| **Pattern (`PTN-*`)** | frase/levada catalogada que o aluno deve empregar | REQ-016, `PatternSignature.h` |
| **Nota de repouso** | nota do acorde que "repousa" | REQ-011, `RestNotes.h` |
| **Nota de tensão** | nota fora do acorde; só vale se pedida (ou se pertence ao acorde) | REQ-012 |
| **Lick do sistema** | frase criada pelo curso, id `LK-<módulo>.<tópico>` | `docs/LICKS.md` §2 |
| **Lick de artista (`LK-REAL-nn`)** | transcrição de gravação real, com fonte, trecho e evidência | `docs/LICKS.md` §4.1 |
| **Lick de apostila** | lick extraído de PDF (hoje: nenhum promovido) | `docs/licks/apostila-report.md` |
| **`CursoMusica.settings`** | preferências legadas (`PropertiesFile`) | ADR-0006/0010 |
| **`CursoMusica.bootstrap`** | arquivo mínimo (modo, servidor, sessão) | REQ-026, `Bootstrap.*` |
| **Migrador** | utilitário que leva o `.settings` para o PostgreSQL | REQ-026, `tools/migrator/` |
| **Afinador transversal** | ferramenta fora do curso, aberta a qualquer momento | REQ-017 |
| **Cadeia de entrada** | plugins VST3 aplicados antes da análise | `PluginChain.h` |
| **FIFO lock-free** | canal UI↔áudio sem lock | ADR-0001 |
| **`stableKey`** | chave estável de plugin (formato + nome + `uniqueId`) | `PluginChainModel.h` |
| **Teste de uso** | harness de aceitação que dirige as classes reais | `tests/usage/` |
| **SMPP** | norma desta memória | `00_METODOLOGIA/memoria.md` |
