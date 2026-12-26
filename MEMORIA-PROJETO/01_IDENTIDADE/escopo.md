# Escopo

- **Fonte:** `docs/ROADMAP.md`, `docs/REQUIREMENTS.md`, `docs/MUSIC.md`
- **Classificação:** declarado
- **Atualizado em:** 2026-12-26

## Dentro do escopo

| Bloco | Conteúdo | Estado |
|---|---|---|
| Curso modular | 20 módulos previstos, progressão linear em 5 níveis | **13 implementados** |
| Teoria + mídia | explicação, imagens embutidas, áudios, partituras com áudio | nos 13 módulos |
| Medição | afinação, nível, notas, grade, repouso×tensão | implementado |
| Gate | ≥90% + BPM meta + `on_grid_ratio` | implementado |
| Ferramentas | afinador, metrônomo, cadeia VST3, pastas de plugins | implementado |
| Dados | contas locais + PostgreSQL + migrador | implementado |
| Entrega | instalador Windows NSIS + instalador de teste | publicado pelo CI |

## Fora do escopo (hoje)

- Avaliação de improvisação completa (motor de repouso/tensão existe; avaliação por pattern/link parcial).
- Playback com velocidade e loop (planejado).
- ASIO (depende de SDK licenciado).
- Módulos 14–20.
- macOS/Linux como produto (Linux é ambiente de validação).
