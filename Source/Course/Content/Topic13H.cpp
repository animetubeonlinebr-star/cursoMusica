#include "Course/Content/Topics.h"

// Topic 13H — Relação entre intenção, acorde e melodia (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13H()
{
    return {

        p (
            "Os sete tópicos anteriores apresentaram sonoridades: menor, híbrida, blues, "
            "mistura de maior e menor, harmônica e melódica, espanhola, cromática e "
            "diminuta. Este tópico faz a pergunta que organiza todas elas: quem decide o "
            "que? A resposta curta é que o acorde decide o que é repouso, a intenção decide "
            "o que é cor, e a melodia decide quando cada uma aparece. Quando os três estão "
            "de acordo, a frase soa inevitável."),
        p (
            "A resposta longa é o método. Toda escolha de sonoridade passa por três "
            "perguntas, na ordem: qual nota define essa sonoridade? O acorde em vigor "
            "sustenta essa nota? Existe um lugar próximo onde ela resolve? Se as três "
            "respostas são sim, a sonoridade é possível. Se alguma é não, a sonoridade é "
            "risco — e risco, em música, precisa de intenção explícita."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Este tópico fecha a etapa com a síntese: intenção, acorde e melodia "
            "na mesma frase. Ele caminha de P1 (vamp) a P3 (dois acordes) e a P7 (standard "
            "com modulação), provando que a escolha de sonoridade funciona em qualquer "
            "nível de dificuldade harmônica."),

        h ("As três perguntas"),
        p (
            "A primeira pergunta é de identificação. Toda sonoridade tem uma nota que a "
            "define: o b2 do frígio, o G# da harmônica, o b5 do blues, a terça dupla do "
            "dominante alterado. Se você não sabe qual é essa nota, não sabe qual "
            "sonoridade está escolhendo — está apenas tocando uma escala. Saber a nota é o "
            "que permite sustentá-la, resolvê-la e, se necessário, abandoná-la."),
        p (
            "A segunda pergunta é de compatibilidade. O acorde em vigor contém ou aceita a "
            "nota? \"Aceita\" significa que a nota aparece na formação do acorde, na "
            "extensão declarada ou na escala que o acompanhamento sugere. Sobre um C7M, o "
            "Mi bemol não é aceito como repouso; sobre um C7#9, o Ré sustenido é aceito "
            "como tensão. A mesma nota muda de status quando o acorde muda."),
        p (
            "A terceira pergunta é de resolução. Toda nota de cor precisa de um destino "
            "próximo: grau conjunto, nota do acorde seguinte ou silêncio. Sem destino, a "
            "cor vira atrito, e o ouvido classifica como erro. É por isso que a etapa "
            "insiste tanto em resolução: ela é o que transforma tensão em expressão."),
        tbl ({ "Acorde", "Intenções possíveis", "Nota que não cabe", "Por quê" }, {
            { "Am7", "menor natural, dórico, frígio", "C# sem preparação", "terça maior sem tensão declarada" },
            { "D7", "mixolídio, alterado, diminuta", "C# como repouso", "sétima maior sobre dominante" },
            { "Cmaj7", "jônio, lídio", "Bb como repouso", "sétima menor sobre acorde maior" },
            { "E7 (para Am)", "frígio dominante, harmônica, diminuta", "G como repouso", "sétima menor não é repouso no V7" },
        }),
        img ("m13_intencao_acorde_melodia",
             "A relação entre os três: o acorde define o que é repouso, a intenção escolhe a "
             "cor, a melodia decide a hora. A última coluna mostra a nota que não cabe sem "
             "preparação."),

        h ("O mesmo motivo, três intenções"),
        p (
            "O lick do tópico H é uma demonstração direta. O motivo é sempre o mesmo — Lá, a "
            "terça, a quinta, a terça e o Lá —, mas a terça muda: na primeira metade é o Dó "
            "(terça menor), na segunda é o Dó sustenido (terça maior). Nada mais muda: "
            "mesmo ritmo, mesmo desenho de arpejo, mesma direção. O ouvido escuta duas "
            "frases diferentes porque uma nota mudou."),
        p (
            "É a lição central da etapa em dez notas. A intenção não está na quantidade de "
            "notas, nem na escala inteira: está na nota que você escolhe expor. Quem "
            "entende isso para de procurar \"a escala certa\" e começa a procurar \"a nota "
            "que diz o que eu quero dizer\". A escala continua sendo necessária — mas ela é "
            "o meio, não o fim."),
        aud ({ "A4", "C5", "E5", "C5", "A4" },
             "O motivo com a terça menor: Lá – Dó – Ré – Mi – Dó – Lá. A cor é menor e "
             "estável."),
        part ("m13_partitura_h", { "A4", "C5", "E5", "C5", "A4", "A4", "C#5", "E5", "C#5", "A4" },
              "Partitura do lick H: o mesmo motivo com as duas terças. Toda partitura tem o "
              "seu áudio."),

        h ("Sobre o vamp e sobre dois acordes"),
        p (
            "Sobre o vamp de Am7 (H1), a síntese é simples: escolha a intenção, sustente a "
            "nota que a define, resolva na tônica ou na quinta. O exercício obriga o lick H "
            "com a escala declarada (menor natural com a terça maior cromática), e o app "
            "confere nota a nota. É a prova de que duas terças podem conviver quando a "
            "intenção é explícita e a resolução é clara."),
        p (
            "Sobre dois acordes (H5: Am7 – D7), a síntese ganha um grau de dificuldade: a "
            "intenção do Am7 não serve ao D7. Sobre o D7, a terça maior (Fá sustenido) é "
            "nota do acorde, e o Dó natural passa a ser a sétima menor — que é repouso do "
            "dominante, não tensão. É o mesmo Dó do vamp, agora com outra função. Quem "
            "acompanha a mudança de função toca harmonia; quem não acompanha toca notas."),
        tbl ({ "Compasso", "Acorde", "Repouso", "Tensão pedida" }, {
            { "1–2", "Am7", "A, C, E, G", "B (9), F (b6)" },
            { "3–4", "D7", "D, F#, A, C", "E (9), G# (11)" },
        }),

        h ("Sobre o standard com modulação"),
        p (
            "No standard que modula (H16), a síntese é o teste final. São seis acordes em "
            "dois centros tonais: Dm7 – G7 – C7M (Dó maior) e Em7 – A7 – Dmaj7 (Ré maior). "
            "A intenção precisa mudar quando o centro muda, e a melodia precisa deixar isso "
            "audível. Uma frase que funciona sobre o primeiro centro e continua igual sobre "
            "o segundo soa desafinada — não porque as notas estejam erradas, mas porque a "
            "função delas mudou."),
        p (
            "É a mesma regra do tópico A, aplicada a uma forma inteira: a intenção é uma "
            "decisão por acorde, e a coerência vem de a decisão acompanhar a harmonia. O "
            "exercício de integração pede exatamente isso: improvisar sobre H16 escolhendo "
            "a sonoridade de cada acorde e resolvendo as tensões no acorde seguinte."),
        b ("No vamp, uma intenção; em dois acordes, uma intenção por acorde."),
        b ("No standard que modula, a intenção muda quando o centro muda."),
        b ("A mesma nota muda de função quando o acorde muda."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico H é o resumo da etapa: dez notas, duas metades, duas terças. "
            "A primeira metade é menor e estável; a segunda é maior e luminosa. O gesto é "
            "idêntico — o que muda é a nota que define a cor. Tocá-lo devagar, com o mesmo "
            "tempo e a mesma articulação nas duas metades, é o melhor exercício de intenção "
            "do módulo."),
        p (
            "O exercício obriga esse lick sobre o vamp de Am7 (H1), e o gate do módulo não "
            "usa este lick: usa o lick E (espanhol), que é o mais completo em termos de "
            "troca de escala. A escolha é deliberada — o gate cobra a sonoridade que exige "
            "troca de escala dentro do exercício, e é ela que prova o domínio da etapa."),
        b ("Lick H: A – C – E – C – A (menor) e A – C# – E – C# – A (maior)."),
        b ("Toque sobre o vamp de Am7 (H1); o app aceita as duas terças declaradas."),
        b ("Meta de tempo: 108 BPM, com as duas metades idênticas em articulação."),

        h ("Como estudar a síntese"),
        p (
            "Escolha um acorde, escolha uma intenção, escolha uma nota de cor. Toque a nota "
            "e resolva. Repita com outra intenção, sobre o mesmo acorde. Depois mude o "
            "acorde e refaça o exercício. O objetivo não é tocar mais notas, é tomar "
            "decisões conscientes em tempo real — e isso só se aprende com repetição lenta "
            "e com escuta atenta."),
        p (
            "O segundo exercício é a autoavaliação. Grave oito compassos sobre uma base e "
            "classifique cada frase: qual era a intenção? Qual era a nota de cor? Ela "
            "resolveu? Se você não consegue responder, a frase não tinha intenção — tinha "
            "notas. O app faz essa classificação automaticamente (repouso, tensão pedida, "
            "passagem cromática, erro), e comparar a sua percepção com a dele é o melhor "
            "treino de ouvido da etapa."),
        c (
            "Rotina sugerida: 5 minutos de uma nota de cor por intenção, 5 minutos de "
            "motivo com duas terças e 5 minutos de improvisação sobre H16 com escolha "
            "consciente de sonoridade por acorde."),

        h ("Escolher a sonoridade de uma música"),
        p (
            "Quando a sonoridade deixa de ser exercício e passa a ser arranjo, a decisão "
            "muda de escala: não é mais \"que escala uso agora?\", e sim \"que cor esta "
            "música pede?\". Três critérios ajudam. O primeiro é o texto ou o clima: uma "
            "letra melancólica pede menor natural ou harmônica; uma cena de tensão pede "
            "diminuta ou alterada; um refrão aberto pede maior com nona."),
        p (
            "O segundo critério é o registro e a instrumentação. A sonoridade espanhola "
            "funciona bem em registro médio, com cordas dedilhadas; a diminuta funciona "
            "melhor em frases rápidas e em registro agudo, onde as tensões ficam nítidas. "
            "Escolher a cor também é escolher onde ela soa melhor."),
        p (
            "O terceiro critério é a economia do arranjo. Se o acompanhamento já é denso, a "
            "melodia deve escolher uma sonoridade simples (menor natural, jônio) e deixar a "
            "cor para o acompanhamento. Se o acompanhamento é uma tríade seca, a melodia "
            "pode assumir a cor sozinha. Intenção, no fim, é também saber dividir o "
            "trabalho com a harmonia."),
        tbl ({ "Clima", "Sonoridade sugerida", "Cuidado" }, {
            { "melancolia", "menor natural, harmônica", "não exagerar na tensão" },
            { "tensão, suspense", "diminuta, alterada, tons inteiros", "precisa de resolução próxima" },
            { "abertura, luz", "jônio, lídio, maior com nona", "evitar b7 como repouso" },
            { "exotismo, drama", "frígio, frígio dominante", "base precisa do b2" },
            { "nostalgia brasileira", "menor com 6 e 7 maiores", "resolver a 6 no 5" },
        }),

        h ("Erros comuns"),
        p (
            "O primeiro erro é escolher a sonoridade antes de olhar o acorde. O acorde "
            "decide o que é repouso; a sonoridade só pode escolher a cor. Quem faz o "
            "contrário — escolhe a escala e depois procura onde usá-la — toca bonito por "
            "acaso e erra na maior parte do tempo."),
        p (
            "O segundo erro é não resolver. Toda nota de cor precisa de destino. A frase "
            "que termina numa tensão não resolvida não é ousada: é incompleta. O ouvido "
            "espera a chegada, e a ausência dela transforma intenção em erro."),
        p (
            "O terceiro erro é confundir variedade com intenção. Trocar de sonoridade a "
            "cada compasso não é riqueza: é falta de decisão. A coerência da etapa vem de "
            "poucas intenções bem sustentadas, e não de muitas intenções justapostas. "
            "Escolha duas por música e defenda as duas."),
        b ("Primeiro o acorde, depois a intenção, depois a nota."),
        b ("Toda nota de cor tem destino."),
        b ("Duas intenções bem sustentadas valem mais que seis justapostas."),

        h ("Fechando a etapa"),
        p (
            "A Etapa 13 começou com uma pergunta simples — que sonoridade eu escolho para "
            "esta harmonia? — e termina com um método: identificar a nota que define a "
            "sonoridade, verificar se o acorde a sustenta, garantir que ela resolve. As "
            "oito sonoridades estudadas (menor, híbrida, blues, mistura, harmônica e "
            "melódica, espanhola, cromática, diminuta) são aplicações do mesmo método, e "
            "nenhuma delas substitui a decisão."),
        p (
            "O gate do módulo cobra essa síntese na prática: o lick espanhol sobre a "
            "progressão Am – Bb – E7, a 108 BPM, na grade, com ≥90% de acerto e "
            "on_grid_ratio ≥ 0,82. É o lick que exige troca de escala dentro do exercício — "
            "e é por isso que ele prova a etapa: não basta tocar as notas, é preciso tocar "
            "a nota certa sobre o acorde certo, no tempo certo."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com uma frase que "
            "você consiga explicar: qual intenção, qual nota de cor, qual resolução. Se "
            "você consegue explicar, o app confirma; se não consegue, a frase ainda não "
            "está pronta."),
    };
}

} // namespace cursomusica::content
