# DATA-MODEL — modelo entidade-relacionamento dos dados guardados

Dono: **data-engineer** (co-own `architect`). Modelo do que o app **realmente
grava** hoje, depois da centralização (ADR 0010): **tudo** vive no schema
PostgreSQL `curso-musica`; na máquina fica só o `CursoMusica.bootstrap`
(endereço do servidor + sessão). O `CursoMusica.settings` continua existindo em
duas situações: build/modo local (sem servidor) e como **fonte de migração**
(o migrador leva o arquivo para o banco e guarda os bytes originais).
Inventário de dados e governança: `docs/DATA.md`.

## 1. Critério de otimização

O volume real é minúsculo: **1 aluno por máquina**, 20 módulos, ~300 exercícios,
algumas centenas de linhas. Otimizar bytes de armazenamento aqui é irrelevante;
o que pesa é:

| Critério | Por quê |
|---|---|
| **Integridade referencial** | hoje `student_id` é um `TEXT` repetido em três tabelas, sem FK: apagar uma conta deixa linhas órfãs |
| **Chave pequena e estável** | o nome de usuário (até 24 bytes) é a PK composta de `exercise_result` e vai em todo índice |
| **Caminho de leitura curto** | o app lê o progresso no arranque: não pode depender de agregação sobre histórico |
| **Zero redundância** | cada fato guardado uma vez só — o resto é derivado |
| **Nenhum índice sem consulta** | índice custa escrita; só entra o que serve a uma consulta que existe no código |

O que **não** é objetivo: escala horizontal, multi-tenant, particionamento.
Nada disso cabe num app desktop local-first (ADR 0006).

## 2. Diagrama — espelho PostgreSQL (modelo físico)

```mermaid
erDiagram
    student ||--o{ module_attempt : "faz"
    student ||--o{ exercise_progress : "tem"
    student ||..o| v_student_progress : "deriva (view)"

    student {
        bigint      id           PK "identity"
        text        username     UK "canônico: minúsculas, 3–24"
        text        display_name    "grafia digitada"
        timestamptz created_at      "default now()"
    }

    module_attempt {
        bigint      id          PK "identity (append-only)"
        bigint      student_id  FK "ON DELETE CASCADE"
        smallint    module_id      "1..20 (CHECK)"
        boolean     passed         "veredito do gate"
        text        source         "gate | migrated"
        timestamptz recorded_at    "default now()"
    }

    exercise_progress {
        bigint      student_id  PK "FK, parte 1 da PK"
        text        exercise_id PK "código do catálogo, EX-…"
        smallint    accuracy       "0..100 (CHECK)"
        timestamptz updated_at     "última tentativa"
    }

    v_student_progress {
        bigint      student_id      PK "view, não tabela"
        smallint    highest_passed_module "max(module_id) WHERE passed"
        timestamptz updated_at
    }

    app_setting {
        text        key        PK "tuner/referenceHz, audio/deviceSelection, vst3…"
        text        value         "texto (o XML do device/plugin vai como está)"
        timestamptz updated_at    "default now()"
    }

    settings_snapshot {
        bigint      id         PK "identity"
        timestamptz taken_at      "default now()"
        text        source        "migrator | backup"
        bytea       payload       "o arquivo original, byte a byte"
    }
```

**Leitura do diagrama**

- `student` é a única raiz: apagar a linha apaga o progresso em cascata (é o que
  o botão de apagar conta precisa fazer, e o `clearProgress()` passa a ser um
  `DELETE` só).
- `module_attempt` é **append-only** (histórico de gates); `exercise_progress`
  guarda **a última** tentativa por exercício (UPSERT), como hoje.
- `v_student_progress` **não é tabela**: é a view que devolve o módulo mais alto
  aprovado. Hoje isso é uma coluna materializada (`progress.highest_passed_module`)
  — ou seja, um segundo lugar onde a mesma verdade mora. Com ≤20 linhas por
  aluno, `max(module_id) filter (where passed)` sobre o índice é mais barato que
  manter a cópia sincronizada.
- `exercise_id` é o código do catálogo (`EX-2.B.2`), que vive **compilado**
  (ADR 0005). Não existe tabela `exercise`: ela seria uma cópia do catálogo para
  dar FK a ~300 códigos estáveis. O `CHECK (exercise_id LIKE 'EX-%')` documenta o
  domínio sem duplicar a fonte.
