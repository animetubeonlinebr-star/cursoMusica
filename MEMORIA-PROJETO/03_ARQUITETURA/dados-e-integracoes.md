# Dados e integrações

- **Fonte:** `docs/DATA.md`, `docs/DATA-MODEL.md`, `docs/POSTGRESQL.md`, ADR-0006/0010, `Source/Data/`
- **Classificação:** confirmado no código e nos documentos
- **Atualizado em:** 2026-12-26

## Armazenamento

| Camada | Onde | O que guarda |
|---|---|---|
| Bootstrap | `CursoMusica.bootstrap` (máquina) | modo (local/remoto), servidor, sessão |
| Banco | PostgreSQL, schema `curso-musica` | contas, progresso, aproveitamento, preferências |
| Legado | `CursoMusica.settings` | formato antigo — só o migrador lê |

Regra (REQ-026): o app instalado **não** lê dados de outros locais; o banco é a fonte.

## Tabelas do schema (resumo de `docs/DATA.md`)

`session`, `tuner_sample`, `settings`, `module`, `challenge`, `attempt`, `note_event`, `pattern_use`, `link_use`, `module_result`, `exercise_result`.

> Resumo. Para operação e migração, a fonte é o DDL em `Source/Data/ProgressDatabase.*` e `docs/DATA.md`.

## Integrações

| Integração | Como |
|---|---|
| Dispositivos de áudio | JUCE `AudioDeviceManager` (ASIO/WASAPI/DirectSound) |
| Plugin VST3 | JUCE `AudioPluginFormatManager` + scan em thread de fundo |
| Banco | libpq (`PQconnectdbParams`), senha fora dos logs |
| CI | `ci.yml` (PR/main), `release.yml` (instalador), `usage-test.yml` (Linux + Windows limpo) |

## Segurança de dados

- Senha do banco vem do ambiente/UI e não é gravada em memória nem em log.
- Contas: usuário + senha com hash (ADR-0009).
- Nenhum segredo nesta memória (§10 do SMPP).
