#include "Course/Content/Topics.h"

// Topic 12J — Vocabulário por estilos (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (improvisação pop, guitarra fusion, fraseado melódico, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12J()
{
    return {

        p (
            "Você construiu, ao longo deste módulo, um vocabulário: arpejos, pentatônicas, "
            "tensões, cromatismos, dez frases, registro e canto. O último passo é organizar "
            "esse vocabulário por estilo. Cada estilo não é uma escala diferente: é uma "
            "maneira diferente de usar as mesmas notas. Blues, rock, funk, bossa, jazz e "
            "fusion compartilham quase todo o material e se distinguem pelo gesto, pelo "
            "ritmo e pela quantidade de tensão que aceitam."),
        p (
            "Reconhecer o gesto é o que permite tocar a música que o acompanhamento pede. "
            "Quem improvisa blues sobre uma base de fusion soa deslocado, mesmo tocando notas "
            "certas. Quem improvisa fusion sobre um blues soa exibido. A pergunta certa não é "
            "\"qual escala eu uso?\", e sim \"que gesto esse acompanhamento espera?\" — e a "
            "resposta vem do estilo."),
        c (
            "Objetivo do tópico: escolher vocabulário coerente com o acompanhamento, critério "
            "de evolução da Etapa 12. O exercício 1 toca o lick sobre o blues menor (P5); o "
            "exercício 2 aplica o vocabulário à progressão fusion (P4); o exercício 3 "
            "improvisa sobre a forma AABA (P6), onde a coerência de estilo é o que mantém a "
            "improvisação unida por 32 compassos."),

        h ("Blues"),
        p (
            "O blues aceita tensão sem pedir desculpa. A terça menor contra a terça maior, a "
            "quinta diminuta como nota de passagem, a sétima menor como repouso do "
            "dominante. O gesto é de pergunta e resposta, com muito espaço, notas longas e "
            "bends expressivos. Frases curtas, repetidas com variação, valem mais que "
            "corridas."),
        p (
            "No blues menor, a diferença é que a terça maior passa a ser exceção: a regra é a "
            "menor, e a maior aparece como cor sobre o acorde dominante do quinto grau (o E7, "
            "no blues em Lá menor). Quem toca a terça maior o tempo todo sobre o blues menor "
            "perde a cor do estilo; quem nunca a toca perde a virada."),
        b ("Blues: b3 e 3 convivendo, b5 de passagem, muito espaço."),
        b ("Pergunta e resposta; repetição com variação."),
        b ("No blues menor, a terça maior é exceção — cor do dominante, não regra."),

        h ("Rock"),
        p (
            "O rock usa a pentatônica como língua franca e valoriza o gesto físico: bends "
            "largos, vibrato, notas longas com sustain, motivos repetidos com deslocamento "
            "rítmico. A harmonia costuma ser mais simples, e o vocabulário compensa com "
            "intensidade. Uma frase de rock bem-feita tem poucas notas e muita atitude."),
        p (
            "Quando o rock se aproxima do metal ou do fusion, entram as escalas modais, a "
            "menor harmônica e os arpejos em velocidade. Mas a lógica continua a mesma: o "
            "motivo repetido e o gesto de tensão — o bend que sobe dois tons, a nota que "
            "sustenta antes de resolver. O vocabulário deste módulo serve; o que muda é a "
            "dosagem."),
        b ("Rock: pentatônica, bends, vibrato, motivo repetido."),
        b ("Poucas notas com intensidade valem mais que muitas sem gesto."),
        b ("Fusion e metal acrescentam modos e arpejos, mas mantêm o motivo."),

        h ("Funk e soul"),
        p (
            "No funk, a frase é rítmica antes de ser melódica. As notas escolhidas são poucas "
            "— muitas vezes só a terça e a sétima, ou a nona — e o que importa é a divisão "
            "rítmica, a acentuação e o silêncio. Improvisar funk com fraseado de blues é o "
            "erro mais comum de quem vem do rock: as notas estão certas, o tempo está "
            "errado."),
        p (
            "O soul fica no meio do caminho: aceita a melodia do blues, mas com harmonia mais "
            "densa e articulação mais suave. O vocabulário é de frases curtas, com notas "
            "longas e vibrato discreto. Bossa e MPB, por sua vez, pedem frases econômicas, "
            "com cromatismos suaves e resolução clara — o oposto do exibicionismo."),
        b ("Funk: ritmo antes de melodia; terça, sétima e nona bastam."),
        b ("Soul: melodia blues com harmonia densa e articulação suave."),
        b ("Bossa e MPB: economia, cromatismo suave, resolução clara."),
        aud ({ "C5", "A4", "G4", "B4", "A4" },
             "A mesma ideia em funk: só a terça menor, a sétima e a nona do Am7, com notas curtas "
             "e acento deslocado — é o ritmo que faz o estilo, não a quantidade de notas."),
        part ("m12_partitura_estilos", { "C5", "A4", "G4", "B4", "A4" },
              "Partitura do exemplo de funk: terça menor, sétima e nona do Am7. Toda partitura tem o "
              "seu áudio."),

        tbl ({ "Estilo", "Material principal", "Gesto", "Tensão típica" }, {
            { "blues", "pentatônica, escala de blues, mixolídia", "pergunta e resposta, espaço", "b3/3, b5" },
            { "rock", "pentatônica menor, modos, arpejos", "motivo repetido, bend", "b5, 9" },
            { "funk/soul", "tríades, nona, sétima", "divisão rítmica, acento", "9, 13" },
            { "bossa/MPB", "acordes estendidos, cromatismo", "economia, canto", "9, 11, 13" },
            { "jazz", "arpejos de tétrade, bop scales", "cromatismo preparado", "b9, #11, b13" },
            { "fusion", "modos, arpejos amplos, quartais", "saltos, registro", "#11, 13" },
        }),
        img ("m12_vocabulario_estilos",
             "O mesmo vocabulário em seis estilos: o material é parecido, o gesto é diferente. "
             "Escolher o gesto é escolher o estilo."),

        h ("Jazz e fusion"),
        p (
            "O jazz pede cromatismo preparado: toda nota de fora chega com aproximação e sai "
            "resolvida. Os arpejos de tétrade e as escalas de bop (a escala do acorde com "
            "notas de passagem cromáticas) são o material básico. A frase de jazz costuma "
            "atravessar a mudança de acorde com uma nota-alvo no tempo forte, exatamente como "
            "você estudou no tópico das frases sobre arpejos."),
        p (
            "O fusion amplia o registro e o intervalo: saltos largos, arpejos em cordas "
            "distantes, empilhamentos de quarta e uma relação mais livre com o tempo. É o "
            "estilo em que o vocabulário deste módulo aparece de forma mais visível — e "
            "também onde é mais fácil exagerar. Fusion sem frase vira demonstração técnica."),
        b ("Jazz: cromatismo preparado, tétrades, alvos no tempo forte."),
        b ("Fusion: saltos, registro amplo, quartais, relação livre com o tempo."),
        b ("Fusion sem frase vira demonstração: o critério da etapa continua valendo."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é uma frase de blues menor: sobe pela pentatônica, toca a "
            "blue note (Mi bemol) e repousa na tônica. É o vocabulário mais reconhecível da "
            "guitarra, e serve de ponto de partida para comparar estilos: a mesma frase, "
            "tocada com bends largos, soa rock; tocada com notas curtas e silêncio, soa funk; "
            "tocada com aproximações cromáticas, soa jazz."),
        p (
            "O exercício 1 toca o lick sobre o blues menor de doze compassos (H13, P5). O "
            "exercício 2 leva o vocabulário à progressão fusion (H17, P4), onde a mesma frase "
            "precisa de saltos e de registro mais amplo para não soar deslocada. O exercício 3 "
            "improvisa sobre a forma AABA (H15, P6) — 32 compassos que exigem coerência de "
            "estilo do começo ao fim."),
        b ("Lick J: A-C-D-Eb-D-C-A (blues menor com blue note)."),
        b ("Exercício 1: blues menor (H13). Exercício 2: progressão fusion (H17)."),
        b ("Exercício 3: forma AABA de 32 compassos (H15, P6)."),

        h ("Escolher o vocabulário do acompanhamento"),
        p (
            "Antes de tocar a primeira nota, escute a base por alguns compassos e responda "
            "três perguntas. Primeira: qual é o estilo? Segunda: quanto espaço a base deixa? "
            "Terceira: qual é o nível de tensão que ela aceita? As respostas definem o "
            "vocabulário: blues com muito espaço pede frases curtas; fusion densa pede outra "
            "coisa; bossa pede economia."),
        p (
            "Esse é o critério de evolução da etapa, agora em prática: a frase precisa ser "
            "coerente com o acompanhamento. Não existe vocabulário melhor, existe vocabulário "
            "adequado. O aluno que domina dois ou três estilos improvisa melhor que o aluno "
            "que domina dez escalas e nenhum gesto."),
        b ("Escute a base antes: estilo, espaço e tensão aceitável."),
        b ("Vocabulário adequado vale mais que vocabulário vasto."),
        b ("Coerência com o acompanhamento é o critério final da etapa."),

        h ("Como estudar por estilo"),
        p (
            "Estudar por estilo não é estudar seis métodos. É escolher uma base de cada estilo "
            "e tocar as mesmas dez frases sobre ela, ajustando o gesto. No blues, alongue as "
            "notas e deixe o silêncio. No rock, acentue o motivo e use o bend. No funk, "
            "encurte as notas e desloque o acento. Na bossa, reduza a frase a duas notas por "
            "compasso. No jazz, prepare o cromatismo. No fusion, mova o registro."),
        p (
            "O exercício tem uma vantagem enorme: você não precisa aprender notas novas. Só "
            "precisa aprender a intenção. Em duas semanas de prática diária, o aluno descobre "
            "que tocar blues e tocar jazz são escolhas de gesto, não de vocabulário — e que a "
            "mesma frase pode servir aos dois, se o gesto for ajustado."),
        b ("Mesmas dez frases sobre bases de estilos diferentes, ajustando o gesto."),
        b ("Não precisa de notas novas: precisa de intenção nova."),
        b ("Duas semanas de prática diária mudam a percepção do estilo."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar o mesmo vocabulário em todos os estilos. É o mais comum e "
            "o mais difícil de perceber: o aluno acha que está improvisando bem porque as "
            "notas estão certas, mas o gesto não combina com a base. Grave-se tocando os "
            "mesmos quatro compassos sobre bases diferentes e compare."),
        p (
            "O segundo erro é imitar estereótipos em vez de gestos. Blues não é bend em toda "
            "nota; jazz não é escala cromática em toda frase. O estilo é a intenção, não a "
            "caricatura. Toque menos recursos e com mais propósito."),
        p (
            "O terceiro erro é escolher o estilo pela dificuldade e não pela música. Tocar "
            "fusion porque é mais difícil é vaidade; tocar blues porque é mais fácil é "
            "preguiça. O objetivo é dizer algo dentro do estilo — e isso vale para todos."),
        b ("Não use o mesmo gesto em todos os estilos: compare gravando."),
        b ("Estilo é intenção, não caricatura: menos recursos, mais propósito."),
        b ("Escolha o estilo pela música, não pela dificuldade."),

        h ("Fechando o módulo"),
        p (
            "Você começou a Etapa 12 com tríades e chega ao fim com um vocabulário organizado "
            "por estilo. O caminho foi sempre o mesmo: tocar devagar, ouvir a nota de chegada, "
            "cantar antes de acelerar e conferir com a base. Arpejos, pentatônicas, tensão e "
            "resolução, dez frases, blues, registro e canto — cada tópico acrescentou uma "
            "ferramenta, e todas continuam disponíveis."),
        p (
            "O critério de evolução da etapa é o mapa do que vem depois: as frases precisam "
            "evidenciar a qualidade dos acordes, conectar arpejos e escalas, criar tensão e "
            "resolução e demonstrar vocabulário coerente com o acompanhamento. Nas Etapas "
            "seguintes, esse vocabulário vai ser aplicado a formas maiores, a standards com "
            "modulação e ao repertório — mas a base já está construída."),
        c (
            "Meta do módulo: 104 BPM. Toque o lick e os exercícios com a base ligada: o app "
            "verifica a nota, o ouvido verifica se a frase soa como o estilo que a base pede."),
    };
}

} // namespace cursomusica::content