- `student` guarda **salt, digest e custo** — as contas passaram para o banco
  (ADR 0010). A senha continua não existindo em lugar nenhum.
- `module_attempt.source` diz de onde veio a linha: `gate` (o aluno tocou) ou
  `migrated` (o migrador reconstruiu o "módulo mais alto" que a v1 guardava sem
  histórico). Sem isso o histórico mentiria sobre a origem.
- `app_setting` guarda o que não é conta nem progresso: referência do afinador,
  dispositivo de áudio escolhido, pastas de VST3 e o cache de plugins. É
  chave/valor porque são fatos independentes, um por assunto.
- `settings_snapshot` é o **array de bytes** pedido pelo cliente: o arquivo
  original inteiro, para poder voltar ao formato antigo (`--export`) sem perda.

## 3. Diagrama — o que fica na máquina (bootstrap)

Depois da centralização (ADR 0010) a máquina guarda **um** arquivo pequeno,
`CursoMusica.bootstrap`, e nada de dado do aluno:

```mermaid
erDiagram
    bootstrap ||--o| session : "quem está logado"
    bootstrap ||--o| server : "onde estão os dados"

    bootstrap {
        text mode "storage/mode = postgres | local"
    }

    server {
        text host   "database/host"
        int  port   "database/port, 5432"
        text user   "database/user"
        text dbname "database/name, curso-musica"
        text schema "database/schema, curso-musica"
    }

    session {
        text current_user "session/currentUser"
        text last_user    "session/lastUser"
    }
```

Por que a sessão fica local: "quem está logado **nesta máquina**" não é um fato
do aluno, é do computador. Se fosse para o banco, dois computadores apontando
para o mesmo servidor brigariam por ele.

A senha do PostgreSQL também não entra aqui: vem de `PGPASSWORD` ou do `pgpass`
do sistema (docs/SECURITY.md).

### 3.1 Modo local (sem servidor)

Sem `storage/mode = postgres` — ou numa máquina de desenvolvimento — o app usa o
`CursoMusica.settings` como sempre: as mesmas chaves `auth/…`, `user/…`,
`tuner/…`, `audio/…`, `vst3…` descritas em `docs/DATA.md` §3. É o caminho que os
testes unitários usam, e é o que o migrador lê.

## 4. Ligação entre o arquivo antigo e o banco

```
CursoMusica.settings (antigo)            CursoMusicaMigrator            PostgreSQL (autoritativo)
┌───────────────────────┐              ┌──────────────────┐           ┌──────────────────────────┐
│ auth/users/<u>/salt   │── conta ────►│ canonicaliza     │──────────►│ student (salt, hash, it.)│
│ auth/users/<u>/hash   │              │ (sem re-hashear) │           │                          │
│ user/<u>/course/…     │── gates ────►│ 1..N, source     │──────────►│ module_attempt           │
│ user/<u>/exercise/…   │── acertos ──►│ último valor     │──────────►│ exercise_progress        │
│ tuner/ audio/ vst3…   │── prefer. ──►│ chave/valor      │──────────►│ app_setting              │
│ (arquivo inteiro)     │── bytes ────►│ bytea            │──────────►│ settings_snapshot        │
└───────────────────────┘              └──────────────────┘           └──────────────────────────┘
```

Regra de ouro (mudou em relação à v1): **o banco manda**. O arquivo antigo é
lido uma vez pelo migrador e nunca mais; o app instalado não o consulta. O
snapshot em `bytea` é a rede de segurança: `CursoMusicaMigrator --export
<arquivo>` devolve o arquivo **idêntico** ao original (conferido byte a byte).

## 5. Dicionário de dados (espelho)

### `student`

| Coluna | Tipo | Nulo | Domínio / regra |
|---|---|---|---|
| `id` | `bigint` | não | `GENERATED ALWAYS AS IDENTITY` |
| `username` | `text` | não | único, minúsculas, 3–24 caracteres; **mesma regra** de `UserAccounts::validateUsername` |
| `display_name` | `text` | não | grafia digitada (para relatórios) |
| `salt` | `text` | não | 16 bytes aleatórios em Base64 (ADR 0009) |
| `hash` | `text` | não | PBKDF2-HMAC-SHA256 em Base64 — **nunca** a senha |
| `iterations` | `integer` | não | custo usado no digest (permite endurecer depois) |
| `created_at` | `timestamptz` | não | `now()` |

