# DATA — CursoMusica

Dono: **data-engineer**. Inventário de dados, schema, pipeline e governança.
Restrição dura: **nada de I/O na thread de áudio** (`AGENTS.md` §1).

## Inventário de dados

| Entidade / evento | Classificação | Retenção | Base legal |
|---|---|---|---|
| Sessão de estudo (início/fim, duração) | interna | local, até o usuário apagar | legítimo interesse / consentimento |
| Leituras do afinador (frequência, cents) | interna (pode revelar áudio) | efêmera / agregada | consentimento |
| Configuração de áudio (dispositivo, buffer, plugins) | interna | local, persistente | execução do serviço |
| Progresso do curso (lições concluídas) | interna | local, persistente | consentimento |
| Dado pessoal (nome, e-mail) | **pessoal** | não coletar nesta fase | — |

Regra: nada de dado pessoal é coletado nesta fase. Se um dia for, precisa de
opt-in explícito e anonimização antes de sair da máquina.

## Schema (proposto — migração versionada)

Armazenamento local (desktop): um único arquivo SQLite em `Source/Data/`.

| Tabela | Colunas | Chaves | Versão |
|---|---|---|---|
| `session` | id, started_at, ended_at, device_name | PK id | v1 |
| `tuner_sample` | id, session_id, hz, cents, at | PK id, FK session_id | v1 |
| `settings` | key, value | PK key | v1 |

Migração v1 inicial; toda mudança vem com rollback documentado.

## Pipeline (ETL/ELT)

- **Extract:** eventos publicados por um FIFO lock-free drenado por um worker
  (nunca no callback de áudio).
- **Transform:** funções puras e testáveis (ex.: agregação de tempo de prática,
  normalização de cents).
- **Load:** gravação idempotente no SQLite local; re-executar não duplica.
- **Serve:** views agregadas (tempo por dia, progresso por lição) para BI local e
  para o futuro modelo de IA (ex.: detectar erro recorrente).

## Governança

- Campos pessoais: nenhum nesta fase. Se introduzidos → cifrar ou anonimizar,
  com base legal registrada aqui antes de qualquer coleta.
- Telemetria (se houver) é **opt-in** e sai agregada/anonimizada.
- Retenção: o usuário pode apagar os dados locais; o app oferece essa ação.

## Pendências

- Pipeline ainda não implementado (depende de M2/M5 no `docs/PLAN.md`).
- Decisão de telemetria (D3) pendente com o PM.

---

# Medição e progressão (REQ-009, REQ-002, REQ-010)

Todo processo do sistema é mensurado (REQ-009). O aluno passa de módulo com
**≥ 90% de acerto**; a progressão é **linear** e **baseada em níveis**
(ADR 0003). Tudo é local, determinístico e auditável.

## Schema adicional (migração v2)

| Tabela | Colunas | Chaves | Versão |
|---|---|---|---|
| `module` | id, level, title, explanation_ref | PK id, UNIQUE level | v2 |
| `challenge` | id, module_id, kind, prompt_ref | PK id, FK module_id | v2 |
| `attempt` | id, challenge_id, started_at, ended_at, score, passed | PK id, FK challenge_id | v2 |
| `note_event` | id, attempt_id, at, hz, pitch_class, cents, verdict | PK id, FK attempt_id | v2 |
| `pattern_use` | id, attempt_id, pattern_ref, detected | PK id, FK attempt_id | v2 |
| `link_use` | id, attempt_id, link_ref, opened | PK id, FK attempt_id | v2 |
| `module_result` | module_id, attempts, hits, accuracy, gate_passed, passed_at | PK module_id | v2 |

`verdict` ∈ {repouso, tensão_pedida, tensão_não_pedida, erro, passagem}.

## Cálculo do gate (determinístico)

```
accuracy(module) = hits / attempts          # por módulo, sobre os desafios
gate_passed      = accuracy >= 0.90
```

Regras de integridade:

- `attempts` só conta tentativas válidas (mínimo de tentativas por desafio,
  definido com o musician) — evita "1 acerto em 1 = 100%".
- `passed` por tentativa é derivado da classificação das notas
  (`docs/MUSIC.md`), nunca de opinião.
- O gate é recalculado a cada tentativa; o histórico é imutável (append-only).
- **Modo de teste (REQ-013):** quando o override está ativo, `module_result`
  ignora o gate para fins de *acesso*, mas o cálculo real continua registrado.

## Pipeline de dados (local, fora da thread de áudio)

- **Extract:** o motor de avaliação publica eventos de nota em um FIFO
  lock-free; um worker drena. Nada é persistido no callback de áudio.
- **Transform:** funções puras — classificação repouso/tensão, agregação de
  acurácia, detecção de uso de pattern.
- **Load:** gravação idempotente no SQLite local.
- **Serve:** views `v_module_accuracy`, `v_progress`, `v_weak_notes` para a UI de
  progresso e para o relatório do aluno.

## Governança e privacidade

