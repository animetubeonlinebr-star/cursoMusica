# PROC-0001 — Desenvolvimento

- **Status:** vigente
- **Fonte:** `AGENTS.md` §3, §4, §8, §11

## Regras de ouro

1. **Um dono por caminho** (`AGENTS.md` §3): `Source/Audio/**` e `Source/Course/**` → developer;
   `Source/UI/**` → ux-ui-designer; `CMakeLists.txt`/`Source/Main.cpp` → architect;
   `Source/Data/**` → data-engineer; `tests/**` → qa/set; `docs/adr/**` → architect.
2. Nada entra em desenvolvimento sem **critério de aceite** rastreável a `REQ-NNN`.
3. Nada com dimensão musical entra sem revisão do **músico** (`docs/MUSIC.md`).
4. Mudança estrutural exige **ADR**.
5. Convenções: `#pragma once`, `juce::` explícito, `juce::FontOptions` (JUCE 8),
   comentário só para invariante/workaround/requisito de tempo real.
6. **Tempo real:** em `Source/Audio/` nada de alocação, lock ou I/O no callback.

## Branches

- Trabalho em branch própria (`feat/…`, `docs/…`, `fix/…`) → **PR** → merge em `test`.
- **Antes de qualquer push:** criar branch/tag de backup (`backup/pre-<nome>-test`) e trazer `test` para a branch (merge local, sem reescrever histórico).
- **`main` não recebe push direto**; só via PR com CI verde.

## Commit

- Mensagem no imperativo, escopo entre parênteses (`docs(licks): …`, `feat(modulo-12): …`).
- Explicar **o que** e **por quê** no corpo quando a mudança não for óbvia.
- Nunca commitar credencial.
