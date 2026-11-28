#include "Course/Content/Topics.h"

// Topic 12A — Arpejos maiores e menores (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12A()
{
    return {

        p (
            "Na Etapa 11 você construiu o mapa do braço: regiões, trilhas, pentatônicas, "
            "Sistema 5, menores harmônica e melódica. Agora a pergunta muda. Não é mais "
            "\"onde estão as notas?\", e sim \"o que eu digo com elas?\". A Etapa 12 chama "
            "isso de vocabulário e cultura de frases: o objetivo não é executar escalas, é "
            "construir ideias melódicas que tenham começo, direção e repouso."),
        p (
            "O primeiro tijolo desse vocabulário é o arpejo. Escalas dizem quais notas "
            "podem aparecer; arpejos dizem quais notas explicam o acorde. Quem improvisa "
            "só com escala toca muito e diz pouco; quem improvisa com arpejo faz o ouvinte "
            "escutar a harmonia sem precisar do acompanhamento. É essa diferença que este "
            "tópico começa a construir."),
        c (
            "Objetivo da Etapa 12: desenvolver a capacidade de construir ideias melódicas, "
            "em vez de apenas executar escalas. A progressão harmônica da etapa é "
            "P1 → P3 → P4/P5: o controle sobre um centro estático, a conexão entre acordes "
            "de uma célula harmônica e, por fim, frases sobre formas maiores — turnaround "
            "e blues."),

        h ("O que é um arpejo"),
        p (
            "Arpejo é o acorde soado nota a nota. Quando você toca Dó, Mi e Sol em "
            "sequência, e não ao mesmo tempo, você arpejou um acorde de Dó maior. O acorde "
            "é vertical (as notas soam juntas); o arpejo é horizontal (as mesmas notas "
            "soam uma depois da outra). Musicalmente, é a mesma informação: o arpejo é a "
            "harmonia colocada no eixo do tempo."),
        p (
            "É por isso que o arpejo é o material mais direto do fraseado sobre harmonia. "
            "Cada nota do arpejo é uma nota do acorde, e nota do acorde é repouso. Se a "
            "sua frase chega ao fim de um compasso e repousa numa nota do arpejo, o "
            "ouvinte sente que a frase concluiu; se repousa fora do arpejo, sente que ela "
            "ficou no ar. Aprender arpejo é aprender onde a frase pode pousar."),
        b ("Arpejo é o acorde no eixo do tempo: as mesmas notas, uma de cada vez."),
        b ("As notas do arpejo são as notas de repouso da frase."),
        b ("Arpejar bem é escolher em qual nota do acorde a frase vai parar."),

        h ("O arpejo maior"),
        p (
            "O arpejo maior tem três notas: a tônica (1), a terça maior (3) e a quinta "
            "justa (5). Em Lá, são Lá, Dó sustenido e Mi. A terça maior é o que define a "
            "cor maior; se ela virar terça menor, o arpejo inteiro muda de caráter. Tocar "
            "esses três graus em qualquer oitava, em qualquer posição do braço, é tocar o "
            "mesmo acorde."),
        p (
            "O arpejo de três notas é o esqueleto. Quando você acrescenta a sétima maior "
            "(o sétimo grau da escala), o esqueleto vira tétrade e o tópico seguinte trata "
            "disso. Por enquanto, fique com as três vozes: elas já bastam para que a frase "
            "tenha direção. Uma frase que passa por 1, 3 e 5 conta ao ouvinte exatamente "
            "qual é o acorde, sem nenhuma ambiguidade."),
        tbl ({ "Arpejo", "Notas em Lá", "Intervalos", "Cor e uso" }, {
            { "maior", "A – C# – E", "1, 3M, 5J", "aberta e clara; acordes maiores e dominantes" },
            { "menor", "A – C – E", "1, 3m, 5J", "escura e contida; acordes menores e m7" },
        }),
        img ("m12_arpejos_maior_menor",
             "Arpejos de Lá maior (A–C#–E) e de Lá menor (A–C–E): a única diferença é a terça. "
             "A tônica e a quinta são as mesmas; a terça decide a cor."),

        h ("O arpejo menor"),
        p (
            "O arpejo menor também tem três notas: tônica (1), terça menor (b3) e quinta "
            "justa (5). Em Lá, são Lá, Dó e Mi. Compare com o maior: a tônica e a quinta "
            "continuam no mesmo lugar, e só a terça desce um semitom — de Dó sustenido "
            "para Dó natural. Um semitom muda todo o clima da frase."),
        p (
            "Essa comparação é uma das mais úteis do curso. Quando a harmonia troca de um "
            "acorde maior para o relativo menor, ou quando um A7 se resolve em Dm, a nota "
            "que muda é quase sempre a terça. Quem escuta a terça com clareza acompanha a "
            "harmonia sem se perder; quem só pensa em escala demora a perceber a mudança e "
            "a frase sai atrasada em relação ao acorde."),
        aud ({ "A4", "C#5", "E5", "A5" },
             "Arpejo maior de Lá: A – C# – E – A. A terça maior (C#) é a nota que dá a cor "
             "aberta; ouça como ela brilha contra o A e o E."),
        part ("m12_partitura_a", { "A4", "C5", "E5", "A5", "E5", "C5", "A4" },
              "Partitura do lick A: arpejo menor de Lá subindo até a tônica aguda e descendo "
              "para o repouso. Toda partitura tem o seu áudio."),

        h ("Por que arpejar, e não só escalar"),
        p (
            "Escala e arpejo não competem: eles se completam. A escala dá o movimento entre "
            "as notas; o arpejo dá os pontos de chegada. Uma frase madura usa a escala para "
            "viajar e o arpejo para pousar. Se você só escala, a frase não conclui; se você "
            "só arpeja, a frase fica telegráfica, sem respiração. O equilíbrio entre os dois "
            "é o que a Etapa 12 chama de vocabulário."),
        p (
            "Há ainda uma razão prática: o arpejo é o material mais econômico para estudar "
            "harmonia. Com três notas por acorde você percorre qualquer progressão sem "
            "precisar decorar escalas diferentes para cada acorde. É por isso que os "
            "guitarristas de jazz começam por arpejos: eles dão o mapa do acorde em qualquer "
            "posição do braço, e a escala entra depois, como enfeite."),
        b ("A escala movimenta; o arpejo conclui."),
        b ("Com três notas por acorde você já consegue contar a harmonia."),
        b ("Estude o arpejo devagar, na grade, antes de acelerar: a clareza vem do tempo lento."),

        h ("Como estudar o arpejo"),
        p (
            "Comece numa só corda. Tocar o arpejo de Lá menor na primeira corda, casas 5, 8 "
            "e 12, mostra a distância real entre as notas e obriga a mão a trabalhar sem a "
            "rede de segurança das outras cordas. Depois leve o mesmo arpejo para as "
            "posições do Sistema 5, onde cada forma de acorde já contém as três notas. Por "
            "último, toque o arpejo em três oitavas, subindo e descendo, sempre no metrônomo."),
        p (
            "O estudo do arpejo é sobretudo um estudo de som. Toque as três notas com o "
            "mesmo volume, o mesmo ataque e a mesma duração; se uma delas sobressair ou "
            "desaparecer, o acorde fica torto e a frase perde credibilidade. Antes de "
            "acelerar, cante o arpejo — quem canta sabe onde está; quem só toca, decora "
            "posições e trava quando a posição muda."),
        c (
            "Rotina sugerida para este tópico: 5 minutos de arpejo em uma corda (5, 8, 12), "
            "5 minutos nas cinco formas do Sistema 5 e 5 minutos improvisando 8 compassos "
            "sobre o vamp de Lá menor, terminando cada frase numa nota do arpejo."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é um arpejo menor de Lá que sobe até a tônica aguda e "
            "desce resolvendo na tônica grave. Ele é curto de propósito: a ideia não é "
            "mostrar virtuosismo, é mostrar que uma frase pode ser construída inteira "
            "apenas com as três notas do acorde, desde que tenha direção e um ponto de "
            "chegada claro."),
        p (
            "O exercício do tópico obriga esse lick sobre o vamp de Am7 (base H1). O centro "
            "é estático: a harmonia não muda, então todo o trabalho é de controle — som, "
            "tempo e clareza na chegada. É o degrau P1 da etapa: se a frase não funcionar "
            "aqui, ela não vai funcionar quando a harmonia começar a se mover nos próximos "
            "exercícios."),
        b ("Lick A: A – C – E – A (agudo) – E – C – A (repouso na tônica)."),
        b ("Toque sobre o vamp de Am7 (H1); o app reconhece nota a nota."),
        b ("Meta de tempo: 104 BPM, começando em 60 e subindo por degraus."),

        h ("Arpejo e inversão"),
        p (
            "Um arpejo não precisa começar pela tônica. Se você tocar as mesmas três notas "
            "começando pela terça (Mi, Sol, Dó) ou pela quinta (Sol, Dó, Mi), o acorde "
            "continua sendo o mesmo, mas o som muda de lugar: a nota do baixo é outra. "
            "Chamamos isso de inversão, e ela é uma ferramenta de fraseado, não apenas de "
            "acompanhamento. Começar o arpejo pela terça faz a frase soar em suspenso, "
            "porque a tônica ainda não apareceu."),
        p (
            "Usar inversões evita um vício muito comum: todas as frases começam na tônica e "
            "sobem. Quando você começa pela terça ou pela quinta, a mão é obrigada a pensar "
            "no acorde e não na posição, e a frase ganha variedade sem que você precise "
            "inventar notas novas. Experimente tocar o mesmo lick nas três inversões e "
            "escolha a que combina com o registro em que você está improvisando."),
        b ("Mesmas notas, outra ordem: o acorde é o mesmo, o som é outro."),
        b ("Começar pela terça deixa a frase em suspenso até a tônica chegar."),
        b ("Varie as inversões para não começar todas as frases na tônica."),

        h ("Erros comuns"),
        p (
            "O erro mais comum é tratar o arpejo como ginástica. O aluno sobe e desce o "
            "arpejo em velocidade, mas não sabe onde parar; quando improvisa, a frase não "
            "tem repouso e soa como exercício. O arpejo só vira música quando a última nota "
            "é escolhida, e não simplesmente a próxima que a mão encontra."),
        p (
            "O segundo erro é ignorar a harmonia quando ela se move. Sobre um único acorde, "
            "qualquer arpejo dele funciona; quando a progressão tem dois ou três acordes, o "
            "arpejo tem de mudar junto. Quem continua no arpejo do primeiro acorde por "
            "inércia fica meio tom fora do acorde e a frase inteira soa errada, mesmo que "
            "as notas isoladas estejam limpas."),
        p (
            "O terceiro erro é deixar a mão tensa. Arpejo em corda única pede deslocamento "
            "do antebraço, não esticamento dos dedos. Se a mão aperta, o som perde corpo e "
            "a frase fica dura. Relaxe o polegar atrás do braço e deixe o braço acompanhar "
            "a subida."),
        b ("Não trate o arpejo como exercício de velocidade: escolha onde a frase para."),
        b ("Quando o acorde muda, o arpejo muda junto — não fique no acorde anterior."),
        b ("Corda única pede deslocamento do braço, não dedos esticados."),

        h ("Fechando o tópico"),
        p (
            "Você agora tem o primeiro material do vocabulário da Etapa 12: o arpejo de "
            "três notas, maior e menor, com a terça como nota que decide a cor. Nos "
            "próximos tópicos esse material cresce: as tétrades acrescentam a sétima, as "
            "maneiras de arpejar mostram direções diferentes, a desmontagem quebra o arpejo "
            "em partes para a frase respirar, e as frases sobre pentatônicas e sobre "
            "arpejos juntam os dois mundos."),
        p (
            "A disciplina para o resto da etapa é sempre a mesma: tocar devagar, ouvir a "
            "nota de chegada, cantar antes de acelerar e conferir com a base se a frase "
            "conta o acorde. O app mede; o ouvido decide. Quando os dois concordarem, a "
            "frase está pronta para o próximo degrau."),
        c (
            "Meta do módulo: 104 BPM. Neste tópico, termine cada estudo com a frase "
            "pousando numa nota do arpejo — é isso que o app verifica e é isso que o "
            "ouvinte escuta."),
    };
}

} // namespace cursomusica::content
