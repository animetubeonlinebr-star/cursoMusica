# This Is the Life — lick de 4:50 a 4:54

Trecho pedido: **4:50 → 4:54** de [`mp3/This Is the Life.mp3`](../../mp3/This%20Is%20the%20Life.mp3)
(Dream Theater, *The Astonishing*, 2016 — John Petrucci, guitarra).

| Item | Valor |
|---|---|
| Áudio | `mp3/This Is the Life.mp3` (6:57, 48 kHz) |
| Tablatura de referência | `mp3/This Is The Life.gp5` (137 compassos, 77 BPM, 5 faixas de guitarra) |
| Compassos do trecho | **c103 a c105** (6/8 cada) |
| Afinação | E2 A2 D3 G3 B3 E4 (padrão) |
| MIDI da tablatura | [`this-is-the-life-450-454-lick.mid`](this-is-the-life-450-454-lick.mid) |
| Registro no catálogo | **`LK-REAL-04`** (lick de artista de referência — `docs/LICKS.md` §4) |
| Proveniência | `LickSourceType::guitarist` (transcrição de gravação) |
| Status | trecho localizado pelo marcador do refrão; bruto |

## 1. Tablatura — só a guitarra do lick, com a harmonia em cima

Convenções (as mesmas da transcrição anterior):

- **só a guitarra do solo** (faixa *Petrucci — Distortion Guitar1* do `.gp5`); a harmonia
  virou a cifra acima de cada compasso;
- **régua das 6 colcheias** do compasso 6/8 (`1` a `6`) e cada coluna = **1/64 do compasso
  (fusa)** — precisão necessária aqui por causa das fusas e das sextinas;
- **toda casa termina em traço**, então `12` e `10` nunca se colam;
- linha `g:` traz o **grau na escala de Ré maior** de cada nota;
- linha com números abaixo da pauta marca as **sextinas** (`6`) e as **tercinas** (`3`).

**compasso 103 · começa em 4:49.1** — o trecho pedido entra no meio deste compasso
```text
  C#
  1                       2                       3                       4                       5                       6
e|------------------------------------------------------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------10----------------12-10-------------------------------------------------|
G|9-----------------------------------------------9-----------------------------------------------12----------11----------9-----------------------|
D|------------------------------------------------------------------------------------------------------------------------------------11----------|
A|------------------------------------------------------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------------------------------------------------------|
g:2...............................................2.......................5.................6..5..4...........3...........2...........7...........
```

**compasso 104 · começa em 4:51.4**
```text
  A                                               G                                               F#
  1                       2                       3                       4                       5                       6
e|---------------------------------------------------------------------------------------------------------14----15-------17-------21-------------|
B|------------------------------------------------------15----14-------------------14----15-------17-------------------------------------19-------|
G|------------------12----11----------------12----16----------------16----14----------------------------------------------------------------------|
D|------11----14----------------14----14----------------------------------------------------------------------------------------------------------|
A|12----------------------------------------------------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------------------------------------------------------|
                                                                        6        6     6        6        6     6        3        3     3
g:5.....7.....2.....4.....3.....2.....2.....4.....6.....1.....7.....6.....5........7.....1........2........3.....4........5........7.....3........
```

**compasso 105 · começa em 4:53.8**
```text
  D
  1                       2                       3                       4                       5                       6
e|22----------------------------------------------------------------------------------------------------------------------------------------------|
B|------------------------------------------------------------------------------------------------------------------------------------------------|
G|------------------------------------------------------------------------------------------------------------------------------------------------|
D|------------------------------------------------------------------------------------------------------------------------------------------------|
A|------------------------------------------------------------------------------------------------------------------------------------------------|
E|------------------------------------------------------------------------------------------------------------------------------------------------|
g:1...............................................................................................................................................
```

## 2. Harmonia e análise

| compasso | começa em | cifra | notas da guitarra |
|---|---|---|---|
| 103 | 4:49.1 | C#5 | E4 E4 A4 B4 A4 G4 F#4 E4 C#4 |
| 104 | 4:51.4 | A5 → G5 → F#5 | A3 C#4 E4 G4 F#4 E4 E4 G4 B4 D5 C#5 B4 · A4 C#5 D5 E5 F#5 G5 · A5 C#6 F#5 |
| 105 | 4:53.8 | D5 | D6 |

