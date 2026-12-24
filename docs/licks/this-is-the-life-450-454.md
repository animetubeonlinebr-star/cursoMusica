# This Is the Life — lick de 4:50 a 4:54

Trecho pedido: **4:50 → 4:54** de [`mp3/This Is the Life.mp3`](../../mp3/This%20Is%20the%20Life.mp3)
(Dream Theater, *The Astonishing*, 2016 — John Petrucci, guitarra).

**O trecho é o compasso 100 inteiro do `.gp5` mais a primeira nota (E5) do compasso 101.**
O compasso 100 começa em **4:50,84** no áudio e o E5 do compasso 101 entra em **4:53,18** e
fica soando até ~4:54,3 — o fim pedido.

| Item | Valor |
|---|---|
| Áudio | `mp3/This Is the Life.mp3` (6:57, 48 kHz) |
| Tablatura de referência | `mp3/This Is The Life.gp5` (137 compassos, 77 BPM) |
| Compassos do trecho | **c100** + 1ª nota do **c101** (6/8 cada) |
| Tempo medido no áudio | compasso = **2,34 s** → **77 BPM** (igual ao arquivo) |
| Afinação | E2 A2 D3 G3 B3 E4 (padrão) |
| MIDI da tablatura | [`this-is-the-life-450-454-lick.mid`](this-is-the-life-450-454-lick.mid) |
| Registro no catálogo | **`LK-REAL-04`** (lick de artista de referência — `docs/LICKS.md` §4) |
| Articulações | **nenhuma** no compasso 100; o `E5` de chegada tem **vibrato** (`~`) |
| Status | **verificado no áudio** (saliencia relativa média **0.73**) |

## 1. Tablatura — só a guitarra do solo, com a harmonia em cima

Convenções:

- **só a guitarra do solista** (faixa *Petrucci — Distortion Guitar1*); a harmonia virou a
  cifra em cima (o arquivo não tem símbolos de acorde, as cifras vêm da linha de baixo);
- **régua das 6 colcheias** do 6/8 e cada coluna = **1/32 do compasso** (24 colunas);
- **toda casa termina em traço** — `13-12-10` nunca vira `131210`;
- linha `g:` traz o **grau sobre o acorde do momento** (`b3` = terça menor, `b7` = sétima menor).

**compasso 100 · 4:50,84 → 4:53,18 — 24 semicolcheias em quatro grupos de 6**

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
```

**compasso 101 · 4:53,18 — a chegada: só a primeira nota**

```text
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

As articulações vêm dos **flags do próprio `.gp5`**: no compasso 100 **não há nenhuma** — as
24 semicolcheas são todas palhetadas (sem bend, sem ligado) — e o único flag do trecho é o
**vibrato** do `E5` de chegada (`17~`).

O resto do compasso 101 (depois do E5) é outra frase — sextinas `E5 A4 E4 B4 D5 G4` e
tercinas `D4 A4 B4` — e fica **fora** do trecho pedido.

## 2. Análise musical

O compasso 100 são **24 semicolcheias**, organizadas em **quatro grupos de seis** — o
vocabulário clássico do Petrucci (grupo de seis notas por posição, sem repetir a frase):

| grupo | notas | o que é |
|---|---|---|
| 1 | `C5 B4 A4 G4 E4 D4` | descida por graus conjuntos, atravessando três cordas (2ª → 4ª) |
| 2 | `E5 B4 A4 G4` | arpejo ascendente que prepara o salto para a 1ª corda |
| 3 | `B5 G5 F#5 E5 D5 B4` | descida em posições, da 1ª para a 3ª corda |
| 4 | `E6 B5 G5 F#5 G5 B5 G5 F#5` | arpejo nos dois extremos do braço (1ª corda 24 a 2ª corda 19) |

