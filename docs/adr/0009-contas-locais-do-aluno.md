# ADR 0009 — Contas locais do aluno (usuário + senha)

- **Status:** aceita (2026-11-17)
- **Decisão de:** architect + security-engineer + developer
- **Requisito:** REQ-025

## Contexto

O app precisa de uma **tela de login** e de uma **tela de cadastro** com apenas
nome de usuário, senha e confirmação de senha. O cliente foi explícito: **nada
além disso** (sem e-mail, telefone, nome completo, data de nascimento). A
finalidade do software não exige identificar a pessoa.

Duas necessidades reais motivam a conta:

1. **Progresso por aluno.** O `ProgressStore` guarda gate, módulo liberado e o
   aproveitamento de cada exercício. Numa máquina compartilhada, dois alunos não
   podem escrever no mesmo registro.
2. **Nome da linha no espelho PostgreSQL** (ADR 0006). O `student_id` já existe
   no schema; hoje ele vem de `CURSOMUSICA_PG_STUDENT` e é o mesmo para todos.

Não existe servidor de identidade, nem conta central: o app é desktop,
local-first e funciona offline.

## Decisão

### 1. A conta é local; a senha nunca é armazenada

`Source/Data/UserAccounts.*` guarda, no `PropertiesFile` compartilhado
(`AppSettings`, ADR 0006/2026-11-16), por usuário:

```
auth/users/<usuário-canônico>/salt        Base64 de 16 bytes aleatórios
auth/users/<usuário-canônico>/hash        Base64 do PBKDF2-HMAC-SHA256
auth/users/<usuário-canônico>/iterations  custo usado ao gravar
auth/users/<usuário-canônico>/display     grafia digitada (só para exibir)
auth/lastUser                             último usuário (pré-preenche o login)
auth/currentUser                          sessão atual
```

- **PBKDF2-HMAC-SHA256**, 120 000 iterações, digest de 256 bits, salt aleatório
  por conta (`juce::Random::getSystemRandom`). Duas contas com a mesma senha
  produzem digests diferentes.
- O custo fica **gravado com o digest**, então subir o padrão no futuro não
  invalida as contas antigas.
- A comparação do digest é **em tempo constante**.
- **Nada de senha em claro** em arquivo, log, mensagem de erro ou no espelho
  PostgreSQL. O `hash` é calculado com `juce::SHA256` (módulo
  `juce_cryptography` do JUCE, sem dependência nova de terceiros).
- **Sem recuperação de senha** nesta fase: não há e-mail. Quem esquecer a senha
  cria outra conta; o registro antigo continua na máquina.

### 2. O nome de usuário é a chave, não um dado pessoal

- 3–24 caracteres, letras sem acento, números, ponto, hífen e sublinhado.
- Comparação **sem diferenciar maiúsculas de minúsculas** (`canonical()`), para
  que `Ana` e `ana` não virem duas contas com dois progressos.
- É o identificador que nomeia a linha no banco (`config.student`).

### 3. Progresso por conta, sem quebrar o registro existente

`ProgressStore` ganhou um parâmetro de perfil:

| Perfil | Chaves locais | Linha no banco |
|---|---|---|
| vazio (legado, testes) | `course/highestPassedModule`, `exercise/<id>` | `student` do ambiente |
| `"ana"` | `user/ana/course/highestPassedModule`, `user/ana/exercise/<id>` | `ana` |

Assim duas contas na mesma máquina **não compartilham** progresso, e o registro
antigo (feito antes do login existir) continua legível no modo sem perfil.

### 4. O gate de login

`MainComponent` abre com `LoginComponent` cobrindo a janela e desabilita os
botões de estudo (Módulos, Afinador, Configurações) até haver sessão. O
cabeçalho passa a mostrar **`Aluno: <usuário>`** e **Sair**; sair destrói os
overlays ligados ao perfil anterior, para que o próximo login leia o registro
certo.

## Alternativas descartadas

| Alternativa | Por quê não |
|---|---|
| Conta no PostgreSQL (servidor de identidade) | Exigiria o app online para entrar; o produto é local-first e o banco é opcional |
| Guardar a senha com hash simples (SHA-256 do texto) | Sem salt/custo, um vazamento do arquivo permite ataque de dicionário |
| Criptografia simétrica com chave no binário | Chave no binário não é segredo; não protege nada |
| Login com e-mail / OAuth | Dado pessoal desnecessário para a finalidade (pedido explícito do cliente) |
| Sem senha (só "perfil" com nome) | O cliente pediu explicitamente **senha** e **confirmação de senha** |

## Consequências

- A cópia do `CursoMusica.settings` não revela senhas, mas **revela os nomes de
  usuário** e o progresso — dado não sensível nesta fase (`docs/SECURITY.md`).
- O login roda na message thread e custa ~0,1–0,3 s por tentativa (PBKDF2 com
  120 000 iterações): é o preço de tornar o ataque de dicionário caro. Nada roda
  na thread de áudio.
- Não há bloqueio por tentativas nesta fase: o app é local e o atacante já tem o
  arquivo. Registrado como follow-up em `docs/RISKS.md` se o cenário mudar.
- Testes usam 1 000 iterações (`setIterationsForTesting`) para não pesar a
  suíte; o valor usado fica gravado por conta.
