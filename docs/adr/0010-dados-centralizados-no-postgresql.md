# ADR 0010 — Dados centralizados no PostgreSQL (e o migrador)

- **Status:** aceito
- **Data:** 2026-11-17
- **Decisores:** architect, data-engineer, developer, security-engineer
- **Substitui parcialmente:** ADR 0006 (o PostgreSQL deixa de ser espelho opcional
  e passa a ser o armazenamento autoritativo)
- **Relacionado:** ADR 0005 (catálogo compilado), ADR 0009 (contas locais),
  REQ-026, `docs/DATA-MODEL.md`

## Contexto

Até aqui o app gravava tudo num arquivo local (`CursoMusica.settings`, XML
chave-valor) e o PostgreSQL era um **espelho opcional** do progresso (ADR 0006).
Três consequências indesejadas:

1. **Dado preso na máquina.** Trocar de computador perdia contas, progresso e
   preferências; duas máquinas não compartilham nada.
2. **Formato espalhado.** Conta, progresso, preferências e cache de plugins
   viviam no mesmo mapa chave-valor, sem integridade referencial (o
   `student_id` era `TEXT` repetido em três tabelas, sem FK).
3. **Espelho mentiroso.** O local "mandava" e o banco era reconstruível — o que
   nunca aconteceu de fato: o reconcile só rodava quando o app abria.

O cliente pediu explicitamente: **centralizar o armazenamento no PostgreSQL**,
com um **migrador** no mesmo diretório do instalador levando os dados antigos, e
com os dados podendo ser guardados como **array de bytes** e devolvidos ao
formato original quando necessário.

## Decisão

1. **O PostgreSQL é a fonte de verdade** quando o app está configurado para ele.
   O schema `curso-musica` guarda contas, progresso, preferências e o snapshot
   do arquivo antigo.
2. **Uma interface única** (`data::DataStore`) esconde o armazenamento do resto
   do app. Duas implementações: `PostgresDataStore` (central) e
   `LocalDataStore` (arquivo, para o modo local e para os testes).
3. **Na máquina fica só o `CursoMusica.bootstrap`**: o modo (`postgres`/`local`),
   o endereço do servidor e a sessão (quem está logado nesta máquina). Nada de
   dado do aluno.
4. **O migrador** (`CursoMusicaMigrator`) lê o `CursoMusica.settings` antigo e
   grava no banco — contas (com salt/digest/custo, sem recalcular nada), gates,
   acertos e preferências — e guarda o **arquivo inteiro como `bytea`**
   (`settings_snapshot`), com `--export` devolvendo o arquivo idêntico.
5. **O instalador** configura o modo `postgres`, garante banco/schema e roda o
   migrador quando encontra um arquivo antigo; o migrador fica no mesmo
   diretório do instalador e dentro da pasta de instalação.

## Modelo (resumo)

```
student(id, username UNIQUE, display_name, salt, hash, iterations, created_at)
module_attempt(id, student_id FK CASCADE, module_id 1..20, passed, source, recorded_at)
exercise_progress(student_id FK, exercise_id, accuracy 0..100, updated_at)   PK(student_id, exercise_id)
app_setting(key PK, value, updated_at)
settings_snapshot(id, taken_at, source, payload bytea)
v_student_progress(student_id, highest_passed_module, updated_at)            -- view
```

`source` em `module_attempt` separa o que o aluno tocou (`gate`) do que o
migrador reconstruiu (`migrated`) — o histórico não mente sobre a origem.

## Por que não um blob único

Guardar o arquivo inteiro num `bytea` e pronto (uma linha, uma coluna) seria mais
simples, mas:

- não permite consulta por aluno, por módulo ou por exercício;
- não tem integridade referencial (apagar conta não apaga progresso);
- obriga o app a ler/escrever o arquivo inteiro para mudar uma preferência.

O `bytea` fica **só** no snapshot, onde ele é exatamente o que se quer: um
arquivo opaco para voltar ao formato antigo.

## Tempo real

A thread de áudio não toca em nada disto (§1 do `AGENTS.md`). O `DataStore`
escreve por uma **thread de escrita** própria (fila FIFO) e lê por uma segunda
conexão, só da message thread — um `PGconn` não pode ser usado por duas threads
ao mesmo tempo (foi o bug encontrado e corrigido na implementação: a leitura
preguiçosa do perfil dividia a conexão com o escritor e travava).

## Consequências

**Boas**

- Dado do aluno sobrevive à máquina; duas máquinas apontando para o mesmo
  servidor veem o mesmo progresso.
- Integridade real (FK + cascade + CHECK) e uma consulta por caso de uso.
- O formato antigo não se perde: snapshot em `bytea` + `--export` byte a byte.
- O modo local continua existindo (desenvolvimento, máquina sem servidor,
  suíte de testes), pela mesma interface.

**Custos**

- O app **precisa** do servidor para funcionar no modo central: sem conexão,
  ele avisa e não grava (não há mais cache local de progresso).
- O instalador passa a depender de `psql`/PowerShell para configurar o banco.
- Duas conexões por app (leitura + escrita).

## Alternativas descartadas

| Alternativa | Por que não |
|---|---|
| Continuar local-first com espelho | era o estado anterior; o cliente pediu centralização |
| Guardar tudo num único `bytea` | ver "Por que não um blob único" |
| SQLite compartilhado em pasta de rede | corrupção com múltiplos clientes; não é o que o cliente pediu |
| Recalcular o hash da senha na migração | exigiria a senha em claro, que não existe |
| Uma conexão só, com lock | serializa a UI atrás do I/O de rede |
