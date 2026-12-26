# CONFLITO-0002 — Matriz de rastreabilidade marca como "pendente" o que está no código

## Fonte A

`docs/REQUIREMENTS.md`, seção **Matriz de rastreabilidade** (a partir da linha 169):
`REQ-001` "existe (engine), falta ligar à UI"; `REQ-002` "decisão pendente";
`REQ-003` "pendente"; `REQ-004` "pendente"; `REQ-009` "pendente"; `REQ-015` "pendente".

## Fonte B

Código (verificado em 2026-12-26):

| REQ | Evidência no código |
|---|---|
| REQ-001 | `Source/Audio/AudioEngine.*` + `PitchDetector.*` + `UI/AudioPortsPanel.*` |
| REQ-002 | `Source/Course/ProgressionRule.h`, `ProgressStore.*`, `Data/ProgressDatabase.*` |
| REQ-003 | 121 arquivos `Source/Course/Content/Topic*.cpp`; `LessonBlock` em `Module.h` |
| REQ-004 | `ContentKind::audio`/`score` em `Module.h`; `Audio/TonePlayer.*` |
| REQ-009 | `ExerciseEvaluator.h`: `passThreshold = 0.90` |
| REQ-015 | `Module::targetBpm`; `Audio/Metronome.*`; `Course/TempoGrid.*` |

## Divergência

O mesmo arquivo tem duas informações contraditórias: a **definição** do requisito
(atual) e a **matriz** (stale) — e ainda uma terceira lista parcial atualizada à mão
para REQ-013…REQ-026.

## Impacto

Alto para decisão: um leitor pode concluir que o gate de 90% "não está implementado".

## Situação

ABERTO

## Resolução sugerida

Regenerar a matriz a partir do código (ou marcar a matriz como histórica). Enquanto
isso, **para estado de implementação vale o código** (§7.2 do SMPP).

## Evidência

Comandos de verificação na sessão de 2026-12-26 (grep em `Source/`), registrados em
`02_REQUISITOS/funcionais/REQ-009.md` (campo Evidência).
