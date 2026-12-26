# Diagramas

- **Fonte:** derivado do código
- **Classificação:** inferido da implementação
- **Atualizado em:** 2026-12-26

## Camadas

```mermaid
flowchart TD
  UI[UI - 26 componentes] -->|atomics / FIFO| AE[AudioEngine - RT]
  AE --> PC[PluginChain VST3]
  AE --> PD[PitchDetector YIN]
  UI --> MC[ModuleCatalog / Course]
  MC --> EE[ExerciseEvaluator]
  MC --> TG[TempoGrid]
  EE --> PS[PracticeSession]
  PS --> PR[ProgressionRule]
  PR --> DS[DataStore]
  DS --> LDS[LocalDataStore]
  DS --> PGS[PostgresDataStore]
  PGS --> DB[(PostgreSQL curso-musica)]
```

## Exercício tocado

```mermaid
sequenceDiagram
  participant A as Aluno
  participant UI
  participant AE as AudioEngine
  participant EE as ExerciseEvaluator
  participant PR as ProgressionRule
  A->>UI: escolhe exercício
  UI->>AE: arma captura + metrônomo
  AE->>EE: notas detectadas (FIFO)
  EE->>EE: alvo x tocado (LCS/acorde/grade)
  EE->>UI: placar ao vivo
  EE->>PR: veredito (>=90%?)
  PR->>UI: libera próximo módulo
```
