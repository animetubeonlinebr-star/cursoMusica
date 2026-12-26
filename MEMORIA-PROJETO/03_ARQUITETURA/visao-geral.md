# Arquitetura — visão geral

- **Fonte:** `Source/`, `AGENTS.md` §1, ADR-0001/0005/0006/0010
- **Classificação:** confirmado no código (2026-12-26)
- **Atualizado em:** 2026-12-26

## Tecnologias

| Item | Valor |
|---|---|
| Linguagem | C++17 |
| Framework | JUCE 8.0.4 (`External/JUCE`) |
| Build | CMake ≥ 3.22 + Ninja (Windows: Visual Studio 2022) |
| Alvo | Windows 10/11 (Linux valida compilação) |
| Banco | PostgreSQL, schema `curso-musica`, libpq |
| Instalador | NSIS (`deploy/windows/installer.nsi`) |
| Namespace | `cursomusica` |

## Estrutura do código

```
Source/
  Main.cpp, MainComponent.*      janela principal, menu, overlays
  Audio/                         ENGINE (tempo real): AudioEngine, PitchDetector,
                                 Metronome, PluginHost/PluginChain/PluginSearchPaths,
                                 TonePlayer, BackingTrack, TuningSettings, DeviceSettings,
                                 AudioPortClassifier
  Course/                        CONTEÚDO + MOTOR: ModuleCatalog, Content/Topic*.cpp,
                                 NoteMath, ExerciseEvaluator, TempoGrid, PracticeSession,
                                 RestNotes, Intervals, Harmony, ProgressStore, QuizSession,
                                 ExerciseFilter.h, ProgressionRule.h, Transposition
  Data/                          PERSISTÊNCIA: DataStore.h, LocalDataStore, PostgresDataStore,
                                 Storage, Bootstrap, UserAccounts, ProgressDatabase, AppSettings
  UI/                            26 componentes (três painéis, overlays, design system)
tests/                           suíte unitária + teste de uso (tests/usage)
tools/                           python de conteúdo/análise + migrador
deploy/windows/                  NSIS + staging
instalador/                      artefatos gerados pelo CI
```

## Fluxo de áudio

```
interface → AudioEngine::callback (RT) → PluginChain (VST3) → medidor (UI por atomics)
                                                └→ FIFO lock-free → thread de análise
                                                                       └→ PitchDetector (YIN) → afinador
```

## Fluxo pedagógico

```
módulo → tópico (explicação + mídia) → exercício (quiz ou tocado)
      → ExerciseEvaluator (alvo × tocado; LCS, acordes, repouso×tensão)
      → TempoGrid + Metronome (grade e BPM meta)
      → PracticeSession → veredito (≥90%?) → ProgressionRule → DataStore
```

## Restrições de arquitetura (contrato)

1. Thread de áudio **nunca** aloca, faz lock ou I/O (ADR-0001).
2. UI ↔ áudio por `std::atomic` e FIFO lock-free.
3. Análise pesada em thread dedicada.
4. Máximo de 8 plugins na cadeia (`PluginChain::maxPlugins`).
5. Conteúdo do curso é código compilado (ADR-0005).
6. Dados do aluno no PostgreSQL; na máquina só o `CursoMusica.bootstrap` (ADR-0010).

## Desejado × atual

| Desejado | Atual |
|---|---|
| ASIO no Windows | não integrado (R-01) |
| 20 módulos | 13 |
| avaliação de improvisação completa | motor de repouso/tensão pronto; pattern/link parcial |
| playback com velocidade/loop | não implementado |
