#include "Course/Content/Topics.h"

// Topic 13C — Mistura de escalas maiores e menores (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (teoria elementar, teoria da música, improvisação pop, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13C()
{
    return {

        p (
            "Misturar escalas maiores e menores é uma das práticas mais antigas da música "
            "popular: o blues faz isso desde sempre, o rock empresta acordes menores para "
            "tonalidades maiores, o jazz usa a terça menor como tensão sobre dominantes e a "
            "bossa mistura as duas cores no mesmo compasso. Não é uma infração da teoria: é "
            "uma técnica, e como toda técnica precisa de critério."),
        p (
            "Neste tópico, a mistura é tratada como intenção, não como acidente. A pergunta "
            "não é \"posso tocar essa nota?\", e sim \"que nota estou misturando, sobre qual "
            "acorde, e para onde ela vai?\". Quando as três respostas estão claras, a "
            "mistura soa intencional; quando não estão, soa erro de leitura."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui a sonoridade é a mistura de maior e menor, aplicada sobre um "
            "dominante (H3), sobre uma célula maior (H6) e sobre a progressão fusion (H17). "
            "A regra de compatibilidade vale: o acorde precisa aceitar a nota misturada."),

        h ("O que exatamente se mistura"),
        p (
            "Misturar maior e menor significa usar, sobre a mesma harmonia, notas que "
            "pertencem à escala maior e notas que pertencem à escala menor paralela. Em "
            "Dó, isso quer dizer conviver com o Mi (terça maior) e o Mi bemol (terça "
            "menor), com o Lá (sexta maior) e o Lá bemol (sexta menor), com o Si (sétima "
            "maior) e o Si bemol (sétima menor). Cada par é uma decisão, e cada decisão "
            "muda a cor do acorde em vigor."),
        p (
            "O caso mais comum, e o mais aceito pelo ouvido, é a terça menor sobre um "
            "acorde maior ou dominante. Em um E7, o Sol natural é a terça menor e funciona "
            "como nona aumentada (#9), tensão que o blues consagrou. Em um C7M, o Mi bemol "
            "é uma tensão mais forte, que precisa resolver rapidamente. A diferença de "
            "aceitação vem do tipo de acorde: o dominante admite mais, o acorde de repouso "
            "admite menos."),
        tbl ({ "Nota misturada", "Sobre acorde maior", "Sobre dominante", "Sobre m7" }, {
            { "b3 (#9)", "tensão forte, resolve logo", "tensão pedida, cor de blues", "é a própria terça" },
            { "b6 (#5)", "tensão, resolve por grau", "tensão pedida (b13)", "tensão (b6)" },
            { "b7", "tensão (dominante emprestado)", "é a sétima do acorde", "é a sétima do acorde" },
            { "3 (maior)", "é a terça do acorde", "é a terça do acorde", "tensão (3M sobre m7)" },
        }),
        img ("m13_mistura_tercas",
             "As duas terças sobre o dominante E7#9: o Sol (terça menor, #9) e o Sol "
             "sustenido (terça maior) convivem porque o acorde declara as duas notas."),

        h ("Sobre o dominante: a mistura como cor"),
        p (
            "O vamp de E7#9 (base H3) é o exemplo mais claro. O acorde já contém o Sol "
            "natural (a #9), então a melodia que toca o Sol não está inventando nada: está "
            "usando uma nota do próprio acorde. Sobre essa base, as duas terças podem "
            "aparecer na mesma frase, e o ouvido entende — é a linguagem do blues, do rock "
            "e do jazz fusion desde os anos 1960."),
        p (
            "A intenção que o exercício declara é a escala mixolídia com a terça menor "
            "acrescentada: E, Fá sustenido, Sol, Sol sustenido, Lá, Si, Dó sustenido, Ré. "
            "Ela não é uma escala clássica com nome próprio — é uma escala de intenção, "
            "montada para descrever exatamente o que a frase faz. Declarar essa escala é o "
            "que permite ao app aceitar o Sol sem tratá-lo como erro, e é o que obriga o "
            "aluno a assumir a mistura como decisão."),
        aud ({ "E4", "G#4", "B4", "D5", "G4", "E4" },
             "As duas terças sobre o dominante: Sol sustenido (terça maior) sobe, Sol "
             "natural (#9) responde. A mesma fundamental, duas cores."),
        part ("m13_partitura_c", { "E4", "G#4", "B4", "D5", "G4", "E4" },
              "Partitura do lick C: o arpejo do dominante com a terça maior e a resposta "
              "pela terça menor. Toda partitura tem o seu áudio."),

        h ("Sobre a célula maior"),
        p (
            "A célula C7M – F7M (base H6) é maior em tudo: as duas tríades são maiores. "
            "Sobre ela, a mistura não vem da terça menor, e sim da sexta menor e da sétima "
            "menor — as notas que o empréstimo modal traz da tonalidade menor paralela. O "
            "Lá bemol sobre C7M é uma b13 que pede resolução no Sol; o Si bemol é a sétima "
            "menor, que transforma o acorde de repouso em dominante emprestado."),
        p (
            "Esse tipo de mistura é a base do que se chama de empréstimo modal: usar "
            "acordes e notas da escala menor paralela dentro de uma tonalidade maior. O "
            "resultado é imediatamente reconhecível — é o som de boa parte da música "
            "brasileira, do rock dos anos 1970 e da trilha sonora de cinema. Sobre H6, a "
            "mistura é mais contida: as notas emprestadas aparecem como tensão e resolvem "
            "no acorde seguinte."),
        tbl ({ "Compasso", "Acorde", "Nota emprestada", "Resolve em" }, {
            { "1–2", "C7M", "Ab (b13) / Bb (b7)", "G (5J) / A (6)" },
            { "3–4", "F7M", "Db (b13) / Eb (b7)", "C (5J) / D (6)" },
        }),

        h ("Sobre a progressão fusion"),
        p (
            "A progressão Am9 – D13 – Gmaj9 – Cmaj9 (base H17) mistura maior e menor de "
            "outra maneira: dois acordes menores com extensões (Am9 e D13, que é dominante "
            "com nona e décima terceira) e dois acordes maiores com nona (Gmaj9 e Cmaj9). "
            "A melodia que funciona aqui não é a que aplica uma escala só, e sim a que "
            "acompanha cada acorde com a sua cor: dórico sobre o Am9, mixolídio sobre o "
            "D13, jônio sobre o Gmaj9 e o Cmaj9."),
        p (
            "O que faz essa progressão soar fusion é justamente a mistura: a terça menor do "
            "Am9 convive com a terça maior do D13 no compasso seguinte, e o ouvido aceita "
            "porque a harmonia mudou. É a mesma lógica da intenção híbrida do tópico A, "
            "aplicada a um contexto onde os acordes têm extensões. A diferença é que aqui a "
            "mistura é vertical (o acorde já traz a extensão) e não apenas melódica."),
        b ("Sobre H17, cada acorde pede a sua escala: dórico, mixolídio, jônio, jônio."),
        b ("A mistura vertical é a que o próprio acorde traz (9, 13, #9)."),
        b ("A mistura melódica é a que a frase escolhe — e precisa resolver."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico C é a mistura em seis notas: sobe pelo arpejo de E7 (E, Sol "
            "sustenido, Si, Ré), toca o Sol natural (#9) e volta ao Mi. A frase é curta "
            "porque o assunto é a nota: o Sol natural precisa ser ouvido como resposta à "
            "terça maior, não como erro de digitação. É o gesto mais econômico possível "
            "para demonstrar a mistura."),
        p (
            "O exercício obriga esse lick sobre o vamp de E7#9 (H3), com a escala de "
            "intenção declarada. Sobre essa base, o Sol natural é nota do acorde — e o app "
            "aceita porque a escala declarada o contém. O aluno aprende, na prática, que "
            "misturar maior e menor não é tocar fora: é tocar uma nota que o acorde "
            "sustenta e que a frase assume."),
        b ("Lick C: E – G# – B – D – G – E (terça maior, arpejo, terça menor)."),
        b ("Toque sobre o vamp de E7#9 (H3); o app aceita a #9 declarada."),
        b ("Meta de tempo: 108 BPM, com o Sol natural resolvendo no Mi."),

        h ("Como estudar a mistura"),
        p (
            "Comece por uma nota só. Toque o vamp de E7 e sustente o Sol natural; depois "
            "sustente o Sol sustenido. A diferença é a mistura inteira. Em seguida, alterne "
            "as duas na mesma frase, sempre resolvendo na terça maior — o ouvido precisa "
            "sentir que a terça menor é a cor e a maior é o repouso. Por último, leve o "
            "mesmo gesto para o acorde maior (C7M) e observe como a mistura fica mais "
            "tensa e exige resolução mais rápida."),
        p (
            "Outro exercício útil é o das três versões: toque a mesma frase três vezes "
            "sobre H6, uma só com notas da escala maior, uma com uma nota emprestada e uma "
            "com duas. O objetivo não é tocar mais notas emprestadas, e sim perceber o "
            "ponto em que a mistura deixa de ser cor e passa a ser confusão. Esse ponto "
            "existe, e ele é diferente para cada acorde."),
        c (
            "Rotina sugerida: 5 minutos alternando as duas terças sobre o dominante, 5 "
            "minutos de empréstimo modal sobre a célula maior e 5 minutos de lick C na "
            "grade, com resolução obrigatória."),

        h ("Empréstimo modal: acordes, não só notas"),
        p (
            "A mistura não acontece só na melodia. Ela também aparece na harmonia, quando "
            "um acorde da tonalidade menor paralela entra numa música maior: o iv menor no "
            "lugar do IV maior, o bVI maior, o bVII maior, o ii meio-diminuto. Esses "
            "acordes trazem, de uma vez, as notas emprestadas que a melodia usaria uma a "
            "uma — e é por isso que a melodia sobre eles muda de escala naturalmente."),
        p (
            "Sobre o iv menor, por exemplo, a sexta menor do tom aparece na própria tríade, "
            "e a melodia que antes evitava essa nota passa a usá-la como nota do acorde. É "
            "a diferença entre tocar uma nota emprestada contra um acorde que não a tem "
            "(tensão) e tocar a mesma nota sobre o acorde que a contém (repouso). Saber "
            "qual dos dois casos está acontecendo é o que separa intenção de sorte."),
        p (
            "Na guitarra, o empréstimo modal é ainda mais direto: as formas de acorde não "
            "mudam, só a posição. O iv menor está a um semitom de distância da terça do IV "
            "maior; o bVII maior usa a mesma forma do I, deslocada. Quem conhece as cinco "
            "fases das famílias de acordes (Etapa 4) encontra todos esses acordes sem "
            "pensar — e pode escolher a cor pela sonoridade, não pela dificuldade."),
        tbl ({ "Acorde emprestado", "Em Dó maior", "Vem da menor paralela", "Cor" }, {
            { "iv menor", "Fm7", "Fm (b6, b3)", "nostálgica, muito usada em MPB" },
            { "bVI maior", "Ab7M", "Ab (b6)", "ampla, cinematográfica" },
            { "bVII maior", "Bb7", "Bb (b7)", "modal, rock" },
            { "iiø", "Dm7(b5)", "Dø (b6)", "prepara o dominante menor" },
        }),

        h ("Três contextos, três critérios"),
        p (
            "A mesma nota misturada tem peso diferente em cada contexto, e o critério para "
            "usá-la muda com o contexto. Sobre um vamp estático (H3), a mistura pode ser "
            "repetida e sustentada: o ouvido tem tempo de absorver a cor. Sobre uma célula "
            "de dois acordes (H6), a mistura precisa resolver dentro do compasso, porque a "
            "harmonia muda rápido. Sobre uma progressão de quatro acordes (H17), a mistura "
            "precisa acompanhar cada acorde, e não a progressão inteira."),
        p (
            "Há um critério de economia que vale para os três: use a mistura uma vez por "
            "frase. Uma nota emprestada por frase já muda a cor; duas ou três transformam "
            "a frase em demonstração. O aluno tende a exagerar quando descobre o recurso, e "
            "o resultado é uma música em que todas as frases disputam atenção. Intenção é "
            "também escolher o que não tocar."),
        p (
            "Por fim, o critério de escuta: grave a frase e ouça sem olhar para o braço. Se "
            "a nota misturada chamar mais atenção que a melodia, ela está no lugar errado. "
            "A cor deve servir à frase, não competir com ela. Esse é o mesmo critério que "
            "os arranjadores usam ao escolher um voicing: a extensão que chama atenção "
            "demais vira protagonista e desequilibra o trecho."),
        b ("Vamp estático aceita mistura sustentada; célula curta pede resolução rápida."),
        b ("Uma nota emprestada por frase já muda a cor; mais que isso vira demonstração."),
        b ("Se a nota misturada chama mais atenção que a melodia, ela está no lugar errado."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é misturar sem resolver. A nota emprestada é tensão: se ela "
            "fica no fim da frase, o ouvido escuta erro; se ela resolve, o ouvido escuta "
            "estilo. A regra prática é que toda nota misturada tem um destino no compasso "
            "seguinte — grau conjunto, nota do acorde ou silêncio."),
        p (
            "O segundo erro é misturar sobre o acorde errado. Sobre o dominante, a terça "
            "menor é cor; sobre o acorde de repouso, a mesma nota é tensão forte. Quem usa "
            "a mesma frase nos dois contextos produz um som instável, porque a função da "
            "nota mudou sem que a frase mudasse."),
        p (
            "O terceiro erro é confundir mistura com falta de escala. Se a frase usa notas "
            "emprestadas a cada compasso, sem que a harmonia justifique, o resultado é "
            "aleatório. A mistura precisa de um centro claro: quanto mais notas "
            "emprestadas, mais firme deve ser o repouso."),
        b ("Toda nota misturada resolve no compasso seguinte."),
        b ("A função da nota misturada depende do acorde em vigor."),
        b ("Mistura precisa de centro claro: mais empréstimo, mais repouso."),

        h ("Fechando o tópico"),
        p (
            "A mistura de maior e menor é o primeiro tópico da etapa em que a intenção "
            "trabalha com notas de fora da escala do acorde. Isso não é uma exceção: é a "
            "regra da música popular. O blues mistura terças, o rock empresta acordes, o "
            "jazz usa tensões alteradas. O que separa uso de abuso é a mesma tríade que "
            "organiza a etapa: nota de cor identificada, acorde que a sustenta e resolução "
            "coerente."),
        p (
            "No próximo tópico, a mistura dá lugar a duas escalas com nome próprio — a "
            "menor harmônica e a menor melódica — que resolvem de forma sistemática o "
            "problema do dominante menor. Elas são o exemplo mais claro de que uma intenção "
            "pode ser uma escala inteira, desde que a base a sustente."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a nota "
            "misturada resolvida — é isso que o app cobra e é isso que o ouvido espera."),
    };
}

} // namespace cursomusica::content
