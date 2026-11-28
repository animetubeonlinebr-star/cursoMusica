#include "Course/Content/Topics.h"

// Topic 12I — Agudo para grave e vice-versa; tocar e cantar (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12I()
{
    return {

        p (
            "Existe uma diferença enorme entre a frase que sobe e a frase que desce, e a "
            "maioria dos alunos só conhece uma das duas. Subir é fácil: a mão já está na "
            "posição, o braço acompanha, o som abre. Descer exige o contrário — a mão precisa "
            "voltar, o pulso controla a pressão e a frase tem de manter o interesse enquanto "
            "perde altura. Este tópico trata do registro como recurso de composição e do "
            "desafio de tocar o que você canta."),
        p (
            "Os dois assuntos parecem separados, mas são o mesmo: direção e ouvido. Quem pensa "
            "a frase de cima para baixo demonstra que está ouvindo a melodia antes de tocar; "
            "quem canta antes de tocar demonstra que a frase existe fora dos dedos. Juntos, "
            "eles transformam o vocabulário dos tópicos anteriores em discurso com intenção — "
            "e é isso que a Etapa 12 chama de cultura de frases."),
        c (
            "Objetivo do tópico: usar o registro (agudo para grave e vice-versa) como recurso "
            "de frase, e cantar antes de tocar. O exercício 1 toca o lick sobre o vamp (P1); o "
            "exercício 2 liga dois registros sobre dois acordes (P3); o exercício 3 improvisa "
            "sobre a progressão fusion (P4), onde a mudança de registro é o próprio gesto."),

        h ("Por que descer é mais difícil"),
        p (
            "Numa frase descendente, cada nota nova fica numa casa mais grave — o que, na "
            "guitarra, quase sempre significa uma casa mais próxima da pestana. A mão precisa "
            "recuar no mesmo tempo em que os dedos continuam trabalhando, e o polegar perde a "
            "referência. O resultado é que a descida sai irregular: as primeiras notas são "
            "fortes e as últimas desaparecem."),
        p (
            "Há também uma razão musical. Subir cria tensão naturalmente — a altura aumenta, o "
            "ouvinte sente o movimento. Descer cria relaxamento e, se a frase não tiver outro "
            "recurso, soa como quem desistiu. Por isso a descida pede apoio: uma nota longa, "
            "uma chegada clara, um motivo que se repete em alturas diferentes. A descida não "
            "carrega a frase sozinha; ela precisa de um gesto que a sustente."),
        b ("Na descida, a mão recua: mantenha o polegar como referência."),
        b ("As últimas notas da descida tendem a desaparecer — articule-as."),
        b ("Descida sem apoio soa como desistência: dê a ela uma chegada."),
        aud ({ "A5", "G5", "F5", "E5", "D5", "C5", "B4", "A4" },
             "Lick I: descida da tônica aguda até a tônica grave, por graus conjuntos. Ouça como a "
             "frase precisa de articulação constante para não cair."),
        part ("m12_partitura_i", { "A5", "G5", "F5", "E5", "D5", "C5", "B4", "A4" },
              "Partitura do lick I: agudo para grave. Toda partitura tem o seu áudio."),

        h ("O registro como recurso"),
        p (
            "O registro é uma das ferramentas mais baratas de composição: você não precisa de "
            "notas novas, só de um lugar novo. Uma frase curta na região grave soa densa; a "
            "mesma frase uma oitava acima soa brilhante. Quando você alterna os dois "
            "registros dentro da mesma improvisação, o ouvinte percebe duas vozes — como se "
            "houvesse um diálogo entre um instrumento grave e outro agudo."),
        p (
            "Há três formas práticas de usar o registro. A primeira é a mudança de oitava pura: "
            "toque a mesma frase uma oitava acima. A segunda é a resposta em outro registro: "
            "a pergunta fica no grave, a resposta no agudo. A terceira é o salto de registro "
            "como gesto: a frase começa no grave e salta para o agudo na nota de tensão. Cada "
            "uma produz um efeito diferente, e todas usam o mesmo vocabulário."),
        tbl ({ "Uso do registro", "Como fazer", "Efeito", "Risco" }, {
            { "Mudança de oitava", "mesma frase, uma oitava acima", "mesma ideia, outra cor", "soa repetitivo se for sempre" },
            { "Pergunta e resposta", "grave pergunta, agudo responde", "diálogo entre vozes", "exige silêncio entre as duas" },
            { "Salto de registro", "grave começa, agudo conclui", "amplidão, clímax", "a mão pode se perder" },
            { "Descida apoiada", "agudo começa, grave conclui", "peso, conclusão", "articulação das últimas notas" },
        }),
        img ("m12_registro_direcao",
             "O registro como recurso: a mesma frase no grave e no agudo soa como duas vozes. "
             "Alternar registros cria diálogo sem precisar de notas novas."),

        h ("Tocar e cantar"),
        p (
            "Cantar antes de tocar é o hábito que separa o músico do digitador. Quando você "
            "canta a frase, ela existe independentemente do instrumento: você sabe onde "
            "começa, onde vai o ponto alto e onde termina. Depois, tocar é só encontrar as "
            "notas no braço. Quando você toca antes de cantar, a frase é o que a mão "
            "encontrou — e a mão encontra sempre as mesmas coisas."),
        p (
            "Não é preciso ter boa voz. O canto aqui é ferramenta de memória e de afinação, "
            "não performance. Cante o arpejo, cante a pentatônica, cante a frase que você "
            "acabou de tocar e compare: se o que você canta é diferente do que você toca, o "
            "ouvido está à frente da mão — e é aí que começa o fraseado consciente."),
        b ("Cante a frase antes de tocar: ela existe fora do instrumento."),
        b ("Cante o que você acabou de tocar e compare — a diferença é o seu próximo estudo."),
        b ("Canto é memória e afinação, não performance."),

        h ("Cantar com o instrumento"),
        p (
            "O passo seguinte é cantar junto com o instrumento. Toque a nota e cante a mesma "
            "nota, no mesmo instante. No começo é difícil: a voz tende a fugir da afinação "
            "quando a mão se mexe. Mas esse é o exercício que constrói a ligação entre ouvido "
            "e dedo — a mesma ligação que permite improvisar uma frase que você imaginou "
            "antes de tocar."),
        p (
            "Há uma versão mais avançada do exercício: cantar a frase, depois tocá-la, depois "
            "tocar e cantar juntos, e por fim improvisar cantando e tocando ao mesmo tempo. "
            "Poucos guitarristas chegam ao último passo em todos os estilos, mas quem chega "
            "improvisa com uma clareza que a mão sozinha não produz. O app verifica as notas; "
            "quem canta sabe se elas são as certas antes do app."),
        b ("Toque e cante a mesma nota ao mesmo tempo: liga ouvido e dedo."),
        b ("Sequência: cantar, tocar, tocar e cantar, improvisar cantando."),
        b ("Quem canta sabe se a nota é certa antes do app."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é uma descida em graus conjuntos da tônica aguda até a tônica "
            "grave. Ele parece simples — e é justamente por isso que serve: sem nenhum "
            "recurso além da articulação, a frase só funciona se cada nota sair com o mesmo "
            "corpo. Toque-o devagar, cantando junto, e observe quais notas desaparecem."),
        p (
            "O exercício 1 toca o lick sobre o vamp de Lá menor (H1, P1). O exercício 2 liga "
            "dois registros sobre dois acordes (H4, Dm7 – G7, P3): a frase pergunta no grave e "
            "responde no agudo, e a harmonia muda entre as duas. O exercício 3 improvisa sobre "
            "a progressão fusion (H17, P4), onde quatro centros de cor pedem mudanças de "
            "registro para não soar sempre igual."),
        b ("Lick I: A-G-F-E-D-C-B-A (descida da tônica aguda à grave)."),
        b ("Exercício 1: vamp de Lá menor (H1). Exercício 2: Dm7 – G7 (H4)."),
        b ("Exercício 3: progressão fusion (H17, P4), com mudanças de registro."),

        h ("O braço inteiro como um só registro"),
        p (
            "Depois de trabalhar com registros separados, o passo seguinte é tratar o braço "
            "inteiro como um registro contínuo. Em vez de pensar \"agora estou no grave, "
            "agora no agudo\", você pensa na frase como uma linha que atravessa o braço. Essa "
            "visão é o que permite fazer uma frase de três oitavas sem que ela pareça três "
            "frases coladas."),
        p (
            "O recurso que liga os registros é a nota comum: uma nota que existe em duas "
            "posições diferentes. Você toca a frase até essa nota, repete-a e continua no "
            "registro seguinte. O ouvinte percebe a mudança como continuação e não como "
            "salto. É a mesma técnica da transição entre regiões que você estudou na Etapa "
            "11, agora aplicada à direção da frase."),
        b ("Trate o braço como um registro contínuo, não como dois blocos."),
        b ("Ligue os registros pela nota comum: repita a nota e continue."),
        b ("Frase de três oitavas deve soar como uma frase, não como três."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar sempre no mesmo registro. A frase inteira na região "
            "central do braço é confortável e monótona. Escolha conscientemente o registro de "
            "cada frase: grave para peso, médio para discurso, agudo para clímax. A escolha "
            "é parte da composição."),
        p (
            "O segundo erro é a descida sem articulação. As notas graves somam-se umas às "
            "outras e a frase vira um borrão. Toque cada nota com clareza, mesmo em "
            "velocidade, e deixe o silêncio separar o fim de uma frase do começo da seguinte."),
        p (
            "O terceiro erro é cantar só quando o exercício pede. O canto deve ser hábito, não "
            "tarefa: cante a escala enquanto espera o ônibus, cante o arpejo antes de dormir. É "
            "assim que o ouvido aprende o vocabulário, e é o ouvido que improvisa — a mão só "
            "executa."),
        p (
            "Há um quarto erro, quase invisível: cantar sempre a mesma coisa. Quem só canta a "
            "escala maior que conhece acaba improvisando sempre na escala maior. Cante o "
            "arpejo, cante a pentatônica, cante a tensão e a resolução, cante a frase blues. "
            "Cada vocabulário cantado é um vocabulário disponível na hora de tocar."),
        b ("Escolha o registro de cada frase: grave, médio ou agudo."),
        b ("Desça articulando: notas graves sem clareza viram borrão."),
        b ("Cante sempre, não só quando o exercício pede."),
        b ("Varie o que você canta: cada vocabulário cantado fica disponível para tocar."),

        h ("Fechando o tópico"),
        p (
            "Com registro e canto você fechou os recursos de expressão da etapa. O último "
            "tópico organiza tudo por estilo: cada estilo é um vocabulário — blues, rock, "
            "funk, bossa, jazz, fusion — com gestos próprios, e reconhecer o gesto é o que "
            "permite tocar a música que o acompanhamento pede."),
        p (
            "Antes de seguir, faça o teste do canto: cante uma frase que você acabou de "
            "improvisar. Se você não consegue, é porque ela não foi imaginada — foi "
            "encontrada. Improvisar de verdade é imaginar e executar; o canto é o caminho."),
        c (
            "Meta do módulo: 104 BPM. Toque o lick descendo com a base ligada e cante junto — "
            "o app verifica a nota, o canto verifica a intenção."),
    };
}

} // namespace cursomusica::content
