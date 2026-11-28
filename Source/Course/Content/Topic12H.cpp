#include "Course/Content/Topics.h"

// Topic 12H — Frases blues e cromatismos no blues (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (improvisação pop, estudos de guitarra, fraseado melódico).
namespace cursomusica::content
{

std::vector<ContentItem> topic12H()
{
    return {

        p (
            "O blues é a língua materna de quase tudo o que você toca na guitarra. Mesmo quem "
            "estuda jazz, fusion ou MPB acaba voltando ao blues quando quer que a frase "
            "tenha peso. E o blues tem uma característica que o resto do curso insistiu em "
            "evitar: ele vive de tensão. A terça menor contra a terça maior, a quinta "
            "diminuta contra a quinta justa, a sétima menor contra a tônica. O blues é o "
            "território onde a tensão não pede desculpa."),
        p (
            "Este tópico junta as duas pontas da etapa: as frases que você construiu nos "
            "tópicos anteriores e o cromatismo que dá ao blues o seu sotaque. Aqui, a "
            "aproximação cromática deixa de ser um recurso jazzístico e vira a própria "
            "linguagem. Aprender a tocar blues com intenção é aprender onde as notas "
            "\"erradas\" são exatamente as certas."),
        c (
            "Objetivo do tópico: aplicar a cultura de frases ao blues, com cromatismo "
            "controlado. O exercício 1 toca o lick sobre o blues maior de doze compassos "
            "(P5); o exercício 2 faz o mesmo sobre o blues menor (P5); o exercício 3 "
            "improvisa sobre o blues jazzístico com dominantes e diminuto de passagem (P5)."),

        h ("A escala de blues"),
        p (
            "A escala de blues tem seis notas: tônica, terça menor, quarta, quinta diminuta, "
            "quinta justa e sétima menor. Em Lá: A, C, D, Eb, E, G. Ela não é uma escala "
            "diatônica — é uma escala de tensão, construída para esfregar contra a harmonia. "
            "A quinta diminuta (Eb) é a nota que o ouvido reconhece como \"blue note\": ela "
            "não pertence ao acorde e é justamente por isso que funciona."),
        p (
            "Repare que a escala tem duas terças (C e C# quando você usa a terça maior do "
            "acorde) e duas quintas (Eb e E). Essa ambiguidade é proposital. O blues não "
            "escolhe entre maior e menor: ele usa as duas, e a passagem de uma para a outra é "
            "parte do discurso. É o que os guitarristas chamam de \"esfregar\" a terça — tocar "
            "a menor e deslizar para a maior na mesma corda."),
        tbl ({ "Nota da escala", "Intervalo", "Função no blues", "Uso típico" }, {
            { "A", "1", "tônica", "repouso e chegada" },
            { "C", "b3", "terça menor", "cor menor, tensão sobre o dominante" },
            { "C#", "3", "terça maior", "chegada, som do acorde maior" },
            { "D", "4", "quarta", "passagem, tensão no acorde maior" },
            { "Eb", "b5", "blue note", "tensão máxima, resolve em E ou D" },
            { "E", "5", "quinta", "repouso" },
            { "G", "b7", "sétima menor", "repouso do dominante, som do blues" },
        }),
        img ("m12_frases_blues",
             "A escala de blues de Lá com as suas tensões: b3 (Dó), b5 (Mi bemol) e b7 (Sol). "
             "A tensão é a linguagem do estilo — não um acidente."),

        h ("Cromatismo: chegar de fora"),
        p (
            "Cromatismo é a aproximação por semitom. No blues ele aparece de três formas "
            "principais. A primeira é a aproximação à terça: tocar a terça menor e deslizar "
            "para a maior. A segunda é a blue note como passagem: a quinta diminuta entre a "
            "quarta e a quinta. A terceira é a aproximação ao alvo de baixo para cima: o "
            "semitom abaixo da tônica ou da quinta, resolvendo na nota do acorde."),
        p (
            "O que separa cromatismo de erro é o tratamento. Uma nota cromática precisa "
            "chegar e sair: ela aparece, cria atrito e resolve na nota seguinte. Se ela fica "
            "solta no fim da frase, soa desafinada. O app classifica isso: passagem cromática "
            "que resolve é aceita; nota fora sem resolução é erro (REQ-012)."),
        b ("Aproximação à terça: b3 deslizando para 3."),
        b ("Blue note: b5 de passagem entre 4 e 5."),
        b ("Semitom abaixo do alvo, resolvendo na nota do acorde."),
        aud ({ "A4", "C5", "C#5", "E5", "D#5", "C#5", "C5", "A4" },
             "Lick H: o esfregar da terça (Dó–Dó#), a blue note (Mi bemol = Ré#) e o repouso na "
             "tônica. Cromatismo que chega e sai."),
        part ("m12_partitura_h", { "A4", "C5", "C#5", "E5", "D#5", "C#5", "C5", "A4" },
              "Partitura do lick H: terça menor e terça maior na mesma frase, com a blue note no "
              "meio. Toda partitura tem o seu áudio."),

        h ("Pergunta e resposta"),
        p (
            "A estrutura clássica do blues é o diálogo: duas frases de quatro compassos, uma "
            "pergunta e uma resposta. Os primeiros quatro compassos apresentam a ideia; os "
            "quatro seguintes a repetem (ou variam) e os últimos quatro concluem. Quem "
            "improvisa blues sem essa estrutura toca notas de blues em sequência, e não "
            "blues."),
        p (
            "A regra prática é simples: deixe o segundo compasso de cada frase em silêncio. O "
            "silêncio é metade da resposta — é o espaço onde o acompanhamento fala e onde o "
            "ouvinte percebe que a frase terminou. Os grandes nomes do blues (B.B. King, "
            "Freddie King, Albert King) constroem carreiras com poucas notas e muito espaço; "
            "o fraseado é de pergunta e resposta, não de corrida."),
        b ("Duas frases de quatro compassos: pergunta e resposta."),
        b ("Deixe o segundo compasso em silêncio — é a respiração do blues."),
        b ("Poucas notas e muito espaço é o fraseado dos mestres do estilo."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é a demonstração mínima do vocabulário blues: sobe pela "
            "pentatônica até a terça maior, esfrega (Dó e Dó#), toca a blue note (Mi bemol), "
            "volta pela terça maior e repousa na tônica. São oito notas que contêm os três "
            "recursos do tópico: terça menor e maior, quinta diminuta e resolução."),
        p (
            "O exercício 1 toca esse lick sobre o blues maior de doze compassos (H12, P5). O "
            "exercício 2 leva o mesmo vocabulário ao blues menor (H13, P5), onde a terça menor "
            "é a regra e a terça maior é a exceção. O exercício 3 vai ao blues jazzístico "
            "(H14, P5), com dominantes, diminuto de passagem e mais movimento harmônico."),
        b ("Lick H: A-C-C#-E-Eb-C#-C-A (terça menor, terça maior, blue note)."),
        b ("Exercício 1: blues maior de 12 compassos (H12). Exercício 2: blues menor (H13)."),
        b ("Exercício 3: blues jazzístico com diminuto de passagem (H14)."),

        h ("Bends, deslizes e a expressão"),
        p (
            "O blues é o estilo em que a expressão física do instrumento conta tanto quanto a "
            "nota. Um bend de semitom na terça, um deslize (glissando) até a tônica, uma "
            "vibração longa: nada disso aparece na partitura, mas é o que faz o som ser blues. "
            "O app não mede bend — ele reconhece a nota que você alcançou. Isso significa que "
            "você precisa chegar na nota certa com o bend, não apenas executá-lo por cima de "
            "outra nota."),
        p (
            "A prática é simples: toque a frase sem bend, no tempo, até que todas as notas "
            "estejam certas. Depois acrescente o bend como acabamento. O caminho inverso — "
            "começar com o bend — ensina a frase torta, porque a mão se acostuma a compensar "
            "com o pulso o que deveria fazer com a posição."),
        b ("Estude a frase sem bend primeiro; o bend é acabamento, não estrutura."),
        b ("O app reconhece a nota alcançada: o bend precisa chegar no tom."),
        b ("Vibração e deslize são expressão — acrescente depois de a frase estar certa."),

        h ("Do blues rural ao blues moderno"),
        p (
            "O blues tem história, e a história aparece na frase. O blues rural do Delta "
            "usava poucas notas, muito espaço e uma relação quase falada com o instrumento. O "
            "blues urbano de Chicago acrescentou a banda elétrica, a levada shuffle e as "
            "frases de naipe — duas guitarras respondendo uma à outra. O blues moderno, "
            "jazzístico, importou os dominantes alterados e as substituições que você estudou "
            "nos módulos anteriores."),
        p (
            "Conhecer essa evolução não é erudição: é ferramenta de escolha. Se você quer que "
            "a frase soe antiga, toque menos, sustente mais e deixe a blue note aparecer com "
            "tempo. Se quer que soe moderna, use os dominantes alterados e o diminuto de "
            "passagem. O vocabulário é o mesmo; a época é uma decisão de arranjo."),
        b ("Blues rural: poucas notas, muito espaço, frase quase falada."),
        b ("Blues urbano: banda elétrica, shuffle, frases de naipe."),
        b ("Blues moderno: dominantes alterados e diminuto de passagem."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar cromatismo sem resolver. A nota de passagem precisa ir "
            "para algum lugar; se fica solta, vira desafinação. No blues, o lugar natural é a "
            "nota do acorde: a terça, a quinta ou a sétima. Resolver é o que torna o "
            "cromatismo expressivo."),
        p (
            "O segundo erro é usar a escala de blues sobre tudo. Ela funciona sobre os "
            "dominantes e sobre o menor, mas sobre um acorde de sétima maior ou sobre uma "
            "harmonia alterada o resultado é outro. O blues não é uma licença para tocar "
            "qualquer coisa: é um vocabulário com contexto."),
        p (
            "O terceiro erro é velocidade. Blues rápido é blues de show; blues lento é blues "
            "de música. Estude no BPM meta com a base ligada e dê às notas longas o tempo que "
            "elas pedem. O app mede a grade, mas o que sustenta o blues é a intenção."),
        p (
            "Há ainda um erro de escuta: não ouvir o acompanhamento. No blues, a resposta "
            "muitas vezes vem do próprio acorde — o baixo e o bumbo marcam a virada e a "
            "guitarra responde em cima. Se você toca sem escutar a base, a frase e o "
            "acompanhamento competem em vez de conversar. Use o botão Base do app e escute "
            "antes de responder."),
        b ("Cromatismo sempre resolve na nota do acorde."),
        b ("A escala de blues tem contexto: dominantes e menor, não qualquer harmonia."),
        b ("Blues lento com intenção vale mais que blues rápido sem frase."),
        b ("Escute a base antes de responder: no blues, a frase conversa com o acompanhamento."),

        h ("Fechando o tópico"),
        p (
            "Com blues e cromatismo você fechou o vocabulário central da Etapa 12: arpejos, "
            "pentatônicas, tensão e resolução, dez frases e blues. O próximo tópico trata do "
            "uso do registro — agudo para grave e vice-versa — e do tocar e cantar, que liga "
            "tudo ao ouvido. Depois, o último tópico organiza o vocabulário por estilos."),
        p (
            "Vale repetir o critério da etapa: a frase deve evidenciar a qualidade dos "
            "acordes, conectar arpejos e escalas, criar tensão e resolução e demonstrar "
            "vocabulário coerente com o acompanhamento. No blues, esse critério é mais fácil "
            "de ouvir e mais difícil de cumprir: a linguagem é simples, a expressão não."),
        b ("O blues é o laboratório da tensão: b3 contra 3, b5 contra 5."),
        b ("Cromatismo é linguagem no blues, mas precisa chegar e sair."),
        b ("Pergunta e resposta, com silêncio no meio: a estrutura do estilo."),
        c (
            "Meta do módulo: 104 BPM. Toque o lick com a base do blues ligada e escute o "
            "momento em que a blue note resolve — é ali que o estilo acontece."),
    };
}

} // namespace cursomusica::content
