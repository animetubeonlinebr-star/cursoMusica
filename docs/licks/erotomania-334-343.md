# Erotomania — lick de 3:34 a 3:43

Trecho pedido: **3:34 → 3:43** de [`mp3/Erotomania.mp3`](../../mp3/Erotomania.mp3)
(Dream Theater, *Awake*, 1994 — John Petrucci, guitarra).

| Item | Valor |
|---|---|
| Áudio | `mp3/Erotomania.mp3` (6:44, 320 kb/s, 48 kHz) |
| Trecho | **3:34.00 → 3:43.00** (9,0 s) |
| Tablatura de referência | `mp3/erotomania.gp3` (Guitar Pro 3, 171 compassos, 152 BPM nominal) |
| Compassos do trecho | **c88 a c93** (6 compassos de 4/4, ~1,62 s cada) |
| Afinação | E2 A2 D3 G3 B3 E4 (padrão) |
| Proveniência | `LickSourceType::guitarist` (transcrição de gravação) |
| Status | frase de 3:41–3:43 confirmada nota a nota; compassos anteriores com alinhamento aproximado |

## 1. Tablatura — só a guitarra do lick, com a harmonia em cima

Convenções:

- aparece **apenas a guitarra solista**; a guitarra-base saiu da tablatura e virou a
  **cifra em cima de cada compasso** (com o voicing dela em parênteses, para você poder
  tocar a harmonia e o lick juntos);
- cada coluna = **1/32 do compasso** (as tercinas de 16 avos estão marcadas com `3`);
- toda casa termina com pelo menos um traço, então `16` e `19` nunca se colam —
  `16-19-16` lê-se sem ambiguidade.

**compasso 88 — começa em 3:34.40 — harmonia: F#5** *(base: A9 · D11 · G11)*
```text
  F#5
e|------------------------------------------------------------------------------------------------|
B|------------------------------------7-----------7--9-----7--------------------------------------|
G|------------------------------------6-----------8-----------------6-----------------------------|
D|------------------------6-----8-----------8-----------------8-----------8--6-----4--------------|
A|------------------------------------------------------------------------------------4-----5-----|
E|------------------------------------------------------------------------------------------------|
                                                 3  3     3              3  3     3
```

**compasso 89 — começa em 3:36.02 — harmonia: B5** *(base: A2 · D4 · G4)*
```text
  B5
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|4-----------4-----------------------------------8-----------9-----------11----------9-----------|
D|4-----------4-----------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|

```

**compasso 90 — começa em 3:37.64 — harmonia: C#5** *(base: A4 · D6 · G6)*
```text
  C#5
e|---------------------------------------------------------------------------------------------11-|
B|------------------------------------12----------------------------------------------11-12-14----|
G|------------------------------------------------------------------------11----13----------------|
D|------------9-----------11----------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|

```

**compasso 91 — começa em 3:39.26 — harmonia: E5** *(base: A7 · D9 · G9)*
```text
  E5
e|12----------------------------------------------------------------------------------------------|
B|------------------------14----------14----------------------12-14-12-11-------------12----------|
G|------------------------------------------------------------------------13----11----------------|
D|------------------------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|

```

**compasso 92 — começa em 3:40.89 — harmonia: B5** *(base: A2 · D4 · G4)*
```text
  B5
e|---------------------16-19-16-------------------------------------------------------------------|
B|------------16-19----------------19-16----------19-16-------------------------------------------|
G|---------------------------------------18----16----------18-16----------18-16-------------------|
D|---------------------------------------------------------------18----16----------18-16----------|
A|---------------------------------------------------------------------------------------18----16-|
E|------------------------------------------------------------------------------------------------|
             3  3     3  3  3     3  3  3     3  3  3     3  3  3     3  3  3     3  3  3     3
```

**compasso 93 — começa em 3:42.51 — harmonia: D5** *(base: A5 · D7 · G7)*
```text
  D5
e|------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------|
D|------------------------------------------------------------------------------------------------|
A|17----------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------|

```

