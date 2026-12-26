# PROC-0002 — Instalação (Windows)

- **Status:** vigente
- **Fonte:** `deploy/windows/installer.nsi`, `docs/POSTGRESQL.md`, REQ-014/REQ-026

## Instalador

`instalador/Instalador CursoMusica.exe` (gerado **somente** pelo CI):

1. escolher o diretório de instalação (CM-010/CM-013);
2. o pacote leva `libpq.dll` e o fecho transitivo (ADR-0008);
3. leva também o **migrador** (`CursoMusicaMigrator.exe`) no mesmo diretório.

## Banco de dados

1. Ter um PostgreSQL acessível (porta padrão 5432).
2. Configurar em **Configurações → Banco de dados…** (host, porta, usuário, banco,
   schema `curso-musica`). A **senha** vem de `PGPASSWORD` (não é gravada).
3. **Testar conexão** cria o schema e as tabelas (idempotente).

## Migração de dados antigos

Executar o migrador: leva `CursoMusica.settings` para o banco, guardando o arquivo
original como `bytea` e sabendo devolvê-lo (`--export`) byte a byte.

## Depois de instalar

O app lê apenas `CursoMusica.bootstrap` (modo/servidor/sessão) e o banco; não lê
mais o `.settings` antigo (REQ-026).
