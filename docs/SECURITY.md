# SECURITY — CursoMusica

Dono: **security-engineer**. Revisão de segurança, licenças e lícito.

## Escopo desta fase

Aplicativo desktop (Windows, C++17/JUCE). Nenhum dado pessoal é coletado
(`docs/DATA.md`). A partir da ADR 0006 o app pode **espelhar o progresso** em um
PostgreSQL; este documento cobre essa superfície.

## Credenciais do banco de dados

- As credenciais vêm **apenas do ambiente** (`PGHOST`, `PGPORT`, `PGUSER`,
  `PGPASSWORD`, `PGDATABASE`). Nunca são embutidas no binário nem versionadas.
- **O que a janela "Banco de dados…" guarda:** apenas os campos **não secretos**
  (host, porta, usuário, banco, schema e o ligar/desligar) no `PropertiesFile`
  local. A **senha nunca é gravada** — nem digitada na janela: vem sempre de
  `PGPASSWORD`.
- A senha **nunca é escrita em log**. A conexão usa `PQconnectdbParams` com
  array de parâmetros, e não uma string de conexão montada à mão — assim a senha
  não pode vazar por interpolação nem aparecer em `lastError()`.
- O nome do schema (`CURSOMUSICA_PG_SCHEMA`, default `curso-musica`) é escapado
  como identificador com `PQescapeIdentifier` antes de entrar em qualquer DDL;
  os valores das consultas usam parâmetros (`$1`, `$2`, …), nunca concatenação.
- Nenhum segredo é gravado no `PropertiesFile` local.
- Repositório e instalador não contêm credenciais. O `.gitignore` cobre arquivos
  de ambiente locais.

## Contas e progresso no banco (ADR 0010)

- Depois da centralização, o schema `curso-musica` guarda **contas** (nome,
  grafia, salt, digest, custo), **progresso** (gates e acertos),
  **preferências** e o **snapshot** do arquivo antigo (`bytea`).
- **A senha continua não existindo** em lugar nenhum: o banco guarda só salt +
  digest PBKDF2-HMAC-SHA256 + custo. O migrador copia esses três campos como
  estão — não há como recalcular o digest sem a senha, e ele não tenta.
- O `CursoMusica.bootstrap` (na máquina) tem **modo, endereço do servidor e a
  sessão** (quem está logado neste computador). **Não tem senha** de banco nem
  do aluno; a do PostgreSQL vem de `PGPASSWORD`/`pgpass`.
- O `CursoMusicaMigrator` recebe o caminho do arquivo e os dados de conexão por
  argumento; a senha do banco vem do ambiente; quando não há `PGPASSWORD`/`pgpass` e o terminal é interativo, ele pede a senha sem eco e não a grava. Ele grava log do que
  fez em `%TEMP%\cursomusica-storage.log` (sem valores sensíveis) e **não
  apaga** o arquivo original.
- O instalador escreve o bootstrap e roda o migrador com
  `powershell -ExecutionPolicy Bypass -File`. O script
  (`deploy/windows/configure-storage.ps1`) só toca em `%APPDATA%\CursoMusica` e
  na pasta de instalação; nenhum download, nenhuma elevação extra.
- Acesso ao banco é por **rede** quando o servidor é remoto: TLS/`sslmode` é
  responsabilidade do servidor e do `pg_hba.conf` do operador (documentado em
  `docs/POSTGRESQL.md`); o app não abre porta nenhuma.

## Contas locais do aluno (REQ-025, ADR 0009)

- O cadastro pede **apenas** nome de usuário, senha e confirmação. Nenhum dado
  pessoal é coletado — não há e-mail, telefone, nome completo nem documento.
- **A senha nunca é gravada.** O `PropertiesFile` guarda salt aleatório (16
  bytes), o digest **PBKDF2-HMAC-SHA256** (120 000 iterações) e o custo usado,
  por conta. A comparação do digest é em tempo constante.
- O nome de usuário é um **identificador de login** (3–24 caracteres, sem
  acento), não um dado pessoal: é o que nomeia a linha do aluno no espelho
  PostgreSQL (`config.student`).
- **Nada de senha** em log, em mensagem de erro, no banco ou no instalador. A
  suíte verifica que o valor gravado não é o texto digitado e que duas contas
  com a mesma senha geram digests diferentes (`tests/TestMain.cpp`,
  `testUserAccounts`).
- Não há recuperação de senha nem bloqueio por tentativas nesta fase: o app é
  local e quem tem o arquivo já tem o controle da máquina. Se o produto passar a
  sincronizar contas entre máquinas, isso volta para revisão (servidor de
  identidade, limite de tentativas, transporte seguro).
- O progresso é **por conta** (`user/<usuário>/…` no modo local e `student` no
  banco), então uma conta não lê nem sobrescreve a outra.

## Superfície de rede

- Conexão de saída (cliente libpq) para o host configurado; **desligada** quando
  `PGHOST` está vazio ou `CURSOMUSICA_PG_DISABLE=1`.
- `connect_timeout` curto (5 s) e gravação em **thread dedicada**: um banco lento
  ou malicioso não trava a UI nem a thread de áudio.
- O app é **local-first**: sem banco, o progresso continua sendo salvo
  localmente. A falha de rede não é um modo degradado de segurança, apenas de
  sincronização.

## Dados

- O que trafega é progresso do curso (`student_id` local, módulo, passou/não).
  **Nenhum dado pessoal** nesta fase.
- Se dado pessoal for introduzido no futuro, exige opt-in explícito e
  anonimização **antes** de sair da máquina (`docs/DATA.md`).

## Dependências e licenças

- **libpq** (cliente PostgreSQL): licença PostgreSQL (permissiva, tipo BSD).
  Compatível com o uso comercial do app. É dependência **opcional** de build;
  quando embarcada no instalador Windows, deve acompanhar a licença.
- JUCE 8.0.4: ver termos de licença vigentes do projeto.

## Revisão

- Mudança que carrega código externo ou dado do usuário passa por este agente
  antes do merge (`AGENTS.md` §5, regra 7). A ADR 0006 foi revisada quanto a
  segredos, injeção de SQL e I/O fora das threads críticas. A ADR 0009 (contas
  locais) foi revisada quanto a armazenamento de senha, salt, custo de hash,
  comparação em tempo constante e ausência de dado pessoal.