### `module_attempt`

| Coluna | Tipo | Nulo | Domínio / regra |
|---|---|---|---|
| `id` | `bigint` | não | identity |
| `student_id` | `bigint` | não | FK → `student(id)` `ON DELETE CASCADE` |
| `module_id` | `smallint` | não | 1..20 (`CHECK`) — hoje o catálogo tem 20 módulos |
| `passed` | `boolean` | não | veredito do gate (≥90%, ADR 0003) |
| `source` | `text` | não | `gate` (o aluno tocou) ou `migrated` (veio do arquivo antigo) |
| `recorded_at` | `timestamptz` | não | `now()` |

### `exercise_progress`

| Coluna | Tipo | Nulo | Domínio / regra |
|---|---|---|---|
| `student_id` | `bigint` | não | FK → `student(id)` `ON DELETE CASCADE`, parte 1 da PK |
| `exercise_id` | `text` | não | código do catálogo, `EX-…` |
| `accuracy` | `smallint` | não | 0..100 (`CHECK`) |
| `updated_at` | `timestamptz` | não | `now()` no UPSERT |

### `app_setting`

| Coluna | Tipo | Nulo | Domínio / regra |
|---|---|---|---|
| `key` | `text` | não | PK; a mesma chave do arquivo antigo (`tuner/referenceHz`, `audio/deviceSelection`, `vst3SearchPaths`, `knownVst3Plugins`) |
| `value` | `text` | não | o valor como texto; o XML do dispositivo/plugin vai literal |
| `updated_at` | `timestamptz` | não | `now()` no UPSERT |

### `settings_snapshot`

| Coluna | Tipo | Nulo | Domínio / regra |
|---|---|---|---|
| `id` | `bigint` | não | identity |
| `taken_at` | `timestamptz` | não | `now()` |
| `source` | `text` | não | quem gerou (`migrator`, `backup`) |
| `payload` | `bytea` | não | o arquivo original inteiro, byte a byte |

### `v_student_progress` (view)

```sql
CREATE OR REPLACE VIEW "curso-musica".v_student_progress AS
SELECT s.id AS student_id,
       COALESCE(max(a.module_id) FILTER (WHERE a.passed), 0)::smallint AS highest_passed_module,
       COALESCE(max(a.recorded_at), s.created_at) AS updated_at
  FROM "curso-musica".student s
  LEFT JOIN "curso-musica".module_attempt a ON a.student_id = s.id
 GROUP BY s.id, s.created_at;
```

## 6. DDL

```sql
CREATE SCHEMA IF NOT EXISTS "curso-musica";

CREATE TABLE IF NOT EXISTS "curso-musica".student (
    id           bigint      GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    username     text        NOT NULL UNIQUE
                             CHECK (username = lower(username)
                                    AND length(username) BETWEEN 3 AND 24),
    display_name text        NOT NULL,
    salt         text        NOT NULL DEFAULT '',
    hash         text        NOT NULL DEFAULT '',
    iterations   integer     NOT NULL DEFAULT 0,
    created_at   timestamptz NOT NULL DEFAULT now()
);

CREATE TABLE IF NOT EXISTS "curso-musica".module_attempt (
    id          bigint      GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    student_id  bigint      NOT NULL
                            REFERENCES "curso-musica".student (id) ON DELETE CASCADE,
    module_id   smallint    NOT NULL CHECK (module_id BETWEEN 1 AND 20),
    passed      boolean     NOT NULL,
    source      text        NOT NULL DEFAULT 'gate',
    recorded_at timestamptz NOT NULL DEFAULT now()
);

CREATE INDEX IF NOT EXISTS module_attempt_student_idx
    ON "curso-musica".module_attempt (student_id);

CREATE TABLE IF NOT EXISTS "curso-musica".exercise_progress (
    student_id  bigint      NOT NULL
                            REFERENCES "curso-musica".student (id) ON DELETE CASCADE,
    exercise_id text        NOT NULL CHECK (exercise_id LIKE 'EX-%'),
    accuracy    smallint    NOT NULL CHECK (accuracy BETWEEN 0 AND 100),
    updated_at  timestamptz NOT NULL DEFAULT now(),
    PRIMARY KEY (student_id, exercise_id)
);

CREATE TABLE IF NOT EXISTS "curso-musica".app_setting (
    key        text        PRIMARY KEY,
    value      text        NOT NULL,
    updated_at timestamptz NOT NULL DEFAULT now()
);

CREATE TABLE IF NOT EXISTS "curso-musica".settings_snapshot (
    id       bigint      GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    taken_at timestamptz NOT NULL DEFAULT now(),
    source   text        NOT NULL,
    payload  bytea       NOT NULL
);
```

