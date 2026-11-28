#include "Course/Content/Topics.h"

// Topic 12E — Frases sobre arpejos (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12E()
{
    return {

        p (
            "Nos dois primeiros tópicos você aprendeu a tocar arpejos. Agora o arpejo deixa "
            "de ser material de estudo e passa a ser o esqueleto da frase. A ideia é simples "
            "e poderosa: em vez de improvisar pensando na escala inteira, você pensa no "
            "arpejo do acorde e pendura o resto da frase nele. As notas do arpejo dão a "
            "estrutura; as outras notas dão a condução entre uma estrutura e a seguinte."),
        p (
            "Esse é o segredo de boa parte do fraseado de jazz, de bossa e de fusion. Quando "
            "você ouve uma linha que \"conta\" a harmonia com clareza, quase sempre há um "
            "arpejo por baixo: a frase chega na terça ou na sétima no tempo forte e as notas "
            "restantes são apenas caminhos entre esses pontos. Compor frase sobre arpejo é, "
            "portanto, compor em torno de alvos."),
        c (
            "Objetivo do tópico: fazer a frase nascer do arpejo, e não da escala. O "
            "exercício 1 toca o lick sobre o vamp de Lá menor (P1); o exercício 2 aplica o "
            "mesmo princípio sobre dois acordes (P3); o exercício 3 improvisa sobre o blues "
            "jazzístico (P5)."),

        h ("O arpejo como alvo"),
        p (
            "Toda frase tem pontos de apoio. No fraseado sobre arpejo, os pontos de apoio são "
            "as notas do arpejo, e o resto é condução. Se você tocar só as notas do arpejo, a "
            "frase fica dura, sem respiração; se tocar só as notas da escala, ela não conta a "
            "harmonia. A mistura certa é: a maior parte do tempo em condução, chegando no "
            "arpejo nos tempos fortes."),
        p (
            "Na prática, isso significa escolher um alvo por compasso — a terça, a quinta ou a "
            "sétima — e construir o caminho até ele. O caminho pode ser uma escala, um "
            "cromatismo, um salto ou uma nota de aproximação. O importante é que o alvo chegue "
            "no tempo. O ouvido reconhece a chegada mesmo quando o caminho é torto; o que ele "
            "não perdoa é a ausência de chegada."),
        b ("Alvos: notas do arpejo nos tempos fortes."),
        b ("Condução: escala, cromatismo, salto — o caminho até o alvo."),
        b ("Um alvo por compasso já basta para a frase contar a harmonia."),

        h ("Aproximações: como chegar ao alvo"),
        p (
            "Existem três formas básicas de chegar a uma nota do arpejo. A primeira é a "
            "aproximação diatônica: chegar por grau conjunto, usando uma nota da escala do "
            "acorde. A segunda é a cromática: chegar um semitom abaixo ou acima, criando "
            "tensão que resolve no alvo. A terceira é o salto: chegar de longe, de uma nota "
            "do próprio arpejo, e deixar o salto como gesto expressivo."),
        p (
            "Cada uma tem um efeito diferente. A diatônica soa natural e é a mais usada em "
            "baladas e bossa. A cromática soa jazzística e precisa de resolução clara — quem "
            "usa cromatismo sem resolver soa fora de tom. O salto soa amplo e é a marca de "
            "guitarristas de fusion, que usam intervalos largos para abrir o som. Escolher a "
            "aproximação é escolher o sotaque da frase."),
        b ("Diatônica: grau conjunto, som natural."),
        b ("Cromática: semitom abaixo, som jazzístico — sempre resolva."),
        b ("Salto: de uma nota do próprio arpejo, som amplo."),
        aud ({ "A4", "C5", "E5", "D5", "C5", "B4", "A4" },
             "Lick E: arpejo de Lá menor até a quinta, descida diatônica pelos graus da escala e "
             "repouso na tônica. O arpejo é o alvo; a escala é o caminho."),
        part ("m12_partitura_e", { "A4", "C5", "E5", "D5", "C5", "B4", "A4" },
              "Partitura do lick E: arpejo e condução. O alvo (E) chega no alto e a frase desce "
              "por graus até a tônica. Toda partitura tem o seu áudio."),

        h ("Arpejo mais escala: a mistura que soa natural"),
        p (
            "A frase ideal alterna arpejo e escala sem que o ouvinte perceba a troca. Um "
            "recurso prático é o \"três mais dois\": três notas do arpejo e duas da escala, "
            "formando grupos que sempre terminam numa nota do acorde. A frase ganha movimento "
            "e mantém a harmonia à vista. É a mesma técnica dos grupos de três que você viu "
            "no tópico das maneiras de arpejar, agora aplicada com notas de condução."),
        p (
            "Outro recurso é começar a frase com a escala e terminar com o arpejo. O ouvido "
            "escuta uma linha solta e, no fim, recebe a informação do acorde. Isso cria a "
            "sensação de que a frase \"conclui\" — mesmo que o último compasso seja longo. "
            "Inverta também: comece no arpejo (informação) e termine na escala (suspensão), "
            "deixando a frase aberta para a próxima."),
        b ("Três do arpejo + dois da escala: grupos que sempre terminam no acorde."),
        b ("Escala primeiro e arpejo no fim: a frase conclui."),
        b ("Arpejo primeiro e escala no fim: a frase fica aberta."),

        h ("Sobre dois acordes e sobre o blues"),
        p (
            "O exercício 2 do tópico leva a ideia para dois acordes (base H5, Am7 – D7). "
            "Aqui aparece o ponto central: o alvo muda quando o acorde muda. Sobre Am7, o "
            "alvo natural é a terça menor (Dó); sobre D7, é a terça maior (Fá sustenido). "
            "Quem mantém o alvo antigo atravessa a mudança sem contar nada. Quem muda o alvo "
            "faz o ouvinte escutar a harmonia inteira."),
        p (
            "O exercício 3 vai ao blues jazzístico (base H14, doze compassos em Fá). O blues é "
            "o melhor laboratório para esse vocabulário, porque tem três acordes dominantes, "
            "passa depressa e se repete. Cada vez que a forma volta, você tem uma chance nova "
            "de escolher outro alvo por acorde. É assim que um vocabulário pequeno rende "
            "muitas frases."),
        b ("Am7 pede a terça menor (Dó); D7 pede a terça maior (Fá sustenido)."),
        b ("No blues, cada volta da forma é uma chance de escolher outro alvo."),
        b ("Mudança de acorde sem mudança de alvo é a frase que não conta a harmonia."),

        h ("O lick do tópico"),
        p (
            "O lick deste tópico é a demonstração exata da ideia: sobe o arpejo de Lá menor "
            "até a quinta, desce por graus conjuntos (Mi, Ré, Dó, Si) e repousa na tônica. "
            "As três primeiras notas são o arpejo — o alvo; as quatro últimas são condução. "
            "É uma frase curta, mas ensina a estrutura que você vai usar em todas as frases "
            "sobre arpejo."),
        p (
            "O exercício 1 obriga o lick sobre o vamp de Am7 (H1, P1). Como o centro é "
            "estático, o trabalho é a clareza do alvo: a quinta (Mi) precisa chegar no tempo "
            "e a descida precisa ser parelha. Depois de conseguir isso, leve a mesma frase "
            "para o exercício 2 e observe como o alvo precisa mudar quando o acorde muda."),
        b ("Lick E: A-C-E (arpejo) e E-D-C-B-A (condução) — alvo e caminho."),
        b ("Exercício 1: vamp de Lá menor (H1). Exercício 2: Am7 – D7 (H5)."),
        b ("Exercício 3: blues jazzístico de 12 compassos em Fá (H14, P5)."),

        h ("Como estudar frase sobre arpejo"),
        p (
            "O estudo tem três passos, e o primeiro não envolve improvisar. Passo 1: toque "
            "apenas os arpejos da progressão, no tempo, sem nenhuma nota extra. Se você não "
            "consegue tocar os alvos no tempo, nenhuma frase vai funcionar. Passo 2: escolha "
            "um alvo por compasso e chegue nele por grau conjunto; o resto pode ser silêncio. "
            "Passo 3: substitua a chegada por grau conjunto por cromatismo, depois por salto, "
            "e compare o efeito."),
        p (
            "Esse método parece lento, mas é o mais rápido para quem quer resultado "
            "audível. A razão é que ele separa duas habilidades que costumam ser aprendidas "
            "juntas e mal: a de tocar as notas certas e a de escolher as notas certas. "
            "Estudando em passos, cada uma recebe a atenção que precisa, e o aluno percebe "
            "onde está o problema quando a frase não funciona."),
        tbl ({ "Passo", "O que tocar", "O que observar", "Sinal de que está pronto" }, {
            { "1", "só os arpejos da progressão", "alvos no tempo", "frase sem nota extra já conta a harmonia" },
            { "2", "alvo + chegada por grau conjunto", "silêncios e pausas", "a frase respira e conclui" },
            { "3", "alvo + cromatismo ou salto", "resolução do cromatismo", "a tensão resolve no alvo" },
        }),
        img ("m12_frases_arpejos",
             "Frase sobre arpejo: o alvo (nota do acorde) no tempo forte e a condução entre um alvo e o "
             "seguinte. Sem alvo, não há frase; sem condução, não há música."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é tocar o arpejo inteiro em todos os compassos. A frase fica com "
            "cara de exercício, e o ouvinte antecipa cada nota. Use o arpejo de forma "
            "fragmentada: uma vez completo, outra vez só a terça e a sétima, outra vez só a "
            "tônica. O contraste é o que mantém o interesse."),
        p (
            "O segundo erro é a aproximação cromática sem resolução. Tocar um semitom abaixo "
            "do alvo e ir para outro lugar qualquer deixa um gosto amargo — o ouvido espera a "
            "resolução e não a recebe. Se você usar cromatismo, resolva na nota do arpejo, "
            "no tempo forte."),
        p (
            "O terceiro erro é a velocidade como substituta da clareza. Frase sobre arpejo "
            "lenta e bem articulada vale mais que a mesma frase em alta velocidade com o alvo "
            "fora do tempo. Estude no metrônomo; o app só reconhece a nota, mas a grade é o "
            "que separa alvo de acidente."),
        p (
            "Há um quarto erro, típico de quem vem do estudo de escala: esquecer que o arpejo "
            "muda de registro. A mesma ideia tocada na região grave soa pesada, e na região "
            "aguda soa brilhante. Se a frase inteira fica sempre na mesma oitava, o ouvinte "
            "cansa antes do fim. Mover o arpejo de região — mantendo o mesmo desenho — é uma "
            "das formas mais simples de manter o interesse sem mudar de nota."),
        b ("Não toque o arpejo inteiro em todo compasso: fragmente."),
        b ("Cromatismo sempre resolve no alvo."),
        b ("Clareza antes de velocidade: o alvo no tempo vale mais que a corrida."),
        b ("Mude o arpejo de região para variar o timbre sem mudar a ideia."),

        h ("Fechando o tópico"),
        p (
            "Frase sobre arpejo é frase com alvo. Você agora sabe escolher o alvo, construir "
            "o caminho e variar as aproximações. O próximo tópico trata da tensão e da "
            "resolução de forma explícita: quais notas são repouso, quais são tensão e como "
            "fazer uma frase que crie expectativa e cumpra a promessa."),
        p (
            "Enquanto isso, guarde a regra que vale para toda a etapa: a frase tem de "
            "evidenciar a qualidade dos acordes. Se você tocar a mesma frase em duas "
            "progressões diferentes e ela soar bem nas duas, provavelmente ela não está "
            "contando nenhuma das duas."),
        c (
            "Meta do módulo: 104 BPM. Toque o lick com a base ligada e escute se o Mi (a "
            "quinta) chega junto com o acorde — é esse alinhamento que o ouvido cobra."),
    };
}

} // namespace cursomusica::content
