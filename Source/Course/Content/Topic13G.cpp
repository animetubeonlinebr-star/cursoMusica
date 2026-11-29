#include "Course/Content/Topics.h"

// Topic 13G — Tensão diminuta e escalas simétricas de oito notas (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (teoria da música, improvisação pop, estudos de guitarra, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13G()
{
    return {

        p (
            "Todas as escalas estudadas até aqui têm um centro: a tônica pesa mais que as "
            "outras notas, e a frase tende a voltar para ela. As escalas simétricas "
            "rompem com isso. A diminuta divide a oitava em oito partes alternando tom e "
            "semitom; a de tons inteiros divide a oitava em seis partes iguais. O resultado "
            "é uma escala sem gravidade: qualquer nota pode ser o começo, e nenhuma soa "
            "como chegada."),
        p (
            "É exatamente essa ausência de centro que faz a sonoridade diminuta ser tão "
            "útil sobre dominantes. O dominante é o acorde da tensão: ele não é repouso, é "
            "passagem. Sobre ele, uma escala sem centro produz a instabilidade que o "
            "momento pede — e resolve quando a harmonia resolve."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui a sonoridade é a tensão diminuta, aplicada sobre o vamp "
            "dominante (H3), sobre o turnaround dominante (H11) e sobre o standard com "
            "dominantes secundárias (H16). Regra de compatibilidade: o dominante precisa "
            "aceitar a tensão e oferecer resolução coerente."),

        h ("Simetria: o que muda"),
        p (
            "A escala diminuta meio-tom/tom, sobre Mi, é Mi, Fá, Sol, Sol sustenido, Lá "
            "sustenido, Si, Dó sustenido, Ré. Se você começar a mesma escala no Sol "
            "sustenido (três semitons acima), obtém as mesmas notas. Se começar no Dó "
            "sustenido (seis semitons acima), idem. Essa repetição a cada três semitons é "
            "a definição de simetria, e é o que faz a escala servir a quatro dominantes "
            "diferentes com o mesmo material."),
        p (
            "Em termos práticos, isso é uma economia enorme: uma única escala diminuta "
            "cobre E7, G7, Bb7 e Db7. Quem aprende o desenho uma vez toca os quatro "
            "dominantes. Em troca, perde a referência tonal: a frase não sabe onde está, e "
            "por isso precisa de resolução externa — o acorde seguinte é que dá sentido ao "
            "que foi tocado."),
        tbl ({ "Escala", "Notas sobre E", "Simetria", "Uso típico" }, {
            { "diminuta (H-W)", "E F G G# A# B C# D", "tom, semitom", "dominante com b9, #9, #11, 13" },
            { "diminuta (W-H)", "E F# G A Bb C Db Eb", "semitom, tom", "acorde diminuto" },
            { "tons inteiros", "E F# G# A# C D", "só tons", "dominante com #5, acorde aumentado" },
        }),
        img ("m13_diminuta",
             "A escala diminuta meio-tom/tom sobre Mi, no braço. O desenho se repete a cada "
             "três semitons — é o que permite usar a mesma escala sobre quatro dominantes."),

        h ("A dominante diminuta"),
        p (
            "Sobre um dominante, a escala mais usada é a diminuta meio-tom/tom: ela oferece "
            "b9, #9, #11 e 13, que são exatamente as tensões que um dominante alterado "
            "aceita. Sobre E7, as notas da escala produzem E (fundamental), Fá (b9), Sol "
            "(#9), Sol sustenido (terça), Lá sustenido (b5/#11), Si (5), Dó sustenido (13) e "
            "Ré (b7). É o dominante mais tenso possível sem sair da lógica do acorde."),
        p (
            "O vamp de E7#9 (base H3) é o laboratório ideal porque já contém duas dessas "
            "tensões na própria formação: a #9 (Sol) e a terça maior (Sol sustenido). "
            "Sobre ele, a escala diminuta não inventa nada — ela organiza o que o acorde já "
            "declara. O exercício do tópico declara a escala diminuta e obriga o lick, para "
            "que o aluno ouça a simetria antes de tentar usá-la em contexto."),
        aud ({ "E4", "F4", "G4", "G#4", "A#4", "B4" },
             "O começo da escala diminuta sobre Mi: tom, semitom, tom, semitom. Ouça como o "
             "desenho não aponta para nenhuma nota em especial."),
        part ("m13_partitura_g", { "E4", "F4", "G4", "G#4", "A#4", "B4", "C#5", "D5" },
              "Partitura do lick G: a escala diminuta meio-tom/tom sobre o dominante. Toda "
              "partitura tem o seu áudio."),

        h ("Sobre o turnaround dominante"),
        p (
            "O turnaround dominante (base H11: C7 – A7 – D7 – G7) é a sequência de quatro "
            "dominantes mais comum do repertório. Sobre ele, a escala diminuta pode ser "
            "usada de duas maneiras. A primeira é aplicar uma escala por acorde (a diminuta "
            "de cada fundamental). A segunda é explorar a simetria: como a diminuta cobre "
            "quatro dominantes, uma única escala resolve os quatro acordes — e a frase "
            "inteira fica coerente sem que você precise mudar de desenho."),
        p (
            "A segunda opção é mais elegante e mais difícil de controlar. Como a escala não "
            "tem centro, a frase precisa criar o seu próprio discurso: motivo, sequência, "
            "variação. Sem isso, o resultado soa como exercício de dedilhado. O turnaround "
            "é, por isso, o melhor lugar para estudar a sonoridade diminuta: a harmonia "
            "muda a cada compasso e a escala não, e o aluno aprende a fazer a frase "
            "acompanhar a harmonia por outros meios que não a troca de escala."),
        tbl ({ "Compasso", "Acorde", "Escala", "Nota de tensão" }, {
            { "1", "C7", "diminuta de C (H-W)", "b9 (Db) e #9 (Eb)" },
            { "2", "A7", "diminuta de A (H-W)", "b9 (Bb) e #9 (C)" },
            { "3", "D7", "diminuta de D (H-W)", "b9 (Eb) e #9 (F)" },
            { "4", "G7", "diminuta de G (H-W)", "b9 (Ab) e #9 (A)" },
        }),

        h ("Sobre o standard"),
        p (
            "No standard com dominantes secundárias (H16), a escala diminuta aparece como "
            "cor local: sobre o A7 que resolve em Ré, a diminuta de A oferece b9 (Si "
            "bemol) e #9 (Dó), que resolvem no Lá e no Ré do acorde seguinte. É a mesma "
            "lógica da aproximação cromática do tópico F, mas com uma escala inteira em vez "
            "de uma nota."),
        p (
            "Aqui vale a regra de compatibilidade em toda a sua força. A diminuta sobre um "
            "acorde de repouso é praticamente impossível de sustentar: não há resolução "
            "próxima, e o ouvido se perde. Sobre um dominante, ela é natural. A escala não "
            "é boa nem ruim: ela é adequada ou inadequada ao acorde em vigor."),
        b ("Uma diminuta cobre quatro dominantes separados por três semitons."),
        b ("Sobre o turnaround, a frase precisa criar o discurso que a escala não cria."),
        b ("Diminuta sobre acorde de repouso não funciona: falta resolução."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico G é a escala diminuta meio-tom/tom sobre Mi, em oito notas "
            "ascendentes: Mi, Fá, Sol, Sol sustenido, Lá sustenido, Si, Dó sustenido, Ré. É "
            "o lick mais \"teórico\" da etapa: ele não conta uma história, ele mostra um "
            "desenho. E é exatamente isso que o aluno precisa ouvir primeiro — o som da "
            "simetria, sem a expectativa de resolução que as outras escalas criam."),
        p (
            "O exercício obriga esse lick sobre o vamp de E7#9 (H3), com a escala diminuta "
            "declarada. Depois, o mesmo material é usado sobre o turnaround (H11) e sobre o "
            "standard (H16), onde a resolução aparece. A sequência é deliberada: primeiro o "
            "som puro, depois o som em contexto."),
        b ("Lick G: E – F – G – G# – A# – B – C# – D (diminuta meio-tom/tom)."),
        b ("Toque sobre o vamp de E7#9 (H3); o app aceita as tensões declaradas."),
        b ("Meta de tempo: 108 BPM, com a simetria audível."),

        h ("Como estudar a simetria"),
        p (
            "Comece pelo desenho, não pela teoria. Toque a escala diminuta de Mi subindo e "
            "descendo, em uma corda, e observe a repetição: tom, semitom, tom, semitom. "
            "Depois comece a mesma escala três semitons acima (Sol sustenido) e confirme "
            "que são as mesmas notas. A simetria deixa de ser um conceito e passa a ser uma "
            "sensação de mão."),
        p (
            "Em seguida, aplique sobre o turnaround: toque a mesma escala sobre C7, A7, D7 e "
            "G7, sem mudar de desenho, e escute como a mesma nota muda de função em cada "
            "acorde. O Lá sustenido é #9 sobre C7 e b9 sobre A7: a mesma nota, dois "
            "nomes, duas funções. É isso que a simetria permite — e é o que obriga a "
            "pensar na harmonia em vigor em vez de pensar no desenho."),
        c (
            "Rotina sugerida: 5 minutos de escala diminuta em uma corda (subindo e "
            "descendo), 5 minutos de quatro dominantes com a mesma escala e 5 minutos de "
            "lick G na grade."),

        h ("Tons inteiros: a outra simetria"),
        p (
            "A escala de tons inteiros é a simetria mais radical: seis notas separadas por "
            "um tom cada. Sobre Dó, é Dó, Ré, Mi, Fá sustenido, Sol sustenido, Lá "
            "sustenido. Ela divide a oitava em duas partes iguais, e por isso só existem "
            "duas escalas de tons inteiros possíveis — a de Dó e a de Ré bemol. Todas as "
            "outras são rotações dessas duas."),
        p (
            "Harmonicamente, a escala de tons inteiros gera o acorde aumentado (C, E, G#) e "
            "o dominante com quinta aumentada (C7#5). Ela é muito usada em trilha sonora "
            "para criar suspensão: a frase soa em suspenso, sem gravidade, e o ouvinte fica "
            "esperando uma resolução que não vem. É a sonoridade do sonho, do transe, do "
            "deslocamento."),
        p (
            "Para o guitarrista, o desenho é simples: dois trastes por corda, sempre. O que "
            "muda é a escolha das notas que você expõe — porque, sem centro, a frase precisa "
            "de outro tipo de organização. Motivo, sequência e dinâmica substituem a "
            "gravidade tonal. É o mesmo problema da diminuta, levado ao extremo."),
        tbl ({ "Escala", "Notas sobre C", "Acorde gerado", "Efeito" }, {
            { "tons inteiros", "C D E F# G# A#", "C7#5, Caug", "suspensão, sonho" },
            { "diminuta (H-W)", "C Db Eb E F# G A Bb", "C7(b9,#9,#11)", "tensão de dominante" },
            { "diminuta (W-H)", "C D Eb F Gb Ab A B", "Cº7", "tensão de diminuto" },
        }),

        h ("Onde a simetria aparece"),
        p (
            "A sonoridade diminuta está em toda parte, mesmo quando não é chamada pelo "
            "nome. Ela aparece nos turnarounds de blues (o #Iº7 que passa entre o I e o "
            "ii), nas pontes de standards, nos arranjos de big band e em boa parte do metal "
            "neoclássico. A escala de tons inteiros aparece em trilhas de suspense, em "
            "passagens de Debussy e em solos de jazz dos anos 1960."),
        p (
            "Reconhecer essas sonoridades de ouvido é o objetivo prático do tópico. Quando "
            "você escuta um acorde que \"não sabe para onde vai\", provavelmente está "
            "ouvindo uma simetria. Quando escuta uma frase que \"flutua\", idem. O nome "
            "vem depois; o reconhecimento vem primeiro — e é ele que permite escolher a "
            "sonoridade em vez de decorar escalas."),
        b ("Diminuta: turnarounds, pontes, big band, metal neoclássico."),
        b ("Tons inteiros: suspense, trilha, impressionismo, jazz dos anos 1960."),
        b ("Reconhecer de ouvido vem antes de nomear."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar a escala diminuta como se fosse uma escala maior com "
            "notas a mais. Ela não tem centro: se você tentar fazer uma frase \"conclusiva\" "
            "com ela, o resultado soa sem direção. A frase diminuta precisa de motivo e "
            "repetição, porque a escala não oferece o repouso que a melodia costuma usar."),
        p (
            "O segundo erro é usá-la sobre acordes que não a sustentam. Sobre um m7 ou um "
            "acorde de repouso, as tensões da diminuta ficam sem resolução e o ouvido "
            "escuta erro. A escala diminuta pertence ao dominante — e, mesmo lá, pede que o "
            "acorde seguinte resolva."),
        p (
            "O terceiro erro é confundir as duas formas. A meio-tom/tom (H-W) serve ao "
            "dominante; a tom/semitom (W-H) serve ao acorde diminuto. Trocar as duas "
            "produz uma sonoridade parecida mas deslocada, e as tensões deixam de coincidir "
            "com o acorde. A diferença está na primeira nota: se a escala começa com tom, é "
            "dominante; se começa com semitom, é diminuto."),
        b ("Diminuta não tem centro: construa a frase com motivo e repetição."),
        b ("Só sobre dominante (H-W) ou diminuto (W-H), com resolução próxima."),
        b ("Começa com tom = dominante; começa com semitom = diminuto."),

        h ("Fechando o tópico"),
        p (
            "As escalas simétricas fecham o ciclo das sonoridades da etapa: começamos com a "
            "intenção menor (uma cor sobre um centro), passamos pela intenção híbrida (uma "
            "cor por acorde), pelo blues (ambiguidade assumida), pela mistura de maior e "
            "menor, pelas escalas harmônica e melódica, pela sonoridade espanhola, pelo "
            "cromatismo — e chegamos à ausência de centro. Cada uma exige uma base "
            "diferente, e é isso que a etapa chama de compatibilidade."),
        p (
            "No último tópico, a pergunta se inverte: em vez de escolher a sonoridade, você "
            "vai aprender a escolher a sonoridade que o acorde e a melodia permitem. É a "
            "síntese da etapa — e o que transforma um catálogo de escalas em decisão "
            "musical."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a tensão "
            "diminuta resolvendo no acorde seguinte — é isso que o app cobra e é isso que o "
            "ouvido espera."),
    };
}

} // namespace cursomusica::content
