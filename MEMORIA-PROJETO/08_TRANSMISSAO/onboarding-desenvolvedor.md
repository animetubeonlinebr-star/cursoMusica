# Onboarding de desenvolvedor

## Ambiente

- C++17, JUCE 8.0.4 em `External/JUCE` (clone raso; não editar).
- CMake ≥ 3.22 + Ninja. Linux compila; Windows é o alvo.
- Para o banco: libpq (opcional no build, ver `PROC-0003`).

## Primeiro build

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Onde mexer

| Quero… | Vá para | Dono |
|---|---|---|
| mudar áudio/análise | `Source/Audio/` | developer |
| mudar conteúdo do curso | `Source/Course/` (`ModuleCatalog.cpp`, `Content/Topic*.cpp`) | developer + musician |
| mudar UI | `Source/UI/` (+ `Design/Theme.h`) | ux-ui-designer |
| mudar persistência | `Source/Data/` | data-engineer |
| mudar build | `CMakeLists.txt` | architect |
| mudar testes | `tests/` | qa/set |

## Contrato que não se quebra

1. Thread de áudio sem alocação/lock/I-O.
2. UI ↔ áudio por atomics/FIFO.
3. Conteúdo do curso é código (ADR-0005).
4. Plugin: chave estável `stableKey` (evita o bug QA-005).

## Antes do PR

`cmake --build build` sem avisos novos; suíte unitária (quando executável);
teste de uso se mexeu em áudio/VST3/banco; evidência anexada.
