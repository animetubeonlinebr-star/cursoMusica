# Registro de licks reais

Fonte de verdade para **substituir, um a um, os licks fictícios** que o catálogo
usa hoje (`Source/Course/ModuleCatalog.cpp`, campo `CourseModule::licks`). Cada
registro aqui é um lick que o aluno deve ouvir e tocar de verdade — o fictício é
apenas o marcador provisório.

> Regra: **nada entra no catálogo antes de estar registrado aqui.** O registro
> guarda o material bruto (tab, notas, referência, trecho) para que a troca no
> código seja mecânica e auditável.

## 1. Como o catálogo usa um lick hoje

| Campo (`Lick`) | Uso no app |
|---|---|
| `id` | `LK-<módulo>.<tópico>` — é a chave citada pelos exercícios (`Exercise::lickId`) |
| `title` | nome curto exibido no painel de prática |
| `guitarist` | link de estudo (REQ-007) |
| `patternId` | pattern do curso; conferido por `course::patternSignatureHolds` |
| `tab` | **uma corda só** (`e|--5-8-...--|`), conferida nota a nota contra `notes` |
| `notes` | sequência MIDI que o app toca e cobra do aluno |
| `source` | apostila curada (REQ-006) |
| `referenceSong` / `referenceNote` | referência de escuta (mesmo vocabulário, frase diferente) |
| `referenceExcerptPending` | `true` enquanto o trecho (faixa + intervalo de tempo) não está mapeado |

**Limitação conhecida:** `Lick::tab` é uma única linha. Licks reais de várias
cordas (como os do Guthrie Govan abaixo) exigem evoluir o modelo para
`tabLines` (uma linha por corda) e ajustar as asserções de tab em
`testModule11/12/13` — trabalho a fazer quando o primeiro lick multi-corda for
promovido ao catálogo.

## 2. Inventário dos licks fictícios (a substituir)

28 licks, todos marcados como provisórios:

| Módulo | Licks | Tópicos |
|---|---|---|
| 11 — Referências de escalas e domínio do braço | `LK-11.A` … `LK-11.J` | 10 |
| 12 — Arpejos, vocabulário e cultura de frases | `LK-12.A` … `LK-12.J` | 10 |
| 13 — Intenções e abordagens melódicas | `LK-13.A` … `LK-13.H` | 8 |

Ao promover um lick real, o id permanece (`LK-13.E` continua `LK-13.E`) e mudam
`title`, `tab`, `notes`, `referenceSong`, `referenceNote` e
`referenceExcerptPending` (que passa a `false`).

## 3. Template de registro

Copie o bloco e preencha. Campos em branco ficam como `—` até serem resolvidos.

```md
### LK-<módulo>.<tópico> — <título curto>

- **Guitarrista / música:** <nome> — "<faixa>" (<álbum>, <ano>)
- **Trecho:** <mm:ss> a <mm:ss>  (compasso <n> ao <n>)
- **Sonoridade / intenção:** <ex.: frígio espanhol sobre Am – Bb – E7>
- **Base do exercício:** <H?> · <C?> (ver `docs/MUSIC.md` §11.7)
- **BPM de referência:** <n>
- **Pattern do curso:** <PTN-...>
- **Apostila de origem:** <pdf-...>

Tab (uma linha por corda, como recebido):

```
e|--...--|
B|--...--|
G|--...--|
D|--...--|
A|--...--|
E|--...--|
```

Notas na ordem tocada (nome + oitava): <ex.: B3 D4 F#4 A4>

- **Registrado por / data:** <quem> · <aaaa-mm-dd>
- **Status:** bruto · revisado (músico) · no catálogo
```

## 4. Registros

<!-- Licks reais recebidos do cliente entram aqui, na ordem em que chegarem. -->
