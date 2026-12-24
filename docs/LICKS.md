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

### LK-REAL-01 — Frase de abertura sobre `Bm7 | D9` (Guthrie Govan)

> Id provisório: o definitivo (`LK-<módulo>.<tópico>`) é atribuído quando o
> músico decidir qual lick fictício este substitui.

- **Guitarrista / música:** Guthrie Govan — "Wonderful Slippery Thing" (*Erotic Cakes*, 2006)
- **Trecho:** 0:04 a 0:06 (início do tema; compassos a confirmar)
- **Sonoridade / intenção:** menor com sétima sobre `Bm7` (F#, A, B, D = 5ª, 7ª, 1ª, 3ª), passando por G (11ª) e A# (7ª maior, cromatismo de aproximação); a segunda frase pousa em `D9` (D, F#, A, C, E) com C# (7ª maior) e B (13ª) como cores de passagem. Terceiro compasso: `E D E` na 5ª corda (dominante do centro, preparando o que vem).
- **Base do exercício:** a definir (candidatos: centro estático `Bm7` ou vamp `Bm7 – D9`)
- **BPM de referência:** 96 BPM, 4/4, semicolcheias (medido no áudio — §5)
- **Pattern do curso:** a definir
- **Apostila de origem:** — (transcrição enviada pelo cliente, 2026-11-17)
- **Status:** bruto

Tab (uma linha por corda, como recebido):

```
e|----------------------|----------------------|-------------|
B|----------------------|----------------------|-------------|
G|---------7----7-------|-6--------6-----------|-------------|
D|------------8----7--9-|----9p7-----------7---|-------------|
A|--9--10---------------|-------------9--------|--7---5---7--|
E|----------------------|----------------------|-------------|
      Bm7                    D9
```

Notas na ordem tocada (nome + oitava): F#3 G3 D4 A#3(=Bb3) D4 A3 B3 · C#4 B3 A3 C#4 F#3 A3 · E3 D3 E3

MIDI (o app toca e cobra esta sequência): `54 55 62 58 62 57 59 61 59 57 61 54 57 52 50 52`

### LK-REAL-02 — Sequência de pares sobre `Bm7 | D9 | Gmaj7 | F#alt` (Guthrie Govan)

> Id provisório, como o anterior.

- **Guitarrista / música:** Guthrie Govan — "Wonderful Slippery Thing" (*Erotic Cakes*, 2006)
- **Trecho:** 0:25 a 0:31 (desenvolvimento do tema, depois da exposição inicial)
- **Sonoridade / intenção:** padrão de **pares** (nota grave → nota aguda) que se desloca entre a 4ª e a 3ª corda, sempre com o mesmo desenho rítmico, sobre a progressão `Bm7 – D9 – Gmaj7 – F#alt`. Sobre `Bm7` os pares são A#3/B3 e D4/E4 (7ª maior e 11ª como cores); sobre `D9`, A#3/B3 e D4/E4 (5ª aumentada e 13ª); sobre `Gmaj7`, entra o F#4 (7ª maior) e o A#3 funciona como 3ª menor de blues; sobre `F#alt` a frase **desce cromaticamente** A4 – G#4 – G4 – F#4 – F4 – E4 (9ª, b9, 1ª, 7ª maior, b7 enarmônica), resolvendo no E.
- **Base do exercício:** a definir (candidatos: `Bm7 – D9 – Gmaj7 – F#alt`, quatro compassos)
- **BPM de referência:** 96 BPM, 4/4, semicolcheias (medido no áudio — §5)
- **Pattern do curso:** a definir (o desenho de pares lembra `PTN-M-3`/`PTN-M-SCALE`; o músico decide)
- **Apostila de origem:** — (transcrição enviada pelo cliente, 2026-11-17)
- **Status:** bruto

Tab (duas pautas de quatro compassos, como recebido):

```
Bm7                              D9
e|-------------------------------|-------------------------------------|
B|-------------------------------|-------------------------------------|
G|--------7--9--------7--9-------|-7--9--------7--9--------7--9--------|
D|--8--9--------7--9--------7--9-|-------8--9--------8--9--------8--9--|
A|-------------------------------|-------------------------------------|
E|-------------------------------|-------------------------------------|

Gmaj7                                    F#alt
e|--------------------------------------|--------------------------------------|
B|--------------------------------------|-------------------10--9--8--7--------|
G|--7--9--------7--11--------7--9-------|-7--9--------7--9---------------10--9-|
D|--------8--9---------8--9--------7--8-|-------7--8---------------------------|
A|--------------------------------------|--------------------------------------|
E|--------------------------------------|--------------------------------------|
```

Notas na ordem tocada (nome + oitava):
`A#3 B3 D4 E4 | A3 B3 D4 E4 | A3 B3 D4 E4` · `D4 E4 A#3 B3 | D4 E4 A#3 B3 | D4 E4 A#3 B3 | D4 E4 A#3 B3` ·
`D4 E4 A#3 B3 | D4 F#4 A#3 B3 | D4 E4 A3 A#3` · `D4 E4 A3 A#3 | D4 E4 A4 G#4 | G4 F#4 F4 E4`

MIDI: `58 59 62 64 | 57 59 62 64 | 57 59 62 64 | 62 64 58 59 | 62 64 58 59 | 62 64 58 59 | 62 64 58 59 | 62 64 58 59 | 62 64 58 59 | 62 66 58 59 | 62 64 57 58 | 62 64 57 58 | 62 64 69 68 | 67 66 65 64`

### Conferência dos dois registros (o que já fecha e o que falta)

O que fecha:

- **Todas as notas caem no braço em posições reais** (5ª/4ª/3ª/2ª cordas, casas 5–11) e formam um desenho coerente de Bm7/B dórico na região 5–10 — nada de casa impossível ou corda trocada.
- **Os acordes declarados batem com as notas**: em `Bm7` predominam F#, A, B, D (5ª, 7ª, 1ª, 3ª); em `D9`, D, F#, A mais B (13ª) e C# (7ª maior de passagem); em `Gmaj7`, D, B, F# (5ª, 3ª, 7ª) com E (6ª) e A# (3ª menor de blues); em `F#alt`, A# (3ª), G#/G (9ª/b9), F# (1ª) e a descida cromática até E.
- **A ordem dos eventos é inequívoca** na tab (as colunas não empatam), então a sequência MIDI acima é determinística.

O que **não** fecha e precisa do músico/cliente:

1. **BPM e compassos não batem entre si**: LK-REAL-01 tem 16 notas em 2 s (8 notas/s) e LK-REAL-02 tem 46 notas em 6 s (7,7 notas/s). Se todas forem semicolcheias, os dois trechos ficam na mesma faixa (**~120 e ~115 BPM**, coerentes); só que a esse tempo as 16 notas de LK-REAL-01 ocupam **um compasso** de 4/4, e não os três que a tab desenha — ou seja, as barras de compasso da tab são agrupamento visual, não a rítmica real. Em LK-REAL-02 as 46 notas dão ~3,8 compassos, o que casa com os quatro escritos. **Falta a rítmica exata** (figuras, ligaduras e pausas) e a **medição no áudio** antes de fixar o `BPM`.
2. **Compasso de entrada**: confirmar em que tempo do compasso cada trecho começa (0:04 e 0:25 podem cair no contratempo, o que muda a contagem do aluno).
3. **Harmonia do 3º compasso de LK-REAL-01** (`E3 D3 E3`): não há acorde declarado — pode ser o início do próximo acorde da progressão ou um *pickup*.
4. **A#3 vs Bb3**: mantive A#3 (3ª de F#alt e 7ª maior de Bm); se o contexto do trecho for bemol, a grafia vira Bb3.
5. **Promoção ao catálogo**: nenhum dos dois licks foi promovido. Para isso é preciso (a) o músico revisar (status → *revisado*) e (b) **evoluir o modelo** — `Lick::tab` é uma única linha e `Lick` não tem campo de minutagem (`docs/LICKS.md` §1). O trabalho é `tabLines` (uma linha por corda) + `referenceExcerptStart/End`, o que também permite marcar `referenceExcerptPending = false` para os licks que já têm trecho mapeado.

### Ferramenta de alinhamento (áudio × tab)

`tools/analyze_reference.py` mede a gravação e alinha a tab a ela: BPM por
autocorrelação do envelope de onsets, fórmula de compasso pela acentuação,
onset/duração por nota, figura rítmica (semicolcheia, tercina, colcheia…) e o
tempo do compasso de cada ataque. A altura de cada nota é conferida com YIN
contra o MIDI esperado da tab.

```bash
# valida a ferramenta com um clique sintético de 120 BPM em 4/4
python3 tools/analyze_reference.py --self-test

# analisa a gravação e alinha as duas frases registradas acima
python3 tools/analyze_reference.py docs/inbox/wst.mp3 \
    --phrase 0:04-0:06 --phrase 0:25-0:31
```

O áudio de referência **não entra no repositório** (`docs/inbox/*.mp3` está no
`.gitignore`): é material de estudo local, na mesma posição de direitos já
registrada em `docs/MUSIC.md` §1.1.

**Pendência (2026-11-17):** o download automático da versão de estúdio foi
bloqueado pelo YouTube para o IP do container (`Sign in to confirm you're not a
bot` / HTTP 403 no fluxo de mídia). O cliente colocará o arquivo manualmente em
`docs/inbox/wst.mp3`.

### Conclusões da medição

- **O tempo e a métrica estão fechados:** 95,96 BPM (batida 0,625 s), 4/4, semicolcheia = 0,156 s,
  compasso = 2,501 s. A grade encaixa as notas com desvio médio de 36–41 ms (máximo 74 ms), ou seja,
  menos de meia semicolcheia — a rítmica da tab é **semicolcheias contínuas**, sem tercinas.
- **As frases ficam no áudio em:** 4,164 s – 7,000 s (primeira nota da tab em **4,355 s**) e
  25,300 s – 31,400 s (primeira nota da tab em **25,503 s**).
- **A tab não é a gravação nota a nota.** Na frase 1, as notas 5–7 da tab (`D4 A3 B3`) soam
  **F#4 D4 E4** no disco; na frase 2 os cromatismos `A3`/`A#3` existem, mas são tão curtos que o
  rastreador só os pega em parte (daí a aderência de 69% e 78%). Antes de promover, o músico
  precisa decidir se o catálogo ensina a **tab do cliente** ou o **que a gravação toca**.
### Verificação espectral das notas divergentes

Cada nota disputada foi conferida por picos espectrais na janela do ataque (FFT 8192, 130–1000 Hz), o que
independe do rastreador de altura:

| Nota | Onde | Tab | Gravação | Veredito |
|---|---|---|---|---|
| frase 1, #5 | 5,02 s | D4 | **F#4** (369 Hz, + F#5) | gravação ≠ tab |
| frase 1, #6 | 5,30 s | A3 | **E4** (328 Hz; sem pico em 220 Hz) | gravação ≠ tab |
| frase 1, #7 | 5,31 s | B3 | **E4** (mesma nota sustentada; sem pico em 247 Hz) | gravação ≠ tab |
| frase 2, #41 | 29,85 s | A4 | **A4** (436 Hz, + A5 e A3) | tab confirmada |
| frase 2, #42 | 29,92 s | G#4 | **G#4** (415 Hz) | tab confirmada |
| frase 2, #45 | 30,40 s | F4 | **D4** (293 Hz; baixo em C3; sem pico em 349 Hz) | gravação ≠ tab |
| frase 2, #46 | 30,66 s | E4 | **E4** (331 Hz) | tab confirmada |

Ou seja: a descida do `F#alt` é `A4 – G#4 – G4 – F#4 – E4 – D4`, e o trecho `D4 A3 B3` da frase 1 é, no
disco, `F#4 D4 E4`. Antes de promover ao catálogo, o músico decide: **ensinar a tab do cliente** (e
marcar a divergência) ou **corrigir a tab pelo disco**.

- **As barras da tab não são compassos reais:** a frase 1 começa no tempo 3 do compasso 2 e termina
  no tempo 3 do compasso 3 (2 compassos, não 3); a frase 2 ocupa ~2,4 compassos (não 4).

### LK-REAL-03 — Arpejo B6 em tercinas sobre `B5` (John Petrucci)

> **Lick de artista de referência.** É a frase do disco, não uma frase original do
> curso: registrada a partir de `mp3/Erotomania.mp3` e conferida contra
> `mp3/erotomania.gp3`. Detalhe completo em [`licks/erotomania-334-343.md`](licks/erotomania-334-343.md);
> dados legíveis por máquina em [`licks/lk-real-03.json`](licks/lk-real-03.json).

- **Guitarrista / música:** John Petrucci (Dream Theater) — "Erotomania" (*Awake*, 1994)
- **Trecho:** **3:34 a 3:43** (compassos **88 a 93** do `.gp3`)
- **Sonoridade / intenção:** frases de **B maior / G# menor** sobre power chords
  `F# – B – C# – E – B – D` (V–I–ii–IV–I–bIII). O centro é o **compasso 92**: arpejo
  **B6** em tercinas de 16 avos (`3 5 6 1 6 5 3 2 1`), descida `5 3 2 1 6 5` e fecho
  caindo no `D` do compasso seguinte. O primeiro compasso é linha por graus conjuntos
  (`6 7 2 5 7 3 5 6 5 7 2 7 6 5`), com a chegada `2 b3` puxando o B.
- **Base do exercício:** power chords do próprio trecho (`F#5 – B5 – C#5 – E5 – B5 – D5`);
  candidato a vamp reduzido `B5 – F#5` se o exercício precisar de uma base só
- **Articulações (do `.gp3`):** **1 bend** (um tom com retorno, `C#5` do c91) · **8 vibratos** · **2 slides** — sem ligados no trecho (marcas `b`, `~`, `s`)
- **BPM de referência:** **152 BPM** no arquivo (4/4). Na gravação o compasso medido é
  ~1,62 s, ou seja ~148 BPM — o `.gp3` corre ~1,5% à frente do disco
- **Pattern do curso:** a definir (o desenho é arpejo em tercinas — candidatos
  `PTN-A-TRIAD` / `PTN-M-3`)
- **Apostila de origem:** — (transcrição de gravação, registrada em 2026-11-17)
- **Status:** bruto — revisado no trecho final (3:41–3:43); alinhamento dos compassos
  88–90 aproximado

Tab (só a guitarra do lick, cifra em cima, grade de 1/32; `·` = sem nota, `g:` = grau na
escala de B maior):

```text
  F#5
  1                       2                       3                       4
e|------------------------------------------------------------------------------------------------|
B|------------------------------------7-----------7--9-----7--------------------------------------|
G|------------------------------------6-----------8-----------------6-----------------------------|
D|------------------------6-----8-----------8-----------------8-----------8s-6-----4--------------|
A|------------------------------------------------------------------------------------4-----5-----|
E|------------------------------------------------------------------------------------------------|
                                                3  3     3              3  3     3
g:························6·····7·····5·····7·····5··6·····5··7·····2·····7··6·····5··2·····b3····

  B5
  1                       2                       3                       4
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|4~----------4~----------------------------------8-----------9-----------11----------9~----------|
D|4~----------4~----------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:1···········1···································3···········4···········5···········4···········

  C#5
  1                       2                       3                       4
e|---------------------------------------------------------------------------------------------11-|
B|------------------------------------12~---------------------------------------------11-12-14----|
G|------------------------------------------------------------------------11----13----------------|
D|------------9-----------11----------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:············1···········2···········1···································5·····6·····7··1··2··3··

  E5
  1                       2                       3                       4
e|12----------------------------------------------------------------------------------------------|
B|------------------------14b---------14~---------------------12-14-12s11-------------12~---------|
G|------------------------------------------------------------------------13----11----------------|
D|------------------------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:4·······················2···········2·······················1··2··1··7··6·····5·····1···········

  B5
  1                       2                       3                       4
e|---------------------16-19-16-------------------------------------------------------------------|
B|------------16-19----------------19-16----------19-16-------------------------------------------|
G|---------------------------------------18----16----------18-16----------18-16-------------------|
D|---------------------------------------------------------------18----16----------18-16----------|
A|---------------------------------------------------------------------------------------18----16-|
E|------------------------------------------------------------------------------------------------|
            3  3     3  3  3     3  3  3     3  3  3     3  3  3     3  3  3     3  3  3     3
g:············3··5·····6··1··6·····5··3··2·····1··5··3·····2··1··6·····5··2··1·····6··5··3·····2··

  D5
  1                       2                       3                       4
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------|
D|------------------------------------------------------------------------------------------------|
A|17----------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:b3······························································································
```

Notas na ordem tocada (nome + oitava): G#3 A#3 C#4 F#4 A#3 D#4 F#4 G#4 F#4 A#3 C#4 A#3 G#3 F#3 C#3 D3 F#3 B3 F#3 B3 D#4 E4 F#4 E4 B3 C#4 B4 F#4 G#4 A#4 B4 C#5 D#5 E5 C#5 C#5 B4 C#5 B4 A#4 G#4 F#4 B4 D#5 F#5 G#5 B5 G#5 F#5 D#5 C#5 B4 F#5 D#5 C#5 B4 G#4 F#4 C#5 B4 G#4 F#4 D#4 C#4 D4

MIDI (o app toca e cobra esta sequência): `56 58 61 66 58 63 66 68 66 58 61 58 56 54 49 50 54 59 54 59 63 64 66 64 59 61 71 66 68 70 71 73 75 76 73 73 71 73 71 70 68 66 71 75 78 80 83 80 78 75 73 71 78 75 73 71 68 66 73 71 68 66 63 61 62`

Cordas/casas (12 primeiras): 4/6, 4/8, 3/6, 2/7, 4/8, 3/8, 2/7, 2/9, 2/7, 4/8, 3/6, 4/8 …

**Verificação:** a frase de 3:41–3:43 bate **nota a nota** com o compasso 92 do `.gp3`
(`F#5 G#5 B5 G#5 F#5 D#5 C#5 B4 | F#5 D#5 C#5 B4 G#4 F#4 | C#5 B4 G#4 F#4 D#4 C#4`);
semelhança de croma por compasso: 0,66 · 0,69 · 0,64 · 0,75 · **0,82**. MIDI só da
guitarra em [`licks/erotomania-334-343-lick.mid`](licks/erotomania-334-343-lick.mid).

- **Registrado por / data:** openhands (agente) · 2026-11-17
- **Pendência de catálogo:** escolher o módulo/tópico que absorve o lick e o exercício
  que o cobra (`LK-<módulo>.<tópico>`), como nos LK-REAL-01/02.

### LK-REAL-04 — Quatro grupos de seis semicolcheias sobre `A – G – F#` (This Is the Life)

> **Lick de artista de referência.** Trecho do disco, transcrito de
> `mp3/This Is the Life.mp3` e conferido contra `mp3/This Is The Life.gp5`.
> Detalhe em [`licks/this-is-the-life-450-454.md`](licks/this-is-the-life-450-454.md);
> dados legíveis por máquina em [`licks/lk-real-04.json`](licks/lk-real-04.json).

- **Guitarrista / música:** John Petrucci (Dream Theater) — "This Is the Life" (*The Astonishing*, 2016)
- **Trecho:** **4:50 a 4:54** = **compasso 100 inteiro** do `.gp5` + **1ª nota (E5) do
  compasso 101**. Compasso 100 começa em **4:50,84**; o E5 entra em **4:53,18** e soa até ~4:54,3.
- **Sonoridade / intenção:** 24 semicolcheias em **quatro grupos de seis** sobre o baixo
  descendente `A – G – F#`, em **A dórico** (o `C5` do primeiro grupo é a terça menor):
  `C5 B4 A4 G4 E4 D4` (descida) · `E5 B4 A4 G4` · `B5 G5 F#5 E5 D5 B4` · `E6 B5 G5 F#5 G5 B5 G5 F#5`,
  resolvendo no **E5** sobre o acorde de E que abre o compasso 101.
- **Base do exercício:** `A` (4 colcheias) → `G` (1) → `F#` (1) → `E` (chegada)
- **BPM de referência:** **77 BPM** em 6/8 (compasso = 2,34 s, medido no áudio e igual ao `.gp5`)
- **Pattern do curso:** a definir (candidatos: `PTN-M-SCALE` para os grupos de seis,
  `PTN-A-TRIAD` para os arpejos do 2º e do 4º grupo)
- **Apostila de origem:** — (transcrição de gravação, registrada e revisada em 2026-11-17)
- **Status:** **verificado no áudio** — saliencia relativa média 0.73,
  contra 0,19–0,29 das hipóteses de controle (deslocamento de ±1 compasso, notas +2 semitons,
  metade do tempo)

Tab (só a guitarra do solo, cifra em cima, 6/8, grade de 1/32; `g:` = grau sobre o acorde):

```text
  A                                               G           F#
  1           2           3           4           5           6
e|------------------12----------19-15-------------24-19----------19-------|
B|13-12-10-------------12-------------19-17-------------20-19-20----20-19-|
G|---------12-9-----------14-12-------------19-16-------------------------|
D|---------------12-------------------------------------------------------|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:b3.2..1..b7.5..4..5..2..1..b7.2..b7.6..5..4..2..6..3..1..7..b2.4..b2.1..

  E
  1           2           3           4           5           6
e|------------------------------------------------------------------------|
B|17~---------------------------------------------------------------------|
G|------------------------------------------------------------------------|
D|------------------------------------------------------------------------|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:1.......................................................................
```

Notas na ordem tocada (nome + oitava): C5 B4 A4 G4 E4 D4 E5 B4 A4 G4 B5 G5 F#5 E5 D5 B4 E6 B5 G5 F#5 G5 B5 G5 F#5 E5

MIDI (o app toca e cobra esta sequência): `72 71 69 67 64 62 76 71 69 67 83 79 78 76 74 71 88 83 79 78 79 83 79 78 76`

- **Registrado por / data:** openhands (agente) · 2026-11-17
- **Pendência de catálogo:** escolher o módulo/tópico que absorve o lick e o exercício que o
  cobra (`LK-<módulo>.<tópico>`).

### LK-REAL-06 — Frase e clímax com bend sobre `A – F#m | G#m – G` (Another Day)

> **Lick de artista de referência.** Trecho do disco, alinhado contra
> `mp3/Another Day - Dream Theater.mp3` e `mp3/another-day-88265445.gp3`.
> Detalhe em [`licks/another-day-311-316.md`](licks/another-day-311-316.md);
> dados em [`licks/lk-real-06.json`](licks/lk-real-06.json).

- **Guitarrista / música:** John Petrucci (Dream Theater) — "Another Day" (*Images and Words*, 1992)
- **Trecho:** **3:11 a 3:16** → **c58 (a partir do tempo 1) e c59**, de 3:10,24 a 3:17,16
- **Harmonia:** **A · F#m · F#m · E | G#m · G#m · G · G**
- **Sonoridade / intenção:** a frase sai da corda A em graus conjuntos, respira no
  `G#3` sustentado e sobe em **fusas pontuadas** até `B5`; no compasso seguinte o clímax
  é o `C#6` (1ª corda, casa 21) com **bend de um tom e retorno**, repetido, sobre
  `G#m → G`.
- **Articulações (do `.gp3`):** `b` = bend, `~` = vibrato, `s` = slide (1 slide no c58,
  2 bends com vibrato no c59); **sem hammer-on/pull-off** no trecho
- **BPM de referência:** **69,4 BPM** (medido; o arquivo traz 69)
- **Pattern do curso:** a definir (`PTN-M-SCALE` na subida, `PTN-M-BEND` no clímax)
- **Apostila de origem:** — (transcrição de gravação, 2026-11-17)
- **Status:** alinhamento por **croma por compasso** (aderência 0,767; controles < 0,60)

```text
  A
  1
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------|
D|------------------------11----9-----7-----------------------7-----------------------------------|
A|------------------------------------------------11----------------------11s---------------------|
E|------------------------------------------------------------------------------------------------|
g:........................3.....2.....1...........7...........1...........7.......................

  F#m
  2
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------|
D|------------------------------------------------------------------------------------------------|
A|9-----------------------9-----------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:1.......................1.......................................................................

  F#m
  3
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|---------------------------------------------------13-------15-------16-------------------------|
D|------------------------13-------14-------16----------------------------------14-------16-------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:........................6........b7.......1........2........3........4........b7.......1........

  E
  4
e|---------------------------------------------------------------16-------18----------19----------|
B|------------------------------------16-------17-------19----------------------------------------|
G|---------15-------16-------18-------------------------------------------------------------------|
D|18----------------------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:3........b5.......5........6........7........1........2........3........b5..........5...........

  G#m                     G#m                     G#                      G#
  1                       2                       3                       4
e|21b---------------------------------------21----21b---------------------------------19----21----|
B|------------------------------------------------------------------------------21----------------|
G|------------------------------------------------------------------------------------------------|
D|------------------------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:4.........................................4.....4.............................1.....b3....4.....
```

MIDI: [`licks/another-day-311-316-lick.mid`](licks/another-day-311-316-lick.mid)

- **Registrado por / data:** openhands (agente) · 2026-11-17
- **Pendência de catálogo:** escolher módulo/tópico e exercício que absorvem o lick.

### LK-REAL-07 — Corredor de legato sobre `E – E – A – A | E – F# – F# – D` (Glasgow Kiss)

> **Lick de artista de referência.** Transcrito de `mp3/glasgow_kiss.gp3`
> (a versão de estúdio). O mp3 do repositório é uma versão mais longa, então **não** houve
> conferência nota a nota — ver §4 do documento.
> Detalhe em [`licks/glasgow-kiss-404-414.md`](licks/glasgow-kiss-404-414.md);
> dados em [`licks/lk-real-07.json`](licks/lk-real-07.json).

- **Guitarrista / música:** John Petrucci — "Glasgow Kiss" (*Suspended Animation*, 2005)
- **Trecho:** **4:04 a 4:14** → **c158 a c164** (12/8), de 4:03,48 a 4:15,65
- **Baixo por tempo:** E–E–A–A · E–F#–F#–D (alternando a cada dois compassos)
- **Sonoridade / intenção:** é o lick de **legato** de Petrucci — o corredor do c159 desce
  todas as cordas em pull-offs, com hammer-ons na subida do c158, "pull-off para corda solta"
  no c161 (`9p 0`) e dois bends de meio tom (c160 e c164) como respiração.
- **Articulações (do `.gp3`):** **13 hammer-ons**, **23 pull-offs**, **4 slides**, **2 bends**
- **BPM de referência:** **207 BPM** (semínima) em 12/8
- **Pattern do curso:** a definir (`PTN-M-SCALE` no corredor de legato)
- **Apostila de origem:** — (transcrição de partitura, 2026-11-17)
- **Status:** **transcrito**; áudio do repositório é de outra versão (7:48 × 5:23)

```text
  E                                   E                                   A                                   A
  1                                   2                                   3                                   4
e|------------------------------------------------------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------------------------------------11h---13h---14----|
D|------------------------------------11----------14----------11----------12p---------11----------------------11h---12h---14----------------------|
A|12s---------11h---------12----------------------------------------------------------------------14----------------------------------------------|
E|------------------------------------------------------------------------------------------------------------------------------------------------|
g:4...........3...........4...........6...........1...........6...........4...........3...........2...........3.....4.....5.....6.....7.....1.....

  E                                   F#                                  F#                                  D
  1                                   2                                   3                                   4
e|------------------------------------------------------------------------------------------------------------------------------------------------|
B|12h---14h15p---14p12----------------------------------------------------------------------------------------------------------------------------|
G|------------------------14p---13p---11----------------------------------------------------------------------------------------------------------|
D|------------------------------------------14p---12p---11h---12h---14p---12p11-------------------------------------------------------------------|
A|---------------------------------------------------------------------------------14p12p11-------------------------------------------------------|
E|---------------------------------------------------------------------------------------------14p12p---10----12h---14p---12p---10s---9s----7-----|
g:5.....6..b7....6..5.....4.....3.....1.....b7....b6....5.....b6....b7....b6.5.....4..b3.2.....1..b7....b6....2.....3.....2.....1.....7.....6.....
```

MIDI: [`licks/glasgow-kiss-404-414-lick.mid`](licks/glasgow-kiss-404-414-lick.mid)

- **Registrado por / data:** openhands (agente) · 2026-11-17
- **Pendência de catálogo:** escolher módulo/tópico e exercício que absorvem o lick.

## 4.1 Licks de artista de referência

Categoria **separada** dos licks do curso. Um lick de artista é a frase **real do disco**,
transcrita e conferida contra o áudio — não uma frase original do CursoMusica com uma
"escuta recomendada". Todo registro desta categoria precisa de: **trecho com tempo de
início e fim**, **fonte** (áudio e, quando existir, a partitura), **verificação descrita** e
**MIDI** da tablatura. O índice legível por máquina é
[`licks/artist-licks.json`](licks/artist-licks.json) (schema `artist-licks/1`).

| Id | Artista / música | Trecho | Andamento | Verificação | Documento | Dados |
|---|---|---|---|---|---|---|
| `LK-REAL-01` | Guthrie Govan — "Wonderful Slippery Thing" (*Erotic Cakes*, 2006) | 0:04 – 0:06 | 96 BPM, 4/4 | bruto — 68,8% de aderência; divergências listadas abaixo | registro em §4 | [`lick-audio.json`](licks/lick-audio.json) |
| `LK-REAL-02` | Guthrie Govan — "Wonderful Slippery Thing" | 0:25 – 0:31 | 96 BPM, 4/4 | bruto — 78% de aderência; divergências listadas abaixo | registro em §4 | [`lk-real-01-02.json`](licks/lk-real-01-02.json) |
| `LK-REAL-03` | John Petrucci — "Erotomania" (*Awake*, 1994) | 3:34 – 3:43 | 152 BPM, 4/4 | verificado no trecho final (frase do compasso 92 nota a nota; croma 0,82) | [`licks/erotomania-334-343.md`](licks/erotomania-334-343.md) | [`lk-real-03.json`](licks/lk-real-03.json) |
| `LK-REAL-05` | John Petrucci — "Barstool Warrior" (*Distance over Time*, 2019) | 4:49 – 4:59 | 156 BPM, 6/4 | **verificado no áudio** (saliência 0,73 contra 0,29–0,38) | [`licks/barstool-warrior-449-459.md`](licks/barstool-warrior-449-459.md) | [`lk-real-05.json`](licks/lk-real-05.json) |
| `LK-REAL-07` | John Petrucci — "Glasgow Kiss" (*Suspended Animation*, 2005) | 4:04 – 4:14 | 207 BPM, 12/8 | **transcrito da partitura**; mp3 do repositório é outra versão | [`licks/glasgow-kiss-404-414.md`](licks/glasgow-kiss-404-414.md) | [`lk-real-07.json`](licks/lk-real-07.json) |
| `LK-REAL-06` | John Petrucci — "Another Day" (*Images and Words*, 1992) | 3:11 – 3:16 | 69,4 BPM, 4/4 | **alinhado por croma** (0,767) com andamento medido | [`licks/another-day-311-316.md`](licks/another-day-311-316.md) | [`lk-real-06.json`](licks/lk-real-06.json) |
| `LK-REAL-04` | John Petrucci — "This Is the Life" (*The Astonishing*, 2016) | 4:50 – 4:54 | 77 BPM, 6/8 | **verificado no áudio** (saliência média 0,73 contra 0,19–0,29 dos controles) | [`licks/this-is-the-life-450-454.md`](licks/this-is-the-life-450-454.md) | [`lk-real-04.json`](licks/lk-real-04.json) |

O que ainda falta em cada um:

- `LK-REAL-01` / `LK-REAL-02` — decidir se o catálogo ensina a tab do cliente ou o que a
  gravação toca (as divergências estão medidas em §4) e medir o BPM no áudio.
- `LK-REAL-03` — conferir se os compassos 88–90 estão deslocados em um compasso.
- `LK-REAL-04` — nada na transcrição; falta só escolher o módulo/tópico que o absorve.

### LK-REAL-05 — Solo em Gm: bends e ligados sobre `Gm – Eb – F – F – G` (Barstool Warrior)

> **Lick de artista de referência.** Trecho do disco, conferido contra
> `mp3/Barstool Warrior - Dream Theater.mp3` e `mp3/barstool_warrior.gp5`.
> Detalhe em [`licks/barstool-warrior-449-459.md`](licks/barstool-warrior-449-459.md);
> dados em [`licks/lk-real-05.json`](licks/lk-real-05.json).

- **Guitarrista / música:** John Petrucci (Dream Theater) — "Barstool Warrior" (*Distance over Time*, 2019)
- **Trecho:** **4:49 a 4:59** → **compassos 159 a 163** (6/4), de 4:49,31 a 5:00,83
- **Progressão:** **Gm – Eb – F – F – G** (baixo G1 · D#1 · F1 · F1 · G1)
- **Sonoridade / intenção:** solo na região aguda (1ª e 2ª cordas, casas 15–20). O bend é a
  assinatura: **8 bends** (sete de um tom e um de meio tom com retorno) e **3 ligados**
  (`15h17`, `15h17p15`) sobre `Gm – Eb – F – F – G`, culminando em três `C6` bendidos
  (casa 20 da 1ª corda) e resolvendo em `G5` quando a harmonia vira G.
- **Articulações (do próprio `.gp5`):** `b` = bend, `h` = hammer-on, `p` = pull-off,
  `~` = vibrato (as quantidades estão na tabela do §3 do documento)
- **BPM de referência:** **156 BPM** em 6/4 (compasso = 2,30 s, medido)
- **Pattern do curso:** a definir (`PTN-M-SCALE` nas subidas, `PTN-A-TRIAD` nos arpejos)
- **Apostila de origem:** — (transcrição de gravação, 2026-11-17)
- **Status:** **verificado no áudio** no compasso 159 (saliência 0,73 contra 0,29–0,38 dos
  controles); compassos 160–163 pelo andamento medido

```text
  Gm
  1           2           3           4           5           6
e|18----------------------------------------------15----------------------|
B|------------------------------------18b---------------18-15-------------|
G|------------------------------------------------------------17b---15----|
D|---------------------------------------------------------------------17-|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:b3..................................b7..........1.....b7.5..4.....b3.1..

  Eb
  1           2           3           4           5           6
e|------------------------------------------------------------------------|
B|------------------------------------------------15----16----------------|
G|15~---------------------17----15----17b---------------------17b------15-|
D|------------------------------------------------------------------------|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:5.......................6.....5.....6...........7.....1.....6........5..

  F
  1              2                 3              4              5                 6
e|------------------------------------------------------------------------15-------17----15h17p15-|
B|---------------------------------------------------------15----18b------------------------------|
G|17~---------------------------------------15----17----------------------------------------------|
D|---------------------------------15h17----------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|
g:5................................1..2.....4.....5........6.....1........2........3.....2..3..2..

  F
  1           2           3           4           5           6
e|------15----17----18----20----18----20b---------20b---------20b---------|
B|18----------------------------------------------------------------------|
G|------------------------------------------------------------------------|
D|------------------------------------------------------------------------|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:1.....2.....3.....4.....5.....4.....5...........5...........5...........

  G
  1           2           3           4           5           6
e|18----------------------------------------------------------------------|
B|------20~---------------------------------------------------------------|
G|------------------------------------------------------------------------|
D|------------------------------------------------------------------------|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:b3....1.................................................................
```

MIDI: [`licks/barstool-warrior-449-459-lick.mid`](licks/barstool-warrior-449-459-lick.mid)

- **Registrado por / data:** openhands (agente) · 2026-11-17
- **Pendência de catálogo:** escolher módulo/tópico e exercício que absorvem o lick.

## 5. Medição da gravação de estúdio (2026-11-17)

Áudio: `mp3/Wonderful Slippery Thing.mp3` (MP3 320 kbps, 48 kHz, 200,803 s).
Ferramenta: `tools/align_lick.py` (beat tracking + YIN na faixa 140–900 Hz).

- **Tempo:** 95.96 BPM (batida de 0.6252 s; pulso duplo 191.93 BPM).
  Desvio entre batidas rastreadas: 24.8 ms em 308 batidas.
- **Compasso:** 4/4 — contraste de acentuação 4/4 = 0.6624 contra 3/4 = 0.0608.
- **Grade:** semicolcheia = 0.1563 s, compasso = 2.501 s, primeiro tempo do compasso 1 em 0.433 s.

### Frase 1 — 4164 ms a 7000 ms

- Notas detectadas: 15 de 16 escritas na tab (aderência de altura 69%).
- Figuras medidas: {'semicolcheia': 9, 'sem detecção': 3, 'colcheia': 2, 'nota de passagem (mesma semicolcheia)': 1, 'colcheia pontuada': 1}.

| # | nota da tab | onset (ms) | figura | compasso.tempo.subdivisão | desvio |
|---|---|---|---|---|---|
| 1 | F#3 | 4355 | semicolcheia | 2.3.e | 15 |
| 2 | G3 | 4472 | semicolcheia | 2.3.contratempo | -25 |
| 3 | D4 | 4675 | semicolcheia | 2.3.a | 22 |
| 4 | A#3 | 4866 | semicolcheia | 2.4.tempo | 57 |
| 5 | D4 | 5191 | semicolcheia | 2.4.contratempo | 69 |
| 6 | A3 | — | não detectada | — | — |
| 7 | B3 | 5313 | semicolcheia | 2.4.a | 35 |
| 8 | C#4 | 5487 | semicolcheia | 3.1.tempo | 53 |
| 9 | B3 | 5673 | colcheia | 3.1.contratempo | -74 |
| 10 | A3 | 5812 | nota de passagem (mesma semicolcheia) | 3.1.contratempo | 65 |
| 11 | C#4 | 5963 | semicolcheia | 3.1.a | 60 |
| 12 | F#3 | — | não detectada | — | — |
| 13 | A3 | 6370 | colcheia pontuada | 3.2.contratempo | -3 |
| 14 | E3 | 6631 | colcheia | 3.3.tempo | -54 |
| 15 | D3 | — | não detectada | — | — |
| 16 | E3 | 6852 | semicolcheia | 3.3.e | 10 |

### Frase 2 — 25300 ms a 31400 ms

- Notas detectadas: 43 de 46 escritas na tab (aderência de altura 78%).
- Figuras medidas: {'semicolcheia': 29, 'colcheia': 2, 'nota de passagem (mesma semicolcheia)': 6, 'sem detecção': 9}.

| # | nota da tab | onset (ms) | figura | compasso.tempo.subdivisão | desvio |
|---|---|---|---|---|---|
| 1 | A#3 | 25503 | semicolcheia | 11.1.tempo | 62 |
| 2 | B3 | 25735 | colcheia | 11.1.contratempo | -18 |
| 3 | D4 | 25840 | semicolcheia | 11.1.a | -70 |
| 4 | E4 | 25950 | nota de passagem (mesma semicolcheia) | 11.1.a | 40 |
| 5 | A3 | — | não detectada | — | — |
| 6 | B3 | 26136 | semicolcheia | 11.2.tempo | 70 |
| 7 | D4 | 26269 | semicolcheia | 11.2.e | 47 |
| 8 | E4 | 26403 | semicolcheia | 11.2.contratempo | 24 |
| 9 | A3 | — | não detectada | — | — |
| 10 | B3 | 26595 | semicolcheia | 11.2.a | 59 |
| 11 | D4 | 26711 | semicolcheia | 11.3.tempo | 19 |
| 12 | E4 | 26833 | semicolcheia | 11.3.e | -15 |
| 13 | A#3 | 26966 | semicolcheia | 11.3.contratempo | -38 |
| 14 | B3 | 27024 | nota de passagem (mesma semicolcheia) | 11.3.contratempo | 20 |
| 15 | D4 | 27129 | semicolcheia | 11.3.a | -32 |
| 16 | E4 | 27245 | semicolcheia | 11.4.tempo | -72 |
| 17 | A#3 | — | não detectada | — | — |
| 18 | B3 | 27419 | semicolcheia | 11.4.e | -54 |
| 19 | D4 | 27541 | nota de passagem (mesma semicolcheia) | 11.4.e | 68 |
| 20 | E4 | 27651 | semicolcheia | 11.4.contratempo | 22 |
| 21 | A#3 | — | não detectada | — | — |
| 22 | B3 | 27825 | semicolcheia | 11.4.a | 40 |
| 23 | D4 | 27959 | semicolcheia | 12.1.tempo | 17 |
| 24 | E4 | 28052 | semicolcheia | 12.1.e | -47 |
| 25 | A#3 | — | não detectada | — | — |
| 26 | B3 | 28255 | semicolcheia | 12.1.contratempo | 0 |
| 27 | D4 | 28365 | semicolcheia | 12.1.a | -46 |
| 28 | F#4 | — | não detectada | — | — |
| 29 | A#3 | 28568 | semicolcheia | 12.2.tempo | 1 |
| 30 | B3 | 28655 | semicolcheia | 12.2.e | -68 |
| 31 | D4 | 28777 | nota de passagem (mesma semicolcheia) | 12.2.e | 54 |
| 32 | E4 | 28876 | semicolcheia | 12.2.contratempo | -4 |
| 33 | A3 | — | não detectada | — | — |
| 34 | A#3 | 29079 | semicolcheia | 12.2.a | 43 |
| 35 | D4 | 29189 | semicolcheia | 12.3.tempo | -3 |
| 36 | E4 | 29294 | semicolcheia | 12.3.e | -55 |
| 37 | A3 | — | não detectada | — | — |
| 38 | A#3 | 29509 | semicolcheia | 12.3.contratempo | 4 |
| 39 | D4 | 29607 | semicolcheia | 12.3.a | -54 |
| 40 | E4 | 29706 | nota de passagem (mesma semicolcheia) | 12.3.a | 45 |
| 41 | A4 | — | não detectada | — | — |
| 42 | G#4 | 29921 | colcheia | 12.4.e | -53 |
| 43 | G4 | 30025 | nota de passagem (mesma semicolcheia) | 12.4.e | 52 |
| 44 | F#4 | 30124 | semicolcheia | 12.4.contratempo | -6 |
| 45 | F4 | 30408 | semicolcheia | 13.1.tempo | -34 |
| 46 | E4 | 30664 | semicolcheia | 13.1.e | 65 |

## 6. Pipeline unificado: áudio + Guitar Pro (`tools/extract_lick.py`)

Fecha o caminho do cliente: uma gravação e a partitura do Guitar Pro na mesma pasta,
um intervalo em minutos:segundos, e sai o lick no schema do catálogo.

```bash
python3 tools/extract_lick.py --gp docs/inbox/lick.gp5 \
    --audio docs/inbox/lick.mp3 --phrase 0:25-0:31 --out docs/licks/lk-real-03.json
python3 tools/extract_lick.py --self-test      # valida o pipeline com fixtures sintéticas
```

Etapas:

1. **Leitura do Guitar Pro.** `.gp3/.gp4/.gp5` via `pyguitarpro` (corda, casa, MIDI, figura,
   ligadura, pausa, acorde, BPM e compassos; usa `beat.start` em ticks quando existe, senão
   acumula durações). `.gpx/.gp` via `zipfile` + `xml.etree.ElementTree` sobre `Content/score.gpif`
   (`Rhythms`, `MasterBars`, `Tracks/Staves/Bars`, propriedades `String`/`Fret`/`Midi`, `Chord`).
2. **Sincronização.** `analyze_reference.py` mede BPM e envelope de onsets do áudio; o
   alinhamento varre offset (0–30 s) e razão de tempo (BPM do áudio ÷ BPM do GP ±2%) e pontua cada
   hipótese com **envelope de onsets + presença da classe de altura no chroma** — só o envelope
   confunde grade de bateria com nota, o termo de altura desempata. Refino final de 1 ms.
3. **Extração e conferência.** O intervalo do áudio vira intervalo de compassos no GP; cada nota é
   conferida por pico espectral na janela do ataque (aceita uníssono, oitava e semitom vizinho) e o
   JSON sai com `tabLines`, `notes`, `chords`, `bpm`, `time_signature`, `referenceExcerptStart/End`,
   `source` (offset, razão, compassos) e `validation.pitch_match_rate`.

**Limites conhecidos:** o caminho `.gpx/.gp` foi validado com uma fixture GPIF sintética (a
estrutura do formato), não com um arquivo exportado pelo Guitar Pro real — o primeiro `.gpx` do
cliente precisa de uma conferência; e o `pyguitarpro` não escreve acordes, então a fixture de `.gp5`
não exercita esse campo (o caminho `.gpx` exercita).

## 7. Mapa dos licks do sistema

Gerado por `tools/licks_inventory.py` a partir de `Source/Course/ModuleCatalog.cpp` (fonte única do conteúdo). Rode `python3 tools/licks_inventory.py --md` para atualizar.

### 7.1 Resumo

- Licks no catálogo: **28** (módulos 11, 12 e 13).
- Origem: **28 criados pelo sistema**, **0 de guitarrista de referência**, **0 de apostila**.
- Tab × notas: **28 ok**, **0 com divergência**.
- Notas fora da escala declarada pelo exercício: **0 lick(s)**.

### 7.2 Como ler a classificação

- **Apostila** — a frase vem de uma apostila curada (`source = pdf-…`). Hoje o campo `source` aponta a apostila que sustenta o tópico; a frase em si é original do curso, então nenhum lick está nesta categoria.
- **Guitarrista de referência** — a frase é o que o guitarrista toca numa música verificada (`referenceSong`). É o caso dos `LK-REAL-01/02` (§4), ainda fora do catálogo.
- **Criado pelo sistema** — frase original do curso; `guitarist`/`referenceSong` são **escuta representativa** (mesmo vocabulário, não a mesma frase).

### 7.3 Tabela dos licks

| Lick | Mód. | Tópico | Origem | Onde foi extraído | Situação de uso | Verificação |
|---|---|---|---|---|---|---|
| `LK-11.A` Grupos de três subindo na região | 11 | A — Desenhos de escalas por regiões | sistema | frase original do curso; escuta representativa: John Petrucci — Dream Theater — "Under a Glass Moon" (Images and Words, 1992); apostila de apoio: `pdf-fraseado-melodico` | EX-11.A.1 (tópico A, base H1, cadência C02) | ok |
| `LK-11.B` Escala ascendente e descendente | 11 | B — Escalas ascendentes e descendentes | sistema | frase original do curso; escuta representativa: Guthrie Govan — "Waves" (Erotic Cakes, 2006); apostila de apoio: `pdf-fraseado-melodico` | EX-11.B.1 (tópico B, base H1, cadência C02) | ok |
| `LK-11.C` Pentatônica menor 7 (a sétima menor) | 11 | C — Pentatônica menor 7 | sistema | frase original do curso; escuta representativa: Richie Kotzen — "Mother Head's Family Reunion" (1994); apostila de apoio: `pdf-desvendando-os-segredos-da-guitarra-fusion` | EX-11.C.1 (tópico C, base H1, cadência C02) | ok |
| `LK-11.D` Pentatônica menor 6 (a sexta como cor) | 11 | D — Pentatônica menor 6 | sistema | frase original do curso; escuta representativa: Greg Howe — "Jump Start" (Introspection, 1993); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-11.D.1 (tópico D, base H1, cadência C02) | ok |
| `LK-11.E` Pentatônica ligando duas posições | 11 | E — Cinco desenhos da pentatônica | sistema | frase original do curso; escuta representativa: Edu Ardanuy — (Dr. Sin) — "Dr. Sin" (Dr. Sin, 1993); apostila de apoio: `pdf-mozart-mello-livroestudosdeguitarra4em1` | EX-11.E.1 (tópico E, base H1, cadência C02) | ok |
| `LK-11.F` Trilha aberta na 3ª corda | 11 | F — Trilhas abertas e fechadas | sistema | frase original do curso; escuta representativa: Joe Satriani — "Flying in a Blue Dream" (1989); apostila de apoio: `pdf-fraseado-melodico` | EX-11.F.1 (tópico F, base H2, cadência C02) | ok |
| `LK-11.G` Escala dentro da forma (Sistema 5) | 11 | G — Sistema 5 (CAGED) | sistema | frase original do curso; escuta representativa: Kiko Loureiro — "No Gravity" (No Gravity, 2005); apostila de apoio: `pdf-caged-e-derivaoes-de-acordes-marcelo-mello-apostila-de-violao-e-guitarra-vol1` | EX-11.G.1 (tópico G, base H2, cadência C01) | ok |
| `LK-11.H` Menor harmônica (segunda aumentada) | 11 | H — Escala menor harmônica | sistema | frase original do curso; escuta representativa: Yngwie Malmsteen — "Far Beyond the Sun" (Rising Force, 1984); apostila de apoio: `pdf-fraseado-melodico` | EX-11.H.1 (tópico H, base H1, cadência C17) | ok |
| `LK-11.I` Menor melódica (6ª e 7ª elevadas) | 11 | I — Escala menor melódica | sistema | frase original do curso; escuta representativa: Steve Vai — "For the Love of God" (Passion and Warfare, 1990); apostila de apoio: `pdf-fraseado-melodico` | EX-11.I.1 (tópico I, base H1, cadência C06) | ok |
| `LK-11.J` Frase de repouso e tensão sobre o vamp | 11 | J — Relação entre escalas e acordes | sistema | frase original do curso; escuta representativa: Santana — "Black Magic Woman / Gypsy Queen" (Abraxas, 1970); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-11.J.1 (tópico J, base H2, cadência C01) | ok |
| `LK-12.A` Arpejo menor subindo até a tônica | 12 | A — Arpejos maiores e menores | sistema | frase original do curso; escuta representativa: Yngwie Malmsteen — "Black Star" (Rising Force, 1984); apostila de apoio: `pdf-fraseado-melodico` | EX-12.A.1 (tópico A, base H1, cadência C02) | ok |
| `LK-12.B` Arpejo de C7M com a sétima maior | 12 | B — Arpejos de tétrades | sistema | frase original do curso; escuta representativa: Pat Metheny — "Bright Size Life" (Bright Size Life, 1976); apostila de apoio: `pdf-fraseado-melodico` | EX-12.B.1 (tópico B, base H2, cadência C01) | ok |
| `LK-12.C` Arpejo em grupos de três | 12 | C — Maneiras de arpejar e desmontagem | sistema | frase original do curso; escuta representativa: Al Di Meola — "Mediterranean Sundance" (Elegant Gypsy, 1977); apostila de apoio: `pdf-mozart-mello-livroestudosdeguitarra4em1` | EX-12.C.1 (tópico C, base H1, cadência C02) | ok |
| `LK-12.D` Motivo pentatônico sobre o vamp | 12 | D — Frases sobre pentatônicas | sistema | frase original do curso; escuta representativa: B.B. King — "The Thrill Is Gone" (Completely Well, 1969); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-12.D.1 (tópico D, base H1, cadência C02) | ok |
| `LK-12.E` Arpejo com condução por graus | 12 | E — Frases sobre arpejos | sistema | frase original do curso; escuta representativa: Joe Pass — "Virtuoso" (Virtuoso, 1973); apostila de apoio: `pdf-mozart-mello-livroestudosdeguitarra4em1` | EX-12.E.1 (tópico E, base H1, cadência C02) | ok |
| `LK-12.F` Tensão (Fá) e resolução (Mi) | 12 | F — Frases de tensão e resolução | sistema | frase original do curso; escuta representativa: Wes Montgomery — "Round Midnight" (Movin' Wes, 1964); apostila de apoio: `pdf-fraseado-melodico` | EX-12.F.1 (tópico F, base H8, cadência C22) | ok |
| `LK-12.G` Frase-modelo das dez frases | 12 | G — O exercício das dez frases | sistema | frase original do curso; escuta representativa: Larry Carlton — "Room 335" (Larry Carlton, 1978); apostila de apoio: `pdf-fraseado-melodico` | EX-12.G.1 (tópico G, base H1, cadência C02) | ok |
| `LK-12.H` Blues com terça maior e blue note | 12 | H — Frases blues e cromatismos no blues | sistema | frase original do curso; escuta representativa: Freddie King — "Hide Away" (Let's Hide Away and Dance Away, 1961); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-12.H.1 (tópico H, base H12, cadência C09) | ok |
| `LK-12.I` Descida do agudo ao grave | 12 | I — Agudo para grave e vice-versa; tocar e cantar | sistema | frase original do curso; escuta representativa: George Benson — "Breezin'" (Breezin', 1976); apostila de apoio: `pdf-fraseado-melodico` | EX-12.I.1 (tópico I, base H1, cadência C02) | ok |
| `LK-12.J` Blues menor com blue note | 12 | J — Vocabulário por estilos | sistema | frase original do curso; escuta representativa: Robben Ford — "Talk to Your Daughter" (Talk to Your Daughter, 1988); apostila de apoio: `pdf-desvendando-os-segredos-da-guitarra-fusion` | EX-12.J.1 (tópico J, base H13, cadência C10) | ok |
| `LK-13.A` Intenção menor: a sexta menor como cor | 13 | A — Intenção menor e intenção híbrida | sistema | frase original do curso; escuta representativa: David Gilmour — "Shine On You Crazy Diamond" (Wish You Were Here, 1975); apostila de apoio: `pdf-fraseado-melodico` | EX-13.A.1 (tópico A, base H1, cadência C02) | ok |
| `LK-13.B` Intenção blues: a blue note de passagem | 13 | B — Intenção blues | sistema | frase original do curso; escuta representativa: B.B. King — "The Thrill Is Gone" (Completely Well, 1969); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-13.B.1 (tópico B, base H12, cadência C09) | ok |
| `LK-13.C` Mistura de terças sobre o dominante | 13 | C — Mistura de escalas maiores e menores | sistema | frase original do curso; escuta representativa: Robben Ford — "Talk to Your Daughter" (Talk to Your Daughter, 1988); apostila de apoio: `pdf-mozart-mello-livroestudosdeguitarra4em1` | EX-13.C.1 (tópico C, base H3, cadência C01) | ok |
| `LK-13.D` Menor harmônica subindo até a tônica | 13 | D — Escalas harmônicas e melódicas | sistema | frase original do curso; escuta representativa: Yngwie Malmsteen — "Far Beyond the Sun" (Rising Force, 1984); apostila de apoio: `pdf-fraseado-melodico` | EX-13.D.1 (tópico D, base H9, cadência C23) | ok |
| `LK-13.E` Frígio espanhol com a cadência frígia | 13 | E — Sonoridades espanholas | sistema | frase original do curso; escuta representativa: Paco de Lucía — "Entre dos aguas" (Fuente y caudal, 1973); apostila de apoio: `pdf-mozart-mello-livroestudosdeguitarra4em1` | EX-13.E.1 (tópico E, base H19, cadência C17) | ok |
| `LK-13.F` Aproximações cromáticas resolvendo no acorde | 13 | F — Aproximações cromáticas e cromatismo | sistema | frase original do curso; escuta representativa: Pat Martino — "Sunny" (Live!, 1972); apostila de apoio: `pdf-desvendando-os-segredos-da-guitarra-fusion` | EX-13.F.1 (tópico F, base H1, cadência C02) | ok |
| `LK-13.G` Escala diminuta sobre o dominante | 13 | G — Tensão diminuta e escalas simétricas | sistema | frase original do curso; escuta representativa: Scott Henderson — "Dog Party" (Dog Party, 1994); apostila de apoio: `pdf-desvendando-os-segredos-da-guitarra-fusion` | EX-13.G.1 (tópico G, base H3, cadência C02) | ok |
| `LK-13.H` O mesmo motivo com as duas terças | 13 | H — Relação entre intenção, acorde e melodia | sistema | frase original do curso; escuta representativa: Larry Carlton — "Room 335" (Larry Carlton, 1978); apostila de apoio: `pdf-mozart-mello-improvisacion-pop` | EX-13.H.1 (tópico H, base H1, cadência C02) | ok |

### 7.4 Dificuldade e enquadramento no módulo

Critérios usados para dizer se o lick cabe no módulo em que está:

1. **Conceito** — as notas têm de caber na escala que o próprio exercício do tópico declara (`declaredScale`). É o teste que pega conceito adiantado (nota de um tópico posterior) e conceito atrasado (frase que não usa o que o tópico ensina).
2. **Demanda motora** — índice que soma saltos (×3), viagem da mão em casas (×2), número de notas (×1) e trocas de corda (×3): até 40 é **baixa**, 40–60 **média**, acima de 60 **alta**. Movimento difícil num módulo inicial trava a evolução do aluno.
3. **BPM** — a velocidade é a do módulo (100/104/108); a frase é de semicolcheias, então a exigência é a mesma para todos e quem separa é o desenho.

Resultado: **28 licks enquadrados** (conceito e escala coerentes), **0 a revisar**. Dificuldade: **12 baixa**, **16 média**.
Nenhum lick é de dificuldade alta, e nenhum usa nota fora da escala do tópico — o enquadramento nos módulos 11–13 (nível 5) está coerente.

| Lick | Notas | Extensão | Casas | Salto máx. | Cordas | Figuras | Duração | BPM | Escala declarada | Fora da escala |
|---|---|---|---|---|---|---|---|---|---|---|
| `LK-11.A` | 18 | A4–A5 | 5–17 | 2 st | e | semicolcheia×18 | 4.5 tempos (2.7 s) | 100 | A, B, C, D, E, F, G | — |
| `LK-11.B` | 15 | A4–A5 | 5–17 | 2 st | e | semicolcheia×15 | 3.75 tempos (2.25 s) | 100 | A, B, C, D, E, F, G | — |
| `LK-11.C` | 11 | A4–A5 | 5–17 | 3 st | e | semicolcheia×11 | 2.75 tempos (1.65 s) | 100 | A, C, D, E, G | — |
| `LK-11.D` | 9 | A4–F#5 | 5–14 | 3 st | e | semicolcheia×9 | 2.25 tempos (1.35 s) | 100 | A, C, D, E, F# | — |
| `LK-11.E` | 11 | A4–A5 | 5–17 | 3 st | e | semicolcheia×11 | 2.75 tempos (1.65 s) | 100 | A, C, D, E, G | — |
| `LK-11.F` | 9 | G3–A4 | 0–14 | 2 st | G | semicolcheia×9 | 2.25 tempos (1.35 s) | 100 | — | — |
| `LK-11.G` | 11 | A4–A5 | 5–17 | 4 st | e | semicolcheia×11 | 2.75 tempos (1.65 s) | 100 | — | — |
| `LK-11.H` | 15 | A4–A5 | 5–17 | 3 st | e | semicolcheia×15 | 3.75 tempos (2.25 s) | 100 | A, B, C, D, E, F, G# | — |
| `LK-11.I` | 15 | A4–A5 | 5–17 | 2 st | e | semicolcheia×15 | 3.75 tempos (2.25 s) | 100 | A, B, C, D, E, F#, G# | — |
| `LK-11.J` | 11 | A4–F5 | 5–13 | 7 st | e | semicolcheia×11 | 2.75 tempos (1.65 s) | 100 | — | — |
| `LK-12.A` | 7 | A4–A5 | 5–17 | 5 st | e | semicolcheia×7 | 1.75 tempos (1.01 s) | 104 | — | — |
| `LK-12.B` | 7 | C5–B5 | 8–19 | 4 st | e | semicolcheia×7 | 1.75 tempos (1.01 s) | 104 | — | — |
| `LK-12.C` | 9 | A4–C6 | 5–20 | 5 st | e | semicolcheia×9 | 2.25 tempos (1.298 s) | 104 | — | — |
| `LK-12.D` | 11 | A4–A5 | 5–17 | 3 st | e | semicolcheia×11 | 2.75 tempos (1.587 s) | 104 | — | — |
| `LK-12.E` | 7 | A4–E5 | 5–12 | 4 st | e | semicolcheia×7 | 1.75 tempos (1.01 s) | 104 | — | — |
| `LK-12.F` | 7 | A4–F5 | 5–13 | 5 st | e | semicolcheia×7 | 1.75 tempos (1.01 s) | 104 | — | — |
| `LK-12.G` | 8 | G4–E5 | 3–12 | 3 st | e | semicolcheia×8 | 2.0 tempos (1.154 s) | 104 | — | — |
| `LK-12.H` | 8 | A4–E5 | 5–12 | 3 st | e | semicolcheia×8 | 2.0 tempos (1.154 s) | 104 | A, C, C#, D, D#, E, G | — |
| `LK-12.I` | 8 | A4–A5 | 5–17 | 2 st | e | semicolcheia×8 | 2.0 tempos (1.154 s) | 104 | A, B, C, D, E, F, G | — |
| `LK-12.J` | 7 | A4–D#5 | 5–11 | 3 st | e | semicolcheia×7 | 1.75 tempos (1.01 s) | 104 | A, C, D, D#, E, G | — |
| `LK-13.A` | 9 | A4–F5 | 5–13 | 3 st | e | semicolcheia×9 | 2.25 tempos (1.25 s) | 108 | A, B, C, D, E, F, G | — |
| `LK-13.B` | 9 | A4–E5 | 5–12 | 3 st | e | semicolcheia×9 | 2.25 tempos (1.25 s) | 108 | A, C, D, D#, E, G | — |
| `LK-13.C` | 6 | E4–D5 | 5–15 | 7 st | B | semicolcheia×6 | 1.5 tempos (0.833 s) | 108 | E, F#, G#, A, B, C#, D, G | — |
| `LK-13.D` | 8 | A4–A5 | 5–17 | 3 st | e | semicolcheia×8 | 2.0 tempos (1.111 s) | 108 | — | — |
| `LK-13.E` | 10 | D4–A#4 | 3–11 | 2 st | B | semicolcheia×10 | 2.5 tempos (1.389 s) | 108 | — | — |
| `LK-13.F` | 11 | G#4–F5 | 4–13 | 4 st | e | semicolcheia×11 | 2.75 tempos (1.528 s) | 108 | A, B, C, D, E, F, G, G# | — |
| `LK-13.G` | 8 | E4–D5 | 5–15 | 2 st | B | semicolcheia×8 | 2.0 tempos (1.111 s) | 108 | E, F, G, G#, A#, B, C#, D | — |
| `LK-13.H` | 10 | A4–E5 | 5–12 | 4 st | e | semicolcheia×10 | 2.5 tempos (1.389 s) | 108 | A, B, C, C#, D, E, F, G | — |

### 7.5 Exemplos com partitura e áudio dos módulos 1–13

Todo exemplo musical dos tópicos é um par **partitura + áudio** (`part`) ou só áudio (`aud`). O que a verificação encontrou:

- `part` (partitura + áudio): **113**; `aud` (só áudio): **471**.
- Partitura × áudio: **113 ok**, **0 divergentes**, **0 sem desenho registrado**.
- **Figura rítmica: não codificada em nenhum deles.** `part()` e `aud()` levam só nomes de nota; o desenho da pauta espaça as notas igualmente e o app toca cada nota por um valor fixo (`TonePlayer::noteSeconds = 0,55 s`). Sem figura, o tempo de cada nota **não pode ser verificado** — pela regra do cliente, esses exemplos servem para demonstrar altura/intervalo, mas ainda não como lick com ritmo.

| Módulo | Partituras | Áudios | Ritmo codificado |
|---|---|---|---|
| 2 | 10 | 69 | não |
| 3 | 11 | 16 | não |
| 4 | 9 | 29 | não |
| 5 | 11 | 40 | não |
| 6 | 7 | 59 | não |
| 7 | 10 | 53 | não |
| 8 | 10 | 47 | não |
| 9 | 4 | 61 | não |
| 10 | 13 | 69 | não |
| 11 | 10 | 10 | não |
| 12 | 10 | 10 | não |
| 13 | 8 | 8 | não |

### 7.6 Áudio de referência

Cada lick tem um WAV renderizado com a figura derivada do espaçamento da tab e o BPM do módulo (arquivos em `build/licks-audio/`, fora do git; manifesto em `docs/licks/lick-audio.json`):

| Lick | Arquivo | BPM | Sem. (s) | Eventos |
|---|---|---|---|---|
| `LK-11.A` | `LK-11-A.wav` | 100 | 0.15 | 18 |
| `LK-11.B` | `LK-11-B.wav` | 100 | 0.15 | 15 |
| `LK-11.C` | `LK-11-C.wav` | 100 | 0.15 | 11 |
| `LK-11.D` | `LK-11-D.wav` | 100 | 0.15 | 9 |
| `LK-11.E` | `LK-11-E.wav` | 100 | 0.15 | 11 |
| `LK-11.F` | `LK-11-F.wav` | 100 | 0.15 | 9 |
| `LK-11.G` | `LK-11-G.wav` | 100 | 0.15 | 11 |
| `LK-11.H` | `LK-11-H.wav` | 100 | 0.15 | 15 |
| `LK-11.I` | `LK-11-I.wav` | 100 | 0.15 | 15 |
| `LK-11.J` | `LK-11-J.wav` | 100 | 0.15 | 11 |
| `LK-12.A` | `LK-12-A.wav` | 104 | 0.1442 | 7 |
| `LK-12.B` | `LK-12-B.wav` | 104 | 0.1442 | 7 |
| `LK-12.C` | `LK-12-C.wav` | 104 | 0.1442 | 9 |
| `LK-12.D` | `LK-12-D.wav` | 104 | 0.1442 | 11 |
| `LK-12.E` | `LK-12-E.wav` | 104 | 0.1442 | 7 |
| `LK-12.F` | `LK-12-F.wav` | 104 | 0.1442 | 7 |
| `LK-12.G` | `LK-12-G.wav` | 104 | 0.1442 | 8 |
| `LK-12.H` | `LK-12-H.wav` | 104 | 0.1442 | 8 |
| `LK-12.I` | `LK-12-I.wav` | 104 | 0.1442 | 8 |
| `LK-12.J` | `LK-12-J.wav` | 104 | 0.1442 | 7 |
| `LK-13.A` | `LK-13-A.wav` | 108 | 0.1389 | 9 |
| `LK-13.B` | `LK-13-B.wav` | 108 | 0.1389 | 9 |
| `LK-13.C` | `LK-13-C.wav` | 108 | 0.1389 | 6 |
| `LK-13.D` | `LK-13-D.wav` | 108 | 0.1389 | 8 |
| `LK-13.E` | `LK-13-E.wav` | 108 | 0.1389 | 10 |
| `LK-13.F` | `LK-13-F.wav` | 108 | 0.1389 | 11 |
| `LK-13.G` | `LK-13-G.wav` | 108 | 0.1389 | 8 |
| `LK-13.H` | `LK-13-H.wav` | 108 | 0.1389 | 10 |

### 7.7 Licks reais fora do catálogo (origem: gravação)

| Lick | Guitarrista / música | Trecho medido | Estado |
|---|---|---|---|
| `LK-REAL-01` | Guthrie Govan — *Wonderful Slippery Thing* | 4,164 s – 7,000 s (primeira nota da tab em 4,355 s) | medido e conferido (§4/§5); fora do catálogo: o modelo `Lick` ainda não tem `tabLines` nem trecho |
| `LK-REAL-02` | Guthrie Govan — *Wonderful Slippery Thing* | 25,300 s – 31,400 s (primeira nota da tab em 25,503 s) | medido e conferido (§4/§5); mesma pendência |

Estes são os únicos licks com **origem em guitarrista de referência** (a frase é o que o guitarrista toca). Para entrarem no catálogo falta: `tabLines` (6 linhas) e o trecho (`referenceExcerptStart/End`, já medido) no modelo `Lick`, e o `tools/extract_lick.py` produz exatamente esse JSON.

### 7.8 Conclusões e pendências

**O que fecha:**

- Os 28 licks do catálogo têm tab coerente com as notas que o app toca (`tab ↔ notes`) e nenhuma nota fora da escala que o próprio exercício declara.
- A figura rítmica de todos eles é **semicolcheia**: a tab é monoespaçada com um traço entre números, o que dá 16 avos contínuos. O áudio de referência (§7.6) foi renderizado nessa figura, no BPM do módulo (100/104/108).
- Cada lick tem tópico, exercício que o obriga (`EX-<módulo>.<tópico>.1`), base harmônica e cadência declaradas — a situação de uso está fechada (§7.3).

**O que não fecha:**

1. **Classificação de origem**: os 28 licks são **criados pelo sistema**. O campo `source` aponta a apostila que sustenta o tópico e `referenceSong` é escuta representativa; nenhum deles é uma frase extraída da apostila ou da música. Se o produto precisa das três categorias, faltam (a) licks extraídos das apostilas (OCR + revisão do músico) e (b) a promoção dos `LK-REAL-01/02`.
2. **Tempo na execução do app**: `TonePlayer` toca cada nota por um valor fixo (`noteSeconds = 0,55 s`), então o lick não soa no BPM do módulo nem na figura da tab — um lick de 18 semicolcheias leva ~10 s em vez de 2,7 s a 100 BPM. O áudio de referência corrige isso no material (§7.6), mas o app precisa de `Lick::figures` e de tocar no BPM do módulo.
3. **Desenho**: os licks não têm partitura desenhada (só a tab em texto). Se o produto quer partitura por lick, é acrescentar o diagrama em `tools/make_diagrams.py` a partir das notas + figuras — o mesmo caminho dos exemplos dos módulos 1–10.
4. **Escuta de referência**: `referenceExcerptPending` está `true` em todos — falta o trecho exato (tempo) de cada música. O pipeline `tools/extract_lick.py` mede isso quando houver áudio + Guitar Pro do trecho.

### 7.9 O que esta revisão corrigiu

A varredura encontrou três defeitos de desenho/áudio, todos corrigidos:

1. **49 partituras fora do manifesto.** `tools/make_diagrams.py` desenhava várias partituras com um nome curto (`_score_image("celula"…)`, `_score_image_m5(…)`, `_m10_score(…)`) enquanto o conteúdo pedia o nome completo (`m3_partitura_celula`, `m5_partitura_cadencia`, `m10_partitura_modal`). O resultado: a imagem exibida não era a que o script gerava, e `ScoreNotes.h` não registrava as notas — o teste de partitura × áudio não cobria esses exemplos. Corrigido: os helpers passam a receber o nome e os 49 stems foram renomeados para o nome usado pelo conteúdo; `ScoreNotes.h` passou de 73 para **87 partituras registradas**, cobrindo os 113 `part()` do curso.
2. **Seis partituras do Módulo 8 uma oitava acima do áudio** (`m8_partitura_v7`, `v7_do_v`, `alterado`, `subv7`, `ii_v_i`, `ii_v_i_menor`): o desenho mostrava G4–B4–D5–F5 enquanto o áudio tocava G3–B3–D4–F4. Corrigido no desenho, para o aluno ouvir o que vê.
3. **Áudio do `m8_partitura_ii_v_i_menor` no tópico H uma oitava abaixo** da imagem e do mesmo exemplo no tópico E (`C3–Eb3–G3` em vez de `C4–Eb4–G4`). Corrigido no conteúdo.

Depois das correções: **113/113 partituras com desenho = áudio**, **28/28 licks com tab = notas e notas dentro da escala declarada**, build Linux sem avisos e **12150/12150 checagens da suíte verdes**.

<!-- apostila:begin -->
## 8. Licks extraídos das apostilas

Gerado por `tools/apostila_licks.py` (não editar à mão). Detalhe por página em `docs/licks/apostila-report.md`; JSONs em `docs/licks/apostila/`.

### 8.1 Pipeline

1. **Triagem** — cada página é classificada (vetorial com texto, vetorial sem texto, híbrida ou imagem) e conta os sistemas de tablatura por geometria (6 linhas regulares).
2. **Extração** — Caminho A (texto vetorial com coordenadas) e Caminho B (render a 300 DPI, linhas por morfologia, dígitos por componentes conexos + classificador de template com voto do Tesseract). Corda pelo eixo Y, tempo pelo eixo X, compasso pelas divisórias verticais.
3. **Reconciliação** — tab → MIDI (afinação padrão), figura rítmica pela grade do compasso (potência de 2 mais próxima de largura/espaçamento mediano).
4. **Gate** — confiança por dígito, fechamento do compasso, coerência da grade e biomecânica (duas notas no mesmo instante com casas distantes). Compasso ambíguo fica `needs_review`.

### 8.2 Triagem do acervo

| Apostila | Páginas | Natureza | Sistemas de tablatura (amostra) |
|---|---|---|---|
| `pdf-apostila-livro-fusion-mozart-mello_compress.pdf` | 270 | imagem (12) | 31 |
| `pdf-apostila-livro-guitarra-fusion-mozart-mello_compress.pdf` | 268 | imagem (12) | 0 |
| `pdf-caged-e-derivaoes-de-acordes-marcelo-mello-apostila-de-violao-e-guitarra-vol1_compress.pdf` | 5 | vetorial (5) | 7 |
| `pdf-desvendando-os-segredos-da-guitarra-fusion_compress.pdf` | 96 | vetorial (12) | 14 |
| `pdf-estudos-de-guitarra-vol-10001_compress.pdf` | 51 | imagem (12) | 11 |
| `pdf-exercicios-psicomotores-de-mozart-mello_compress.pdf` | 1 | vetorial (1) | 7 |
| `pdf-fraseado-melodico_compress.pdf` | 141 | imagem (12) | 28 |
| `pdf-frases-e-harmonia-para-guitarra-fusion_compress.pdf` | 19 | hibrido (4), vetorial (8) | 41 |
| `pdf-guitarra-blues-manual-de-mozart-mello_compress.pdf` | 22 | hibrido (1), vetorial (11) | 42 |
| `pdf-guitarra-igampt_compress.pdf` | 136 | imagem (12) | 27 |
| `pdf-improvisaao-em-guitarra-brasileira_compress.pdf` | 9 | vetorial (9) | 15 |
| `pdf-manual-de-regulagem-e-manutenao-em-guitarra-contrabaixos-e-violoes-mozart-carvalho_compress.pdf` | 129 | imagem (12) | 0 |
| `pdf-master-class-mozart-mello-pdf_compress.pdf` | 16 | imagem (12) | 3 |
| `pdf-mozart-mello-improvisacion-pop_compress.pdf` | 5 | imagem (5) | 0 |
| `pdf-mozart-mello-livroestudosdeguitarra4em1_compress.pdf` | 180 | vetorial (12) | 28 |
| `pdf-mozart-mello-pdf_compress.pdf` | 20 | imagem (12) | 21 |
| `pdf-mozart-mello002_compress.pdf` | 1 | imagem (1) | 0 |
| `pdf-p-classtruncatedtext-module-lineclamped-85ulhh-style-max-lines5bohumil-med-teoria-da-musica-5-edicao-p_compress.pdf` | 424 | imagem (12) | 4 |
| `pdf-rock-1-mozart-mello_compress.pdf` | 1 | imagem (1) | 2 |
| `pdf-teoria-da-guitarra-fusion-modos-e-escalas_compress.pdf` | 22 | imagem (12) | 55 |
| `pdf-teoria-elementar-da-musica-ricordi-osvaldo-lacerda_compress.pdf` | 152 | imagem (11), vetorial (1) | 1 |
| `pdf-toaz-info-igt-modulo-01-pr_compress.pdf` | 78 | imagem (12) | 2 |

### 8.3 Resultado da extração

- Apostilas processadas: **7**; páginas com tablatura: **92**.
- Sistemas extraídos: **241** (ignorados por poucos dígitos/eventos: 114).
- Sistemas aprovados sem revisão: **1**; confiança média dos dígitos: **0.51**.
- Distribuição: confiança ≥ 0,85 em **2** sistemas, ≥ 0,70 em **9**.

### 8.4 O que sai aproveitável

| Apostila | Página | Sistema | Dígitos | Compassos | Confiança | Primeiras notas |
|---|---|---|---|---|---|---|
| `pdf-frases-e-harmonia-para-guitarra-fu` | 18 | 1 | 7 | 6 | 0.87 | C3 D3 A#3 C4 A#3 C4 |

### 8.5 Veredito

- **A geometria funciona**: os sistemas de tablatura são localizados em 92 páginas e 17 das 22 apostilas têm tablatura; o recorte de cada sistema sai limpo.
- **A leitura ainda não**: de 241 sistemas, só 1 passou o gate sem revisão. O motivo medido é a confiança por dígito (média 0.51): template e Tesseract concordam no dígito isolado de tablatura digitada, mas divergem no dígito pequeno de digitalização ruim, e as **pausas não são detectadas** — sem pausa o compasso não fecha, e o sistema inteiro cai para `needs_review`.
- **Manuscrito está fora de alcance**: `pdf-fraseado-melodico` (141 páginas) e boa parte de `pdf-estudos`/`pdf-teoria-da-guitarra` são tablatura escrita à mão; nenhum classificador clássico lê isso de forma confiável.
- **Caminho recomendado**: usar o que o tool já entrega — triagem + recorte de cada sistema (`--crops`) — como entrada de um modelo de visão (VLM) e manter o gate como auditoria do que volta. Enquanto isso não existe, nenhum lick de apostila entra no catálogo automaticamente.
- **Pauta (partitura)**: o extrator **não** faz OMR da pauta; a figura rítmica vem do espaçamento na tablatura.

### 8.6 Como rodar

```bash
python3 tools/apostila_licks.py --self-test
python3 tools/apostila_licks.py --triage            # classifica o acervo
python3 tools/apostila_licks.py --extract apostilas/<arquivo>.pdf --pages 0-3
python3 tools/apostila_licks.py --report-only       # remonta os relatórios
```

<!-- apostila:end -->

## 9. Licks extraídos de gravações

Índice da categoria: [`licks/artist-licks.json`](licks/artist-licks.json) (ver §4.1).

| Id | Lick | Fonte | Trecho | Documento |
|---|---|---|---|---|
| `LK-REAL-05` | Barstool Warrior (Dream Theater) | `mp3/Barstool Warrior - Dream Theater.mp3` + `mp3/barstool_warrior.gp5` | 4:49 → 4:59 | [`licks/barstool-warrior-449-459.md`](licks/barstool-warrior-449-459.md) |
| `LK-REAL-04` | This Is the Life (Dream Theater) | `mp3/This Is the Life.mp3` + `mp3/This Is The Life.gp5` | 4:50 → 4:54 | [`licks/this-is-the-life-450-454.md`](licks/this-is-the-life-450-454.md) |
| `LK-REAL-07` | Glasgow Kiss (John Petrucci) | `mp3/Glasgow Kiss.mp3` + `mp3/glasgow_kiss.gp3` | 4:04 → 4:14 | [`licks/glasgow-kiss-404-414.md`](licks/glasgow-kiss-404-414.md) |
| `LK-REAL-06` | Another Day (Dream Theater) | `mp3/Another Day - Dream Theater.mp3` + `mp3/another-day-88265445.gp3` | 3:11 → 3:16 | [`licks/another-day-311-316.md`](licks/another-day-311-316.md) |
| `LK-REAL-03` | Erotomania (Dream Theater) | `mp3/Erotomania.mp3` + `mp3/erotomania.gp3` | 3:34 → 3:43 | [`licks/erotomania-334-343.md`](licks/erotomania-334-343.md) |
