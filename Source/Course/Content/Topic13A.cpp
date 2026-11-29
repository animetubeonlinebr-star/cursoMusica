#include "Course/Content/Topics.h"

// Topic 13A — Intenção menor e intenção híbrida (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13A()
{
    return {

        p (
            "A Etapa 12 ensinou a construir frases: arpejo, motivo, tensão e resolução, "
            "vocabulário de estilo. A Etapa 13 muda a pergunta de novo. Não é mais "
            "\"que notas eu toco?\", e sim \"que sonoridade eu escolho para esta "
            "harmonia?\". As duas perguntas usam o mesmo braço, as mesmas escalas e os "
            "mesmos acordes, mas a segunda é uma decisão de gosto, de intenção e de "
            "discurso."),
        p (
            "Intenção, aqui, é a cor que a melodia dá a uma harmonia que não muda. Sobre o "
            "mesmo vamp de Am7, você pode soar modal e escuro, pode soar dórico e "
            "luminoso, pode soar espanhol com um único bemol, ou pode soar dramático com "
            "uma sétima maior. O acorde é o mesmo; o que muda é a nota que você escolhe "
            "expor, sustentar e resolver."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. A progressão da etapa é P1 → P3 → P4/P6: o controle sobre um "
            "centro estático, a conexão entre dois acordes e, por fim, formas que "
            "sustentam a sonoridade estudada. Regra de compatibilidade: uma escala ou "
            "intenção especial só deve ser usada sobre uma base que evidencie a sua "
            "característica."),

        h ("Intenção não é escala"),
        p (
            "A diferença parece pequena e é decisiva. Escala é um conjunto de notas "
            "disponíveis; intenção é a decisão de qual dessas notas vai caracterizar a "
            "frase. Quem pensa só em escala toca as sete notas e espera que a harmonia "
            "apareça; quem pensa em intenção escolhe duas ou três notas e faz delas o "
            "assunto da frase. A escala é o vocabulário; a intenção é a frase."),
        p (
            "Há uma consequência prática imediata. Se a intenção é menor e escura, a "
            "sexta menor (o Fá, sobre Lá) precisa aparecer e ser sustentada; se a "
            "intenção é dórica, é a sexta maior (o Fá sustenido) que precisa aparecer. "
            "As duas frases podem usar as mesmas notas de passagem, mas a nota que fica "
            "no tempo forte, a nota que a frase expõe, é diferente. É essa nota que o "
            "ouvinte guarda."),
        b ("Escala é o que está disponível; intenção é o que você escolhe mostrar."),
        b ("A nota exposta — no tempo forte ou sustentada — é a assinatura da intenção."),
        b ("Duas intenções diferentes podem compartilhar quase todas as notas."),

        h ("Quatro cores sobre o mesmo vamp"),
        p (
            "O vamp de Am7 (base H1) é o laboratório perfeito porque não se move: qualquer "
            "diferença que você ouvir vem da melodia, não da harmonia. Sobre ele, quatro "
            "intenções se destacam, e cada uma é definida por uma ou duas notas que as "
            "outras não têm. É por isso que estudar intenção sobre um centro estático é "
            "mais eficiente do que estudar sobre uma progressão: o ouvido compara sem "
            "distração."),
        tbl ({ "Intenção", "Notas em Lá", "Nota que a define", "Efeito" }, {
            { "menor natural (eólio)", "A B C D E F G", "b6 (F)", "escura, estável, modal" },
            { "dórico", "A B C D E F# G", "6 (F#)", "menor com luz, jazz e fusion" },
            { "frígio", "A Bb C D E F G", "b2 (Bb)", "tensa, espanhola, dramática" },
            { "menor harmônica", "A B C D E F G#", "7M (G#)", "dramática, pede resolução" },
        }),
        img ("m13_intencoes",
             "As quatro intenções sobre o mesmo braço, em Lá. A base (Am7) é a mesma; o que "
             "muda é uma nota em cada caso: o Fá (b6), o Fá sustenido (6), o Si bemol (b2) "
             "ou o Sol sustenido (7M)."),

        h ("A intenção menor"),
        p (
            "A intenção menor natural é a mais direta: a terça menor (Dó) dá o caráter "
            "menor, a sexta menor (Fá) dá o caráter escuro e a sétima menor (Sol) dá o "
            "repouso modal. Sobre um vamp de Am7, essa é a cor padrão do rock, do blues "
            "menor e de boa parte da música modal. Ela não pede resolução: o Sol pode "
            "ficar soando indefinidamente sem criar tensão."),
        p (
            "O erro mais comum nessa intenção é tratá-la como escala de exercício. Tocar "
            "Lá menor de ponta a ponta sobre um vamp conta a escala, não conta uma frase. "
            "A intenção menor aparece de verdade quando o Fá é sustentado sobre o acorde e "
            "resolvido na quinta (Mi) ou na terça (Dó), com tempo para o ouvido registrar "
            "a cor. Uma nota longa vale mais que dez notas rápidas."),
        aud ({ "A4", "C5", "F5", "E5", "C5", "A4" },
             "Intenção menor em Lá: a terça menor (C) e a sexta menor (F) são as notas que "
             "dão a cor. Ouça como o Fá sobre o acorde pede o Mi, e não o Fá sustenido."),
        part ("m13_partitura_a", { "A4", "C5", "D5", "E5", "F5", "E5", "D5", "C5", "A4" },
              "Partitura do lick A: a intenção menor sobre o vamp de Am7, com chegada na "
              "tônica. Toda partitura tem o seu áudio."),

        h ("A intenção híbrida"),
        p (
            "Intenção híbrida é a que muda de cor quando o acorde muda — e é o coração da "
            "progressão espanhola (base H19: Am – Bb – E7). Sobre o Am e o Bb, a melodia "
            "usa o frígio (Lá, Si bemol, Dó, Ré, Mi, Fá, Sol); sobre o E7, usa a menor "
            "harmônica (com o Sol sustenido, terça do dominante). Uma única nota muda de "
            "função: o Sol natural do frígio vira Sol sustenido quando o dominante chega."),
        p (
            "Chamar isso de híbrido não é licença para misturar tudo. É o contrário: cada "
            "acorde recebe exatamente a nota que o define, e a frase inteira fica coerente "
            "porque a mudança de escala coincide com a mudança de acorde. O resultado soa "
            "espanhol, flamenco, trilha de faroeste — e soa assim porque a base evidencia "
            "as notas: o Si bemol do acorde Bb é a segunda menor sobre a tônica, e o Sol "
            "sustenido do E7 é a terça maior do dominante."),
        tbl ({ "Compasso", "Acorde", "Escala da melodia", "Nota que importa" }, {
            { "1–2", "Am", "Lá frígio (A Bb C D E F G)", "Bb: a b2 que anuncia o clima" },
            { "3–4", "Bb", "Lá frígio (mesma escala)", "Bb é a tônica do acorde e está na escala" },
            { "5–6", "E7", "Lá menor harmônica (A B C D E F G#)", "G#: terça maior do dominante" },
        }),
        img ("m13_hibrida",
             "Intenção híbrida sobre a progressão espanhola: o mesmo centro (Lá), duas "
             "escalas, uma por acorde. A troca de escala acontece junto com a troca de "
             "acorde — nunca no meio dele."),

        h ("A regra de compatibilidade"),
        p (
            "Uma sonoridade especial só faz sentido sobre uma base que a evidencie. Lídio "
            "precisa de uma quarta aumentada audível no contexto; a escala alterada e a "
            "dominante diminuta precisam de um dominante que aceite a tensão e ofereça uma "
            "resolução coerente. Sem isso, a intenção não soa: soa errada. É a diferença "
            "entre uma nota de cor e uma nota fora do lugar."),
        p (
            "Na prática, a regra funciona como um teste de três perguntas. Primeira: o "
            "acorde contém ou aceita a nota que define a sonoridade? Segunda: a nota "
            "aparece no acompanhamento, ou pelo menos não é contradita por ele? Terceira: "
            "existe um acorde seguinte onde essa nota resolve? Se as três respostas forem "
            "sim, a intenção está sustentada. Se alguma for não, a sonoridade vira ruído."),
        b ("A base precisa evidenciar a nota que define a sonoridade."),
        b ("Se o acompanhamento contradiz a nota de cor, o ouvido escuta erro, não estilo."),
        b ("Toda tensão especial pede uma resolução coerente — e próxima."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico A é a intenção menor em estado puro: sobe do Lá grave ao Fá, "
            "passa pelo Dó (terça menor), pelo Ré e pelo Mi, e desce resolvendo na tônica. "
            "São nove notas, todas dentro do acorde ou da escala declarada, e nenhuma delas "
            "é enfeite. O exercício obriga esse lick sobre o vamp de Am7 (H1): o centro é "
            "estático, então todo o trabalho é de som, tempo e clareza na chegada."),
        p (
            "Esse é o degrau P1 da etapa, e o degrau P1 tem uma função específica: provar "
            "que você consegue sustentar uma intenção sem a desculpa da harmonia em "
            "movimento. Se a frase não convence sobre um único acorde, ela não vai "
            "convencer sobre uma forma. Depois de dominar o lick, troque uma nota por "
            "intenção — o Fá pelo Fá sustenido (dórico) ou o Ré pelo Si bemol (frígio) — e "
            "escute a cor mudar sem que o acorde mude."),
        b ("Lick A: A – C – D – E – F – E – D – C – A, com chegada na tônica."),
        b ("Toque sobre o vamp de Am7 (H1); o app reconhece nota a nota."),
        b ("Meta de tempo: 108 BPM, começando em 60 e subindo por degraus."),

        h ("Como estudar a intenção"),
        p (
            "Comece cantando. Toque o vamp, cante a nota que define a intenção (o Fá para "
            "menor, o Fá sustenido para dórico, o Si bemol para frígio) e só depois leve a "
            "nota para o instrumento. Quem canta a nota de cor não precisa procurá-la no "
            "braço; quem não canta fica dependendo da posição decorada e trava quando a "
            "posição muda."),
        p (
            "Depois, faça o exercício das quatro cores: uma frase curta (três a cinco "
            "notas) tocada quatro vezes sobre o mesmo vamp, trocando apenas a nota de cor. "
            "A frase não muda, a intenção muda. É o exercício mais econômico da etapa, "
            "porque isola exatamente a variável que você quer treinar — e é o que o app "
            "verifica quando compara as notas tocadas com a escala declarada."),
        c (
            "Rotina sugerida para este tópico: 5 minutos de vamp com a nota de cor "
            "sustentada (uma intenção por vez), 5 minutos de frases de três notas variando "
            "a intenção e 5 minutos de lick A sobre a grade, subindo 4 BPM por dia."),

        h ("A nota de cor no tempo forte"),
        p (
            "Há uma diferença enorme entre tocar a nota de cor e fazê-la ser ouvida. Se o "
            "Fá aparece numa fusa, entre o Mi e o Sol, o ouvido registra uma passagem; se "
            "o Fá aparece no tempo forte e fica dois tempos, o ouvido registra uma "
            "intenção. A mesma nota, o mesmo acorde, dois resultados completamente "
            "diferentes. Escolher onde a nota de cor cai é a decisão mais importante de "
            "quem quer soar intencional em vez de apenas correto."),
        p (
            "O teste prático é simples: grave a sua frase sobre o vamp e ouça só o começo "
            "de cada compasso. Se nos tempos fortes só aparecerem tônica, terça e quinta, "
            "a frase é segura e sem cor. Se aparecer o Fá, o Fá sustenido ou o Si bemol, "
            "a intenção existe. Isso não significa começar todas as frases na nota de cor; "
            "significa que, em algum ponto forte do ciclo, ela precisa aparecer e ser "
            "sustentada."),
        p (
            "Quando a nota de cor é tensa — o Si bemol do frígio, o Sol sustenido da "
            "harmônica — ela pede resolução no compasso seguinte. A resolução pode ser por "
            "grau conjunto (Bb para Lá, G# para Lá) ou por salto para uma nota do acorde. "
            "O que não funciona é deixar a tensão sem destino: o ouvido espera a chegada, "
            "e a ausência dela transforma a nota em erro, mesmo que a escala esteja "
            "correta."),
        b ("Nota de cor em passagem é enfeite; no tempo forte, é intenção."),
        b ("Ouça só os tempos fortes: se não há nota de cor, não há intenção."),
        b ("Tensão sem resolução no compasso seguinte vira erro de audição."),

        h ("Intenção e acompanhamento"),
        p (
            "A intenção é uma conversa com o acompanhamento, não um monólogo. Se a base "
            "está tocando Am7 com a sétima (Sol) exposta, o Fá da melodia forma um "
            "intervalo de nona menor com o Sol — tensão real, que o ouvido percebe. Se a "
            "base está tocando só tônica e quinta, o mesmo Fá soa mais solto. É por isso "
            "que a Etapa 13 insiste na regra de compatibilidade: a mesma nota pode ser "
            "brilhante sobre uma base e desastrosa sobre outra."),
        p (
            "Na prática, isso muda como você estuda. Antes de escolher a escala, ouça o "
            "que o acompanhamento expõe. Base com sétima e nona pede melodia mais "
            "econômica; base com tríade e pedal aceita melodia mais livre. O guitarrista "
            "que acompanha harmonia densa com melodia densa produz sopa; o que acompanha "
            "harmonia densa com melodia esparsa produz música."),
        p (
            "Há também o caminho inverso, e ele é sofisticado: escolher a intenção e "
            "depois montar o acompanhamento que a evidencia. É o que os arranjadores fazem "
            "quando querem um lídio e colocam a quarta aumentada no voicing, ou quando "
            "querem um frígio e pedem o Si bemol ao baixo. No curso, as bases H* já vêm "
            "com essa curadoria: cada uma foi montada para sustentar as intenções do "
            "tópico correspondente."),
        b ("Ouça o que a base expõe antes de escolher a escala."),
        b ("Harmonia densa pede melodia esparsa; pedal e tríade aceitam mais movimento."),
        b ("A intenção pode nascer no acompanhamento: escolha o voicing que a evidencia."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é achar que intenção é licença para tocar qualquer nota. Não "
            "é: a intenção escolhe uma cor, e a cor tem notas. Tocar Fá e Fá sustenido na "
            "mesma frase, sem preparação, não soa \"moderno\" — soa desafinado, porque o "
            "ouvido espera que uma das duas seja resolvida. Mistura de terças funciona no "
            "blues porque o acorde é dominante e aceita as duas; sobre um m7, ela precisa "
            "de intenção explícita e de resolução."),
        p (
            "O segundo erro é trocar de intenção no meio do acorde. A sonoridade é uma "
            "decisão por acorde (ou por trecho de acorde), não por nota. Quem troca de "
            "escala a cada compasso, sem que a harmonia troque, deixa a frase sem centro; "
            "quem sustenta a mesma cor até o acorde mudar constrói discurso. No caso da "
            "intenção híbrida, a troca de escala coincide com a troca de acorde — esse é o "
            "contrato."),
        p (
            "O terceiro erro é confundir intenção com velocidade. As intenções se ouvem "
            "melhor em tempo lento, com notas longas, porque o ouvido precisa de tempo "
            "para comparar a nota de cor com a harmonia. Estude a 60 BPM e sustente cada "
            "nota por dois tempos: se a cor não aparecer, o problema não é o tempo, é a "
            "escolha da nota."),
        b ("Intenção é uma decisão por acorde, não uma troca de escala por nota."),
        b ("Mistura de terças pede acorde que aceite as duas e resolução clara."),
        b ("Estude devagar: a cor aparece quando a nota é sustentada."),

        h ("Fechando o tópico"),
        p (
            "Você agora tem o vocabulário central da Etapa 13: a intenção como escolha de "
            "nota sobre uma harmonia que não muda, e a intenção híbrida como troca de cor "
            "quando o acorde muda. Nos próximos tópicos, esse mesmo raciocínio se aplica "
            "ao blues (terça dupla), à mistura de maior e menor, às escalas harmônica e "
            "melódica, às sonoridades espanholas, ao cromatismo e às escalas simétricas."),
        p (
            "A disciplina é sempre a mesma: uma cor por acorde, a nota que define a cor "
            "exposta e sustentada, e uma resolução coerente quando a cor é de tensão. O "
            "app mede a nota contra a escala declarada; o ouvido decide se a escolha faz "
            "sentido. Quando os dois concordarem, a intenção está pronta para o próximo "
            "degrau."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a frase "
            "pousando numa nota que só exista na intenção que você escolheu — é isso que o "
            "app verifica e é isso que o ouvinte escuta."),
    };
}

} // namespace cursomusica::content
