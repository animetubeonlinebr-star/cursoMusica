#include "Course/Content/Topics.h"

// Topic 13F — Aproximações cromáticas e cromatismo (Módulo 13, Etapa 13).
// Fonte de verdade do texto: docs/MUSIC.md (Etapa 13) e as apostilas curadas
// (fraseado melódico, improvisação pop, estudos de guitarra, guitarra fusion).
namespace cursomusica::content
{

std::vector<ContentItem> topic13F()
{
    return {

        p (
            "Toda nota de uma frase tem duas histórias: a que ela conta quando soa e a que "
            "ela conta ao chegar. O cromatismo trata da segunda. Em vez de escolher a nota "
            "pela escala, você escolhe o caminho até ela — e o caminho muda o sentido da "
            "nota. Um Dó que chega por grau conjunto é uma nota da escala; o mesmo Dó que "
            "chega por semitom é uma chegada."),
        p (
            "Neste tópico, o cromatismo é tratado como intenção, não como enfeite. A "
            "pergunta é sempre a mesma: para onde a nota cromática vai? Se ela resolve na "
            "nota do acorde, é aproximação; se fica parada, é erro. É essa disciplina que "
            "separa o fraseado jazzístico do fraseado aleatório."),
        c (
            "Objetivo da Etapa 13: escolher diferentes sonoridades para um mesmo contexto "
            "harmônico. Aqui a sonoridade é a aproximação cromática, aplicada sobre o vamp "
            "(H1), sobre o II–V–I maior (H8) e sobre o standard com dominantes secundárias "
            "(H16). Regra de compatibilidade: a nota cromática precisa ter destino — e o "
            "destino é uma nota que o acorde sustenta."),

        h ("Quatro maneiras de chegar"),
        p (
            "A aproximação diatônica é a mais simples: chegar à nota por grau conjunto "
            "dentro da escala. A cromática chega por semitom, de baixo ou de cima. A "
            "aproximação por dominante chega pelo V7 do alvo — é a mais forte de todas, "
            "porque traz a tensão do dominante para dentro da frase. E o enclosure cerca a "
            "nota por cima e por baixo antes de tocar, criando uma pequena tensão dupla que "
            "se resolve no alvo."),
        p (
            "Cada uma tem um custo e um efeito. A diatônica soa natural e passa "
            "despercebida; a cromática soa jazzística e chama atenção; a de dominante soa "
            "funcional e prepara a harmonia; o enclosure soa moderno e exige precisão "
            "rítmica. Escolher entre elas é escolher o grau de exposição que a frase vai "
            "ter naquele ponto."),
        tbl ({ "Tipo", "Como chega ao alvo", "Efeito", "Risco" }, {
            { "diatônica", "grau conjunto da escala", "natural, discreta", "nenhum" },
            { "cromática", "semitom abaixo ou acima", "jazzística, expressiva", "se não resolve, soa desafinada" },
            { "dominante", "pelo V7 do alvo", "funcional, forte", "exige tempo para o V7 soar" },
            { "enclosure", "cerca o alvo por cima e por baixo", "moderna, precisa", "exige precisão rítmica" },
        }),
        img ("m13_cromatismo",
             "As quatro aproximações sobre Am7. A nota cromática é sempre passagem: ela "
             "existe para fazer a nota do acorde soar como chegada."),

        h ("Cromatismo controlado"),
        p (
            "O erro clássico do aluno que descobre o cromatismo é usar cromatismo em tudo. "
            "Uma frase com todas as notas cromáticas não tem centro, porque nenhuma nota "
            "soa como repouso. O cromatismo funciona por contraste: ele precisa de notas "
            "estáveis em volta para que a aproximação seja percebida como movimento."),
        p (
            "A regra prática é uma nota cromática por frase curta, duas no máximo. Ela entra "
            "no tempo fraco (ou na segunda metade do tempo) e resolve no tempo forte "
            "seguinte. Quando você toca uma nota cromática no tempo forte, o ouvido a trata "
            "como nota estrutural e espera que ela pertença ao acorde — e aí a aproximação "
            "vira erro, mesmo que resolva depois."),
        p (
            "Há ainda o cromatismo harmônico, que é outra coisa: a harmonia se move por "
            "semitom (o #Iº7 entre o I e o ii, o bIII, o bVI). A Etapa 9 já mostrou como "
            "esses acordes funcionam como passagem. Na melodia, o mesmo raciocínio se "
            "aplica: o cromatismo melódico imita o cromatismo harmônico, e a frase ganha "
            "coerência quando os dois coincidem."),
        aud ({ "A4", "G#4", "A4", "C5", "B4", "C5" },
             "Duas aproximações por semitom: Sol sustenido chegando ao Lá e Si chegando ao "
             "Dó. Ouça como a nota cromática empurra a frase para a nota do acorde."),
        part ("m13_partitura_f", { "A4", "G#4", "A4", "C5", "B4", "C5", "E5", "F5", "E5", "C5", "A4" },
              "Partitura do lick F: aproximações cromáticas resolvendo nas notas do "
              "acorde. Toda partitura tem o seu áudio."),

        h ("Sobre o vamp e sobre o II–V–I"),
        p (
            "Sobre o vamp de Am7 (H1), o cromatismo tem espaço para aparecer devagar: o "
            "Sol sustenido chega ao Lá, o Si chega ao Dó, o Ré sustenido chega ao Mi. Cada "
            "aproximação é um semitom abaixo do alvo, e cada uma resolve no tempo seguinte. "
            "A escala declarada do exercício inclui o Sol sustenido — é a intenção "
            "cromática assumida, não um acidente."),
        p (
            "Sobre o II–V–I maior (H8: Dm7 – G7 – C7M), o cromatismo passa a ter função "
            "harmônica: a aproximação ao Fá do Dm7 pode vir do Mi, a aproximação ao Si do "
            "G7 pode vir do Dó, e a chegada no Dó do C7M pode vir do Si. É o mesmo gesto do "
            "vamp, aplicado a três alvos diferentes em quatro compassos — e é aí que a "
            "frase começa a soar como jazz."),
        p (
            "O detalhe importante é a ordem: primeiro a nota do acorde, depois a "
            "aproximação. Quem constrói a frase a partir do alvo sabe onde está; quem "
            "constrói a partir da aproximação se perde. As duas frases podem ter as mesmas "
            "notas, mas só uma tem direção."),
        b ("Uma aproximação por frase curta; duas no máximo."),
        b ("Cromatismo no tempo fraco, resolução no tempo forte."),
        b ("Construa a frase a partir do alvo, não da aproximação."),

        h ("Sobre o standard com dominantes secundárias"),
        p (
            "No standard com dominantes secundárias (H16), cada acorde de dominante pede a "
            "sua aproximação. Sobre o A7 que resolve em Ré, a aproximação natural é o Dó "
            "sustenido chegando ao Ré; sobre o G7 que resolve em Dó, é o Si chegando ao "
            "Dó. O cromatismo, nesse contexto, não é ornamento: é a maneira mais econômica "
            "de mostrar que você ouviu a harmonia."),
        p (
            "É aqui que a Etapa 13 encontra a Etapa 8. Os dominantes secundários são "
            "acordes que não pertencem à tonalidade; as suas terças são notas cromáticas em "
            "relação ao tom. Aproximar-se do alvo pelo semitom que o dominante oferece é, "
            "ao mesmo tempo, uma decisão melódica e uma leitura harmônica. Quem faz isso "
            "bem parece que está tocando a harmonia; quem não faz, parece que está tocando "
            "a escala."),
        b ("Cada dominante secundário traz a sua aproximação: a terça dele é o semitom do alvo."),
        b ("No standard, o cromatismo é leitura harmônica, não ornamento."),
        b ("Aproximar-se do alvo pelo dominante é a aproximação mais forte que existe."),

        h ("O lick do tópico"),
        p (
            "O lick do tópico F usa três aproximações em sequência: Sol sustenido chegando "
            "ao Lá, Si chegando ao Dó, e Fá chegando ao Mi. Depois desce por grau conjunto "
            "até o Lá. São onze notas, e nenhuma delas é gratuita: cada semitom tem um "
            "alvo, e cada alvo é uma nota do acorde. É o lick mais \"explicativo\" da etapa "
            "— ele mostra o mecanismo em vez de escondê-lo."),
        p (
            "O exercício obriga esse lick sobre o vamp de Am7 (H1), com a escala de intenção "
            "declarada (menor natural com a sétima maior cromática). O app confere nota a "
            "nota e aceita o Sol sustenido porque ele está declarado; o aluno aprende que o "
            "cromatismo, quando assumido, é parte da escala — e quando não é assumido, é "
            "erro."),
        b ("Lick F: A – G# – A – C – B – C – E – F – E – C – A."),
        b ("Toque sobre o vamp de Am7 (H1); o app aceita as aproximações declaradas."),
        b ("Meta de tempo: 108 BPM, com cada aproximação resolvendo no tempo forte."),

        h ("Como estudar cromatismo"),
        p (
            "Comece com uma nota só. Toque o Lá, depois o Sol sustenido e o Lá de novo, no "
            "metrônomo lento, até a aproximação soar inevitável. Depois faça o mesmo com o "
            "Dó (Si → Dó) e com o Mi (Fá → Mi). Três alvos, três aproximações, um gesto. Só "
            "depois junte tudo numa frase."),
        p (
            "Em seguida, estude o enclosure: toque o Si bemol, o Sol sustenido e o Lá — o "
            "alvo cercado por cima e por baixo. Ele é mais difícil ritmicamente, porque "
            "exige que as três notas caibam no tempo, mas o efeito é imediato. Por último, "
            "leve as aproximações para o II–V–I e observe como elas mudam de alvo a cada "
            "acorde."),
        c (
            "Rotina sugerida: 5 minutos de aproximações isoladas (semitom abaixo de cada "
            "nota do acorde), 5 minutos de enclosure sobre uma nota e 5 minutos de lick F na "
            "grade."),

        h ("Bordaduras, passagens e retardos"),
        p (
            "A teoria clássica já nomeava esses movimentos: nota de passagem, bordadura, "
            "retardo e antecipação. O cromatismo moderno usa os mesmos mecanismos com "
            "nomes diferentes. A nota de passagem preenche o intervalo entre duas notas da "
            "escala; a bordadura sai da nota e volta a ela; o retardo adia a chegada; a "
            "antecipação chega antes do acorde mudar."),
        p (
            "Conhecer os nomes não é erudição: é ferramenta de escolha. Se a frase precisa "
            "de movimento, use passagem; se precisa de ênfase, use bordadura; se precisa de "
            "suspense, use retardo; se precisa de impulso, use antecipação. Cada uma tem "
            "um lugar natural no compasso, e tocar a figura no lugar errado produz a "
            "sensação de que a frase \"corre atrás do tempo\"."),
        tbl ({ "Figura", "Movimento", "Lugar natural", "Efeito" }, {
            { "passagem", "entre duas notas da escala", "tempo fraco", "liga e movimenta" },
            { "bordadura", "sai e volta à mesma nota", "início de tempo", "enfatiza" },
            { "retardo", "atrasa a chegada da nota", "tempo forte", "suspende" },
            { "antecipação", "chega antes da troca de acorde", "fim do compasso", "impulsiona" },
        }),

        h ("Cromatismo por estilo"),
        p (
            "Cada estilo usa o cromatismo de um jeito. No bebop, ele é estrutural: as "
            "aproximações preenchem os arpejos e fazem a frase parecer contínua. No blues, "
            "ele é expressivo: a blue note e a terça maior chegam por bend, e o semitom é "
            "gesto, não passagem. No rock, ele é dramático: a aproximação aparece em frases "
            "longas, com bends amplos. No choro e na bossa, ele é decorativo e preciso, "
            "sempre resolvido dentro do compasso."),
        p (
            "Para o aluno, isso significa que o mesmo mecanismo tem pesos diferentes. A "
            "frase que soa elegante no choro pode soar tímida no rock; a frase que soa "
            "expressiva no blues pode soar exagerada na bossa. O critério não é a quantidade "
            "de cromatismo, é a coerência com o estilo — e essa é uma decisão de intenção, "
            "não de escala."),
        b ("Bebop: cromatismo estrutural, dentro do arpejo."),
        b ("Blues: cromatismo expressivo, por bend e por gesto."),
        b ("Rock: cromatismo dramático, em frases longas."),
        b ("Choro e bossa: cromatismo decorativo, resolvido no compasso."),

        h ("Erros comuns"),
        p (
            "O primeiro erro é cromatismo sem resolução. A nota cromática precisa chegar a "
            "algum lugar; se ela fica no fim da frase, o ouvido escuta desafinação. A "
            "solução é simples: nunca termine uma frase numa nota de aproximação — termine "
            "na nota que ela estava aproximando."),
        p (
            "O segundo erro é cromatismo em excesso. Uma frase em que todas as notas são "
            "aproximações não tem centro, e o ouvinte perde a referência. O cromatismo é "
            "sal: pouco realça, muito estraga. A contagem prática é uma ou duas notas por "
            "frase, com pelo menos duas notas estáveis em volta."),
        p (
            "O terceiro erro é confundir cromatismo com falta de escala. Tocar notas fora "
            "da escala sem saber para onde vão não é cromatismo: é erro. A diferença entre "
            "os dois é exatamente a resolução — e é isso que o app verifica quando "
            "classifica a nota como passagem cromática ou como erro (REQ-012)."),
        b ("Nunca termine uma frase numa nota de aproximação."),
        b ("Uma ou duas notas cromáticas por frase, com notas estáveis em volta."),
        b ("Cromatismo sem resolução é erro, não estilo."),

        h ("Fechando o tópico"),
        p (
            "O cromatismo mostra que a intenção também pode estar no caminho, e não apenas "
            "na nota. As mesmas notas, chegando por graus diferentes, contam histórias "
            "diferentes — e o ouvido percebe a diferença mesmo sem saber teoria. É a lição "
            "mais transferível da etapa: em qualquer sonoridade, a chegada importa tanto "
            "quanto a nota."),
        p (
            "No próximo tópico, a intenção fica simétrica: as escalas diminuta e de tons "
            "inteiros dividem a oitava em partes iguais, e a frase deixa de ter centro "
            "tonal. É o último grau de tensão da etapa antes da síntese final."),
        c (
            "Meta do módulo: 108 BPM. Neste tópico, termine cada estudo com a nota "
            "cromática resolvida na nota do acorde — é isso que o app cobra e é isso que o "
            "ouvido espera."),
    };
}

} // namespace cursomusica::content
