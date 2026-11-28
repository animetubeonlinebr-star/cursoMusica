#include "Course/Content/Topics.h"

// Topic 12G — O exercício das dez frases (Módulo 12, Etapa 12).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 12) e as apostilas curadas
// (improvisação pop, fraseado melódico, estudos de guitarra).
namespace cursomusica::content
{

std::vector<ContentItem> topic12G()
{
    return {

        p (
            "Existe um exercício antigo, usado por professores de improvisação de várias "
            "escolas, que resolve a maior parte dos problemas de vocabulário: compor dez "
            "frases diferentes sobre a mesma progressão. Dez, não uma. A primeira frase sai "
            "fácil; a terceira obriga a variar; a sétima obriga a inventar; a décima obriga a "
            "ter personalidade. É esse esforço que transforma exercício em vocabulário."),
        p (
            "O exercício tem uma regra simples e dura: nenhuma frase pode ser a anterior com "
            "uma nota trocada. Cada frase precisa de um recurso diferente — outro motivo, "
            "outro ritmo, outro registro, outra densidade, outro tipo de tensão. As dez "
            "frases juntas cobrem o vocabulário da etapa inteira, e é por isso que este "
            "tópico fecha o bloco de construção de frases antes de irem para o blues."),
        c (
            "Objetivo do tópico: sistematizar a prática de composição de frases. O exercício "
            "1 toca a frase-modelo sobre o vamp (P1); o exercício 2 leva o método a dois "
            "acordes (P3); o exercício 3 é a improvisação sobre o turnaround (P4), onde as "
            "dez frases podem aparecer de verdade."),

        h ("Por que dez e não três"),
        p (
            "Três frases cabem na memória de curto prazo: você compõe, toca e esquece. Dez "
            "frases obrigam a registrar, comparar e escolher. O número força o aluno a sair do "
            "primeiro gesto que a mão encontrou e a procurar alternativas — e é aí que o "
            "vocabulário cresce. Quem faz três frases aprende três frases; quem faz dez "
            "aprende o método de fazer frases."),
        p (
            "Há também um efeito sobre a escuta. Ao comparar dez frases sobre a mesma "
            "harmonia, o aluno percebe quais funcionam e por quê. Algumas vão soar genéricas, "
            "outras vão soar como música; a diferença está quase sempre na escolha do "
            "motivo, na tensão bem resolvida e no silêncio. O exercício ensina o ouvido a "
            "distinguir o que a mão produz."),
        b ("Três frases cabem na memória; dez obrigam a registrar e comparar."),
        b ("Cada frase precisa de um recurso diferente das anteriores."),
        b ("Comparar as dez ensina o ouvido a distinguir o que funciona."),

        h ("Os dez recursos"),
        p (
            "A forma mais prática de chegar a dez frases é dar a cada uma um recurso "
            "diferente. Assim você não depende de inspiração: segue a lista. Os recursos "
            "abaixo cobrem o vocabulário de todos os tópicos do módulo, e a ordem não é "
            "obrigatória — escolha a que fizer sentido para a harmonia do exercício."),
        tbl ({ "Frase", "Recurso", "Como soa" }, {
            { "1", "motivo repetido três vezes", "insistente, memorável" },
            { "2", "motivo com variação na terceira repetição", "previsível e surpreendente" },
            { "3", "arpejo do acorde no tempo forte", "clara, harmônica" },
            { "4", "pentatônica com chegada na tônica", "segura, cantável" },
            { "5", "tensão no meio, resolução no fim", "expressiva" },
            { "6", "frase curta com muito silêncio", "confiante, madura" },
            { "7", "nota longa e descida lenta", "dramática" },
            { "8", "cromatismo preparando o alvo", "jazzística" },
            { "9", "salto de registro (grave para agudo)", "ampla, aberta" },
            { "10", "frase que termina em tensão", "aberta, deixa expectativa" },
        }),
        img ("m12_dez_frases",
             "As dez frases sobre a mesma progressão: cada uma usa um recurso diferente — motivo, arpejo, "
             "tensão, silêncio, registro. O método vale mais que as frases."),

        h ("A frase-modelo"),
        p (
            "O lick deste tópico é a frase-modelo: começa na sétima menor (Sol), sobe pela "
            "pentatônica até a tônica aguda, desce e conclui na tônica. Ela é feita para ser "
            "imitada e transformada. Sobre essa mesma frase você constrói as outras nove: "
            "muda o ritmo, inverte a direção, troca a chegada, encurta o motivo, aumenta o "
            "silêncio."),
        p (
            "Repare que a frase-modelo começa numa nota que não é a tônica. Esse detalhe é "
            "proposital: começar na sétima menor (ou na terça, ou na quinta) tira a frase do "
            "lugar-comum. A maioria dos alunos começa todas as frases na tônica, e é isso que "
            "faz dez frases diferentes soarem iguais. Variar a nota de partida é o primeiro "
            "truque para multiplicar o vocabulário sem inventar notas novas."),
        b ("Frase-modelo: Sol-Lá-Dó-Ré-Mi-Ré-Dó-Lá (começa na sétima menor)."),
        b ("Transforme a modelo: ritmo, direção, chegada, duração, silêncio."),
        b ("Começar fora da tônica já faz a frase soar diferente."),
        aud ({ "G4", "A4", "C5", "D5", "E5", "D5", "C5", "A4" },
             "Lick G: a frase-modelo do exercício das dez frases. Começa na sétima menor, sobe pela "
             "pentatônica e repousa na tônica."),
        part ("m12_partitura_g", { "G4", "A4", "C5", "D5", "E5", "D5", "C5", "A4" },
              "Partitura do lick G: frase-modelo para as dez variações. Toda partitura tem o seu "
              "áudio."),

        h ("Como praticar em dez minutos"),
        p (
            "O exercício funciona melhor com tempo curto e foco total. Cinco minutos para "
            "compor as dez frases, sem tocar rápido, apenas encontrando as ideias. Cinco "
            "minutos para tocar cada uma com a base ligada, uma vez cada, e anotar quais "
            "funcionaram. Não tente tocar as dez em sequência na primeira sessão: o objetivo "
            "do dia é compor, não apresentar."),
        p (
            "Na sessão seguinte, repita as dez e escolha três para aperfeiçoar. Aperfeiçoar "
            "significa ajustar a chegada, limpar o tempo e decidir onde está o silêncio. Ao "
            "cabo de uma semana você tem um vocabulário de dez frases que pode levar para "
            "qualquer harmonia — bastando trocar as notas-alvo quando o acorde muda."),
        b ("Cinco minutos compondo, cinco tocando com a base e anotando o que funcionou."),
        b ("Na sessão seguinte, aperfeiçoe três: chegada, tempo e silêncio."),
        b ("Ao fim da semana, dez frases viram vocabulário transportável."),

        h ("Levando as dez frases para outro acorde"),
        p (
            "Uma frase que funciona sobre Lá menor não funciona automaticamente sobre Dó "
            "maior: as notas-alvo mudam. O procedimento é simples: mantenha o desenho "
            "(motivo, ritmo, direção) e troque as notas que identificam o acorde — a terça "
            "principalmente. O desenho é o vocabulário; as notas-alvo são a harmonia. Separar "
            "as duas coisas é o que permite improvisar sobre harmonia nova sem recomeçar do "
            "zero."),
        p (
            "O exercício 2 do tópico faz exatamente isso em pequena escala: a mesma ideia "
            "sobre Am7 e sobre D7 (base H5). O aluno que consegue manter o desenho e mudar o "
            "alvo demonstrou o que a etapa chama de aplicação e conexão (P3). O exercício 3 já "
            "é integração e autonomia (P4): o turnaround completo, onde a frase atravessa "
            "quatro acordes e volta ao começo."),
        b ("Mantenha o desenho, troque as notas-alvo: terça primeiro."),
        b ("Desenho = vocabulário; alvo = harmonia."),
        b ("Exercício 2: mesma ideia em Am7 e D7 (H5). Exercício 3: turnaround (H10, P4)."),

        h ("Como avaliar uma frase"),
        p (
            "Antes de aceitar uma frase como boa, faça quatro perguntas. Primeira: ela tem um "
            "começo reconhecível? Segunda: ela tem um ponto alto, isto é, um momento em que o "
            "ouvinte presta mais atenção? Terceira: ela conclui, ou pelo menos deixa claro que "
            "não queria concluir? Quarta: ela conta o acorde que estava tocando? Se as quatro "
            "respostas forem sim, a frase é boa, mesmo que tenha três notas."),
        p (
            "Esse critério é o mesmo que o app usa, traduzido para o ouvido: o critério de "
            "evolução da etapa pede que a frase evidencie a qualidade dos acordes, crie tensão "
            "e resolução e demonstre vocabulário coerente com o acompanhamento. A diferença é "
            "que o app mede notas e o ouvido mede intenção. Os dois precisam concordar."),
        b ("A frase tem começo? Tem ponto alto? Conclui? Conta o acorde?"),
        b ("Frase boa pode ter três notas; frase ruim pode ter trinta."),
        b ("O app mede notas; o ouvido mede intenção. Os dois precisam concordar."),

        h ("Uma sessão completa, do começo ao fim"),
        p (
            "Aqui está a sessão de estudo deste tópico, na ordem em que ela funciona. Primeiro, "
            "cinco minutos de aquecimento com o arpejo e a pentatônica do centro, sem base, "
            "para a mão acordar. Segundo, cinco minutos compondo as dez frases, ainda sem "
            "base, anotando as ideias. Terceiro, cinco minutos tocando cada frase com a base "
            "ligada, uma vez cada, marcando quais funcionaram. Quarto, cinco minutos "
            "aperfeiçoando as três melhores: chegada no tempo, silêncio no lugar."),
        p (
            "Vinte minutos, uma vez por dia, durante duas semanas — é o suficiente para que o "
            "vocabulário mude de patamar. O erro típico é estudar uma hora num dia e nada nos "
            "outros seis: o vocabulário se constrói pela repetição curta e diária, não pela "
            "sessão heroica. A constância também é o que o app mede sem perceber, porque a "
            "métrica de acerto sobe com o tempo."),
        b ("Aquecimento, composição, teste com a base, aperfeiçoamento: 20 minutos por dia."),
        b ("Repetição curta e diária vale mais que sessão longa semanal."),
        b ("Duas semanas mudam o patamar do vocabulário."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é compor dez frases que são a mesma frase com notas trocadas. "
            "Isso não é vocabulário: é variação cosmética. O teste é simples — toque as dez "
            "para alguém e pergunte quais ele lembra. Se só uma for lembrada, as outras nove "
            "são a mesma."),
        p (
            "O segundo erro é esquecer a base. Sem harmonia, todas as frases parecem "
            "funcionar; com a base, metade cai. O app oferece a base justamente para isso: "
            "tocar com a harmonia declarada é o único teste honesto de uma frase sobre "
            "acorde."),
        p (
            "O terceiro erro é não anotar. A frase que você não registrou desaparece em dois "
            "dias. Anote a tablatura ou grave no celular. Um caderno de frases é o "
            "instrumento de estudo mais subestimado do curso — e o mais barato."),
        b ("Dez frases que são a mesma frase não são vocabulário."),
        b ("Teste sempre com a base: sem harmonia, tudo parece funcionar."),
        b ("Anote ou grave: frase não registrada desaparece."),

        h ("Fechando o tópico"),
        p (
            "O exercício das dez frases é o método que transforma os recursos dos tópicos "
            "anteriores em vocabulário próprio. Depois dele, os tópicos seguintes ganham "
            "sentido imediato: as frases blues mostram como a tensão funciona no estilo, e o "
            "trabalho de agudo para grave e de tocar e cantar mostra como usar o registro e o "
            "ouvido para variar o que você já compôs."),
        p (
            "Se você só puder levar uma coisa desta etapa, leve esta: compor dez frases sobre "
            "a mesma harmonia é o caminho mais curto entre saber escalas e improvisar de "
            "verdade."),
        c (
            "Meta do módulo: 104 BPM. Toque as dez frases com a base ligada e anote, para cada "
            "uma, qual nota é a chegada — o app verifica a nota, você verifica a intenção."),
    };
}

} // namespace cursomusica::content