## 2. Harmonia do trecho

| compasso | começa em | cifra | voicing da base (corda · casa) |
|---|---|---|---|
| 88 | 3:34.40 | **F#5** | A9 · D11 · G11 |
| 89 | 3:36.02 | **B5** | A2 · D4 · G4 |
| 90 | 3:37.64 | **C#5** | A4 · D6 · G6 |
| 91 | 3:39.26 | **E5** | A7 · D9 · G9 |
| 92 | 3:40.89 | **B5** | A2 · D4 · G4 |
| 93 | 3:42.51 | **D5** | A5 · D7 · G7 |

O trecho está em **B maior / G# menor** (B C# D# E F# G# A#). A sequência de cifras é
`F# – B – C# – E – B – D`: V–I–ii–IV–I–bIII. A frase do compasso 92 (F#5 G#5 B5 G#5
F#5 D#5 C#5 B4) é o arpejo **B6** (3ª, 5ª, 6ª e 8ª) — cai inteirinha sobre o B5, e
também funciona sobre o F# (a 5ª do próprio acorde).

## 3. Como o trecho foi localizado no arquivo

O `.gp3` usa **152 BPM fixos**, mas a gravação tem mudanças de andamento — a
correspondência não é `segundo = compasso × duração`. O alinhamento foi ancorado na
frase final, inconfundível, e estendido para trás com o compasso medido no áudio
(~1,62 s):

```text
áudio 3:41 → 3:43 : F#5 G#5 B5 G#5 F#5 D#5 C#5 B4 | F#5  C#5 B4 G#4 F#4 | C#5 ...
gp3  compasso 92  : D#5 F#5 G#5 B5 G#5 F#5 D#5 C#5 B4 | F#5 D#5 C#5 B4 G#4 F#4 | C#5 B4 G#4 F#4 D#4 C#4
```

A mesma frase, com a mesma digitação (2ª corda 16/19, 1ª corda 16/19). Conferência
compasso a compasso por semelhança de croma com o áudio:

| compasso | começa em | hipótese escolhida | vizinha |
|---|---|---|---|
| 88 | 3:34.40 | 0,66 | 0,72 |
| 89 | 3:36.02 | 0,69 | 0,76 |
| 90 | 3:37.64 | 0,64 | 0,68 |
| 91 | 3:39.26 | 0,75 | 0,21 |
| 92 | 3:40.89 | 0,68 | **0,82** |

O compasso 92 — o único verificado nota a nota — é também o de maior pontuação.

## 4. O que a extração direta do áudio ouviu (conferência independente)

Sem usar o `.gp3`: separação de fontes (`demucs htdemucs_6s`), passa-alta em 380 Hz e
saliência harmônica por ataque. A linha mais aguda saiu como:

| tempo | nota | corda / casa | confiança |
|---|---|---|---|
| 3:35.51 | `B5` | 1ª / 19 | 2.74 |
| 3:35.75 | `C6` | 1ª / 20 | 2.00 |
| 3:35.83 | `G#5` | 1ª / 16 | 2.61 |
| 3:35.99 | `E5` | 1ª / 12 | 2.26 |
| 3:36.15 | `B4` | 2ª / 12 | 3.21 |
| 3:36.40 | `C#5` | 2ª / 14 | 3.34 |
| 3:36.71 | `B4` | 2ª / 12 | 2.80 |
| 3:37.58 | `G#4` | 3ª / 13 | 2.28 |
| 3:37.81 | `A#4` | 2ª / 11 | 3.15 |
| 3:37.91 | `C#5` | 2ª / 14 | 2.31 |
| 3:38.10 | `D#5` | 2ª / 16 | 3.35 |
| 3:38.18 | `E5` | 1ª / 12 | 3.31 |
| 3:38.79 | `G#4` | 3ª / 13 | 2.19 |
| 3:38.93 | `D#5` | 2ª / 16 | 2.50 |
| 3:39.11 | `C#5` | 2ª / 14 | 3.81 |
| 3:39.31 | `D5` | 3ª / 15 | 2.35 |
| 3:39.41 | `C#5` | 2ª / 14 | 2.99 |
| 3:39.67 | `B4` | 2ª / 12 | 3.26 |
| 3:39.89 | `A#4` | 2ª / 11 | 3.68 |
| 3:39.99 | `G#4` | 3ª / 13 | 3.14 |
| 3:40.16 | `F#4` | 3ª / 11 | 3.38 |
| 3:40.29 | `B4` | 2ª / 12 | 3.35 |
| 3:40.73 | `C5` | 2ª / 13 | 2.41 |
| 3:40.79 | `C#5` | 2ª / 14 | 2.05 |
| 3:40.92 | `B4` | 2ª / 12 | 2.16 |
| 3:40.99 | `F#5` | 2ª / 19 | 4.10 |
| 3:41.11 | `G#5` | 1ª / 16 | 3.56 |
| 3:41.19 | `B5` | 1ª / 19 | 2.71 |
| 3:41.33 | `G#5` | 1ª / 16 | 3.18 |
| 3:41.41 | `F#5` | 2ª / 19 | 3.59 |
| 3:41.50 | `D#5` | 2ª / 16 | 2.80 |
| 3:41.62 | `C#5` | 2ª / 14 | 3.66 |
| 3:41.72 | `B4` | 2ª / 12 | 4.80 |
| 3:41.81 | `F#5` | 2ª / 19 | 3.53 |
| 3:41.92 | `C#5` | 2ª / 14 | 2.98 |
| 3:42.12 | `B4` | 2ª / 12 | 4.08 |
| 3:42.22 | `G#4` | 3ª / 13 | 3.37 |
| 3:42.31 | `F#4` | 3ª / 11 | 2.21 |
| 3:42.39 | `C#5` | 2ª / 14 | 2.62 |
| 3:42.52 | `G#4` | 3ª / 13 | 2.95 |
| 3:42.71 | `F#4` | 3ª / 11 | 2.15 |
| 3:42.81 | `D5` | 3ª / 15 | 1.95 |

Confiança = saliência da nota vencedora ÷ média das candidatas na janela do ataque
(acima de ~2,2 é sólida). O filtro de 380 Hz deixa de fora o registro grave, por isso o
compasso 88 (notas em torno de B3/F#3, 185–247 Hz) aparece de forma esparsa aqui.

![notas transcritas sobre o espectrograma](img/erotomania-334-343-overlay.png)

## 5. Limites

- A tablatura vem do `.gp3` da pasta; o trabalho aqui foi **localizar o trecho e conferir
  contra o áudio**. Nos compassos 88–90 o alinhamento pode estar deslocado em um
  compasso (semelhança 0,64–0,69).
- A extração direta do áudio é **monofônica** (voz mais aguda): não separa as duas
  guitarras, acordes nem harmônicos.
- `tools/extract_lick.py` **não alinha este par automaticamente**: ele busca offset de
  0–30 s e razão de tempo ±2% em torno do BPM do Guitar Pro, e aqui a defasagem entre
  `.gp3` e gravação passa de um minuto. Resultado: trecho de 2 s com 0% de altura
  conferida. Melhoria anotada: busca de offset longa + ancoragem por frase.

## 6. Como conferir

1. Abra `mp3/Erotomania.mp3` em **3:34**.
2. Toque a cifra de cada compasso (voicing da coluna da direita) e o lick por cima.
3. O trecho termina na tercina descendente do compasso 92 (F#5 G#5 B5 G#5 F#5 D#5 C#5 B4).
4. Se a divisão dos compassos iniciais não casar, o deslocamento é de um compasso — me
   diga e eu reancoro.
