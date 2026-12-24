# Barstool Warrior — lick de 4:49 a 4:50

Trecho pedido: **4:49 → 4:50** de
[`mp3/Barstool Warrior - Dream Theater.mp3`](../../mp3/Barstool%20Warrior%20-%20Dream%20Theater.mp3)
(Dream Theater, *Distance over Time*, 2019 — John Petrucci, guitarra).

| Item | Valor |
|---|---|
| Áudio | `mp3/Barstool Warrior - Dream Theater.mp3` (6:44) |
| Tablatura de referência | `mp3/barstool_warrior.gp5` (205 compassos, 156 BPM, 7 faixas) |
| Compasso do trecho | **c159** (6/4), de **4:49,31** a **4:51,61** |
| Andamento medido | **156,2 BPM** (compasso de 6/4 = 2,30 s) |
| Afinação | E2 A2 D3 G3 B3 E4 (padrão) |
| MIDI da tablatura | [`barstool-warrior-449-450-lick.mid`](barstool-warrior-449-450-lick.mid) |
| Registro no catálogo | **`LK-REAL-05`** (lick de artista de referência — `docs/LICKS.md` §4.1) |
| Status | verificado no áudio |

## 1. Tablatura

O que está dentro da janela de 1 s (4:49–4:50) é o **começo do compasso 159**: a guitarra
ataca um **A#5 longo** (bend com vibrato) e só volta a atacar em **F5**, já em 4:50,46. Por
isso a tablatura abaixo traz o **compasso inteiro** — é a frase que começa nessa janela.

```text
  Gm
  1           2           3           4           5           6
e|18----------------------------------------------15----------------------|
B|------------------------------------18----------------18-15-------------|
G|------------------------------------------------------------17----15----|
D|---------------------------------------------------------------------17-|
A|------------------------------------------------------------------------|
E|------------------------------------------------------------------------|
g:b3..................................b7..........1.....b7.5..4.....b3.1..
```

- cada coluna = **1/16** do compasso (6/4, seis tempos de semínima);
- **toda casa termina em traço** — `18` e `15` nunca se colam;
- `g:` = grau sobre **Gm** (`G=1, A#=b3, C=4, D=5, F=b7`).

## 2. Harmonia

`Gm` — o baixo faz **G1** inteiro e o teclado toca **A#4 + G4** (terça e fundamental); nos
tempos 5 e 6 o teclado sobe **C5** e **D5**, e a guitarra responde por cima.

A frase é um **Gm7** clássico: começa na **terça menor** (`A#5`), desce para a **sétima**
(`F5`), toca a **fundamental** (`G5`), volta à sétima, e cai **D5 – C5 – A#4 – G4** (5ª, 4ª,
3ª, 1ª) — ou seja, a escala de Gm resolvendo na tônica.

## 3. Como o trecho foi localizado

Sem automação de andamento no `.gp5`, o tempo foi medido no áudio: ajuste de
*(andamento × deslocamento)* maximizando a **saliência harmônica** de cada nota do compasso
no instante em que ela deveria soar (FFT 4096, passo de 5,8 ms), usando os compassos 158–161.

| ajuste | saliência relativa média |
|---|---|
| **156,2 BPM, c159 em 4:49,31** | **0,73** |
| deslocado −1 compasso | 0,31 |
| deslocado +1 compasso | 0,38 |
| notas +2 semitons | 0,29 |

Conferência independente pela leitura da melodia no áudio (pico espectral a cada 50 ms): entre
4:49,3 e 4:49,8 o áudio sustenta **A#5** (com vibrato), e o ataque seguinte em registro agudo
aparece em **4:50,8** (`G5`) — coerente com a tablatura.

## 4. Nota a nota

| # | nota | corda/casa | tempo | grau em Gm |
|---|---|---|---|---|
| 1 | `A#5` | 1/18 | 4:49.31 | b3 |
| 2 | `F5` | 2/18 | 4:50.46 | b7 |
| 3 | `G5` | 1/15 | 4:50.84 | 1 |
| 4 | `F5` | 2/18 | 4:51.04 | b7 |
| 5 | `D5` | 2/15 | 4:51.13 | 5 |
| 6 | `C5` | 3/17 | 4:51.23 | 4 |
| 7 | `A#4` | 3/15 | 4:51.42 | b3 |
| 8 | `G4` | 4/17 | 4:51.51 | 1 |

MIDI (o app toca e cobra esta sequência): `82 77 79 77 74 72 70 67`

## 5. Limites

- A janela de 1 s pedida cobre só o **primeiro ataque** do compasso; a frase completa (o que
  o aluno estuda) está no compasso 159 inteiro, reproduzido acima.
- O `A#5` é uma nota **bendida** no disco: a tablatura registra a altura escrita
  (1ª corda, casa 18) e não o movimento do bend — o `gp5` também não o detalha.
- O trecho tem 8 notas; o resto do compasso (tempos 5 e 6) são as mesmas notas em registro
  mais baixo (`C5 D5` do teclado) — não confundir com a guitarra.

## 6. Como conferir

1. Abra o mp3 em **4:49** e ouça até 4:52.
2. Toque o `A#5` (1ª corda, casa 18) segurando com vibrato e resolva como está na tablatura.
3. Compare com o MIDI.