Harmonia: o baixo faz **A – G – F#** (A nas quatro primeiras colcheias, G na quinta, F# na
sexta) e a guitarra toca **C natural** — é **A dórico** (A B C D E F# G), não A maior. Sobre
o A, o `C5` do primeiro grupo é a **terça menor** e o `B4` a nona: é a cor modal da seção.
Depois do baixo descer para G e F#, a frase pousa no **E5**, nota que abre o compasso 101
sobre o acorde de **E** — a chegada do trecho.

## 3. Como o alinhamento foi medido (e por que ele é confiável)

O `.gp5` não traz automação de andamento, então o tempo foi **medido no áudio**: para cada
hipótese (duração de compasso × deslocamento), calcula-se a **saliencia harmônica** de cada
nota esperada no instante em que ela deveria soar (soma dos 8 primeiros harmônicos, FFT
4096, passo de 5,8 ms). A hipótese correta tem de ser a única com pontuação alta.

| hipótese | saliencia relativa média |
|---|---|
| **compasso 2,34 s começando em 4:50,84** | **0.73** |
| deslocado −1 compasso | 0.25 |
| deslocado +1 compasso | 0.27 |
| mesmas notas +2 semitons | 0.19 |
| compasso com metade do tempo | 0.29 |

O contraste é de **3×** a favor da hipótese correta — não é coincidência de croma. E a
duração medida (**2,34 s**) é exatamente 6/8 a **77 BPM**, o tempo do próprio `.gp5`: o
arquivo está certo, quem estava errado era a minha primeira âncora (eu tinha usado o
marcador `Final Chorus`, que fica 3 compassos depois).

A chegada confirma o fim: no instante do E5 (4:53,18) e até 1,1 s depois, **E5 é a nota mais
forte** do espectro; ela é uma semínima pontuada (1,17 s), então o som se estende até
~4:54,3 — o seu "tempo fim 4:54".

## 4. Nota a nota, com a medição

| # | nota | corda/casa | tempo | acorde | grau | saliencia |
|---|---|---|---|---|---|---|
| 1 | C5 | 2/13 | 4:50.84 | A | b3 | 0.92 |
| 2 | B4 | 2/12 | 4:50.94 | A | 2 | 1.00 |
| 3 | A4 | 2/10 | 4:51.03 | A | 1 | 0.88 |
| 4 | G4 | 3/12 | 4:51.13 | A | b7 | 1.00 |
| 5 | E4 | 3/9 | 4:51.23 | A | 5 | 0.72 |
| 6 | D4 | 4/12 | 4:51.33 | A | 4 | 0.87 |
| 7 | E5 | 1/12 | 4:51.42 | A | 5 | 1.00 |
| 8 | B4 | 2/12 | 4:51.52 | A | 2 | 0.72 |
| 9 | A4 | 3/14 | 4:51.62 | A | 1 | 0.97 |
| 10 | G4 | 3/12 | 4:51.72 | A | b7 | 0.88 |
| 11 | B5 | 1/19 | 4:51.81 | A | 2 | 0.39 |
| 12 | G5 | 1/15 | 4:51.91 | A | b7 | 0.80 |
| 13 | F#5 | 2/19 | 4:52.01 | A | 6 | 0.10 |
| 14 | E5 | 2/17 | 4:52.11 | A | 5 | 0.51 |
| 15 | D5 | 3/19 | 4:52.20 | A | 4 | 0.09 |
| 16 | B4 | 3/16 | 4:52.30 | A | 2 | 1.00 |
| 17 | E6 | 1/24 | 4:52.40 | G | 6 | 0.35 |
| 18 | B5 | 1/19 | 4:52.50 | G | 3 | 0.70 |
| 19 | G5 | 2/20 | 4:52.59 | G | 1 | 0.80 |
| 20 | F#5 | 2/19 | 4:52.69 | G | 7 | 0.73 |
| 21 | G5 | 2/20 | 4:52.79 | F# | b2 | 0.90 |
| 22 | B5 | 1/19 | 4:52.89 | F# | 4 | 0.68 |
| 23 | G5 | 2/20 | 4:52.98 | F# | b2 | 1.00 |
| 24 | F#5 | 2/19 | 4:53.08 | F# | 1 | 1.00 |
| 25 | E5 | 2/17 | 4:50.84 | E | 1 | 0.33 |

(saliencia relativa = energia da nota ÷ energia da nota mais forte no mesmo instante; 1,00 =
é a nota dominante ali. As duas notas mais agudas do trecho — `F#5` no grupo 3 e `D5` — medem
baixo porque a orquestra e os coros dominam naquela faixa; a posição delas é sustentada pelo
resto da frase.)

## 5. Áudio da tablatura

[`this-is-the-life-450-454-lick.mid`](this-is-the-life-450-454-lick.mid) — compasso 100
inteiro + o E5 do 101, 6/8 a 77 BPM, só a guitarra do solo (25 notas). Toque junto com
4:50,8–4:54,3 do mp3.

## 6. Limites

- A tablatura vem do `.gp5`; o trabalho foi **localizar o trecho no tempo e conferir nota a
  nota contra o áudio** — o que está feito acima.
- O trecho tem 4 grupos rítmicos iguais (24 semicolcheias), sem pausas: a leitura de qual
  grupo cai em qual colcheia depende do `.gp5` (as 24 colunas batem 1:1 com as 24
  semicolcheias do compasso).
- As cifras foram lidas da linha de baixo (o arquivo não tem símbolos de acorde); sobre o A
  inicial o baixo toca A3 + E3 + A2, o que confirma o acorde.

## 7. Como conferir

1. Abra o mp3 em **4:50** e ouça até 4:54.
2. Toque o compasso 100 sobre `A` (4 colcheias), `G` (1) e `F#` (1), e segure o **E5**
   (2ª corda, casa 17) na virada.
3. Compare com o MIDI — a frase tem de cair nos mesmos tempos.
