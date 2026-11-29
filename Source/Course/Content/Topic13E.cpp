#include "Course/Content/Topics.h"

// Topic 13E — Sonoridades espanholas (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13E()
{
    return {

        p (
            "Poucas sonoridades são tão reconhecíveis quanto a espanhola. Duas notas "
            "bastam: a tônica e a segunda menor. Em Lá, o Si bemol. Sobre ele se constrói "
            "um mundo inteiro de frases — flamenco, trilha de faroeste, música de concerto "
            "espanhola, metal neoclássico, bossa com sabor ibérico. A escala tem nome "
            "(frígio), a cadência tem nome (cadência frígia) e o acorde tem nome (E7 "
            "espanhol, ou frígio dominante)."),
        p (
            "Neste tópico, a sonoridade espanhola é estudada sobre uma única base — a "
            "progressão Am – Bb – E7 (H19) — em três exercícios que mudam o ponto de vista: "
            "a frase (controle), o voicing (variação) e a forma ampliada com condução "
            "(integração). É a mesma harmonia, três maneiras de sustentar a mesma cor."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui o contexto é a progressão espanhola e a sonoridade é o frígio "
            "sobre Am e Bb, com a menor harmônica sobre o E7. Regra de compatibilidade: a "
            "base precisa evidenciar o b2 (o Si bemol) — e o acorde Bb é exatamente isso."),

        h ("O frígio"),
        p (
            "O modo frígio é o terceiro modo da escala maior: em Lá, é a escala de Fá maior "
            "começando em Lá. As suas notas são Lá, Si bemol, Dó, Ré, Mi, Fá, Sol. O que o "
            "distingue de todos os outros modos menores é a segunda menor: o Si bemol está "
            "a um semitom da tônica, e esse semitom é a assinatura sonora do frígio."),
        p (
            "Essa segunda menor é tensa, e é por isso que o frígio é o modo mais dramático. "
            "Ele não pede resolução como a sétima maior da harmônica; ele simplesmente fica "
            "ali, criando um atrito estável com a tônica. A música espanhola explora "
            "exatamente essa estabilidade tensa: o Si bemol soa como cor, não como erro, "
            "porque a harmonia o sustenta (o acorde Bb é o bII, o acorde napolitano)."),
        tbl ({ "Grau", "Nota em Lá", "Intervalo", "Papel" }, {
            { "1", "A", "tônica", "centro" },
            { "b2", "Bb", "segunda menor", "assinatura espanhola" },
            { "b3", "C", "terça menor", "cor menor" },
            { "4", "D", "quarta justa", "passagem" },
            { "5", "E", "quinta justa", "dominante da cadência" },
            { "b6", "F", "sexta menor", "cor" },
            { "b7", "G", "sétima menor", "repouso modal" },
        }),
        img ("m13_frigio_espanhol",
             "O frígio em Lá no braço, com o Si bemol (b2) em destaque. A cadência frígia "
             "desce por graus: Sol – Fá – Mi – Lá."),

        h ("A cadência frígia"),
        p (
            "A cadência frígia é a fórmula harmônica da sonoridade espanhola: bVII – bVI – V "
            "– i. Em Lá, isso é Sol – Fá – Mi – Lá, ou, com acordes, G – F – E – Am. A "
            "descida por graus conjuntos no baixo é o que dá o efeito de lamento, e a "
            "chegada no V (E) com a terça maior (Sol sustenido) é o que dá a tensão que "
            "resolve na tônica."),
        p (
            "A progressão do curso (H19: Am – Bb – E7) é uma variação mais compacta da "
            "cadência: em vez de descer Sol – Fá – Mi, ela usa o bII (Bb) como acorde de "
            "cor e vai direto ao dominante. O resultado é mais dramático e mais moderno, e "
            "aparece muito em trilhas sonoras e em música latina. A escala que funciona "
            "sobre Am e Bb é o frígio; sobre o E7, a menor harmônica — porque o dominante "
            "tem o Sol sustenido, que o frígio não tem."),
        p (
            "É essa troca de escala no dominante que torna a sonoridade espanhola "
            "interessante para a Etapa 13. A intenção não é uma escala só, é um par: frígio "
            "sobre o centro, harmônica sobre o dominante. Quem toca frígio sobre o E7 fica "
            "sem a terça maior do dominante e a cadência perde a força; quem toca harmônica "
            "sobre o Am fica com o Sol sustenido contra o Sol do frígio e a cor se desfaz."),
        aud ({ "A4", "Bb4", "A4", "G4", "F4", "E4" },
             "A segunda menor em ação: Lá – Si bemol – Lá, e depois a descida Sol – Fá – Mi. "
             "É o gesto que identifica o som espanhol."),
        part ("m13_partitura_e", { "A4", "Bb4", "A4", "G4", "F4", "E4", "D4", "E4", "F4", "E4" },
              "Partitura do lick E: o frígio espanhol com a b2 e a cadência frígia. Toda "
              "partitura tem o seu áudio."),

        h ("Variação de voicing"),
        p (
            "A sonoridade espanhola não depende só da melodia: depende do voicing. O mesmo "
            "Am pode soar modal, napolitano ou flamenco conforme as notas que você escolhe "
            "expor e conforme o baixo. Colocar o Si bemol no baixo (Bb/Am, ou um Bb7M#11 "
            "sobre Lá) muda o peso do acorde sem trocar a escala: a segunda menor deixa de "
            "ser uma nota da melodia e passa a ser uma nota da harmonia."),
        p (
            "Na guitarra, isso é imediato: toque Am na quinta casa, depois toque a mesma "
            "forma deslocada um semitom (Bb) e depois acrescente o baixo de Lá. As três "
            "coisas usam as mesmas notas do frígio, mas o ouvido percebe três acordes "
            "diferentes. Voicing é a decisão de qual nota fica embaixo e qual fica exposta "
            "— e, na sonoridade espanhola, é o que separa o amador do arranjador."),
        tbl ({ "Voicing", "Notas", "Efeito" }, {
            { "Am (forma aberta)", "A E A C E", "modal, neutro" },
            { "Bb/Am (baixo em Lá)", "A Bb D F", "napolitano, tenso" },
            { "Am(add9)", "A B E C", "suspenso, moderno" },
            { "E7 (dominante)", "E G# B D", "tensão da cadência" },
        }),

        h ("Forma ampliada e condução"),
        p (
            "O terceiro exercício amplia a forma: a progressão de três acordes é tocada em "
            "duas voltas, com o lick na primeira e a improvisação na segunda. O objetivo é "
            "mostrar que a sonoridade espanhola não é um efeito de dois compassos — ela "
            "sustenta um discurso mais longo, desde que a condução das vozes acompanhe a "
            "harmonia."),
        p (
            "Condução, aqui, significa mover a frase junto com os acordes: quando o Am vira "
            "Bb, a nota que estava exposta (por exemplo, o Lá) pode virar o Si bemol por "
            "semitom; quando o Bb vira E7, o Si bemol pode descer para o Sol sustenido ou "
            "subir para o Si. Essa condução por semitom é o que faz a progressão soar "
            "inevitável, e não apenas correta."),
        b ("A sonoridade espanhola é um par de escalas: frígio no centro, harmônica no V7."),
        b ("O voicing decide o peso: o b2 no baixo muda tudo."),
        b ("Conduza as vozes por semitom quando o acorde muda."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico E é a sonoridade espanhola em dez notas: começa no Lá, toca o "
            "Si bemol (a b2), volta ao Lá, desce Sol – Fá – Mi, e resolve por grau conjunto "
            "até o Ré, o Mi e o Fá. Tudo dentro do frígio, e todo o gesto construído sobre a "
            "segunda menor. É o lick mais \"de estilo\" da etapa — e o mais fácil de "
            "reconhecer de ouvido."),
        p (
            "O exercício obriga esse lick sobre a progressão espanhola (H19), com as escalas "
            "declaradas acorde a acorde: frígio sobre Am e Bb, menor harmônica sobre E7. É "
            "também o lick do gate do módulo, tocado na grade a 108 BPM — porque ele "
            "condensa exatamente o que a etapa ensina: uma intenção forte, sustentada por "
            "uma base que a evidencia, e uma resolução coerente no dominante."),
        b ("Lick E: A – Bb – A – G – F – E – D – E – F – E."),
        b ("Toque sobre H19 (Am – Bb – E7); o app confere a escala de cada acorde."),
        b ("Meta de tempo: 108 BPM, na grade, para o gate do módulo."),

        h ("Como estudar a sonoridade espanhola"),
        p (
            "Comece pela segunda menor. Toque Lá e Si bemol alternados sobre o vamp de Am, "
            "sem mais nada, até o intervalo deixar de soar estranho. Depois acrescente a "
            "descida Sol – Fá – Mi e escute a cadência frígia aparecer. Só então leve a "
            "frase para a progressão H19, onde o Bb deixa de ser uma nota da melodia e "
            "passa a ser um acorde."),
        p (
            "O segundo passo é o dominante. Toque o E7 e sustente o Sol sustenido, depois "
            "volte ao Am. A diferença entre o Sol natural do frígio e o Sol sustenido da "
            "harmônica é a diferença entre a cor e a resolução. Quem entende isso toca "
            "espanhol; quem não entende toca frígio sobre tudo e a cadência nunca fecha."),
        c (
            "Rotina sugerida: 5 minutos de segunda menor sobre o vamp, 5 minutos de cadência "
            "frígia com a troca de escala no dominante e 5 minutos de lick E na grade, com "
            "chegada no Lá."),

        h ("O napolitano e o dominante espanhol"),
        p (
            "A progressão H19 tem dois acordes que merecem nome. O Bb é o acorde "
            "napolitano: o bII, um acorde maior um semitom acima da tônica, muito usado na "
            "música clássica e no flamenco para preparar o dominante. O E7 é o dominante "
            "espanhol (ou frígio dominante): um dominante com terça maior e sétima menor, "
            "que aceita b9 e b13 e resolve na tônica menor com força total."),
        p (
            "O efeito combinado é curioso: o napolitano não pertence à tonalidade de Lá "
            "menor, e o dominante pertence. A progressão salta de uma cor estranha para a "
            "cor esperada, e é esse contraste que o ouvido guarda como \"espanhol\". Quem "
            "toca a progressão com escalas \"corretas\" mas sem perceber o contraste toca "
            "as notas e perde o efeito."),
        p (
            "Há uma substituição clássica que vale conhecer: o bII pode substituir o V em "
            "cadências, porque os dois compartilham o trítono. Em Lá, o Bb7 e o E7 têm as "
            "mesmas notas de tensão (o Ré e o Sol sustenido), o que os torna "
            "intercambiáveis em muitas situações. É a mesma lógica da substituição de "
            "trítono que a Etapa 8 apresentou, aplicada a um contexto modal."),
        tbl ({ "Acorde", "Nome", "Função", "Tensão típica" }, {
            { "Bb", "napolitano (bII)", "preparação do dominante", "nenhuma; é cor" },
            { "Bb7", "napolitano com sétima", "substituto do V", "b9 implícita no trítono" },
            { "E7", "dominante espanhol (V7)", "resolução na tônica", "b9 (Fá) e b13 (Dó)" },
            { "Am", "tônica menor", "repouso", "9 (Si) e 6 (Fá sustenido)" },
        }),

        h ("A tradição: flamenco e concerto"),
        p (
            "A sonoridade espanhola não nasceu na guitarra elétrica: ela vem de duas "
            "tradições que se cruzaram. No flamenco, o modo frígio é a base dos palos mais "
            "antigos, com a cadência andaluza (Am – G – F – E) e o rasgueado como "
            "articulação. Na música de concerto espanhola do fim do século XIX e começo do "
            "século XX, o mesmo material aparece orquestrado, com a segunda menor exposta "
            "em metais e cordas."),
        p (
            "Na guitarra moderna, as duas tradições se juntam: o flamenco contribuiu com a "
            "técnica de mão direita e o rasgueado; o concerto contribuiu com a harmonia "
            "ampla e as vozes conduzidas. O metal neoclássico pegou a escala e a "
            "velocidade; a trilha sonora pegou o clima. Em todos os casos, a nota que "
            "identifica o estilo é a mesma: a segunda menor sobre a tônica."),
        p (
            "Para o estudo, isso significa que a sonoridade espanhola tem três camadas: a "
            "escala (frígio), a harmonia (napolitano e dominante) e a articulação "
            "(rasgueado, silêncio, ataque). Quem estuda só a escala toca espanhol de "
            "conservatório; quem estuda as três toca espanhol de verdade."),
        b ("Flamenco: frígio, cadência andaluza e rasgueado."),
        b ("Concerto: frígio orquestrado, vozes conduzidas, harmonia ampla."),
        b ("A segunda menor sobre a tônica é a assinatura comum a todas as vertentes."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar frígio sobre o E7. O Sol natural contra o Sol sustenido "
            "do acorde é atrito sem resolução, e a cadência perde a força. A escala do "
            "dominante é a harmônica, e a troca acontece quando o acorde muda — nunca antes, "
            "nunca depois."),
        p (
            "O segundo erro é transformar a segunda menor em nota de repouso. O Si bemol "
            "sobre o Am é cor, e cor se sustenta por pouco tempo; se ele fica como nota "
            "final da frase, o ouvido espera resolução. O repouso espanhol é a tônica, o "
            "Mi ou o Dó — nunca o b2."),
        p (
            "O terceiro erro é tocar a escala sem a harmonia. O frígio só soa espanhol "
            "porque o acorde Bb está lá para sustentar o Si bemol. Sobre uma base que não "
            "tenha o b2, a mesma escala soa apenas exótica, ou simplesmente errada. É a "
            "regra de compatibilidade em ação: a base precisa evidenciar a sonoridade."),
        b ("Frígio no centro, harmônica no dominante; a troca segue o acorde."),
        b ("b2 é cor, não repouso."),
        b ("Sem o acorde que sustenta o b2, a escala soa exótica e não espanhola."),

        h ("Fechando o tópico"),
        p (
            "A sonoridade espanhola é o exemplo mais completo da Etapa 13: uma escala com "
            "assinatura clara (o b2), uma progressão que a evidencia (Am – Bb – E7), uma "
            "cadência com nome e uma troca de escala no dominante que fecha o discurso. "
            "Estudá-la é estudar, de uma vez, intenção, compatibilidade e resolução."),
        p (
            "No próximo tópico, a intenção deixa de ser uma cor fixa e passa a ser um "
            "movimento: as aproximações cromáticas e o cromatismo, que chegam às notas por "
            "semitom. É o outro lado da moeda: em vez de escolher a escala, você escolhe o "
            "caminho até a nota."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a cadência "
            "fechando no Lá — é isso que o app cobra e é isso que o ouvido espera."),
    };
}

} // namespace cursomusica::content
