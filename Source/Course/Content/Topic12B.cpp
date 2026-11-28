#include "Course/Content/Topics.h"

// Topic 12B — Arpejos de tétrades (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12B()
{
    return {

        p (
            "No tópico anterior o arpejo tinha três notas: tônica, terça e quinta. Esse é "
            "o esqueleto mínimo do acorde, e já basta para dizer ao ouvinte qual harmonia "
            "está soando. Quando você acrescenta a quarta nota, a sétima, o arpejo ganha "
            "uma nova dimensão: ele passa a dizer não só qual é o acorde, mas qual é a "
            "função dele na progressão."),
        p (
            "Tétrade é o nome desse arpejo de quatro notas. É o material padrão de boa "
            "parte do vocabulário do jazz, da bossa, do fusion e da música pop sofisticada, "
            "e é por isso que ele aparece logo no começo da Etapa 12. Quem só arpeja tríades "
            "toca dentro do acorde; quem arpeja tétrades toca dentro da harmonia."),
        c (
            "Regra da etapa: a explicação vem antes do desafio. Este tópico apresenta as "
            "cinco tétrades que sustentam o curso — 7M, 7, m7, m7(b5) e º7 — e o exercício "
            "do tópico pede o arpejo de Cmaj7 sobre o vamp de Cmaj7 (base H2), no degrau P1."),

        h ("Da tríade à tétrade"),
        p (
            "Uma tríade tem três notas: tônica, terça e quinta. Uma tétrade tem quatro: as "
            "três da tríade mais a sétima. A sétima é a nota que fica a um intervalo de "
            "sétima acima da tônica — maior (11 semitons) ou menor (10 semitons). O nome do "
            "acorde diz qual das duas você tem: Cmaj7 usa a sétima maior; C7 usa a sétima "
            "menor; Cm7 usa a terça menor com a sétima menor."),
        p (
            "A diferença entre Cmaj7 e C7 não é de vocabulário: é de função. O acorde com "
            "sétima maior é um ponto de chegada; o acorde com sétima menor é um ponto de "
            "partida, um acorde que pede para resolver. Quem toca a sétima errada num "
            "acorde de repouso faz a frase soar como se estivesse sempre indo embora. É por "
            "isso que a tétrade é uma ferramenta de harmonia, e não só uma nota extra."),
        tbl ({ "Tétrade", "Notas em Dó", "Intervalos", "Função e sensação" }, {
            { "Cmaj7", "C – E – G – B", "1, 3M, 5J, 7M", "tônica; estável e luminosa" },
            { "C7", "C – E – G – Bb", "1, 3M, 5J, 7m", "dominante; pede resolução" },
            { "Cm7", "C – Eb – G – Bb", "1, 3m, 5J, 7m", "subdominante menor; suave" },
            { "Cm7(b5)", "C – Eb – Gb – Bb", "1, 3m, 5b, 7m", "ii do menor; suspensa" },
            { "Cº7", "C – Eb – Gb – Bbb", "1, 3m, 5b, 7b", "passagem; tensão dramática" },
        }),
        img ("m12_tetrades",
             "As cinco tétrades sobre Dó: a terça decide maior ou menor, a quinta decide justa ou "
             "diminuta, e a sétima decide se o acorde é repouso (7M) ou tensão (7m)."),

        h ("A sétima e a direção da frase"),
        p (
            "A sétima tem uma propriedade acústica que o ouvido capta imediatamente: ela "
            "cria uma tensão que quer descer ou subir. No acorde dominante (C7), a sétima "
            "menor (Bb) quer descer um semitom para a terça do acorde de chegada (A em "
            "Fá maior, ou B em Cmaj7). No acorde de sétima maior (Cmaj7), a sétima (B) é "
            "estável e funciona como repouso, porque ela é a mesma nota que a terça do "
            "acorde vizinho em muitas progressões."),
        p (
            "Por isso uma frase que termina na sétima de um acorde dominante soa inacabada, "
            "e a mesma nota no acorde de sétima maior soa resolvida. Essa é a primeira lição "
            "de vocabulário da etapa: a nota de repouso depende do acorde em vigor. Não "
            "existe \"nota boa\"; existe nota que conta a história certa naquele momento."),
        b ("7M diz \"cheguei\"; 7m diz \"vou resolver\"."),
        b ("A sétima menor do dominante pede para descer um semitom."),
        b ("A nota de repouso muda quando o acorde muda — não existe nota boa em abstrato."),
        aud ({ "C5", "E5", "G5", "B5" },
             "Arpejo de Cmaj7: C – E – G – B. Ouça como a sétima maior (B) sustenta a frase em "
             "repouso, sem pedir resolução."),
        part ("m12_partitura_b", { "C5", "E5", "G5", "B5", "G5", "E5", "C5" },
              "Partitura do lick B: arpejo de Cmaj7 subindo até a sétima maior e descendo para o "
              "repouso na tônica. Toda partitura tem o seu áudio."),

        h ("Como arpejar uma tétrade"),
        p (
            "Arpejar quatro notas exige uma decisão a mais que arpejar três. As três notas "
            "cabem confortavelmente numa posição; a quarta obriga a mão a escolher entre "
            "esticar um dedo, deslizar a posição ou trocar de corda. A solução mais usada na "
            "guitarra é a troca de corda: tocar as duas primeiras notas numa corda e as duas "
            "últimas na corda seguinte, mantendo a mão quase parada. É o que se chama de "
            "arpejo em cordas adjacentes."),
        p (
            "Há ainda o arpejo em salto de corda (string skipping), em que você pula uma "
            "corda para alcançar a nota seguinte. Ele soa mais aberto e é muito usado em "
            "frases de fusion. Nenhuma das duas soluções é melhor em abstrato: a escolha "
            "depende do registro, da velocidade e do som que você quer. O importante é que a "
            "quarta nota chegue no tempo — ela é a nota que dá sentido ao arpejo."),
        b ("Comece por cordas adjacentes: duas notas por corda, mão quase parada."),
        b ("O salto de corda abre o som e serve às frases de fusion."),
        b ("A sétima é a nota que não pode atrasar: ela é o sentido do arpejo."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é o arpejo de Cmaj7 subindo até a sétima maior e descendo "
            "para o repouso na tônica. Ele foi escrito para que a sétima seja o ponto mais "
            "alto da frase: assim o ouvinte escuta exatamente a nota que faz o acorde ser "
            "Cmaj7 e não C. É uma frase curta, mas completa — começo, clímax e repouso."),
        p (
            "O exercício obriga esse lick sobre o vamp de Cmaj7 (base H2). Como o centro é "
            "estático, o trabalho é de controle e de som: as quatro notas precisam sair "
            "uniformes, e a sétima precisa chegar no tempo. Nos próximos exercícios do "
            "tópico a harmonia se move, e aí o mesmo arpejo passa a ter de acompanhar a "
            "mudança de acorde."),
        b ("Lick B: C – E – G – B (sétima maior) – G – E – C."),
        b ("Toque sobre o vamp de Cmaj7 (H2), verificando nota a nota no app."),
        b ("Meta de tempo: 104 BPM, subindo por degraus a partir de 60."),

        h ("Tétrades no braço"),
        p (
            "Uma tétrade tem quatro formas básicas no braço, uma para cada nota no baixo: "
            "fundamental, primeira inversão (terça no baixo), segunda inversão (quinta no "
            "baixo) e terceira inversão (sétima no baixo). Conhecer as quatro é o que "
            "permite tocar a mesma tétrade em qualquer região do braço sem pensar em casas. "
            "É o mesmo princípio do Sistema 5, agora com quatro notas."),
        p (
            "O exercício útil é tocar a tétrade nas quatro inversões, ligando uma à outra "
            "pela nota comum mais próxima. O ouvido percebe a inversão como uma mudança de "
            "peso: a mesma harmonia, apoiada em outro lugar. Quando você improvisa, escolher "
            "a inversão é escolher em qual nota a frase vai se apoiar — e isso é decisão "
            "musical, não digitação."),
        b ("Quatro inversões: fundamental, terça, quinta e sétima no baixo."),
        b ("Ligue uma inversão à outra pela nota comum mais próxima."),
        b ("Escolher a inversão é escolher onde a frase se apoia."),

        h ("Tétrades e o estilo que você toca"),
        p (
            "A mesma tétrade soa diferente em cada estilo, e o arpejo é onde isso aparece "
            "primeiro. No blues, o arpejo do dominante costuma ser tocado com a sétima menor "
            "bem exposta e a terça maior usada como chegada — é o som de Freddie King e de "
            "B.B. King. No jazz, o arpejo de sétima maior circula entre as quatro notas com "
            "mais liberdade e a sétima vira linha interna. Na bossa, o arpejo é mais curto e "
            "mais econômico, porque a harmonia já é densa."),
        p (
            "Isso significa que aprender a tétrade não é aprender um único gesto. É aprender "
            "quatro notas que podem ser percorridas de muitas maneiras, e cada estilo escolhe "
            "a sua. O aluno que estuda o mesmo arpejo em três estilos diferentes ganha três "
            "vocabulários com o mesmo material — e é exatamente esse o objetivo da etapa: "
            "construir vocabulário, não acumular exercícios."),
        b ("Blues: sétima menor exposta, terça maior como chegada."),
        b ("Jazz: as quatro notas circulam, a sétima vira linha interna."),
        b ("Bossa: arpejo curto e econômico, porque a harmonia já é densa."),

        h ("Erros comuns"),
        p (
            "O erro mais comum é tocar a tétrade como se fosse uma escala de quatro notas, "
            "sem acentuar a sétima. O resultado é uma frase que passa pelo acorde sem "
            "contar nada. A sétima precisa de lugar: chegada, suspensão ou resolução. Se ela "
            "aparece de passagem, em nota curta, o ouvinte não registra a cor do acorde."),
        p (
            "O segundo erro é misturar a sétima maior com a sétima menor. Parece detalhe, "
            "mas muda a função: um Cmaj7 tocado com Bb vira C7 e a frase passa a pedir "
            "resolução que não vem. Na dúvida, cante a tétrade antes de tocar; o ouvido "
            "distingue as duas sétimas com facilidade, mesmo quando a mão não distingue."),
        p (
            "O terceiro erro é esquecer a base. Arpejo de tétrade estudado sem harmonia vira "
            "exercício de digitação; com a base tocando, você escuta imediatamente se a "
            "sétima está no lugar. Use o botão Base do app: a harmonia declarada é a mesma "
            "contra a qual o app corrige."),
        p (
            "Há ainda um quarto erro, mais silencioso: tocar sempre a mesma inversão. Como a "
            "fundamental é a posição mais confortável, o aluno repete essa forma por anos e "
            "a frase fica presa no mesmo lugar do braço. Force a mão a começar pela terça e "
            "pela quinta; no começo soa estranho, mas em poucas semanas a mão ganha o braço "
            "inteiro e a frase deixa de ter sempre o mesmo ponto de partida."),
        b ("Não deixe a sétima passar de passagem: dê a ela um papel na frase."),
        b ("7M e 7m têm funções diferentes; não troque uma pela outra."),
        b ("Estude com a base ligada — a sétima se revela contra o acorde."),
        b ("Varie a inversão de partida para não prender a frase no mesmo lugar do braço."),

        h ("Fechando o tópico"),
        p (
            "Com tríades e tétrades você já tem o material harmônico da etapa: três notas "
            "para dizer o acorde, quatro para dizer a função. O próximo tópico mostra que "
            "arpejar não é só subir e descer: existem maneiras diferentes de percorrer as "
            "mesmas notas, e cada uma muda o gesto da frase. Depois vem a desmontagem, que "
            "quebra o arpejo em pedaços para que ele respire."),
        p (
            "A disciplina continua a mesma: lento, na grade, cantando antes de acelerar. A "
            "novidade é que agora você tem uma nota a mais para ouvir — a sétima. Treine o "
            "ouvido para reconhecê-la e a harmonia das próximas etapas vai ficar muito mais "
            "fácil de acompanhar."),
        c (
            "Meta do módulo: 104 BPM. Termine cada estudo com o arpejo de Cmaj7 pousando na "
            "tônica depois de passar pela sétima — é esse caminho que o app verifica."),
    };
}

} // namespace cursomusica::content