## 7. Índices — um por consulta real

Consultas que o código faz hoje (`Source/Data/ProgressDatabase.cpp`):

| # | SQL | Índice que serve |
|---|---|---|
| 1 | `SELECT highest_passed_module … WHERE student_id = $1` | `v_student_progress` → `module_attempt_student_idx` |
| 2 | `INSERT INTO progress … ON CONFLICT (student_id)` | deixa de existir (view) |
| 3 | `INSERT INTO module_result (student_id, module_id, passed)` | PK de `module_attempt` |
| 4 | `INSERT INTO exercise_result … ON CONFLICT (student_id, exercise_id)` | PK de `exercise_progress` |
| 5 | `SELECT accuracy … WHERE student_id = $1 AND exercise_id = $2` | PK de `exercise_progress` |
| 6 | `SELECT exercise_id, accuracy … WHERE student_id = $1` | prefixo da PK de `exercise_progress` |
| 7 | `DELETE FROM <tabela> WHERE student_id = $1` | FK + `module_attempt_student_idx` (o cascade precisa dele) |
| 8 | resolver `student.id` pelo nome no arranque | `student_username_key` (UNIQUE) |

Índices criados: 3 PKs + 1 UNIQUE + 1 secundário. **Nenhum índice sobra** e
nenhuma consulta fica sem caminho.

Índices que eu **não** criaria agora (e o gatilho para criar):

| Índice | Só quando |
|---|---|
| `module_attempt (student_id, recorded_at DESC)` | existir tela de histórico de gates |
| `module_attempt (student_id) WHERE passed` | o volume passar de ~10⁴ linhas e a view pesar |
| `exercise_progress (student_id, updated_at DESC)` | existir relatório "exercícios recentes" |

## 8. Migração do schema atual (v1 → v2)

**Implementada.** Roda no `ensureSchema()` (idempotente) e, para o arquivo local,
no `CursoMusicaMigrator` (seção 11).

```sql
-- 1. contas: o nome sai de qualquer uma das três tabelas antigas
INSERT INTO "curso-musica".student (username, display_name)
SELECT DISTINCT student_id, student_id FROM "curso-musica".progress
UNION
SELECT DISTINCT student_id, student_id FROM "curso-musica".module_result
UNION
SELECT DISTINCT student_id, student_id FROM "curso-musica".exercise_result
ON CONFLICT (username) DO NOTHING;

-- 2. gates (uma vez; o NOT EXISTS evita duplicar se rodar de novo)
INSERT INTO "curso-musica".module_attempt (student_id, module_id, passed, recorded_at)
SELECT s.id, m.module_id, m.passed, m.recorded_at
  FROM "curso-musica".module_result m
  JOIN "curso-musica".student s ON s.username = m.student_id
 WHERE NOT EXISTS (
       SELECT 1 FROM "curso-musica".module_attempt a
        WHERE a.student_id = s.id
          AND a.module_id  = m.module_id
          AND a.recorded_at = m.recorded_at);

-- 3. última tentativa por exercício
INSERT INTO "curso-musica".exercise_progress (student_id, exercise_id, accuracy, updated_at)
SELECT s.id, e.exercise_id, e.accuracy, e.recorded_at
  FROM "curso-musica".exercise_result e
  JOIN "curso-musica".student s ON s.username = e.student_id
ON CONFLICT (student_id, exercise_id) DO UPDATE
   SET accuracy = EXCLUDED.accuracy, updated_at = EXCLUDED.updated_at;
```

