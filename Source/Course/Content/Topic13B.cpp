#include "Course/Content/Topics.h"

// Topic 13B — Intenção blues (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic13B()
{
    return {

        p (
            "O blues não é um estilo de música: é uma intenção. A mesma progressão de doze "
            "compassos pode soar jazzística, roqueira, soul ou country, e o que muda é a "
            "maneira de tratar três notas: a terça (que pode ser menor e maior), a quinta "
            "(que ganha a blue note) e a sétima (que é sempre menor). Quem entende isso "
            "para de tocar \"a escala de blues\" e começa a tocar blues."),
        p (
            "Neste tópico, a intenção blues é estudada sobre as três bases que o curso já "
            "usa: o blues maior em Lá (H12), o blues menor em Lá (H13) e o blues "
            "jazzístico em Fá (H14). A escala é a mesma família em todas; o que muda é "
            "qual nota é repouso e qual é tensão em cada acorde — e é essa decisão que "
            "define o som."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui o contexto é o blues de doze compassos e a sonoridade é a "
            "intenção blues: terça dupla, blue note e sétima menor. A progressão da etapa "
            "é P1 → P3 → P4/P6; este tópico opera em P5, porque a forma já é o blues "
            "completo."),

        h ("A terça dupla"),
        p (
            "A característica mais reconhecível do blues é a terça que não se decide. Sobre "
            "um acorde de Lá, o Dó (terça menor) é a cor menor, e o Dó sustenido (terça "
            "maior) é a cor maior. O blues usa as duas, muitas vezes na mesma frase, e o "
            "ouvido aceita porque o acorde é dominante e porque a tradição construiu essa "
            "ambiguidade como linguagem, não como erro."),
        p (
            "Na guitarra, isso aparece de forma física: o bend de um semitom na segunda "
            "corda leva o Dó ao Dó sustenido, e a volta é tão expressiva quanto a subida. "
            "O que o blues ensina é que a nota não é um ponto fixo, é um caminho. Quem "
            "toca a terça maior sem passar pela menor perde metade da informação; quem "
            "passa pela menor sem chegar à maior deixa a frase sem resolução."),
        tbl ({ "Grau", "Nota em Lá", "Papel na intenção blues", "Onde aparece" }, {
            { "1", "A", "repouso", "todos os acordes" },
            { "b3", "C", "cor menor", "I7, IV7 (como #9)" },
            { "3", "C#", "cor maior", "I7 e V7 (terça do acorde)" },
            { "4", "D", "passagem", "entre b3 e 5" },
            { "b5", "Eb", "blue note", "passagem obrigatória, nunca repouso" },
            { "5", "E", "repouso", "todos os acordes" },
            { "b7", "G", "repouso do dominante", "I7, IV7, V7" },
        }),
        img ("m13_blues_intencoes",
             "A escala de blues em Lá no braço: 1, b3, 4, b5, 5, b7. A b3 e a 3 convivem "
             "sobre o dominante; a b5 é a blue note, nota de passagem por definição."),

        h ("A blue note"),
        p (
            "A quinta diminuta (o Mi bemol, sobre Lá) é a nota mais maltratada do curso. "
            "Ela não é repouso, não é alvo e não é chegada: é passagem. Entra entre a "
            "quarta e a quinta, ou entre a quinta e a quarta, e sai. Quando o aluno "
            "sustenta a blue note como se fosse uma nota do acorde, a frase inteira "
            "desmonta, porque o ouvido espera que ela resolva — e ela não resolve."),
        p (
            "Há duas resoluções clássicas: a blue note sobe para a quinta (Eb para E) ou "
            "desce para a quarta (Eb para D). As duas são usadas, e a escolha depende da "
            "direção da frase. Subir dá sensação de chegada ao acorde; descer dá sensação "
            "de continuidade. O que não existe é a blue note parada."),
        aud ({ "A4", "C5", "D5", "E5", "D5", "C5", "A4" },
             "A escala de blues em Lá, sem a blue note: a cor menor com a quarta e a "
             "quinta. Ouça como já soa blues mesmo sem o Mi bemol — a blue note é um "
             "acento, não a base."),
        part ("m13_partitura_b", { "A4", "C5", "D5", "Eb5", "E5", "Eb5", "C5", "A4" },
              "Partitura do lick B: a subida até a blue note (Eb), a chegada na quinta "
              "(E) e a volta. Toda partitura tem o seu áudio."),

        h ("Blues maior, blues menor, blues jazzístico"),
        p (
            "As três bases do curso não são o mesmo blues com nomes diferentes. O blues "
            "maior em Lá (H12) tem I7, IV7 e V7: todos dominantes, todos com sétima menor, "
            "e a escala de blues de Lá cobre os três. O blues menor em Lá (H13) troca o I "
            "por Am7 e o IV por Dm7, guardando F7 e E7 nos últimos compassos: a terça "
            "menor deixa de ser tensão e passa a ser a própria base, e a blue note ganha "
            "outro peso."),
        p (
            "O blues jazzístico em Fá (H14) acrescenta dominantes e cromatismo: a passagem "
            "por Bb7 e a volta por C7 pedem que a frase acompanhe a harmonia em vez de "
            "repetir o lick. É a diferença entre tocar blues e tocar sobre blues. Nesse "
            "ponto, a intenção blues já incorporou vocabulário de jazz — e é exatamente o "
            "que a Etapa 13 quer: a mesma intenção, adaptada a contextos diferentes."),
        tbl ({ "Base", "Acordes", "Repouso da melodia", "Tensão principal" }, {
            { "H12 — blues maior em Lá", "A7, D7, E7", "1, 3, b7 de cada acorde", "b5 (blue note)" },
            { "H13 — blues menor em Lá", "Am7, Dm7, F7, E7", "b3, 5, b7", "3 maior sobre o Am7" },
            { "H14 — blues jazzístico em Fá", "F7, Bb7, C7", "3 e b7 de cada dominante", "b5 e 9 (G sobre F7)" },
        }),

        h ("O lick do tópico"),
        p (
            "O lick do tópico B é a intenção blues em oito notas: sobe do Lá ao Mi passando "
            "pelo Dó, toca o Mi bemol (a blue note), chega ao Mi (quinta) e desce pelo "
            "Mi bemol até o Dó e o Lá. É curto e é completo: tem terça menor, blue note, "
            "quinta e resolução. Tocado devagar, ele ensina a nota de passagem; tocado "
            "rápido, ele vira frase."),
        p (
            "O exercício obriga esse lick sobre o blues maior de doze compassos em Lá "
            "(H12), com a escala de blues declarada. Declarar a escala é essencial: sem "
            "isso, o Mi bemol seria classificado como erro pelo app, e o aluno seria "
            "punido por tocar exatamente o que o tópico ensina. O app reconhece as notas "
            "do lick sobre a forma; o aluno aprende que a blue note é aceita porque é "
            "pedida."),
        b ("Lick B: A – C – D – Eb – E – Eb – C – A."),
        b ("Toque sobre o blues maior em Lá (H12); o app aceita a blue note declarada."),
        b ("Meta de tempo: 108 BPM, com a blue note sempre de passagem."),

        h ("Como estudar a intenção blues"),
        p (
            "Comece pela terça. Toque só o Lá e o Dó sobre o blues, e depois só o Lá e o Dó "
            "sustenido. A diferença é a intenção inteira em duas notas. Depois junte as "
            "duas na mesma frase, com o bend ou com a passagem rápida, e escute o ouvido "
            "aceitar a ambiguidade. É o único lugar do curso em que as duas terças "
            "convivem sem pedir desculpas."),
        p (
            "Em seguida, trabalhe a blue note com metrônomo lento: toque-a como colcheia "
            "entre a quarta e a quinta, sempre resolvendo. Depois inverta a direção. Por "
            "último, leve o lick para as três bases do tópico — H12, H13 e H14 — e observe "
            "o que muda: sobre o blues menor, a terça menor é repouso; sobre o jazzístico, "
            "a frase precisa acompanhar Bb7 e C7."),
        c (
            "Rotina sugerida: 5 minutos de terça dupla (menor e maior alternadas), 5 "
            "minutos de blue note resolvendo para cima e para baixo e 5 minutos de lick B "
            "sobre a forma, na grade."),

        h ("A forma de doze compassos"),
        p (
            "O blues de doze compassos é a forma mais estudada da música popular, e a razão "
            "é simples: ela é um ciclo fechado, com três centros e uma virada. Os quatro "
            "primeiros compassos são o centro (I7); os dois seguintes vão ao subdominante "
            "(IV7) e voltam; os dois últimos do primeiro bloco preparam a volta ao centro. "
            "O segundo bloco desce ao subdominante, o dominante aparece no nono compasso e "
            "os três últimos compassos são a virada — o momento em que a forma decide se "
            "recomeça ou conclui."),
        p (
            "Para a melodia, essa estrutura dá um mapa de expectativas. Nos primeiros "
            "compassos, a frase pode ser afirmativa; no subdominante, ela pede movimento; "
            "no dominante, pede tensão; na virada, pede conclusão. Quem improvisa blues "
            "sem perceber essa estrutura toca as notas certas nos lugares errados — e o "
            "resultado soa correto e sem discurso. A intenção blues inclui a forma."),
        p (
            "Há ainda a variação chamada de quick change: no segundo compasso, em vez de "
            "continuar no I7, a harmonia vai ao IV7. É uma das muitas variações que a "
            "forma aceita, e a Etapa 12 já mostrou que o vocabulário de estilo é o que "
            "permite tocar a mesma forma de maneiras diferentes. O blues é, por isso, o "
            "melhor laboratório da Etapa 13: a forma é fixa, e a intenção é livre."),
        b ("Doze compassos: I7 (4), IV7 (2), I7 (2), IV7 (2), V7 e virada (2)."),
        b ("Cada bloco pede um tipo de frase: afirmação, movimento, tensão, conclusão."),
        b ("A virada é o lugar em que a forma decide entre recomeçar e concluir."),

        h ("Articulação: o que separa blues de escala"),
        p (
            "Duas pessoas podem tocar exatamente as mesmas notas de blues, e uma soar "
            "autêntica e a outra soar como exercício. A diferença está na articulação: o "
            "bend que chega antes do tempo, o vibrato que sustenta a nota, o ataque forte "
            "no tempo fraco, o silêncio depois da frase. Nada disso aparece na partitura, e "
            "tudo isso é a intenção blues."),
        p (
            "O bend de semitom é o gesto mais característico. Ele pode ser lento (chegando "
            "à nota depois do tempo) ou rápido (chegando antes). Chegar antes soa "
            "afirmativo; chegar depois soa cantado. A escolha muda a frase inteira, mesmo "
            "que a nota final seja idêntica. O vibrato, por sua vez, é o que transforma uma "
            "nota longa em discurso: sem ele, a nota longa soa parada; com ele, soa "
            "sustentada."),
        p (
            "O silêncio é o recurso mais subestimado. Uma frase de blues clássica ocupa "
            "dois compassos e deixa dois de resposta. O aluno que preenche todo o espaço "
            "com notas não deixa espaço para o acompanhamento responder — e o blues é "
            "diálogo. Tocar menos, com mais intenção, é mais difícil do que tocar muito."),
        b ("Bend que chega antes soa afirmativo; depois, soa cantado."),
        b ("Vibrato transforma nota longa em discurso."),
        b ("Deixe espaço: o blues é pergunta e resposta."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tratar a escala de blues como escala maior com enfeites. "
            "Ela não é: é uma escala de tensão, montada sobre a ambiguidade da terça e "
            "sobre a blue note. Quem toca a escala de blues com frases de pentatônica "
            "maior fica com duas linguagens misturadas e nenhuma convincente."),
        p (
            "O segundo erro é sustentar a blue note. Ela precisa de resolução no tempo "
            "seguinte; se ficar parada, o ouvido escuta desafinação. O mesmo vale para a "
            "terça menor sobre o acorde maior: ela pode durar, mas precisa ser tratada "
            "como tensão expressiva — com bend, vibrato ou resolução — e não como nota "
            "estática."),
        p (
            "O terceiro erro é ignorar a harmonia do blues jazzístico. H14 tem Bb7 e C7, e "
            "a frase que serve para o F7 não serve automaticamente para eles. A intenção "
            "blues não dispensa a leitura da progressão; ela só permite mais liberdade "
            "sobre cada acorde."),
        b ("A escala de blues é escala de tensão, não escala maior enfeitada."),
        b ("Blue note é passagem: entra, soa e resolve."),
        b ("No blues jazzístico, a frase acompanha Bb7 e C7 em vez de repetir o lick."),

        h ("Blues e as outras intenções"),
        p (
            "Vale comparar a intenção blues com as vizinhas, porque as fronteiras são "
            "tênues e o ouvido precisa aprendê-las. Sobre um vamp menor, a intenção menor "
            "natural (tópico A) usa a terça menor e a sexta menor e não admite a terça "
            "maior como repouso; a intenção blues usa a terça menor e a maior na mesma "
            "frase, porque o acorde é dominante e porque a blue note cria um terceiro "
            "caminho. A diferença não é de notas disponíveis, é de permissão."),
        p (
            "Sobre um acorde maior com sétima, a intenção blues funciona como tensão, não "
            "como repouso: a terça menor é #9 e pede resolução. Já a intenção de mistura "
            "de maior e menor (tópico C) transforma essa tensão em assunto principal, "
            "usando as duas terças sobre o dominante. É o mesmo material com funções "
            "diferentes — e é exatamente isso que a Etapa 13 chama de intenção."),
        tbl ({ "Contexto", "Intenção blues", "Intenção vizinha" }, {
            { "Vamp menor (Am7)", "b3 e 3 convivem, blue note de passagem", "menor natural: só b3" },
            { "Dominante (E7#9)", "b3 como #9 pedindo resolução", "mistura: as duas terças como assunto" },
            { "Acorde maior (C7M)", "b3 é tensão forte", "jônio: nenhuma terça menor" },
            { "Blues jazzístico (F7)", "b5 e 9 como tensões pedidas", "alterado: b9 e #9 no lugar" },
        }),

        h ("Fechando o tópico"),
        p (
            "A intenção blues é o primeiro caso da Etapa 13 em que a sonoridade tem nome "
            "próprio e história. Ela mostra que uma intenção pode ser construída sobre "
            "ambiguidades — terça dupla, blue note, sétima menor — e que essas "
            "ambiguidades não são erros quando a base as sustenta. É a lição que vale para "
            "os próximos tópicos: cada sonoridade tem as suas notas de tensão, e a base "
            "precisa aceitá-las."),
        p (
            "Nos próximos tópicos, a mesma lógica aparece em contextos menos óbvios: a "
            "mistura de maior e menor sobre dominantes, as escalas harmônica e melódica, o "
            "frígio espanhol, o cromatismo e as escalas simétricas. Em todos, a pergunta é "
            "a mesma: qual nota define a sonoridade, e a base sustenta essa nota?"),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a blue note "
            "resolvida — é isso que o app cobra e é isso que o ouvido espera."),
    };
}

} // namespace cursomusica::content
