# Componentes e responsabilidades

- **Fonte:** `Source/**`
- **Classificação:** confirmado no código
- **Atualizado em:** 2026-12-26

## Áudio (tempo real)

| Componente | Responsabilidade | Contrato |
|---|---|---|
| `AudioEngine` | dispositivo, callback, medidor, FIFO | sem alocação/lock/IO no callback |
| `PitchDetector` | YIN monofônico (80–1400 Hz, ±5 cents) | allocation-free |
| `Metronome` | clique na grade com BPM meta | RT-safe |
| `PluginChain` | até 8 VST3 na entrada | índice atômico com handshake |
| `PluginHost` | scan/instanciação/persistência | fora da thread de áudio |
| `PluginSearchPaths` | lógica pura das pastas | testável |
| `TonePlayer`, `BackingTrack` | exemplos e acompanhamento | fora da thread de áudio |
| `AudioPortClassifier` | rotular portas por direção | lógica pura |

## Curso e medição

| Componente | Responsabilidade |
|---|---|
| `ModuleCatalog` | catálogo (fonte única do conteúdo) |
| `Content/Topic*.cpp` | texto de cada tópico (≥5 páginas/tópico nos implementados) |
| `NoteMath` | nomes, classes de altura, MIDI, cifra |
| `ExerciseEvaluator` | alvo × tocado (LCS, acorde, intervalo, progressão) |
| `TempoGrid` | grade rítmica binária e ternária |
| `PracticeSession` | sessão, placar, veredito |
| `RestNotes` | repouso × tensão (REQ-011/012) |
| `Intervals`, `Harmony` | teoria pura |
| `QuizSession` | questionário com gate |
| `ProgressionRule` | regra de liberação (≥90%) |
| `ExerciseFilter` | filtro módulo+tópico (pura) |
| `Transposition`, `PatternSignature` | transposição, assinatura de pattern |

## Dados

| Componente | Responsabilidade |
|---|---|
| `DataStore.h` | abstração única de armazenamento |
| `LocalDataStore` | implementação local/legada |
| `PostgresDataStore` | implementação no PostgreSQL |
| `Storage` | escolha do modo, leitura do bootstrap |
| `Bootstrap` | `CursoMusica.bootstrap` |
| `UserAccounts` | contas (usuário + senha com hash) |
| `ProgressDatabase` | DDL/migrações e acesso |
| `AppSettings` | instância única de propriedades |
| `ProgressStore` | progresso offline-first |

## UI

26 componentes em `Source/UI/` — três painéis (módulos, conteúdo, prática), overlays (Módulos, Afinador, Configurações, Pastas de VST3, Banco de dados, Login) e o design system (`Source/UI/Design/`).
