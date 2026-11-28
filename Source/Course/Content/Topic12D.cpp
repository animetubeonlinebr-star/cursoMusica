#include "Course/Content/Topics.h"

// Topic 12D — Frases sobre pentatônicas (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (improvisação pop, estudos de guitarra, fraseado melódico).
namespace cursomusica::content
{

std::vector<ContentItem> topic12D()
{
    return {

        p (
            "A pentatônica é a escala mais tocada da guitarra, e ao mesmo tempo a mais mal "
            "usada. Ela é fácil de decorar, então o aluno tende a ficar num vaivém de cinco "
            "notas por anos. A diferença entre um solo de pentatônica que cansa e outro que "
            "emociona não está na escala: está na frase. Este tópico trata exatamente disso — "
            "como transformar cinco notas em ideias que tenham começo, direção e repouso."),
        p (
            "O material da Etapa 11 já está pronto: você conhece a pentatônica menor 7, a "
            "menor 6 e as cinco posições. O que falta é a cultura de frase — a capacidade de "
            "construir motivos, variá-los, respirar e concluir. Pentatônica não é um saco de "
            "notas onde a mão mergulha: é um vocabulário com regras de fraseado."),
        c (
            "Objetivo do tópico: construir frases sobre a pentatônica usando motivos, "
            "silêncio e notas de chegada. O exercício 1 toca o lick do tópico sobre o vamp de "
            "Lá menor (P1); o exercício 2 leva a frase para dois acordes (P3); o exercício 3 "
            "improvisa sobre o blues maior de doze compassos (P5)."),

        h ("Por que a pentatônica funciona"),
        p (
            "A pentatônica menor é formada por tônica, terça menor, quarta, quinta e sétima "
            "menor. Ela não tem segunda nem sexta, e é justamente a ausência dessas notas que "
            "a torna tão segura: sem a segunda e a sexta não há semitons contra a harmonia, "
            "então praticamente qualquer nota da escala serve sobre um acorde menor. Essa é "
            "a razão de a pentatônica soar bem desde o primeiro dia — e também a razão de ela "
            "soar genérica quando o fraseado não faz mais nada além de subir e descer."),
        p (
            "O caminho para sair do genérico é usar a pentatônica como esqueleto e o "
            "vocabulário como acabamento. Sobre o blues, por exemplo, a pentatônica menor "
            "funciona sobre os três acordes dominantes, mas quem só a toca não mostra a "
            "mudança de acorde. Quem acrescenta a terça maior do acorde como chegada (ou a "
            "sexta, no blues maior) mostra a harmonia sem abandonar a escala."),
        tbl ({ "Escala", "Notas em Lá", "Sobre o quê", "Cor" }, {
            { "pentatônica menor 7", "A – C – D – E – G", "Am7, blues menor", "escura, segura" },
            { "pentatônica menor 6", "A – C – D – E – F#", "Am6, dórico", "dórica, suspensa" },
            { "pentatônica maior", "A – B – C# – E – F#", "A7, A6", "aberta, country" },
            { "blues scale", "A – C – D – Eb – E – G", "blues, dominantes", "sujo, expressivo" },
        }),
        img ("m12_frases_pentatonicas",
             "A pentatônica menor no braço e as notas de chegada: tônica, terça e quinta em destaque. "
             "A frase nasce do motivo, não da escala inteira."),

        h ("O motivo é a unidade da frase"),
        p (
            "Frase boa é frase que se lembra. E o que se lembra é o motivo: um pequeno grupo "
            "de duas a cinco notas com um ritmo próprio. Quando você toca um motivo e o "
            "repete — igual ou variado —, o ouvinte cria expectativa e acompanha. Quando você "
            "toca vinte notas diferentes, o ouvido não tem onde se apoiar e a frase vira "
            "ruído organizado."),
        p (
            "Construir um motivo sobre a pentatônica é simples. Escolha uma nota de chegada "
            "(a tônica, a terça ou a quinta), chegue nela por uma nota vizinha e dê à chegada "
            "um tempo forte. Depois repita o mesmo gesto uma terça acima, depois uma quinta "
            "acima. Você acabou de construir uma sequência de motivos — e ela é reconhecível, "
            "porque o gesto se repete mesmo quando a nota muda."),
        b ("Motivo: 2 a 5 notas com ritmo próprio e uma nota de chegada."),
        b ("Repita o gesto em alturas diferentes: é isso que cria sequência."),
        b ("Dê à nota de chegada um tempo forte — o ouvido marca a chegada."),
        aud ({ "A4", "C5", "D5", "E5", "G5", "A5", "G5", "E5", "D5", "C5", "A4" },
             "Lick D: motivo pentatônico subindo até a tônica aguda e voltando ao repouso. Mesmo "
             "gesto, alturas diferentes, chegada clara."),
        part ("m12_partitura_d", { "A4", "C5", "D5", "E5", "G5", "A5", "G5", "E5", "D5", "C5", "A4" },
              "Partitura do lick D: pentatônica menor de Lá com chegada na tônica. Toda partitura "
              "tem o seu áudio."),

        h ("O silêncio como parte da frase"),
        p (
            "Quem começa a improvisar tem medo do silêncio e preenche todos os espaços. O "
            "resultado é uma parede de notas onde nada se destaca. O silêncio é o que dá "
            "significado à nota: uma frase curta seguida de dois tempos de silêncio soa mais "
            "forte que oito notas seguidas. Na pentatônica, isso é ainda mais verdadeiro, "
            "porque a escala é pequena e a repetição aparece rápido."),
        p (
            "Regra prática: toque a metade do que você acha que deveria tocar. Se você "
            "pensou em oito notas, toque quatro e deixe o resto em silêncio. O silêncio "
            "também é tempo de escuta: é nele que você ouve a base, percebe para onde a "
            "harmonia vai e decide a próxima frase. Improvisar é conversar, e conversa tem "
            "pausa."),
        b ("Silêncio dá significado: uma nota depois do silêncio pesa mais."),
        b ("Toque a metade do que pensou e escute o resto."),
        b ("Use a pausa para ouvir a base e decidir o próximo gesto."),

        h ("Pentatônica e a harmonia"),
        p (
            "Sobre um único acorde menor, a pentatônica menor é praticamente toda de "
            "repouso. Quando a harmonia se move, é preciso escolher onde pousar em cada "
            "acorde: sobre o D7, por exemplo, a terça maior (F#) não está na pentatônica de "
            "Lá menor, mas é a nota que faz o acorde soar como D7. Quem não a toca deixa o "
            "acorde passar em branco."),
        p (
            "Há duas soluções para esse problema. A primeira é deslocar a pentatônica: sobre "
            "D7, toque a pentatônica menor de Ré (D F G A C), que já contém a terça do "
            "acorde. A segunda é continuar na pentatônica de Lá e acrescentar a nota que "
            "identifica o acorde (o F#, no caso do D7). As duas funcionam; a primeira é mais "
            "fácil de ouvir, a segunda mantém a identidade da frase. Escolher entre elas é "
            "decisão de arranjo, não de teoria."),
        b ("Sobre acorde menor, a pentatônica menor é quase toda repouso."),
        b ("Sobre um dominante, a terça maior identifica o acorde — não a ignore."),
        b ("Deslocar a pentatônica para o acorde é uma solução; acrescentar a nota é outra."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é um motivo pentatônico que sobe até a tônica aguda e volta "
            "ao repouso na tônica grave. Ele tem onze notas, o que já é bastante para uma "
            "pentatônica: a frase não é longa, mas é completa, porque tem um ponto alto "
            "claro e um repouso evidente. Toque-o devagar e observe que ele não é uma "
            "escala: é um gesto com chegada."),
        p (
            "O exercício 1 obriga esse lick sobre o vamp de Lá menor (H1, degrau P1). O "
            "exercício 2 leva o mesmo tipo de gesto para dois acordes (H5, Am7 – D7), onde a "
            "chegada muda de nota quando o acorde muda. O exercício 3 é improvisação sobre o "
            "blues maior de doze compassos (H12, P5): é o teste real do vocabulário, porque "
            "a forma passa por três acordes e volta ao começo."),
        b ("Lick D: A-C-D-E-G-A-G-E-D-C-A (motivo com chegada na tônica)."),
        b ("Exercício 1: vamp de Lá menor (H1). Exercício 2: Am7 – D7 (H5)."),
        b ("Exercício 3: blues maior de 12 compassos (H12, P5)."),

        h ("A pentatônica e o estilo"),
        p (
            "A mesma pentatônica é falada de formas muito diferentes conforme o estilo. No "
            "blues, ela vem com a terça menor dobrada na terça maior (o famoso esfregar de "
            "duas notas na mesma corda) e com a quinta diminuta como nota de passagem. No "
            "rock, as frases são mais longas, com bends largos e repetição insistente de "
            "motivos. No country, a pentatônica maior, com a segunda e a sexta, dá o som "
            "aberto das linhas de Telecaster."),
        p (
            "Escolher o estilo não é escolher a escala: é escolher os gestos. Se você quer "
            "soar blues, o gesto é a nota longa com bend e a resposta curta; se quer soar "
            "rock, é o motivo repetido com deslocamento rítmico; se quer soar country, é a "
            "pentatônica maior com notas de passagem rápidas. O material é o mesmo; a cultura "
            "de frase é que muda."),
        b ("Blues: terça menor e terça maior na mesma corda, quinta diminuta de passagem."),
        b ("Rock: motivo repetido, bends largos, deslocamento rítmico."),
        b ("Country: pentatônica maior, segunda e sexta, passagens rápidas."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é o vaivém. Subir e descer a pentatônica na mesma posição, "
            "sempre na mesma ordem, é o som de quem decorou a escala. Se você se pegar "
            "fazendo isso, mude uma coisa: comece por outra nota, inverta a direção, toque "
            "só três notas e cale. Qualquer variação consciente quebra o automatismo."),
        p (
            "O segundo erro é ignorar a mudança de acorde. Sobre um blues em Lá, os acordes "
            "mudam para Ré e Mi, e a pentatônica de Lá continua funcionando — mas quem não "
            "marca a mudança toca sempre a mesma cor. Uma nota por acorde basta: a terça "
            "maior do novo acorde, ou a tônica dele. O ouvinte percebe imediatamente."),
        p (
            "O terceiro erro é velocidade antes de tempo. Pentatônica rápida sem metrônomo "
            "soa impressionante para quem toca e confusa para quem ouve. Estude com a base "
            "ligada e no BPM meta: o app mede a grade, e a grade é o que separa frase de "
            "corrida."),
        b ("Quebre o vaivém: comece por outra nota, inverta a direção, toque menos."),
        b ("Marque a mudança de acorde com uma nota só — a terça do novo acorde."),
        b ("Estude no metrônomo e com a base: frase sem tempo é corrida."),

        h ("Fechando o tópico"),
        p (
            "A pentatônica deixa de ser um saco de notas quando você a trata como "
            "vocabulário: motivo, repetição variada, silêncio e nota de chegada. Os próximos "
            "tópicos aprofundam exatamente esses recursos — frases sobre arpejos, frases de "
            "tensão e resolução, o exercício das dez frases e as frases blues com "
            "cromatismo."),
        p (
            "Pratique com um caderno de frases. Escreva (ou grave) cada ideia que gostar, dê "
            "um nome a ela e reuse em contextos diferentes. É assim que se constrói "
            "vocabulário de verdade: não decorando escalas novas, mas reutilizando as mesmas "
            "notas com intenções diferentes."),
        p (
            "E lembre-se do critério de evolução da etapa: a frase precisa evidenciar a "
            "qualidade dos acordes, conectar arpejos e escalas, criar tensão e resolução e "
            "demonstrar vocabulário coerente com o acompanhamento. Uma frase de pentatônica "
            "que cumpre esse critério vale mais que dez exercícios decorados."),
        c (
            "Meta do módulo: 104 BPM. O app reconhece as notas; a base mostra se a frase "
            "conta a harmonia. Toque sempre com as duas referências."),
    };
}

} // namespace cursomusica::content
