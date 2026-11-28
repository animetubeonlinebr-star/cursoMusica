#include "Course/Content/Topics.h"

// Topic 12F — Frases de tensão e resolução (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (improvisação pop, fraseado melódico, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12F()
{
    return {

        p (
            "Toda música que prende a atenção trabalha com expectativa. O ouvinte espera, a "
            "frase adia, e a chegada resolve. Esse jogo entre tensão e repouso é o que a "
            "Etapa 12 chama de cultura de frases, e é o assunto deste tópico. Sem ele, o "
            "aluno toca notas certas e não diz nada; com ele, até uma frase de três notas "
            "vira discurso."),
        p (
            "A boa notícia é que a tensão não é arbitrária. Cada acorde tem notas de repouso "
            "e notas de tensão, e o app classifica exatamente isso: repouso quando a nota "
            "pertence ao acorde ou à escala declarada, tensão quando ela é uma tensão pedida "
            "pela harmonia, passagem quando é cromatismo que resolve, e erro quando está fora "
            "de tudo. Aprender tensão e resolução é aprender a usar essas categorias a favor "
            "da frase."),
        c (
            "REQ-012: tensão não pedida é erro. A frase pode usar tensão, desde que ela seja "
            "parte da harmonia (uma nona, uma décima primeira, uma décima terceira) ou uma "
            "passagem que resolve. Tensão sem resolução e sem pedido não é expressão: é nota "
            "fora."),

        h ("Repouso e tensão: as duas metades da frase"),
        p (
            "Repouso é tudo o que confirma o acorde: a tônica, a terça, a quinta, a sétima "
            "quando ela pertence ao acorde, e as notas da escala do acorde. Tensão é o que "
            "pede continuação: a nona sobre um acorde em que ela não está escrita, a décima "
            "primeira sobre um dominante, a décima terceira, a nona bemol, a quinta aumentada. "
            "A frase que só tem repouso é estável e sem direção; a que só tem tensão é "
            "instável e cansa."),
        p (
            "O fraseado maduro alterna as duas. Em geral, a tensão aparece no meio da frase e "
            "o repouso no fim — mas há frases que terminam em tensão de propósito, deixando a "
            "resolução para o compasso seguinte. Esse adiamento é um dos recursos mais "
            "expressivos do improviso: a frase \"não termina\", e o ouvinte fica esperando."),
        tbl ({ "Nota", "Sobre o acorde", "Categoria", "Como resolver" }, {
            { "tônica, 3ª, 5ª", "qualquer acorde", "repouso", "não precisa resolver" },
            { "7ª", "maj7, m7, 7", "repouso (pertence ao acorde)", "não precisa resolver" },
            { "9ª, 13ª", "acorde com extensão", "tensão pedida", "desce por grau ou salta para o acorde" },
            { "11ª", "dominante e m7", "tensão pedida", "resolve na 3ª ou na 5ª" },
            { "b9, #11, b13", "dominante alterado", "tensão pedida", "resolve por semitom" },
            { "fora do acorde e da escala", "qualquer", "erro (REQ-012)", "não use" },
        }),
        img ("m12_tensao_resolucao",
             "Tensão e resolução sobre a cadência II–V–I: a tensão aparece no meio e o repouso chega "
             "no acorde seguinte. A frase adia a chegada para criar expectativa."),

        h ("Tensão pedida × tensão não pedida"),
        p (
            "A diferença entre tensão pedida e tensão não pedida é a harmonia. Sobre um "
            "dominante alterado, a nona bemol é uma tensão pedida: ela está no acorde, ou na "
            "escala que o acompanhamento sugere. Sobre um acorde maior sem alteração, a mesma "
            "nona bemol é uma nota fora — o ouvido estranha, e não no bom sentido. Por isso a "
            "mesma nota pode ser escolha elegante num acorde e erro no acorde seguinte."),
        p (
            "Um exemplo claro é a quarta justa. Sobre um acorde menor (m7), a quarta é tensão "
            "pedida e faz parte da sonoridade dórica; sobre um acorde maior, a quarta é uma "
            "suspensão que pede resolução na terça. O aluno que toca a quarta no acorde maior "
            "sem resolver deixa a frase suspensa, e o ouvinte sente que faltou algo. Resolver "
            "é parte do gesto, não um detalhe."),
        b ("Tensão pedida: pertence ao acorde ou à escala declarada."),
        b ("Tensão não pedida: fora de tudo — erro (REQ-012)."),
        b ("Quarta sobre acorde maior pede resolução na terça."),
        aud ({ "A4", "C5", "F5", "E5", "D5", "B4", "C5" },
             "Lick F: a frase sobe até o Fá (tensão), resolve por semitom no Mi, desce e conclui no "
             "Dó. A tensão aparece no meio; o repouso chega no fim."),
        part ("m12_partitura_f", { "A4", "C5", "F5", "E5", "D5", "B4", "C5" },
              "Partitura do lick F: tensão (Fá) e resolução (Mi) antes do repouso final. Toda "
              "partitura tem o seu áudio."),

        h ("Como criar expectativa"),
        p (
            "Expectativa se cria de três maneiras. A primeira é a repetição: um motivo que "
            "volta cria a certeza de que vai voltar de novo, e a frase quebra essa certeza no "
            "momento escolhido. A segunda é a nota longa: uma nota sustentada no tempo forte "
            "faz o ouvinte esperar o que vem depois. A terceira é a tensão explícita: uma nota "
            "fora do acorde que claramente precisa resolver."),
        p (
            "As três funcionam melhor juntas. Repita o motivo duas vezes, sustente a terceira "
            "na nota de tensão e resolva na quarta. É a estrutura mais comum de frase no "
            "jazz e no blues, e funciona igualmente bem em três notas. O que importa é que a "
            "resolução chegue — se ela não chega, a repetição vira teimosia e a tensão vira "
            "erro."),
        b ("Repetição cria certeza; a quebra da repetição cria interesse."),
        b ("Nota longa no tempo forte adia e prepara a chegada."),
        b ("Tensão explícita precisa de resolução explícita."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico mostra a estrutura completa: começa nas notas do acorde, sobe "
            "até a tensão (Fá), resolve por semitom no Mi, desce e conclui na tônica de Dó. "
            "São sete notas, mas a frase tem começo (acorde), meio (tensão) e fim (repouso). "
            "É a menor frase completa que existe, e é o modelo para todas as outras."),
        p (
            "O exercício 1 toca esse lick sobre o II–V–I maior (H8, nível P3): a harmonia já "
            "se move, então a tensão precisa estar no acorde certo. O exercício 2 vai ao "
            "II–V–i menor (H9, P4), onde a tensão é a nona bemol do dominante. O exercício 3 "
            "improvisa sobre o standard com modulação (H16, P7), o teste mais duro: dois "
            "centros tonais, cada um com suas tensões."),
        b ("Lick F: A-C-F (tensão) – E (resolução) – D-B-C (repouso)."),
        b ("Exercício 1: II–V–I maior (H8). Exercício 2: II–V–i menor (H9)."),
        b ("Exercício 3: standard com modulação (H16, P7)."),

        h ("Tensão no blues e no menor"),
        p (
            "No blues, a tensão tem nome: a quinta diminuta (a blue note) e a terça menor "
            "sobre o acorde dominante. Sobre um A7, tocar Dó natural é tensão pedida — é a "
            "terça menor do centro menor, esfregada contra a terça maior do acorde. Essa "
            "convivência é o som do blues. Já no menor, a tensão vem da sexta e da sétima: a "
            "menor harmônica cria a segunda aumentada, que pede resolução imediata."),
        p (
            "Saber onde estão as tensões de cada estilo é o que permite improvisar sem "
            "consultar a teoria a cada nota. No blues: b3, b5, 9 e 13. No menor: 6, 7 e b9 do "
            "dominante. No maior: 9, #11 e 13. Decore as tensões de cada contexto e o "
            "vocabulário cresce sem que você precise pensar em escala."),
        b ("Blues sobre dominante: b3, b5, 9 e 13 são tensão pedida."),
        b ("Menor harmônica: a segunda aumentada é a tensão que caracteriza a escala."),
        b ("Maior: 9, #11 e 13 são as tensões usuais."),

        h ("Ensinar o ouvido a esperar"),
        p (
            "Tensão e resolução não são conceitos abstratos: são sensações que o ouvido "
            "reconhece muito antes de a teoria chegar. Quando você escuta um solo e sente "
            "que \"faltou uma nota\", quase sempre a frase parou numa tensão sem resolver. "
            "Quando sente que \"fechou\", a resolução chegou. O trabalho do estudante é "
            "aproximar o vocabulário da sensação: dar nome ao que o ouvido já sabe."),
        p (
            "Um exercício eficiente é cantar antes de tocar. Cante a nota de tensão, sustente "
            "e só depois procure a resolução no instrumento. O corpo aprende a esperar, e a "
            "espera é metade da música. Quem toca sem cantar costuma resolver tensões cedo "
            "demais — com medo do desconforto — e a frase perde a força que teria se "
            "sustentasse mais um tempo."),
        b ("Cante a tensão antes de tocar: o corpo aprende a esperar."),
        b ("Se a frase \"faltou\" algo, provavelmente a tensão ficou sem resolução."),
        b ("Sustentar a tensão mais um tempo é o que dá força à chegada."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é confundir tensão com nota errada. Uma nota fora do acorde só é "
            "tensão se a frase a trata como tal: aparece no meio, resolve por semitom e chega "
            "ao repouso. Sem esse tratamento, ela é simplesmente um erro. O app distingue as "
            "duas coisas, e o ouvido também."),
        p (
            "O segundo erro é resolver sempre da mesma forma. Quem resolve toda tensão com a "
            "mesma descida de semitom vira previsível. Varie: resolva por semitom, por salto, "
            "adiando a resolução para o compasso seguinte. O adiamento é especialmente "
            "eficaz — a frase \"não termina\" e o ouvinte continua escutando."),
        p (
            "O terceiro erro é usar tensão em excesso. Frase com tensão em todas as notas é "
            "cansativa; o ouvido precisa de repouso para valorizar o desvio. A proporção "
            "saudável é a maior parte em repouso e a tensão como acento — como o sal na "
            "comida."),
        p (
            "Há ainda um erro de planejamento: resolver a tensão no mesmo tempo em que ela "
            "aparece. Se a tensão dura uma fusa e a resolução vem imediatamente, o ouvido "
            "quase não registra o desvio. Dê à tensão um tempo mínimo — uma colcheia, no "
            "mínimo — para que ela exista como som e não como acidente de passagem. É esse "
            "tempo que transforma um cromatismo em expressão."),
        b ("Tensão tratada (preparada e resolvida) não é erro; fora disso, é."),
        b ("Varie a resolução — semitom, salto ou adiamento."),
        b ("Tensão em excesso cansa: use como acento, não como norma."),
        b ("Dê à tensão um tempo audível: pelo menos uma colcheia antes de resolver."),

        h ("Fechando o tópico"),
        p (
            "Tensão e resolução é o coração da cultura de frases. Com esse recurso você já "
            "consegue montar frases que começam, criam expectativa e concluem — em qualquer "
            "acorde e em qualquer estilo. Os próximos tópicos aplicam esse vocabulário a "
            "contextos específicos: o exercício das dez frases sistematiza a prática, as "
            "frases blues com cromatismo mostram a tensão no estilo, e o tópico de tocar e "
            "cantar liga tudo ao ouvido."),
        p (
            "O critério de evolução da etapa é exatamente este: as frases devem criar tensão "
            "e resolução e demonstrar vocabulário coerente com o acompanhamento. Se a sua "
            "frase cumpre isso, ela está pronta para qualquer uma das Etapas seguintes."),
        c (
            "Meta do módulo: 104 BPM. Toque o lick com a base ligada e escute o momento exato "
            "em que o Fá resolve no Mi — é esse instante que o ouvido registra como música."),
    };
}

} // namespace cursomusica::content