O trecho é o **fim do solo principal** (o `.gp5` marca `Main Guitar-Solo` no c89) e termina
no primeiro tempo do **refrão final** (`Final Chorus`, c105).

- **c103** — sobre `C#5`, a frase gira em torno da 2ª e desce a escala (`2 … 5 6 5 4 3 2 7`) e para em `C#4` (a 7ª de Ré): a mão fica na região 9–12.
- **c104** — o coração do lick. Sobre o baixo descendente **A – G – F#** a guitarra arpeja
  **Am7** (A C E G), repete o desenho, e então **sobe a escala de Ré maior em fusas por
  posições**: `A4 C#5 D5 E5 F#5 G5` (sextinas) e `A5 C#6 F#5` (tercinas), com a mão subindo
  da 5ª corda até a 1ª casa 21.
- **c105** — a chegada: **D6** (1ª corda, casa 22) sustentado, sobre o acorde de **D** que
  abre o refrão. É a nota mais aguda do trecho e o alvo melódico de toda a subida.

Graus na escala de Ré maior: `A=5, C#=7, D=1, E=2, F#=3, G=4, B=6` — o c104 é literalmente
`5 7 2 4 3 2 2 4 6 1 7 6 | 5 7 1 2 3 4 | 5 7 3`, ou seja, uma subida por graus conjuntos
por três oitavas.

## 3. Áudio da tablatura

[`this-is-the-life-450-454-lick.mid`](this-is-the-life-450-454-lick.mid) — 3 compassos de
6/8 a 77 BPM, só a guitarra do solo (31 notas). Abra no Guitar Pro/Reaper e toque junto com
4:49–4:54 do mp3.

## 4. Como o trecho foi localizado

O `.gp5` traz **marcadores de seção**: `Main Guitar-Solo` (c89) e `Final Chorus` (c105).
A 77 BPM — o tempo do próprio arquivo, 4/4 e 6/8 misturados — o compasso 105 começa em
**4:53,8**, exatamente o fim pedido (4:54). Daí para trás, cada compasso de 6/8 dura
2,34 s: c104 começa em **4:51,4** e c103 em **4:49,1**.

Conferência no áudio (banda 600–3000 Hz, ataques por segundo):

| janela | ataques/s | o que é |
|---|---|---|
| 4:46 – 4:50 | ~6 | notas longas do fim da frase anterior |
| **4:51 – 4:53** | **~10** | as fusas/sextinas do c104 |
| 4:53,8 – 4:54 | 1 ataque | o D6 longo que abre o refrão |

## 5. Limites

- O `.gp5` **não traz automação de andamento** por compasso, e o total do arquivo
  (507 tempos = **395 s** a 77 BPM) é menor que o mp3 (**417,5 s**): existe mudança de
  andamento em algum ponto da música. O alinhamento aqui está **ancorado no marcador do
  refrão**; o trecho anterior pode estar deslocado.
- As cifras foram lidas da linha de baixo do `.gp5` (o arquivo não tem símbolos de acorde);
  o `D5` do c105 vem do voicing D–A de D4/A3/D3/A2 sob o D6.
- A transcrição direta do áudio (pyin/saliência) **não funcionou** neste trecho: a mixagem
  da *Astonishing* é densa (orquestra + coros) e o rastreador de altura fica preso na
  energia grave. Aqui a tablatura vem da partitura, conferida por densidade de ataques.
- O `.gp5` marca armadura de Dó maior; a música está em **Ré maior** (todas as notas do
  trecho pertencem a Ré maior).

## 6. Como conferir

1. Abra `mp3/This Is the Life.mp3` em **4:49** e ouça até 4:54.
2. Toque as cifras (`C#5`, depois `A5 – G5 – F#5`, depois `D5`) e o lick por cima.
3. Compare com o MIDI: a subida em fusas tem de cair nos mesmos tempos.
4. A última nota é o **D6** (1ª corda, casa 22) junto com o primeiro acorde do refrão.