As três tabelas antigas (`progress`, `module_result`, `exercise_result`) **não**
são removidas por esta versão: o `ensureSchema()` as lê quando existem e deixa
como estão. Removê-las exige uma versão posterior (publicar v2 → confirmar que
ninguém está na v1 → `DROP TABLE`).

### Impacto no código (implementado)

| Arquivo | Mudança |
|---|---|
| `Source/Data/ProgressDatabase.*` | resolve `student.id` com `INSERT … ON CONFLICT … RETURNING id` e usa `bigint` em todas as consultas |
| `Source/Data/DataStore.h` | a interface que o resto do app enxerga (contas, progresso, preferências) |
| `Source/Data/PostgresDataStore.*` | implementação central: cache + uma thread de escrita + uma conexão só de leitura |
| `Source/Data/LocalDataStore.*` | implementação em arquivo (modo local e testes) |
| `Source/Course/ProgressStore.*` | mesma API; agora só fala com o `DataStore` |
| `tools/migrator/Migrator.cpp` | leva o arquivo antigo para o banco e devolve os bytes (`--export`) |
| `tests` | integração confere cascade, view, snapshot byte a byte e o `PostgresDataStore` |

## 9. O que fica fora do modelo (de propósito)

| Fora | Motivo |
|---|---|
| Notas tocadas nota a nota (`note_event`), tentativas por desafio (`attempt`) | não são gravadas hoje; só entram se a avaliação de improvisação passar a exigir auditoria nota a nota (REQ-010) |
| Áudio, espectro, leituras do afinador | efêmeros; nunca saem da memória |
| Senha em claro | não existe em lugar nenhum; o banco guarda salt + digest (ADR 0009/0010) |
| Tabela `exercise` (catálogo) | o catálogo é compilado (ADR 0005); copiá-lo para o banco criaria uma segunda fonte de verdade |
| UUID como PK | não há escrita distribuída; `bigint` identity é menor e localizado |
| `citext` para `username` | exigiria extensão; `CHECK (username = lower(username))` resolve sem dependência |

## 10. Trade-off da view

`v_student_progress` elimina a coluna duplicada `progress.highest_passed_module`,
mas muda a garantia de "monotônico" para "derivado do histórico". Dois efeitos
que precisam estar ditos:

1. Um build de teste com `TEST_UNLOCK_ALL` libera módulos **sem** gravar gate:
   o `unlockAll` é só memória e nunca chega ao banco (o que é o correto — build
   de teste não pode contaminar o progresso real).
2. Se o histórico crescer muito, a view vira o gargalo → nesse momento se
   materializa numa tabela, mantida na **mesma transação** do insert (ou por
   trigger). O gatilho está na seção 7.

## 11. Migrador (`CursoMusicaMigrator`)

Fica no mesmo diretório do instalador e dentro da pasta de instalação
(`instalador/CursoMusicaMigrator.exe`). O instalador roda ele sozinho quando
acha um `CursoMusica.settings` antigo; também serve para rodar à mão:

```bash
# importa o arquivo do app (ou um caminho explícito) para o banco
CursoMusicaMigrator --settings "C:/Users/<voce>/AppData/Roaming/CursoMusica/CursoMusica.settings" \
    --host localhost --port 5432 --user cursomusica --database curso-musica --schema curso-musica

# só relata, não grava
CursoMusicaMigrator --dry-run --settings ...

# devolve o último snapshot ao formato original (byte a byte)
CursoMusicaMigrator --export CursoMusica.settings --host ... 
```

Sem `PGPASSWORD`/`pgpass`, o migrador pede a senha no terminal (sem eco) quando
o terminal é interativo; ela não é gravada. O instalador roda sem terminal e
continua usando `PGPASSWORD`/`pgpass`.

Garantias do migrador:

| Garantia | Como |
|---|---|
| Nenhuma senha é lida nem recalculada | salt, digest e custo são copiados como estão |
| Nada é perdido | o arquivo inteiro vai para `settings_snapshot.payload` (`bytea`) |
| Reexecutável | contas são UPSERT; gates usam `NOT EXISTS`; acertos são UPSERT |
| Reversível | `--export` escreve o snapshot; conferido com `cmp` (idêntico) |
| Não destrutivo | o arquivo original não é apagado (`--archive` renomeia, se pedido) |

Códigos de saída: `0` ok, `1` conexão/schema, `2` nada a importar.
