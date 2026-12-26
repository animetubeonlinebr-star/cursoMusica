# CONFLITO-0001 — `docs/STATUS.md` descreve um projeto que não é o atual

## Fonte A

`docs/STATUS.md` — "Ciclo atual — [data: 2026-11-07]", milestone M1, descreve só o
**Módulo 1** fechado e cita "122/160/180 checagens".

## Fonte B

Repositório (verificado em 2026-12-26, branch `test` @ `923e08d`): **13 módulos**
implementados, **432 exercícios**, login (REQ-025), dados centralizados (REQ-026),
instalador de 2026-12-08.

## Divergência

O documento de status está ~5 semanas e ~12 módulos atrás do código. Quem ler só o
`STATUS.md` concluirá que o produto tem um módulo.

## Impacto

Médio: não afeta o produto, afeta a decisão (planejamento, comunicação, onboarding).
Pode induzir uma IA a "reimplementar" algo que já existe.

## Situação

ABERTO

## Resolução sugerida

Atualizar `docs/STATUS.md` com o ciclo atual **ou** renomeá-lo para
`docs/STATUS-HISTORICO-2026-11.md` e passar a alimentar o estado por
`MEMORIA-PROJETO/PROJECT_STATE.md`. Depende de decisão do responsável /
engineering-manager (`docs/STATUS.md` tem dono: `project-manager`).

## Evidência

`Source/Course/ModuleCatalog.cpp` (`makeModule1`…`makeModule13`);
`git log` da branch `test` até 2026-12-14; `instalador/Instalador CursoMusica.exe` (2026-12-08).
