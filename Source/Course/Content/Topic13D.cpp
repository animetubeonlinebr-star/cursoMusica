#include "Course/Content/Topics.h"

// Topic 13D — Escalas harmônicas e melódicas (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (teoria elementar, teoria da música, improvisação pop, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13D()
{
    return {

        p (
            "A escala menor natural tem um problema antigo: o seu quinto grau é um acorde "
            "menor. Em Lá menor, o quinto grau é o Em7 — e um acorde menor não puxa para "
            "a tônica como um dominante. Durante séculos, os compositores resolveram isso "
            "elevando a sétima da escala: o Sol virou Sol sustenido, o Em7 virou E7, e a "
            "cadência passou a fechar. A escala que resulta disso é a menor harmônica."),
        p (
            "A menor melódica nasceu de outro problema: a segunda aumentada que a harmônica "
            "cria entre a sexta menor e a sétima maior (Fá e Sol sustenido, em Lá) é "
            "difícil de cantar. A solução foi elevar também a sexta na subida, e manter a "
            "sexta menor na descida. O jazz pegou a versão ascendente e transformou-a numa "
            "escala própria — a menor melódica de jazz, usada de baixo para cima e de cima "
            "para baixo."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui as sonoridades são duas escalas com nome próprio, aplicadas "
            "sobre o II–V–i menor (H9) e sobre um standard com modulação (H16). Regra de "
            "compatibilidade: a harmônica e a melódica só soam sobre bases que evidenciem "
            "a sétima maior e a sexta maior — normalmente o dominante do menor."),

        h ("A menor harmônica"),
        p (
            "A menor harmônica de Lá é Lá, Si, Dó, Ré, Mi, Fá, Sol sustenido. Em relação à "
            "menor natural, muda uma nota: a sétima. Essa única nota cria um intervalo de "
            "segunda aumentada entre o Fá e o Sol sustenido — o intervalo que dá à escala o "
            "seu som reconhecível, meio oriental, meio barroco, e que a música flamenca, a "
            "música árabe e o metal neoclássico usam à exaustão."),
        p (
            "Harmonicamente, a escala gera uma família de acordes muito usada: o i menor "
            "com sétima maior (Am(maj7)), o ii meio-diminuto (Bm7(b5)), o III aumentado "
            "(C7M#5), o iv menor (Dm7), o V7 (E7) e o vii diminuto (G#º7). O vii diminuto "
            "é o acorde mais característico: ele é o dominante sem fundamental, e resolve "
            "na tônica com uma força que nenhum outro acorde da escala tem."),
        tbl ({ "Grau", "Nota em Lá", "Acorde na harmônica", "Função" }, {
            { "1", "A", "Am(maj7)", "tônica" },
            { "2", "B", "Bm7(b5)", "preparação" },
            { "3", "C", "C7M#5", "mediante, cor de aumentado" },
            { "4", "D", "Dm7", "subdominante menor" },
            { "5", "E", "E7", "dominante que resolve" },
            { "6", "F", "F7M", "submediante" },
            { "7", "G#", "G#º7", "dominante sem fundamental" },
        }),
        img ("m13_harmonica_melodica",
             "Menor natural, harmônica e melódica em Lá. A harmônica eleva a sétima (Sol "
             "sustenido); a melódica eleva a sexta e a sétima (Fá sustenido e Sol "
             "sustenido)."),

        h ("A menor melódica"),
        p (
            "A menor melódica de Lá, na forma usada pelo jazz, é Lá, Si, Dó, Ré, Mi, Fá "
            "sustenido, Sol sustenido. Ela soa como uma escala menor com a parte de cima "
            "maior: a terça continua menor, mas a sexta e a sétima são maiores. É a escala "
            "do acorde m(maj7), do m6 e de boa parte do som de jazz moderno sobre acordes "
            "menores com extensões."),
        p (
            "O que torna a melódica tão importante não é ela mesma, e sim os seus modos. O "
            "quarto modo é a escala lídia dominante (usada sobre dominantes com #11); o "
            "sexto é a locria com segunda natural (usada sobre o iiø); o sétimo é a escala "
            "alterada (usada sobre o dominante alterado, com b9, #9, #11 e b13). Quem "
            "aprende a melódica ganha, de uma vez, o vocabulário de tensão do jazz "
            "moderno."),
        tbl ({ "Modo da melódica", "Sobre", "Cor" }, {
            { "1º — menor melódica", "m(maj7), m6", "menor com brilho" },
            { "4º — lídia dominante", "7 com #11", "dominante luminoso" },
            { "6º — locria 2", "m7(b5)", "meio-diminuto com nona" },
            { "7º — alterada", "7 alterado", "tensão máxima, resolve por semitom" },
        }),

        h ("Sobre o II–V–i menor"),
        p (
            "O II–V–i menor (base H9: Bm7(b5) – E7 – Am7) é o contexto em que as duas "
            "escalas aparecem juntas. Sobre o Bm7(b5), a melodia usa a locria com segunda "
            "natural (ou a menor natural de B); sobre o E7, usa a menor harmônica de Lá — "
            "que contém o Sol sustenido, a terça do dominante; sobre o Am7, volta à menor "
            "natural de Lá. Cada acorde tem a sua escala, e a passagem de uma para outra é "
            "o que faz a cadência funcionar."),
        p (
            "É importante entender por que a escala muda no dominante e não antes. O "
            "Bm7(b5) não contém o Sol sustenido, e o Am7 também não: se a melodia usasse a "
            "harmônica o tempo todo, o Sol sustenido apareceria contra acordes que não o "
            "sustentam. A regra de compatibilidade, aplicada acorde a acorde, resolve o "
            "problema: cada escala vale onde o acorde a sustenta."),
        aud ({ "A4", "B4", "C5", "D5", "E5", "F5", "G#5", "A5" },
             "A menor harmônica de Lá subindo: o Fá e o Sol sustenido formam a segunda "
             "aumentada que dá o caráter da escala. Ouça como o Sol sustenido pede o Lá."),
        part ("m13_partitura_d", { "A4", "B4", "C5", "D5", "E5", "F5", "G#5", "A5" },
              "Partitura do lick D: a menor harmônica subindo até a tônica aguda. Toda "
              "partitura tem o seu áudio."),

        h ("Sobre o standard com modulação"),
        p (
            "No standard que modula (base H16: Dm7 – G7 – C7M – Em7 – A7 – Dmaj7), as duas "
            "escalas não aparecem como centro, e sim como cor local. Sobre o A7, que é o "
            "dominante de Ré, a melódica alterada (ou a harmônica de Ré) oferece as tensões "
            "que resolvem no Dmaj7. Sobre o Em7, a dórica dá a cor modal. O aluno que "
            "conhece as duas escalas passa a escolher a tensão em vez de aceitá-la."),
        p (
            "Há um detalhe que separa amador e profissional nesse ponto: a escala "
            "escolhida precisa preparar o acorde seguinte. Sobre o A7, a tensão que resolve "
            "em Ré é o Si bemol (b9) e o Fá (b13); a escala alterada oferece as duas. "
            "Escolher a escala em função do alvo, e não do acorde em si, é o que a Etapa 13 "
            "chama de intenção."),
        b ("No II–V–i menor: locria 2 no iiø, harmônica no V7, menor natural no i."),
        b ("No standard que modula: a escala do dominante prepara o acorde seguinte."),
        b ("A escala muda onde o acorde sustenta a nota nova — nunca antes."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico D é a menor harmônica de Lá subindo em oito notas, do Lá "
            "grave ao Lá agudo. Ele existe para fixar o som da segunda aumentada: o Fá "
            "seguido do Sol sustenido é o gesto que identifica a escala, e quem o toca "
            "devagar aprende a ouvi-lo antes de tocar rápido. A chegada na tônica aguda "
            "fecha a frase com o repouso que a escala pede."),
        p (
            "O exercício obriga esse lick sobre o II–V–i menor (H9), com as escalas "
            "declaradas acorde a acorde. É a primeira vez na etapa em que o aluno toca uma "
            "frase cuja escala muda dentro do exercício — e o app confere nota a nota "
            "contra a harmonia em vigor. Se o Sol sustenido aparecer sobre o Am7, ele não "
            "estará na escala declarada daquele trecho, e o app aponta."),
        b ("Lick D: A – B – C – D – E – F – G# – A (menor harmônica ascendente)."),
        b ("Toque sobre H9; o app confere as notas contra a escala de cada acorde."),
        b ("Meta de tempo: 108 BPM, com a segunda aumentada audível."),

        h ("Como estudar as duas escalas"),
        p (
            "Comece pela diferença. Toque a menor natural, depois a harmônica, depois a "
            "melódica, sempre de Lá a Lá, e cante cada uma. A natural tem o Sol; a "
            "harmônica tem o Sol sustenido; a melódica tem o Fá sustenido e o Sol "
            "sustenido. Três escalas, três cores, uma tônica. Esse é o exercício que "
            "organiza todo o resto."),
        p (
            "Depois, associe cada escala ao seu acorde. Toque um E7 e sustente o Sol "
            "sustenido; toque um Am7 e sustente o Sol natural. A diferença de som é "
            "imediata, e o ouvido aprende que a escala não é um exercício de dedos: é uma "
            "resposta a uma pergunta harmônica. Por último, leve o lick D para a grade e "
            "observe onde ele encosta na harmonia — o Fá cai sobre o Bm7(b5), o Sol "
            "sustenido cai sobre o E7."),
        c (
            "Rotina sugerida: 5 minutos de três escalas (natural, harmônica, melódica) na "
            "mesma posição, 5 minutos de cadência menor com a escala certa em cada acorde e "
            "5 minutos de lick D na grade."),

        h ("Onde essas escalas aparecem"),
        p (
            "A menor harmônica é onipresente na música tonal menor: toda cadência menor do "
            "barroco ao rock passa pelo dominante com sétima elevada. Na guitarra, ela "
            "aparece no metal neoclássico (como base do fraseado rápido), no flamenco (na "
            "forma do frígio dominante) e em boa parte do repertório de jazz latino. "
            "Reconhecer o som da segunda aumentada é reconhecer metade dessas músicas."),
        p (
            "A menor melódica, na versão de jazz, é mais recente: ela se consolidou no "
            "bebop e virou a base do vocabulário moderno. Os seus modos — lídia dominante, "
            "alterada, locria com segunda natural — são as escalas que os improvisadores "
            "usam sobre dominantes e meio-diminutos. Quando alguém diz que um solo \"soa "
            "moderno\", muitas vezes está ouvindo um modo da melódica."),
        tbl ({ "Contexto", "Escala", "Exemplo de uso" }, {
            { "Cadência menor", "menor harmônica", "E7 resolvendo em Am" },
            { "Dominante alterado", "alterada (7º modo da melódica)", "G7alt resolvendo em Cm" },
            { "Dominante com #11", "lídia dominante (4º modo)", "F7#11 em progressão blues" },
            { "Meio-diminuto", "locria com 2 (6º modo)", "Bm7(b5) no II–V–i menor" },
            { "Flamenco", "frígio dominante (5º modo da harmônica)", "E7 sobre Am espanhol" },
        }),

        h ("As duas escalas no braço"),
        p (
            "Na guitarra, a harmônica e a melódica aparecem nas mesmas posições da menor "
            "natural, com um ou dois dedos deslocados. Isso é uma vantagem enorme: você não "
            "precisa aprender três desenhos novos, precisa aprender onde ficam as notas que "
            "mudam. Na quinta posição de Lá menor, por exemplo, o Sol está na segunda corda, "
            "casa 8; na harmônica, o mesmo lugar passa a ser Sol sustenido (casa 9)."),
        p (
            "O hábito mais produtivo é estudar por tríades. Toque a tríade de Am, depois a "
            "de E7, e observe como o Sol sustenido está na tríade do dominante. A escala "
            "harmônica nada mais é do que a menor natural com a terça do dominante "
            "incorporada — e essa frase resolve a teoria inteira. Quem pensa em tríades "
            "acha a nota; quem pensa em desenho decora posições."),
        p (
            "A melódica, por sua vez, é a escala do acorde m(maj7). Na guitarra, isso "
            "significa que as formas de acorde com sétima maior sobre a terça menor "
            "aparecem naturalmente na escala. Estudar a melódica por arpejos de m(maj7) e "
            "m6 é mais eficiente do que estudar o desenho de ponta a ponta, porque liga "
            "cada nota a um acorde real."),
        b ("Mesmas posições da menor natural: mude as notas, não o desenho."),
        b ("Harmônica = menor natural + terça do dominante."),
        b ("Melódica = escala do m(maj7); estude por arpejos."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é usar a harmônica sobre a tônica menor. O Sol sustenido "
            "sobre o Am7 é uma segunda menor contra o Sol do acorde: soa duro, e o ouvido "
            "espera resolução imediata. A harmônica pertence ao dominante, e é lá que ela "
            "brilha; usá-la na tônica é trocar a cor por atrito."),
        p (
            "O segundo erro é tocar a melódica como se fosse a natural, com a sexta menor. "
            "A melódica de jazz tem sexta maior; tocar o Fá natural sobre um acorde que "
            "declara Fá sustenido é tocar fora da escala, mesmo que a nota seja bonita "
            "isolada. A escala é uma decisão: se você escolheu a melódica, assuma a sexta "
            "maior."),
        p (
            "O terceiro erro é estudar as duas escalas só como dedilhado. Elas não são "
            "ginástica: são respostas harmônicas. Quem decora o desenho e não sabe em que "
            "acorde usá-lo toca a escala no lugar errado e conclui que \"não soa bem\". O "
            "problema nunca foi a escala — foi o acorde."),
        b ("Harmônica no dominante; natural na tônica menor."),
        b ("Melódica de jazz tem sexta e sétima maiores — assuma as duas."),
        b ("Decore o desenho e o acorde: escala sem contexto não é intenção."),

        h ("Fechando o tópico"),
        p (
            "As escalas harmônica e melódica mostram que uma intenção pode ser uma escala "
            "inteira, com nome, história e família de acordes. Elas também mostram o limite "
            "da intenção: fora do contexto que as sustenta, soam erradas. A regra de "
            "compatibilidade não é burocracia — é o que separa a cor do atrito."),
        p (
            "No próximo tópico, a intenção espanhola usa uma terceira escala com nome "
            "próprio — o frígio — sobre uma progressão que a evidencia de ponta a ponta. É "
            "o exemplo mais claro de que harmonia e escala podem ser escolhidas juntas."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com o Sol sustenido "
            "resolvendo no Lá — é isso que o app cobra e é isso que o ouvido espera."),
    };
}

} // namespace cursomusica::content
