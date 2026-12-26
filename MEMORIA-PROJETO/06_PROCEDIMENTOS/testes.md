# PROC-0004 — Testes

- **Status:** vigente
- **Fonte:** `docs/QA.md`, `tools/usage-test.sh`, `.github/workflows/`

## Suíte unitária

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build
./build/CursoMusicaTests_artefacts/Release/CursoMusicaTests
# ou
ctest --test-dir build --output-on-failure
```

## Teste de uso (aceitação do cliente)

```bash
tools/usage-test.sh          # sobe PostgreSQL + JACK dummy, compila o plugin de teste e roda o roteiro
```

Roteiro: banco → pasta VST3 → scan → cadeia → afinador (3 notas) → exercícios do
módulo 2 e do último módulo implementado.

## Estados obrigatórios de registro (SMPP §4.2)

`NAO_EXECUTADO` · `PASSOU` · `FALHOU` · `BLOQUEADO` · `NAO_APLICAVEL`

**Regra:** teste escrito não é teste executado; teste executado sem log não é evidência.

## Situação em 2026-12-26

| Suíte | Estado |
|---|---|
| `CursoMusicaTests` | **BLOQUEADO** — `libpq.so.5` ausente no ambiente |
| `tools/usage-test.sh` | **NAO_EXECUTADO** nesta sessão |
| CI (GitHub Actions) | **NÃO VERIFICADO** (sem credencial para consultar os runs) |