- As notas tocadas são dado do aluno; ficam **locais** e são apagáveis pelo
  usuário (LGPD). Nenhum dado pessoal é coletado nesta fase.
- Telemetria de "link estudado" é **local** e opt-in; sem consentimento, o
  critério de link (REQ-010) é registrado mas não enviado a lugar algum.
- Retenção: o usuário pode limpar o histórico de tentativas.

---

# Gate de andamento (metrônomo) — migração v3 (REQ-015)

Segundo eixo de gate (ADR 0004): além da acurácia, o aluno precisa **atingir o
BPM meta** para avançar. O BPM vem do metrônomo do próprio app.

## Schema adicional (migração v3)

| Tabela / coluna | Descrição | Versão |
|---|---|---|
| `challenge.target_bpm` | BPM meta do desafio (definido pelo musician) | v3 |
| `attempt.achieved_bpm` | maior BPM em que o aluno executou o desafio dentro da tolerância | v3 |
| `tempo_sample` (id, attempt_id, bpm, on_grid_ratio, at) | amostras de alinhamento à grade | v3 |
| `module_result.bpm_passed` | se o BPM meta do módulo foi atingido | v3 |

## Cálculo do gate de andamento

```
target_bpm(module)  = 60..140               # sobe progressivamente (ver MUSIC.md)
target_grid(module) = 0.75..0.82            # módulos 1–14: faixa de estudo
target_grid(module) = 0.82..0.90            # módulos 15–20: rampa progressiva
target_grid(module) = 0.90                  # módulos 21+: performance

bpm_passed(module) = achieved_bpm >= target_bpm AND on_grid_ratio >= target_grid(module)
gate_passed(module) = accuracy >= 0.90 AND bpm_passed
```

Regras:

- **Tanto o BPM meta quanto o alvo de `on_grid_ratio` crescem com o módulo.**
  Nada de salto para uma velocidade não construída: o aluno constrói o tempo
  junto com o currículo (60 → 140 BPM; +4 BPM por módulo do 15 ao 20).
- O alvo de `on_grid_ratio` reflete a pedagogia: primeiro a precisão rítmica com
  respiração (75–82%), depois a precisão de performance (90%).
- `achieved_bpm` só conta se `on_grid_ratio` atingir o alvo do módulo.
- Síncope brasileira (bossa/samba) exige que a grade modele o deslocamento —
  senão o aluno é penalizado por tocar certo (ver `docs/MUSIC.md`, R-13).
- O BPM é medido contra o metrônomo interno, o que torna o resultado
  determinístico.
- Continua valendo: histórico append-only; override de teste (REQ-013) libera
  acesso mas não altera os dois cálculos.

---

# Progresso em PostgreSQL — migração v4 (ADR 0006)

Pedido do cliente: "o progresso seja salvo, conecte o sistema ao banco de dados
PostgreSQL, porta 5432, schema `curso-musica`". O `ProgressStore` passa a
**espelhar** o progresso em um banco PostgreSQL, além do registro local. O
banco é opcional: sem `libpq` no build, ou sem banco no ar, o app funciona
localmente (offline-first).

## Schema (migração v4)

Banco: PostgreSQL, porta **5432** por padrão. Schema: **`curso-musica`** por
padrão (configurável por `CURSOMUSICA_PG_SCHEMA`).

| Tabela | Colunas | Chaves | Versão |
|---|---|---|---|
| `progress` | student_id, highest_passed_module, updated_at | PK student_id | v4 |
| `module_result` | id, student_id, module_id, passed, recorded_at | PK id | v4 |

Regras de integridade:

- `progress.highest_passed_module` é **monotônico**: o `UPSERT` usa
  `GREATEST(atual, novo)`, então um write atrasado ou fora de ordem nunca
  regride o progresso.
- `module_result` é **append-only** (auditoria e base para BI). Nada de
  `UPDATE`/`DELETE` pela aplicação.
- As duas tabelas são criadas de forma **idempotente**
  (`CREATE ... IF NOT EXISTS`), incluindo o próprio schema
  (`CREATE SCHEMA IF NOT EXISTS "curso-musica"`).
- O identificador de aluno (`student_id`) é o `CURSOMUSICA_PG_STUDENT`
  (default `local`); **não é dado pessoal** nesta fase.

## Configuração (variáveis de ambiente)

| Variável | Papel | Default |
|---|---|---|
| `PGHOST` | host do banco; **sem ele não há tentativa remota** | (vazio) |
| `PGPORT` | porta | `5432` |
| `PGUSER` | usuário | (vazio) |
| `PGPASSWORD` | senha (nunca logada, nunca versionada) | (vazio) |
| `PGDATABASE` | banco | (vazio) |
| `CURSOMUSICA_PG_SCHEMA` | schema | `curso-musica` |
| `CURSOMUSICA_PG_STUDENT` | id do aluno | `local` |
| `CURSOMUSICA_PG_DISABLE` | força modo local | (desligado) |

