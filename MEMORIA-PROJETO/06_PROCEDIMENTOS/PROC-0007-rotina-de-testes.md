# PROC-0007 — Rotina de testes (procedimento de trabalho)

- **Status:** vigente desde 2026-12-26
- **Arquivo operacional:** `teste/teste.md` (branch `docs/rotina-de-testes-main`, base `test`)
- **Fonte da norma:** `00_METODOLOGIA/NORMAS-DO-RESPONSAVEL.md` NORMA-005…010

## Papéis

| Papel | Responsabilidade | Arquivo |
|---|---|---|
| Dono da rotina | manter `teste/teste.md` vivo | `qa` (co-own `set`) |
| Executor | rodar o ciclo e anexar evidência | qualquer IA/dev |
| Julgador | classificar `PASSOU`/`FALHOU`/`BLOQUEADO` | `qa` |

## Quando atualizar `teste/teste.md` (obrigatório)

1. **Erro encontrado em teste** → §6 (ID `E-nnn`), com ambiente e estado.
2. **Resultado não esperado** → §7 (ID `R-nnn`) e **criação de caso de teste** em §5.
3. **Antes de cada ciclo** → revisar §3 (o que é possível no ambiente) e §4.
4. **Mudança de código que altere cobertura** → ajustar o grupo em §4 e o `TC-nnn`.

## Estados e evidência

`NAO_EXECUTADO` · `PASSOU` · `FALHOU` · `BLOQUEADO` · `NAO_APLICAVEL` — com registro em
`MEMORIA-PROJETO/09_EVIDENCIAS/testes/TEST-nnn.md` e log bruto em
`09_EVIDENCIAS/logs/`.

## Ligação com a memória

| Evento | Vai para |
|---|---|
| teste passou | `09_EVIDENCIAS/testes/TEST-nnn.md` + `PROJECT_STATE.md` ("testado") |
| teste falhou por defeito de produto | `07_ESTADO/bugs.md` (`BUG-nnn`) + `05_HISTORICO/problemas/` |
| teste bloqueado por ambiente | `07_ESTADO/pendencias.md` + `teste/teste.md` §3/§6 |
| rotina alterada | `CHANGELOG.md` da memória |

## Situação em 2026-12-26

| Suíte | Estado |
|---|---|
| suíte unitária | **BLOQUEADO** (`libpq.so.5`) — `TEST-0001` |
| teste de uso | NAO_EXECUTADO |
| `licks_inventory --check` | **PASSOU** (28/28, exit 0) |
| `validar_memoria.py` | **PASSOU** (0 avisos, 0 erros) |
