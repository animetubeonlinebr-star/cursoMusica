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