Os mesmos campos **não secretos** (host, porta, usuário, banco, schema e o
ligar/desligar) podem ser guardados pela janela **Configurações → Banco de
dados…** no `CursoMusica.settings`; nesse caso valem sobre o ambiente. A **senha
nunca** é guardada ali (`docs/SECURITY.md`).

## Pipeline (offline-first, fora da thread de áudio)

- **Extract:** `ProgressStore::recordGateResult` enfileira o resultado (thread de
  UI, sem rede).
- **Transform:** o merge local×remoto escolhe o **maior** `highest_passed_module`
  e o propaga para os dois lados, convergindo sem perder progresso.
- **Load:** `UPSERT` idempotente no PostgreSQL, numa **thread dedicada**
  (`ProgressStore::SyncThread`); a thread de áudio nunca toca o banco
  (`AGENTS.md` §1). No encerramento há um flush final de melhor esforço.
- **Serve:** consultas diretas às tabelas (`progress`, `module_result`,
  `exercise_result`) para relatório e suporte; views agregadas ficam para M2/M5.

## Aproveitamento por exercício — migração v5

Pedido do cliente: ao reabrir um exercício já realizado, mostrar a **última
percentagem de acertos**. O `ProgressStore` passa a guardar, por exercício, o
resultado da última tentativa.

| Tabela | Colunas | Chaves | Versão |
|---|---|---|---|
| `exercise_result` | student_id, exercise_id, accuracy, recorded_at | PK (student_id, exercise_id) | v5 |

Regras de integridade:

- Uma linha por **(aluno, exercício)**: o `UPSERT` grava a **última**
  tentativa, que é exatamente o que o cliente pediu ("última percentagem", não
  "melhor percentagem").
- `accuracy` é um inteiro de **0 a 100** (o app arredonda e limita antes de
  gravar).
- Local-first: o mesmo valor é guardado no `PropertiesFile`
  (chave `exercise/<id>`) e espelhado no banco na thread de sincronização. Ao
  abrir um exercício, a UI lê o valor local; se este perfil nunca o fez aqui, o
  valor vindo do banco (feito em outra máquina) é mesclado no `connect`.
- O `exercise_id` é o identificador estável do exercício no catálogo
  (`Exercise::id`); não é dado pessoal.

## Armazenamento central — migração v6 (ADR 0010)

Pedido do cliente: **centralizar** os dados no PostgreSQL, com um **migrador**
ao lado do instalador e com os dados podendo ser guardados como **array de
bytes** e devolvidos ao formato original.

| Objeto | Colunas | Chaves | Versão |
|---|---|---|---|
| `student` | id, username, display_name, **salt, hash, iterations**, created_at | PK id, UK username | v6 |
| `module_attempt` | id, student_id, module_id, passed, **source**, recorded_at | PK id, FK student | v6 |
| `exercise_progress` | student_id, exercise_id, accuracy, updated_at | PK (student_id, exercise_id) | v2 |
| `app_setting` | key, value, updated_at | PK key | v6 |
| `settings_snapshot` | id, taken_at, source, **payload bytea** | PK id | v6 |
| `v_student_progress` | student_id, highest_passed_module, updated_at | view | v2 |

Regras:

- **Contas no banco**: o digest da senha (PBKDF2-HMAC-SHA256) vai como está —
  o migrador **não** recalcula nada e nunca vê a senha (ADR 0009).
- **`source`** em `module_attempt`: `gate` (o aluno tocou) ou `migrated` (o
  migrador reconstruiu o "módulo mais alto" que a v1 guardava sem histórico).
- **Preferências** (`tuner/referenceHz`, `audio/deviceSelection`, `vst3…`) vão
  para `app_setting` como chave/valor; o XML do dispositivo/plugin vai literal.
- **Array de bytes**: o arquivo antigo inteiro é guardado em
  `settings_snapshot.payload` (`bytea`); `CursoMusicaMigrator --export` escreve
  esse blob de volta e o resultado é **idêntico byte a byte** ao original
  (verificado com `cmp`).
- **Migração idempotente e não destrutiva**: contas e acertos são UPSERT, gates
  usam `NOT EXISTS`, e o arquivo original não é apagado.
- O que fica na máquina é só o `CursoMusica.bootstrap` (modo, endereço do
  servidor e sessão) — nenhum dado do aluno.

## Governança

- **Nada de dado pessoal** nesta fase: `student_id` é um rótulo local.
- Credenciais vêm **só do ambiente**; ver `docs/SECURITY.md`.
- Como ligar o banco (Windows/Linux, inclusive PostgreSQL 18): `docs/POSTGRESQL.md`; script pronto em `tools/setup_postgres.sh`.
- O modo local continua existindo (sem servidor); no modo central o banco **é**
  o armazenamento (ADR 0010). Comportamento antigo, mantido só como referência:
  o app continua **local-first**: o banco é espelho, não dependência de
  execução. `main` e o instalador permanecem funcionais sem banco.
