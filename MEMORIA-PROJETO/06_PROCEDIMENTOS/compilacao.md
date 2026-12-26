# PROC-0003 — Compilação

- **Status:** vigente
- **Fonte:** `CMakeLists.txt`, `AGENTS.md` §9

## Linux (validação; sem dispositivo de áudio)

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Dependências de sistema (Ubuntu) que o `juceaide` exige:
`cmake ninja-build pkg-config libasound2-dev libfreetype6-dev libfontconfig1-dev` (+ X11).

## Windows

```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Opções conhecidas

| Opção | Efeito |
|---|---|
| `-DCURSOMUSICA_USAGE_TEST=ON` | compila o teste de uso (`CursoMusicaUsageTest`) |
| `-DCURSOMUSICA_REQUIRE_POSTGRES=ON` | falha o build se o libpq não for encontrado |
| `TEST_UNLOCK_ALL=ON` | libera todos os módulos (instalador de teste) |
| `PostgreSQL_ROOT` | aponta a instalação do PostgreSQL (ex.: `C:/Program Files/PostgreSQL/18`) |

## Armadilha

O binário compilado **com** PostgreSQL exige `libpq.so.5` em tempo de execução; numa
máquina sem o cliente do PostgreSQL ele não abre
(`09_EVIDENCIAS/testes/TEST-0001.md`).
