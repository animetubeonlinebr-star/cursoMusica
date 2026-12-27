# PROJECT_STATE — estado do projeto

- **Verificado em:** 2026-12-26 (leitura de código, git e artefatos; testes **não** executados)
- **PRs abertos (2026-12-26):** #41 (`docs/rotina-de-testes-main` → `main`),
  #42 (`docs/agents-mapa-memoria-testes` → `test`), #43 (`feat/equipe` → `test`) — todos MERGEABLE
- **Branches publicadas em `origin`:** `memoria` (`9b017ed`), `feat/equipe` (`3fbe20d`),
  `docs/rotina-de-testes-main` (`905a07e`, base `main`), `docs/agents-mapa-memoria-testes`
- **Base:** branch `test`, commit `923e08d` (2026-12-14)
- **Versão do projeto (CMake):** `0.1.0`

## Módulos (13 de 20 implementados)

| # | Título | Nível | BPM meta | `onGridTarget` |
|---|---|---|---|---|
| 1 | Ambientação, instrumento e organização musical | 1 | 60 | 0,75 |
| 2 | Teoria dos intervalos e percepção musical | 1 | 64 | 0,76 |
| 3 | Ritmo, leitura e levadas | 2 | 68 | 0,77 |
| 4 | Construção de acordes: tríades e tétrades | 2 | 72 | 0,78 |
| 5 | Campo harmônico maior e funções harmônicas | 3 | 76 | 0,79 |
| 6 | Escalas menores e campos harmônicos | 3 | 80 | 0,80 |
| 7 | Empilhamentos, estruturas modais e sonoridades | 3 | 84 | 0,80 |
| 8 | Dominantes, cadências e substituições harmônicas | 4 | 88 | 0,81 |
| 9 | Harmonia avançada e estruturas especiais | 4 | 92 | 0,81 |
| 10 | Análise harmônica, verticalização e reharmonização | 4 | 96 | 0,82 |
| 11 | Referências de escalas e domínio do braço | 5 | 100 | 0,82 |
| 12 | Arpejos, vocabulário e cultura de frases | 5 | 104 | 0,82 |
| 13 | Intenções e abordagens melódicas | 5 | 108 | 0,82 |
| 14–20 | placeholders (`implemented = false`) | — | — | — |

Fonte: `Source/Course/ModuleCatalog.cpp`; valores musicais fixados em `docs/MUSIC.md`.

## Funcionalidades implementadas (com fonte no código)

| Área | Fonte | Estado |
|---|---|---|
| Motor de áudio RT-safe | `Source/Audio/AudioEngine.*` | implementado |
| Detecção de afinação (YIN) | `Source/Audio/PitchDetector.*` | implementado |
| Metrônomo com BPM meta | `Metronome.*`, `Course/TempoGrid.*` | implementado |
| Host VST3 (scan, cadeia, editor, pastas) | `PluginHost.*`, `PluginChain.*`, `PluginSearchPaths.*` | implementado |
| Afinador transversal (A4 editável) | `TuningSettings.*`, `UI/Tuner*` | implementado |
| Curso: 13 módulos, 432 exercícios, gate 90% | `ModuleCatalog.cpp`, `ProgressionRule.h` | implementado |
| Medição (notas, grade, repouso×tensão) | `NoteMath`, `ExerciseEvaluator`, `RestNotes`, `PracticeSession` | implementado |
| Login/cadastro | `Data/UserAccounts.*`, `UI/LoginComponent.*` | implementado (REQ-025) |
| Dados centralizados + migrador | `DataStore.h`, `PostgresDataStore.*`, `LocalDataStore.*`, `Storage.*`, `Bootstrap.*`, `tools/migrator/` | implementado (REQ-026) |
| Instalador Windows (NSIS) | `deploy/windows/`, `instalador/` | build de 2026-12-08 |
| Licks do sistema (28) verificados | `tools/licks_inventory.py` | 28/28 ok, sem pendência |
| Licks de artista `LK-REAL-01/02` | `docs/licks/lk-real-01-02.json` | registrados (brutos) |

## Funcionalidades testadas

| Item | Estado | Evidência |
|---|---|---|
| Suíte `CursoMusicaTests` | **BLOQUEADO** nesta sessão | `09_EVIDENCIAS/testes/TEST-0001.md` |
| Suíte declarada em `AGENTS.md` (~12.097 checagens) | declarada, **não verificada** | `AGENTS.md` §7 |
| CI Linux (build + testes) | declarado verde em PRs | `.github/workflows/ci.yml` |
| Teste de uso (aceitação) | declarado | `tools/usage-test.sh`, `usage-test.yml` |

## Processo (normas do responsável, 2026-12-26)

| Item | Onde | Estado |
|---|---|---|
| Memória exclusiva na branch `memoria` | `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` | vigente |
| Rotina de memória por etapa/push | `06_PROCEDIMENTOS/PROC-0006` | vigente |
| Rotina de testes | `teste/teste.md` (branch `docs/rotina-de-testes-main`) | criada, **não publicada** |
| Equipe (17 papéis do anexo + papéis do projeto) | `.agents/EQUIPE.md` + `13_EQUIPE/` | criada em `feat/equipe`; **não publicada** |
| Procedimento de equipe | `06_PROCEDIMENTOS/PROC-0008` | vigente |

## Bugs conhecidos

QA-001 a QA-005, todos **corrigidos** (`docs/QA.md`). Nenhum bug aberto registrado; ver `07_ESTADO/bugs.md`.

## Pendências (macro)

1. Módulos **14–20** não implementados.
2. ASIO SDK não integrado (licença Steinberg — R-01).
3. Latência real não medida em Windows (R-02).
4. Licks de artista: 5 músicas aguardando arquivos.
5. `docs/STATUS.md` desatualizado (CONFLITO-0001).
6. ~~Publicação das branches bloqueada~~ **RESOLVIDO**: as quatro branches estão em `origin`
   (push pelo credential helper do git; o `$GITHUB_TOKEN` do ambiente estava vazio).
7. ~~`equipe.md` não encontrado~~ resolvido: equipe criada a partir de `equipecurso_musica.md`.
8. Ciclo mínimo de testes (`teste/teste.md` §9) não executado neste ambiente.

## Próxima atividade recomendada

Publicar a memória (push) e retomar os licks de artista com os arquivos que faltam.

## Última verificação do estado real

2026-12-26: árvore de código; `ModuleCatalog.cpp` com 13 módulos; `docs/REQUIREMENTS.md` com 26 requisitos; 10 ADRs; `instalador/` com 2 executáveis (2026-12-08); suíte de testes **não executada** (`libpq.so.5` ausente).
