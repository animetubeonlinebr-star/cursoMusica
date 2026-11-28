#include "Course/Content/Topics.h"

// Topic 12C — Maneiras de arpejar e desmontagem dos arpejos (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12C()
{
    return {

        p (
            "Um arpejo é um conjunto de notas. Tocar essas notas sempre na mesma ordem, "
            "porém, é um vício de quem estudou arpejo como exercício e nunca como "
            "vocabulário. Quando você sobe o arpejo e desce de volta em todas as frases, o "
            "ouvinte reconhece o exercício, não a música. Este tópico trata do que faz a "
            "diferença: as maneiras de percorrer as mesmas notas."),
        p (
            "Há duas ideias juntas aqui. A primeira é a combinação das notas — subir, descer, "
            "saltar, agrupar. A segunda é a desmontagem: quebrar o arpejo em pedaços menores "
            "e usá-los de forma fragmentada, em vez de apresentar o acorde inteiro, de uma "
            "vez, como quem recita uma lista. As duas ideias atacam o mesmo problema: fazer o "
            "arpejo soar como frase, e não como tablatura."),
        c (
            "Objetivo do tópico: mostrar que as mesmas três ou quatro notas podem gerar "
            "gestos muito diferentes. O exercício do tópico toca o arpejo de Lá menor em "
            "grupos de três sobre o vamp de Lá menor (base H1) — degrau P1 — e o segundo "
            "exercício move a mesma ideia por dois acordes."),

        h ("Subir, descer e as direções intermediárias"),
        p (
            "A forma mais óbvia de arpejar é subir: tônica, terça, quinta. Serve para "
            "apresentar o acorde, e é o que se faz na primeira vez que a harmonia muda. "
            "Descer tem outro efeito: quando o arpejo desce e resolve na tônica grave, a "
            "frase ganha peso, como se pousasse. Alternar as duas direções dentro de uma "
            "mesma frase é o que dá movimento — sobe, respira, desce, resolve."),
        p (
            "Entre subir e descer existem direções menos óbvias, e são elas que separam o "
            "fraseado maduro do exercício. Você pode tocar o arpejo em vaivém (sobe duas "
            "notas, desce uma), em zigue-zague (1-5-3-7), em pedal (repete a tônica entre as "
            "outras notas) ou em bloco (as notas de baixo e depois as de cima). Cada uma "
            "dessas direções produz um gesto reconhecível, e o ouvido do aluno começa a "
            "associar gesto a intenção."),
        tbl ({ "Maneira", "Ordem das notas", "Efeito", "Quando usar" }, {
            { "Ascendente", "1 – 3 – 5 (– 7)", "apresenta o acorde", "chegada de harmonia nova" },
            { "Descendente", "(7 –) 5 – 3 – 1", "pousa, ganha peso", "fim de frase, resolução" },
            { "Grupos de três", "1-3-5, 3-5-7, 5-7-1", "movimento contínuo", "ligar acordes, criar tensão" },
            { "Saltos", "1 – 5 – 3 – 7", "som aberto", "fusion, frases amplas" },
            { "Pedal", "1 – 3 – 1 – 5", "insistência", "blues, groove, ostinato" },
            { "Bloco", "1-3 depois 5-7", "peso e resposta", "duas vozes em diálogo" },
        }),
        img ("m12_maneiras_arpejar",
             "As mesmas quatro notas, quatro gestos: ascendente, descendente, grupos de três e saltos. "
             "A escolha da direção é uma decisão musical, não uma questão de digitação."),

        h ("Os grupos de três"),
        p (
            "Os grupos de três são a maneira mais eficiente de fazer um arpejo durar. Em vez "
            "de tocar 1-3-5 e parar, você toca 1-3-5, depois 3-5-7, depois 5-7-1 — cada grupo "
            "começa na nota em que o anterior começou a segunda nota. O resultado é uma "
            "sequência que sobe sem repetir o mesmo desenho e sem soar como escala, porque "
            "todas as notas continuam sendo do acorde."),
        p (
            "Esse gesto tem duas vantagens. A primeira é que ele preenche o tempo com material "
            "harmonico: cada nota diz o acorde, então você pode tocar rápido sem sair da "
            "harmonia. A segunda é que ele cria expectativa: o ouvinte escuta o padrão e "
            "espera a continuação. Quando você quebra o padrão na nota mais aguda, a frase "
            "tem clímax sem precisar de velocidade."),
        b ("Cada grupo de três começa na segunda nota do grupo anterior."),
        b ("O padrão cria expectativa; quebrá-lo no ponto alto cria clímax."),
        b ("Todas as notas continuam sendo do acorde: velocidade sem sair da harmonia."),
        aud ({ "A4", "C5", "E5", "C5", "E5", "A5", "E5", "A5", "C6" },
             "Arpejo de Lá menor em grupos de três: A-C-E, C-E-A, E-A-C. O desenho sobe sem repetir "
             "a mesma ordem e sem sair do acorde."),
        part ("m12_partitura_c", { "A4", "C5", "E5", "C5", "E5", "A5", "E5", "A5", "C6" },
              "Partitura do lick C: grupos de três subindo o arpejo de Lá menor. Toda partitura tem "
              "o seu áudio."),

        h ("A desmontagem"),
        p (
            "Desmontar um arpejo é quebrá-lo em partes e usar apenas uma parte por vez. Em vez "
            "de tocar 1-3-5-7, você toca a tônica e a quinta; depois a terça e a sétima; "
            "depois dois elementos separados. A frase deixa de apresentar o acorde inteiro e "
            "passa a sugerir o acorde — e sugerir é mais sofisticado que apresentar."),
        p (
            "A desmontagem é a base do fraseado econômico. Quando você toca só a terça e a "
            "sétima de um acorde, o ouvinte completa mentalmente o resto, porque essas duas "
            "notas já definem o tipo de acorde (maior ou menor pela terça, repouso ou tensão "
            "pela sétima). É o mesmo princípio usado por guitarristas de jazz quando reduzem "
            "uma harmonia a dois sons por compasso e deixam o resto para o baixo e o piano."),
        p (
            "Há três formas práticas de desmontar. A primeira é tocar as notas de baixo "
            "(fundamental e quinta) e deixar as de cima para outra frase. A segunda é tocar "
            "as notas de cima (terça e sétima) e usar o resto como passagem. A terceira é "
            "alternar fragmentos de acordes diferentes: duas notas do primeiro acorde, duas "
            "do segundo, ligando os dois pela nota que eles têm em comum."),
        b ("Desmontar é sugerir o acorde em vez de recitá-lo."),
        b ("Baixo (1 e 5) sustenta; cima (3 e 7) define a cor."),
        b ("Alternar fragmentos de dois acordes liga a harmonia pela nota comum."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é o arpejo de Lá menor em grupos de três: A-C-E, C-E-A, "
            "E-A-C. Ele sobe sem repetir a ordem, usa apenas notas do acorde e termina na "
            "nota mais aguda, deixando a frase em suspenso. É um fragmento de desmontagem: "
            "o acorde nunca é apresentado inteiro de uma vez, mas está todo ali."),
        p (
            "O exercício obriga esse lick sobre o vamp de Am7 (base H1), no degrau P1. O "
            "segundo exercício do tópico pega a mesma ideia e a leva para dois acordes (base "
            "H5, Am7 – D7), onde a mão precisa mudar o grupo de três junto com a harmonia. "
            "O terceiro vai ao turnaround (base H10), onde o gesto atravessa quatro acordes."),
        b ("Lick C: A-C-E, C-E-A, E-A-C (grupos de três subindo)."),
        b ("Toque sobre o vamp de Am7 (H1); o app reconhece nota a nota."),
        b ("Meta de tempo: 104 BPM, subindo a partir de 60."),

        h ("Desmontagem aplicada à frase"),
        p (
            "Desmontar não é tocar menos por preguiça: é escolher o que o ouvinte precisa "
            "ouvir naquele momento. Se a harmonia acabou de mudar, apresente o acorde — pelo "
            "menos a tônica e a terça. Se o acorde já está estabelecido, você pode sugerir "
            "apenas a cor (terça e sétima) e gastar o resto do tempo em tensão. É esse "
            "planejamento que dá a sensação de que a frase conversa com a harmonia."),
        p (
            "Na prática, a desmontagem se estuda em três passos. Primeiro, toque o arpejo "
            "inteiro e cante. Segundo, toque somente as duas notas do fragmento escolhido, "
            "sem se preocupar com tempo. Terceiro, junte os fragmentos em uma frase de oito "
            "compassos, alternando cheio e vazio: um compasso com o arpejo completo, outro "
            "com só duas notas. O contraste entre cheio e vazio é o que faz a frase "
            "respirar."),
        b ("Acorde novo: apresente tônica e terça; acorde estabelecido: sugira a cor."),
        b ("Estude em três passos: arpejo inteiro, fragmento, frase alternando cheio e vazio."),
        b ("Contraste entre cheio e vazio é o que faz a frase respirar."),

        h ("O mesmo gesto em outra corda"),
        p (
            "Toda maneira de arpejar deve ser treinada em mais de uma corda. O gesto de "
            "grupos de três na primeira corda usa casas 5 a 20; na segunda corda, as mesmas "
            "notas aparecem dez casas acima; na terceira, quinze. Trocar a corda obriga a "
            "mão a reconhecer o intervalo em vez da casa, e é esse reconhecimento que "
            "permite improvisar em qualquer região do braço sem decorar posições."),
        p (
            "Há um ganho de som nesse exercício. O arpejo tocado na corda mais grave soa "
            "cheio e curto; na corda mais aguda soa brilhante e longo. Escolher a corda é "
            "escolher o timbre, e o timbre faz parte do vocabulário tanto quanto a nota. Um "
            "guitarrista que só toca na primeira corda perde metade das cores que o "
            "instrumento oferece."),
        b ("Treine cada gesto em pelo menos duas cordas."),
        b ("A mesma nota em outra corda é outra casa: reconheça o intervalo, não a casa."),
        b ("Corda grave soa cheia; corda aguda soa brilhante. Timbre é vocabulário."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é confundir variedade com quantidade. O aluno aprende seis "
            "maneiras de arpejar e toca as seis na mesma frase, e o resultado soa como "
            "catálogo. O gesto bom é aquele que se repete o suficiente para o ouvinte "
            "reconhecer e varia no momento certo. Repetição e contraste, não acumulação."),
        p (
            "O segundo erro é desmontar sem critério. Tocar duas notas aleatórias do arpejo "
            "não é sugerir o acorde: é escondê-lo. O fragmento precisa conter a informação "
            "que identifica o acorde — normalmente a terça —, senão o ouvinte não sabe qual é "
            "a harmonia e a frase perde o chão."),
        p (
            "O terceiro erro é estudar as maneiras fora do tempo. Grupo de três sem metrônomo "
            "vira corrida desigual; salto sem metrônomo vira atraso. Todas essas formas são "
            "gestos rítmicos tanto quanto melódicos, e o tempo é o que os torna audíveis."),
        b ("Repita o gesto o bastante para o ouvinte reconhecê-lo; varie no momento certo."),
        b ("Todo fragmento precisa carregar a terça (ou a informação que identifica o acorde)."),
        b ("Estude cada maneira no metrônomo: o gesto também é rítmico."),

        h ("Fechando o tópico"),
        p (
            "Você agora tem o arpejo em várias direções e sabe desmontá-lo. Isso significa que "
            "o mesmo material harmônico pode gerar frases completamente diferentes sem que "
            "você aprenda notas novas. Os próximos tópicos usam exatamente esse recurso: "
            "frases sobre pentatônicas, frases sobre arpejos e frases de tensão e resolução "
            "são aplicações das maneiras e da desmontagem que você acabou de estudar."),
        p (
            "A disciplina é a de sempre: lento, cantando, com a base ligada. E um exercício "
            "que vale para todas as etapas seguintes — grave a sua frase e ouça depois. O "
            "que parecia variedade pode soar repetitivo, e o que parecia simples pode soar "
            "elegante. O ouvido é o juiz final."),
        c (
            "Meta do módulo: 104 BPM. O app verifica as notas; quem decide se elas soam como "
            "música é o seu ouvido — por isso toque cada exercício também com a base."),
    };
}

} // namespace cursomusica::content
