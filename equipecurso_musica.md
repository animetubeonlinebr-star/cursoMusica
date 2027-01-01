# EQUIPE DE DESENVOLVIMENTO E FLUXO DE TRABALHO

## Projeto: Software de Masterização Automática Multiplataforma (JUCE / VST3)

**Documento:** estrutura organizacional, responsabilidades, governança e
fluxo de desenvolvimento\
**Produto:** software de masterização automática de áudio, com
processamento compartilhado e distribuição multiplataforma\
**Plataformas-alvo:** Windows, Linux e macOS\
**Formato principal:** plugin JUCE/VST3, com arquitetura preparada para
os formatos de distribuição definidos pelo projeto

------------------------------------------------------------------------

# 1. Objetivo do documento

Este documento define a equipe responsável pelo desenvolvimento do
software musical e estabelece como as atividades devem avançar desde a
identificação das necessidades até a entrega de uma versão validada.

O fluxo não considera apenas o caminho ideal. Ele define também os
retornos obrigatórios quando:

-   uma necessidade do músico não foi compreendida;
-   os requisitos estão incompletos ou são contraditórios;
-   a arquitetura não suporta a funcionalidade;
-   o processamento de áudio apresenta defeitos;
-   a masterização não produz resultado musicalmente adequado;
-   a interface não representa corretamente o funcionamento do motor;
-   os testes encontram regressões ou problemas de compatibilidade;
-   a instalação ou distribuição falha;
-   o escopo muda durante o desenvolvimento.

**Princípio central:** uma etapa só é considerada concluída quando suas
entregas foram verificadas e aceitas pelos responsáveis seguintes.
Encontrar um problema não significa avançar com uma ressalva informal:
significa registrar o problema, identificar sua origem e retornar à
etapa responsável por corrigi-lo.

# 2. Visão do produto

O produto é um sistema de masterização automática que analisa o áudio,
toma decisões de processamento e aplica uma cadeia de masterização
controlável pelo usuário.

A arquitetura do produto deve manter separadas três responsabilidades
principais:

1.  **Análise musical compartilhada:** interpreta características do
    material de áudio e produz informações que orientam as decisões de
    masterização.
2.  **Motor DSP:** executa o processamento de áudio, incluindo
    equalização, compressão, saturação, processamento estéreo e limiter.
3.  **Perfis de entrega:** aplicam objetivos de masterização associados
    aos destinos de distribuição selecionados.

O usuário poderá selecionar uma plataforma de destino e deixar que o
sistema determine os parâmetros de masterização. Também deverá poder
travar parâmetros ou estágios manualmente, impedindo que a automação
altere as escolhas que deseja preservar.

O modo padrão recomendado pelo produto é **master universal**. Versões
específicas por plataforma e formato podem ser oferecidas como opções
adicionais, conforme os requisitos aprovados.

## 2.1 Destinos de distribuição contemplados

-   Spotify
-   YouTube
-   Tidal
-   Apple Music
-   Amazon Music
-   Deezer
-   Qobuz
-   SoundCloud
-   Sua Música
-   Palco MP3

Os objetivos e limites de cada destino devem ser tratados como dados
versionados e rastreáveis. Não se deve presumir que uma plataforma
mantenha indefinidamente os mesmos requisitos técnicos.

## 2.2 Capacidades e comportamentos que precisam ser preservados

-   Análise do áudio antes da aplicação da masterização.
-   Decisão automática dos parâmetros, com justificativa rastreável.
-   Possibilidade de controle manual por estágio.
-   Estados explícitos AUTO e MANUAL para os estágios aplicáveis.
-   Teto de true peak contínuo configurável no intervalo de −6 a 0 dBTP,
    conforme a implementação já estabelecida no projeto.
-   Relatório por estágio, contendo decisão, motivo e resultado.
-   Separação entre a análise, a decisão de parâmetros e a execução DSP.
-   Funcionamento consistente entre os formatos de aplicação suportados.
-   Instaladores para Windows, Linux e macOS, com seleção do diretório
    de instalação e verificação de integridade por SHA-256.

Esses pontos constituem a linha de base conhecida do produto. Alterações
devem passar pelo processo de controle de escopo descrito neste
documento.

# 3. Estrutura da equipe de desenvolvimento

A equipe é organizada por responsabilidades. Uma pessoa pode exercer
mais de uma função em uma equipe pequena, mas as responsabilidades e
aprovações continuam distintas. Quem implementa uma funcionalidade não
deve ser o único responsável por declarar que ela está validada.

## 3.1 Músico / Produtor Musical --- Cliente e Usuário Final

É a referência de uso musical do produto. Avalia se o resultado sonoro
atende à finalidade pretendida e se os controles fazem sentido para o
fluxo de trabalho de produção.

**Responsabilidades:** - Identificar necessidades reais de
masterização. - Descrever gêneros, estilos, fontes e situações de uso
relevantes. - Fornecer faixas de referência e materiais de teste
autorizados. - Avaliar equilíbrio tonal, dinâmica, loudness percebido,
impacto, estéreo, distorção e transparência. - Comparar resultados
automáticos e resultados de referência. - Avaliar se a masterização
preserva a intenção artística. - Verificar se os controles AUTO/MANUAL
são compreensíveis. - Validar se o relatório explica decisões de maneira
útil. - Aprovar ou reprovar o resultado musical de cada entrega.

**Poder de decisão:** pode reprovar uma entrega por inadequação musical,
mesmo quando os testes automatizados passam. A reprovação deve conter
exemplos, arquivos de referência ou descrição reproduzível sempre que
possível.

## 3.2 Product Manager (PM) --- Gestão Estratégica do Produto

Responsável pelo propósito, posicionamento e evolução do produto.

**Responsabilidades:** - Conduzir a descoberta de necessidades de
músicos e produtores. - Definir a visão e os objetivos de longo prazo. -
Identificar públicos, cenários de uso e diferenciais do produto. -
Priorizar capacidades do produto e organizar o roadmap. - Definir
indicadores de sucesso, como estabilidade, qualidade percebida, tempo de
processamento, adoção dos recursos e taxa de aprovação musical. -
Avaliar oportunidades e riscos de mercado. - Decidir prioridades
estratégicas diante de restrições de recursos. - Gerenciar expectativas
dos stakeholders. - Avaliar solicitações de mudança de escopo junto ao
PO e ao PM de Projeto.

**Não é responsabilidade do PM:** definir sozinho algoritmos DSP,
critérios técnicos de áudio ou detalhes de implementação.

## 3.3 Product Owner (PO) --- Requisitos e Especificação Funcional

Transforma a visão do produto em requisitos claros, testáveis e
priorizados.

**Responsabilidades:** - Manter e priorizar o backlog. - Escrever
histórias de usuário e requisitos funcionais. - Definir critérios de
aceite verificáveis. - Especificar os fluxos de seleção de destino,
análise, masterização, ajustes manuais, comparação e exportação. -
Definir o comportamento de cada estágio em AUTO e MANUAL. - Especificar
como parâmetros travados devem ser preservados. - Definir estados,
mensagens, erros e condições de recuperação. - Especificar o conteúdo
dos relatórios. - Esclarecer requisitos com arquitetura, DSP, áudio,
UX/UI e QA. - Validar funcionalmente as entregas em relação aos
critérios aprovados.

**Exemplo de história de usuário:**

> Como produtor musical, quero selecionar um destino de distribuição e
> executar uma masterização automática, para obter uma versão adequada
> ao destino sem precisar configurar manualmente todos os processadores.

**Critérios de aceite devem esclarecer, no mínimo:** - quais formatos de
áudio são aceitos; - como a análise é iniciada e concluída; - quais
dados são apresentados; - quais estágios podem ser travados; - como o
sistema reage a arquivos inválidos; - como o resultado é comparado e
exportado; - quais informações aparecem no relatório.

## 3.4 Project Manager (Gerente de Projetos) --- Planejamento e Governança

Responsável por organizar a execução, acompanhar entregas e controlar
dependências.

**Responsabilidades:** - Estruturar fases, atividades e marcos. -
Distribuir atividades entre especialidades. - Acompanhar dependências
técnicas e riscos. - Manter registro de decisões, impedimentos e
mudanças. - Organizar reuniões de revisão e aprovação. - Monitorar
prazo, esforço e recursos. - Controlar o fluxo de retorno entre
etapas. - Impedir que tarefas reprovadas sejam consideradas
concluídas. - Comunicar impactos de mudanças de escopo. - Manter a
rastreabilidade entre requisito, implementação, teste e release.

## 3.5 Arquiteto de Software --- Arquitetura e Governança Técnica

Define a estrutura do sistema e garante que os módulos possam evoluir
sem comprometer a consistência do produto.

**Responsabilidades:** - Definir a arquitetura geral e os limites entre
módulos. - Preservar a separação entre análise musical, decisão de
parâmetros, motor DSP, interface e perfis de entrega. - Definir
contratos de dados e interfaces entre módulos. - Planejar a reutilização
do núcleo de processamento nos formatos de aplicação suportados. -
Definir gerenciamento de estado e parâmetros. - Definir estratégias de
compatibilidade e versionamento. - Estabelecer padrões de código,
revisão e documentação. - Avaliar impactos arquiteturais de novas
funcionalidades. - Definir tratamento de erros, recuperação e telemetria
local apropriada. - Revisar decisões técnicas de alto impacto.

**Entregáveis:** diagramas, contratos entre módulos, decisões
arquiteturais (ADRs), padrões técnicos e plano de evolução.

## 3.6 Engenheiro de Áudio Digital --- Análise e Representação do Áudio

Responsável pelos fundamentos de medição, análise e representação do
sinal de áudio.

**Responsabilidades:** - Definir e validar métricas de análise do
sinal. - Tratar sample rate, bit depth, canais, duração e formatos. -
Avaliar clipping, true peak, loudness, RMS, pico, dinâmica e correlação
estéreo. - Definir janelas, filtros e estratégias de medição
adequadas. - Avaliar comportamento com silêncio, transientes, sinais
muito baixos e materiais extremos. - Garantir consistência entre análise
offline e processamento. - Investigar diferenças entre valores medidos e
resultados percebidos. - Criar conjuntos de sinais sintéticos e faixas
de teste. - Documentar limites, tolerâncias e condições de validade das
medições.

## 3.7 Especialista em Masterização / Engenheiro de Masterização (SME)

Responsável pela qualidade técnica e musical das decisões de
masterização.

**Responsabilidades:** - Definir objetivos de masterização e critérios
de qualidade. - Avaliar referências por gênero e contexto de produção. -
Definir critérios de equilíbrio tonal, dinâmica, loudness e imagem
estéreo. - Avaliar os resultados do sistema em diferentes materiais
musicais. - Definir quando o sistema deve evitar processamento
excessivo. - Identificar artefatos, pumping, aspereza, perda de
transientes, distorção e largura estéreo inadequada. - Validar os perfis
de entrega e suas fontes. - Participar da criação de faixas de
referência e testes auditivos. - Recomendar limites seguros e
comportamentos de fallback. - Aprovar tecnicamente os resultados de
masterização.

O especialista deve diferenciar conformidade de medição de qualidade
musical: atingir um valor numérico não garante uma boa masterização.

## 3.8 Engenheiro DSP --- Processamento Digital de Sinais

Responsável pelos algoritmos que modificam o áudio.

**Responsabilidades:** - Implementar e manter os processadores de EQ,
compressão, saturação, estéreo e limiter. - Garantir estabilidade
numérica e ausência de comportamento inesperado. - Avaliar latência,
consumo de CPU e alocação de memória no caminho de áudio. - Implementar
suavização de parâmetros e transições sem artefatos. - Evitar operações
bloqueantes no callback de áudio. - Tratar mudanças de sample rate,
tamanho de bloco e configuração de canais. - Desenvolver testes de
resposta, estabilidade e comportamento em extremos. - Validar interações
entre processadores. - Investigar ruídos, clicks, clipping, pumping e
instabilidade. - Documentar parâmetros, unidades, faixas e limitações.

## 3.9 Engenheiro de Análise e Decisão Automática

Responsável por transformar os dados da análise musical em decisões de
processamento.

**Responsabilidades:** - Definir a lógica de decisão automática. -
Relacionar características analisadas aos parâmetros dos
processadores. - Definir prioridades e dependências entre decisões. -
Considerar o destino selecionado e o modo master universal. - Respeitar
parâmetros e estágios travados em MANUAL. - Evitar mudanças inesperadas
em parâmetros definidos pelo usuário. - Explicar a origem e a
justificativa de cada decisão. - Implementar limites, validações e
estratégias de fallback. - Criar testes para entradas ambíguas,
incompletas ou extremas. - Avaliar consistência entre análises
semelhantes.

## 3.10 Especialista em Perfis de Entrega e Conformidade

Responsável pelos dados e regras que relacionam a masterização aos
destinos de distribuição.

**Responsabilidades:** - Pesquisar documentação oficial e fontes
confiáveis de cada plataforma. - Registrar fonte, data de consulta,
versão e justificativa dos valores adotados. - Definir os parâmetros
aplicáveis a cada destino. - Diferenciar recomendações, limites técnicos
e requisitos obrigatórios. - Manter perfis versionados. - Identificar
alterações nas especificações dos destinos. - Criar testes de
conformidade para os perfis. - Garantir que o relatório identifique o
perfil utilizado. - Evitar apresentar recomendações como garantias de
aprovação por plataformas externas.

## 3.11 UX/UI Designer --- Experiência e Interface

Responsável por tornar o fluxo de masterização compreensível e
controlável.

**Responsabilidades:** - Mapear a jornada do usuário. - Projetar seleção
de destino e modo de masterização. - Projetar visualização da análise. -
Apresentar estados AUTO e MANUAL de forma inequívoca. - Tornar visíveis
os parâmetros travados. - Projetar controles, medidores e comparação
A/B. - Projetar relatório por estágio com decisão, motivo e resultado. -
Exibir erros e alertas com orientações úteis. - Garantir consistência
visual entre plugin e demais aplicações suportadas. - Validar
usabilidade com músicos e produtores.

## 3.12 Desenvolvedor de Software / Integração JUCE

Responsável pela implementação da aplicação e integração dos módulos.

**Responsabilidades:** - Implementar a aplicação utilizando a
arquitetura e tecnologias aprovadas. - Integrar o núcleo de áudio ao
ambiente JUCE. - Implementar parâmetros, estado, automação e
persistência. - Integrar interface, análise, motor DSP e perfis. -
Garantir comportamento correto no ciclo de vida do plugin. - Implementar
carregamento, processamento e exportação conforme o escopo. - Tratar
erros e incompatibilidades. - Criar testes unitários e de integração. -
Manter compatibilidade com os formatos de plugin definidos. - Documentar
decisões e limitações de implementação.

## 3.13 Engenheiro de Integração de Hosts e Compatibilidade

Responsável por verificar o comportamento do plugin em diferentes hosts
e configurações.

**Responsabilidades:** - Testar carregamento, remoção, salvamento e
restauração do estado. - Testar automação de parâmetros. - Verificar
comportamento em diferentes sample rates e tamanhos de bloco. -
Verificar mono, estéreo e configurações de canais suportadas. - Testar
processamento offline e em tempo real, quando aplicável. - Investigar
diferenças entre hosts. - Manter matriz de compatibilidade. - Reproduzir
e documentar falhas específicas de host.

## 3.14 QA Engineer --- Garantia de Qualidade

Responsável por verificar se o produto atende aos requisitos e não
apresenta falhas impeditivas.

**Responsabilidades:** - Elaborar plano de testes baseado nos
requisitos. - Criar testes funcionais, unitários, integração e regressão
em conjunto com as especialidades. - Testar formatos, canais, sample
rates e tamanhos de bloco. - Verificar estados AUTO/MANUAL e parâmetros
travados. - Validar relatórios e rastreabilidade das decisões. - Testar
arquivos inválidos, corrompidos, vazios ou extremos. - Verificar
estabilidade, desempenho e recuperação de erros. - Testar
compatibilidade de hosts e sistemas operacionais. - Registrar defeitos
com passos de reprodução e evidências. - Executar testes de regressão
após correções. - Conduzir testes de uso ponta a ponta.

**Regra:** QA não corrige silenciosamente um requisito ambíguo. Quando o
critério de aceite não permite determinar o comportamento correto,
retorna ao PO.

## 3.15 Validador de Qualidade Musical --- Escuta Crítica

Atua como uma função de validação independente, podendo ser exercida
pelo músico/cliente e pelo especialista em masterização.

**Responsabilidades:** - Realizar escuta crítica em condições
controladas. - Comparar original e master com compensação de loudness
quando necessário. - Avaliar artefatos e alterações indesejadas. -
Verificar diferentes gêneros e densidades de arranjo. - Registrar
avaliações e exemplos de falhas. - Reprovar resultados que atendam às
métricas, mas não à qualidade musical esperada.

## 3.16 DevOps / Build e Distribuição

Responsável por automatizar compilação, testes, empacotamento e
distribuição.

**Responsabilidades:** - Configurar builds reproduzíveis. - Automatizar
testes e verificações em CI. - Gerenciar dependências e versões. - Gerar
artefatos para Windows, Linux e macOS. - Gerar instaladores com seleção
de diretório quando aplicável. - Calcular e validar hashes SHA-256. -
Verificar instalação, atualização e desinstalação. - Organizar
versionamento e releases. - Manter instruções de build e distribuição. -
Impedir publicação de artefatos que não passaram pelos gates de
qualidade.

## 3.17 Data Engineer / Governança de Dados de Análise

Responsável pela estrutura, integridade e rastreabilidade dos dados
usados pelo produto.

**Responsabilidades:** - Definir estruturas de dados de análise,
decisões e relatórios. - Garantir consistência entre versões de análise
e processamento. - Organizar metadados de perfis e referências. -
Implementar validações de integridade. - Definir versionamento e
migração de estruturas. - Preservar a proveniência de dados e
parâmetros. - Garantir que resultados antigos possam ser interpretados
com a versão correspondente do motor e dos perfis.

------------------------------------------------------------------------

# 4. Artefatos obrigatórios do projeto

Cada fase deve produzir evidências verificáveis. Os artefatos devem ser
versionados junto ao projeto ou em sistema de gestão aprovado.

  -----------------------------------------------------------------------
  Artefato                Responsável principal   Finalidade
  ----------------------- ----------------------- -----------------------
  Visão do produto        PM                      Registrar propósito e
                                                  objetivos

  Roadmap                 PM                      Organizar evolução e
                                                  prioridades

  Backlog e histórias     PO                      Definir o que será
                                                  construído

  Critérios de aceite     PO + QA                 Definir como validar

  Documento de            Arquiteto               Registrar estrutura e
  arquitetura                                     limites

  ADRs                    Arquiteto               Registrar decisões
                                                  técnicas relevantes

  Especificação DSP       Eng. DSP                Definir comportamento
                                                  dos processadores

  Especificação de        Eng. Áudio              Definir métricas e
  análise                                         medições

  Regras de decisão       Eng. de Decisão         Explicar como
  automática                                      parâmetros são
                                                  escolhidos

  Catálogo de perfis      Especialista de Entrega Registrar destinos,
                                                  fontes e versões

  Protótipos              UX/UI                   Validar fluxos e
                                                  interface

  Plano e casos de teste  QA                      Planejar verificação

  Relatórios de teste     QA e especialidades     Registrar evidências

  Relatório musical       SME / Músico            Registrar qualidade
                                                  auditiva

  Release notes           DevOps + PO             Registrar conteúdo da
                                                  versão

  Pacotes e hashes        DevOps                  Garantir integridade da
                                                  distribuição
  -----------------------------------------------------------------------

# 5. Fluxo completo de trabalho

O fluxo é dividido em etapas com entradas, atividades, entregas,
responsáveis e critérios de saída.

`<em>`{=html}Uma etapa não pode ser marcada como concluída apenas porque
sua atividade foi executada. É necessário que a entrega seja aprovada
pelo responsável seguinte.`</em>`{=html}

## ETAPA 0 --- Registro da necessidade

**Responsável:** Músico / Cliente\
**Apoio:** PM

**Atividades:** 1. Registrar o problema ou necessidade musical. 2.
Descrever o contexto de uso. 3. Informar o resultado esperado. 4.
Fornecer exemplos de áudio, quando disponíveis. 5. Indicar limitações e
prioridades.

**Entrega:** solicitação registrada, com contexto e resultado esperado.

**Decisão:** - Necessidade compreensível: segue para o PM. - Necessidade
incompleta: retorna ao músico para esclarecimento. - Solicitação fora do
propósito do produto: PM avalia se deve ser rejeitada ou tratada como
mudança de visão.

## ETAPA 1 --- Descoberta e avaliação estratégica

**Responsável:** PM\
**Participantes:** Músico, SME, PO, Project Manager

**Atividades:** 1. Avaliar a necessidade e seu valor para o produto. 2.
Verificar se já existe funcionalidade equivalente. 3. Avaliar impacto
sobre usuários e objetivos do produto. 4. Identificar riscos e
dependências. 5. Priorizar ou rejeitar a iniciativa. 6. Definir
resultado esperado e indicadores de sucesso.

**Entrega:** proposta de iniciativa aprovada, rejeitada ou devolvida
para esclarecimento.

**Decisão:** - A iniciativa não atende à visão: encerra-se com
justificativa ou é submetida à revisão estratégica. - A necessidade não
está clara: retorna à Etapa 0. - A iniciativa é válida: segue para o PO.

## ETAPA 2 --- Requisitos e critérios de aceite

**Responsável:** PO\
**Participantes:** PM, Músico, Arquiteto, Eng. de Áudio, DSP, SME, UX/UI
e QA

**Atividades:** 1. Criar histórias de usuário. 2. Definir requisitos
funcionais e não funcionais. 3. Especificar entradas, saídas e estados.
4. Definir o comportamento AUTO/MANUAL. 5. Definir regras de travamento
de parâmetros. 6. Definir como o usuário seleciona destino e modo
universal. 7. Definir critérios de qualidade e medição. 8. Definir
erros, alertas e recuperação. 9. Definir critérios de aceite
verificáveis. 10. Identificar dependências e pré-requisitos.

**Entrega:** especificação funcional e critérios de aceite.

**Decisão:** - Requisito ambíguo ou contraditório: retorna ao PO para
revisão e, se necessário, à Etapa 1. - Requisito tecnicamente inviável
ou incompleto: retorna ao PM/PO para reavaliação. - Músico não reconhece
a necessidade descrita: retorna à Etapa 0. - Requisitos aprovados:
seguem para arquitetura e planejamento.

## ETAPA 3 --- Viabilidade, arquitetura e planejamento técnico

**Responsável:** Arquiteto de Software\
**Participantes:** Eng. de Áudio, DSP, Eng. de Decisão, Dev, QA, DevOps
e PO

**Atividades:** 1. Avaliar viabilidade técnica. 2. Definir módulos e
contratos. 3. Definir fluxo entre análise, decisão, DSP, perfis e
interface. 4. Definir modelo de parâmetros e estados. 5. Definir
compatibilidade de formatos e hosts. 6. Definir requisitos de desempenho
e estabilidade. 7. Definir persistência e versionamento. 8. Avaliar
dependências externas. 9. Registrar decisões arquiteturais. 10.
Identificar riscos e protótipos técnicos necessários.

**Entrega:** arquitetura aprovada, decisões técnicas, riscos e plano de
implementação.

**Decisão:** - Arquitetura não atende aos requisitos: retorna à Etapa 2
para ajuste de requisitos ou à Etapa 3 para revisão arquitetural. -
Limitação técnica altera o valor ou o escopo: retorna à Etapa 1. -
Arquitetura aprovada: segue para detalhamento especializado.

## ETAPA 4 --- Especificações especializadas

**Responsáveis:** Eng. de Áudio, Eng. DSP, Eng. de Decisão, SME e
Especialista de Perfis\
**Apoio:** Arquiteto e PO

**Atividades:** 1. Definir medições e características extraídas do
áudio. 2. Definir processadores, parâmetros, limites e tolerâncias. 3.
Definir regras de decisão automática. 4. Definir como os parâmetros
MANUAL serão preservados. 5. Definir objetivos dos perfis de entrega e
fontes. 6. Definir casos extremos e comportamentos de fallback. 7.
Definir testes técnicos e auditivos. 8. Documentar limitações
conhecidas.

**Entrega:** especificações técnicas e musicais prontas para
implementação.

**Decisão:** - Especificação DSP instável ou incompleta: retorna ao Eng.
DSP e Arquiteto. - Decisão automática sem justificativa ou sem critérios
claros: retorna ao Eng. de Decisão e PO. - Perfil sem fonte confiável ou
sem versão: retorna ao Especialista de Perfis. - Resultado esperado
musicalmente inadequado: retorna ao SME e Músico para redefinir
critérios. - Especificações aprovadas: seguem para prototipação e
desenvolvimento.

## ETAPA 5 --- UX/UI e validação de fluxo

**Responsável:** UX/UI Designer\
**Participantes:** PO, Músico, Arquiteto, SME e QA

**Atividades:** 1. Mapear a jornada do usuário. 2. Prototipar seleção de
arquivo/entrada, destino e modo de masterização. 3. Prototipar análise e
estados de processamento. 4. Prototipar controles AUTO/MANUAL e travas.
5. Prototipar comparação A/B. 6. Prototipar relatório por estágio. 7.
Prototipar erros, alertas e recuperação. 8. Validar o fluxo com o
músico.

**Entrega:** protótipo e especificação de interface aprovados.

**Decisão:** - Fluxo confuso ou incompatível com o uso musical: retorna
ao UX/UI. - Requisito de interface contradiz regra funcional: retorna ao
PO. - Limitação de arquitetura: retorna à Etapa 3. - Protótipo aprovado:
segue para implementação.

## ETAPA 6 --- Provas de conceito e protótipos técnicos

**Responsáveis:** Arquiteto, Eng. de Áudio, DSP, Eng. de Decisão e
Desenvolvedor\
**Apoio:** QA e SME

**Atividades:** 1. Provar os caminhos críticos da arquitetura. 2.
Verificar a análise com sinais de teste. 3. Provar processadores
individualmente. 4. Verificar estabilidade e desempenho. 5. Provar o
fluxo de decisão automática. 6. Verificar o respeito aos parâmetros
travados. 7. Verificar integração com JUCE e hosts representativos. 8.
Registrar limitações e resultados.

**Entrega:** provas de conceito, medições, evidências e decisão de
viabilidade.

**Decisão:** - Algoritmo não atende: retorna à especificação
especializada. - Arquitetura não suporta a prova: retorna à Etapa 3. -
Requisito não é viável dentro do escopo: retorna ao PM/PO. - Prova
aprovada: autoriza implementação completa.

## ETAPA 7 --- Desenvolvimento por módulos

**Responsáveis:** Desenvolvedores e especialistas técnicos\
**Coordenação:** Arquiteto e Project Manager

**Frentes de trabalho:** - Módulo de análise musical. - Módulo de
decisão automática. - Motor DSP. - Perfis de entrega. - Gerenciamento de
parâmetros e estados AUTO/MANUAL. - Interface JUCE. - Relatórios e
proveniência. - Integração com hosts e formatos de aplicação.

**Atividades:** 1. Dividir requisitos em tarefas pequenas. 2.
Implementar conforme contratos aprovados. 3. Criar testes unitários. 4.
Revisar código. 5. Integrar alterações em branch controlada. 6. Executar
testes automatizados. 7. Atualizar documentação técnica. 8. Registrar
limitações e pendências.

**Entrega:** módulos implementados e revisados, com testes unitários.

**Decisão:** - Falha de implementação: retorna ao desenvolvedor
responsável. - Falha de contrato entre módulos: retorna ao Arquiteto. -
Requisito mal definido: retorna ao PO. - Algoritmo inadequado: retorna
ao especialista responsável. - Módulo aprovado: segue para integração.

## ETAPA 8 --- Integração do produto

**Responsável:** Desenvolvedor de Integração\
**Participantes:** Arquiteto, desenvolvedores dos módulos, QA e
especialistas

**Atividades:** 1. Integrar análise, decisão e DSP. 2. Integrar perfis
de entrega. 3. Integrar interface e motor. 4. Integrar estados
AUTO/MANUAL. 5. Verificar preservação dos parâmetros travados. 6.
Integrar relatórios. 7. Verificar consistência de dados e versões. 8.
Testar fluxo completo com arquivos reais e sintéticos.

**Entrega:** versão integrada candidata a testes.

**Decisão:** - Falha localizada em módulo: retorna à Etapa 7. - Contrato
incorreto ou arquitetura inadequada: retorna à Etapa 3. - Divergência
entre implementação e requisito: retorna à Etapa 2 ou 7, conforme a
origem. - Integração aprovada: segue para QA técnico.

## ETAPA 9 --- QA técnico, funcional e de compatibilidade

**Responsável:** QA Engineer\
**Participantes:** Desenvolvedores, Eng. de Áudio, DSP, Eng. de Hosts e
DevOps

**Atividades:** 1. Executar testes funcionais. 2. Testar arquivos e
formatos aceitos. 3. Testar sample rates, canais e tamanhos de bloco. 4.
Testar AUTO/MANUAL e travas. 5. Testar relatórios e proveniência. 6.
Testar falhas e recuperação. 7. Testar consumo de CPU, memória e
estabilidade. 8. Testar compatibilidade com hosts e sistemas suportados.
9. Executar regressão. 10. Registrar defeitos com evidências.

**Entrega:** relatório de QA, lista de defeitos e recomendação de
aprovação ou reprovação.

**Decisão:** - Defeito de código: retorna à Etapa 7 ou 8. - Defeito de
requisito: retorna à Etapa 2. - Defeito arquitetural: retorna à Etapa
3. - Defeito de perfil ou medição: retorna à Etapa 4. - QA aprovado:
segue para validação musical.

## ETAPA 10 --- Validação musical e auditiva

**Responsáveis:** Músico / Cliente e Especialista em Masterização\
**Apoio:** Eng. de Áudio, DSP, Eng. de Decisão e QA

**Atividades:** 1. Selecionar faixas representativas e de referência. 2.
Executar a masterização em cada cenário definido. 3. Comparar original e
master em condições adequadas. 4. Avaliar equilíbrio tonal, dinâmica,
transientes, estéreo e distorção. 5. Avaliar se o destino escolhido foi
respeitado. 6. Verificar se o modo universal produz resultado coerente.
7. Verificar se parâmetros manuais permanecem intactos. 8. Avaliar
clareza e utilidade do relatório. 9. Registrar aprovação ou reprovação
por cenário.

**Entrega:** relatório de validação musical com exemplos e evidências.

**Decisão:** - Resultado musical ruim por algoritmo: retorna à Etapa 4
ou 7, conforme a origem. - Medição incorreta: retorna à Etapa 4, Eng. de
Áudio. - Perfil de entrega inadequado: retorna ao Especialista de Perfis
na Etapa 4. - Interface induz a erro: retorna à Etapa 5. - Critério
musical mal definido: retorna ao SME/PO na Etapa 2 ou 4. - Validação
musical aprovada: segue para release candidate.

**Regra de bloqueio:** aprovação numérica não substitui aprovação
auditiva. Uma entrega pode passar em todos os testes automatizados e
ainda ser reprovada musicalmente.

## ETAPA 11 --- Release candidate e validação ponta a ponta

**Responsáveis:** QA e DevOps\
**Participantes:** PO, Project Manager, Músico e especialistas

**Atividades:** 1. Congelar o conjunto de funcionalidades da versão. 2.
Compilar os artefatos de release candidate. 3. Instalar em ambientes
limpos. 4. Executar o fluxo completo como usuário. 5. Testar
carregamento do plugin, processamento, salvamento e restauração. 6.
Testar relatórios. 7. Testar atualização e desinstalação. 8. Conferir
hashes e integridade dos pacotes. 9. Executar regressão final. 10.
Registrar aprovação de release.

**Entrega:** release candidate aprovado ou lista de bloqueios.

**Decisão:** - Falha de build/empacotamento: retorna ao DevOps. - Falha
de instalação: retorna ao DevOps e, se necessário, ao Desenvolvedor
Desktop/Integração. - Falha funcional ou de áudio: retorna à etapa
responsável pela origem. - Regressão: retorna ao desenvolvimento e exige
repetição dos testes afetados. - Release candidate aprovado: segue para
publicação.

## ETAPA 12 --- Publicação e distribuição

**Responsável:** DevOps\
**Aprovação:** Project Manager, PO e QA

**Atividades:** 1. Gerar os pacotes finais. 2. Gerar e verificar
SHA-256. 3. Organizar instaladores por sistema operacional. 4. Conferir
versão, notas de lançamento e requisitos. 5. Disponibilizar os artefatos
aprovados. 6. Arquivar evidências e artefatos da release. 7. Registrar a
versão publicada.

**Entrega:** versão publicada e rastreável.

**Decisão:** - Integridade inválida: bloquear distribuição e retornar ao
DevOps. - Pacote incorreto: gerar novamente e repetir validações. - Erro
descoberto após publicação: abrir incidente e seguir o fluxo de
manutenção.

## ETAPA 13 --- Monitoramento, manutenção e evolução

**Responsáveis:** PM, PO, Project Manager, QA e especialidades técnicas

**Atividades:** 1. Registrar problemas relatados. 2. Reproduzir e
classificar incidentes. 3. Identificar impacto sobre usuários e versões.
4. Corrigir defeitos. 5. Atualizar perfis quando fontes oficiais
mudarem. 6. Avaliar melhorias e novas funcionalidades. 7. Planejar a
próxima versão. 8. Manter compatibilidade e documentação.

**Entrega:** correções, atualizações e backlog revisado.

------------------------------------------------------------------------

# 6. Fluxos de retorno e tratamento de problemas

Esta seção define explicitamente para onde o trabalho deve voltar. O
retorno deve ocorrer à etapa mais antiga que precisa ser corrigida, e
não simplesmente à etapa imediatamente anterior.

## 6.1 Necessidade ou produto mal definido

``` text
Músico identifica necessidade
        |
        v
PM avalia valor e alinhamento
        |
        v
PO especifica requisito
        |
        v
Músico avalia a especificação
        |
        +---- Não representa a necessidade
        |          |
        |          v
        |      Retorna ao PM/PO
        |
        +---- Necessidade original estava incompleta
        |          |
        |          v
        |      Retorna ao Músico
        |
        v
Requisito aprovado
```

## 6.2 Problema de arquitetura

``` text
Requisitos aprovados
        |
        v
Arquiteto define solução
        |
        v
Prova de conceito / implementação
        |
        v
A solução atende aos requisitos?
        |
        +---- Não, arquitetura inadequada
        |          |
        |          v
        |      Revisar arquitetura
        |          |
        |          v
        |      Revalidar provas de conceito
        |
        +---- Não, requisito inviável
        |          |
        |          v
        |      Retornar ao PO / PM
        |
        v
Arquitetura validada
```

## 6.3 Problema de qualidade sonora

``` text
Análise do áudio
        |
        v
Decisão automática
        |
        v
Processamento DSP
        |
        v
Medição técnica
        |
        v
Escuta crítica
        |
        +---- Medição incorreta
        |          |
        |          v
        |      Engenheiro de Áudio
        |
        +---- Decisão inadequada
        |          |
        |          v
        |      Engenheiro de Decisão / SME
        |
        +---- Algoritmo DSP inadequado
        |          |
        |          v
        |      Engenheiro DSP
        |
        +---- Perfil de destino inadequado
        |          |
        |          v
        |      Especialista de Perfis
        |
        +---- Critério musical incorreto
        |          |
        |          v
        |      SME / PO / Músico
        |
        v
Nova versão testada
        |
        v
Repetir QA e validação musical
```

## 6.4 Problema de interface ou usabilidade

``` text
PO define fluxo
      |
      v
UX/UI cria protótipo
      |
      v
Músico valida
      |
      +---- Fluxo não é compreensível
      |          |
      |          v
      |      Retorna ao UX/UI
      |
      +---- Regra funcional está errada
      |          |
      |          v
      |      Retorna ao PO
      |
      +---- Arquitetura não permite o fluxo
                 |
                 v
             Retorna ao Arquiteto
```

## 6.5 Problema encontrado pelo QA

``` text
Desenvolvimento
      |
      v
Integração
      |
      v
QA executa testes
      |
      v
Defeito encontrado?
      |
      +---- Erro de código
      |          |
      |          v
      |      Desenvolvedor
      |
      +---- Erro de integração
      |          |
      |          v
      |      Equipe de integração
      |
      +---- Erro de requisito
      |          |
      |          v
      |      PO
      |
      +---- Erro de arquitetura
      |          |
      |          v
      |      Arquiteto
      |
      +---- Erro de processamento de áudio
      |          |
      |          v
      |      Especialista responsável
      |
      v
Correção concluída
      |
      v
QA repete o teste
      |
      v
Executa regressão relacionada
```

## 6.6 Problema de build, instalação ou distribuição

``` text
Código aprovado
      |
      v
Build multiplataforma
      |
      v
Empacotamento
      |
      v
Instalação em ambiente limpo
      |
      +---- Falha de compilação
      |          |
      |          v
      |      DevOps / Desenvolvedor
      |
      +---- Falha no instalador
      |          |
      |          v
      |      DevOps
      |
      +---- Falha de integração com o sistema
      |          |
      |          v
      |      Dev Desktop / Integração
      |
      +---- Hash ou integridade inválida
                 |
                 v
             DevOps
      |
      v
Rebuild e repetição dos testes
```

# 7. Classificação de problemas e prioridade

Todo problema deve ser registrado com categoria, severidade, responsável
e evidência.

  -----------------------------------------------------------------------
  Severidade              Definição               Tratamento
  ----------------------- ----------------------- -----------------------
  Crítica                 Perda/corrupção de      Bloqueia a release
                          áudio, crash            
                          recorrente, risco de    
                          segurança ou resultado  
                          gravemente incorreto    

  Alta                    Função central          Corrigir antes da
                          indisponível ou         release
                          resultado sonoro        
                          inadequado em cenário   
                          importante              

  Média                   Função secundária       Corrigir ou aprovar
                          incorreta,              exceção documentada
                          incompatibilidade       
                          limitada ou relatório   
                          incompleto              

  Baixa                   Problema visual ou      Priorizar no backlog
                          melhoria sem impacto    
                          relevante no            
                          processamento           
  -----------------------------------------------------------------------

**Categorias mínimas:** - REQ --- requisito/especificação; - ARC ---
arquitetura; - ANA --- análise de áudio; - DSP --- processamento; - AUTO
--- decisão automática; - PERF --- perfil de entrega; - UX ---
interface/usabilidade; - INT --- integração; - HOST --- compatibilidade
de host; - QA --- teste/regressão; - BUILD --- compilação; - INST ---
instalação; - DOC --- documentação.

Cada registro deve conter: 1. Identificador único. 2. Versão afetada. 3.
Categoria e severidade. 4. Descrição do problema. 5. Passos para
reproduzir. 6. Arquivo de áudio ou projeto de teste, quando aplicável.
7. Resultado esperado e resultado obtido. 8. Logs, medições ou capturas
relevantes. 9. Responsável pela correção. 10. Etapa para a qual o
problema retornou. 11. Testes necessários após a correção. 12. Evidência
de encerramento.

# 8. Controle de mudanças de escopo

Nenhuma alteração relevante deve ser incorporada informalmente durante a
implementação.

**Fluxo de mudança:**

1.  Músico, PM ou membro da equipe registra a solicitação.
2.  PO descreve a mudança e seus critérios de aceite.
3.  PM avalia valor estratégico.
4.  Arquiteto avalia impacto técnico.
5.  Especialistas avaliam impacto em áudio, DSP, análise e perfis.
6.  QA avalia impacto sobre testes e regressão.
7.  Project Manager estima impacto em esforço, dependências e marcos.
8.  PM aprova, rejeita ou adia a mudança.
9.  PO atualiza backlog e requisitos.
10. Arquiteto e responsáveis atualizam os documentos afetados.
11. A equipe executa a mudança pelo fluxo normal.

**Possíveis decisões:** - **Aprovada:** entra no escopo e recebe
prioridade. - **Rejeitada:** permanece registrada com justificativa. -
**Adiada:** entra no backlog futuro. - **Exige redefinição do produto:**
retorna à descoberta estratégica.

Uma mudança que altere o comportamento do motor DSP, a estrutura de
dados, os perfis ou os estados AUTO/MANUAL deve passar por avaliação
técnica antes da implementação.

# 9. Critérios de qualidade e gates de aprovação

Cada gate é um ponto formal de decisão. Sem aprovação, o fluxo não
avança.

  -----------------------------------------------------------------------
  Gate                    Verificação             Aprovadores
  ----------------------- ----------------------- -----------------------
  G0 --- Necessidade      Problema e resultado    Músico + PM
                          esperado compreendidos  

  G1 --- Estratégia       Iniciativa alinhada ao  PM
                          produto                 

  G2 --- Requisitos       Requisitos e critérios  PO + Músico + QA
                          testáveis               

  G3 --- Arquitetura      Solução viável e        Arquiteto +
                          modular                 especialistas

  G4 --- Especificações   Análise, DSP, automação Especialistas + PO
                          e perfis definidos      

  G5 --- UX               Fluxo compreensível     Músico + PO

  G6 --- Prova técnica    Caminhos críticos       Arquiteto + QA
                          demonstrados            

  G7 --- Módulos          Código revisado e       Responsáveis técnicos
                          testes unitários        
                          aprovados               

  G8 --- Integração       Módulos funcionam em    Arquiteto + QA
                          conjunto                

  G9 --- QA               Testes técnicos e       QA
                          funcionais aprovados    

  G10 --- Musical         Resultado auditivo      Músico + SME
                          aprovado                

  G11 --- Release         Instalação,             QA + DevOps
  candidate               compatibilidade e       
                          regressão aprovadas     

  G12 --- Publicação      Pacotes e integridade   PM + PO + DevOps
                          conferidos              
  -----------------------------------------------------------------------

## 9.1 Qualidade de áudio

A aprovação deve considerar, conforme aplicável ao requisito: - ausência
de clipping não intencional; - comportamento de true peak conforme o
teto configurado; - loudness e dinâmica coerentes com o objetivo; -
ausência de artefatos audíveis indevidos; - estabilidade em diferentes
níveis de entrada; - comportamento consistente em diferentes sample
rates; - ausência de clicks, pops e descontinuidades causadas por
mudanças de parâmetros; - coerência de imagem estéreo; - preservação dos
parâmetros MANUAL; - rastreabilidade das decisões automáticas.

Os limites numéricos específicos devem ser definidos nos requisitos e
nas especificações técnicas. Não devem ser inventados pelo processo de
QA.

## 9.2 Qualidade de software

-   Sem crashes conhecidos em fluxos essenciais.
-   Sem corrupção de estado ou parâmetros.
-   Sem alocação ou bloqueio indevido no caminho crítico de áudio.
-   Testes automatizados aprovados.
-   Regressão executada.
-   Compatibilidade validada nos ambientes definidos.
-   Relatórios consistentes com o processamento efetivamente realizado.
-   Builds reproduzíveis e pacotes íntegros.

# 10. Fluxo resumido de ponta a ponta

``` text
MÚSICO / CLIENTE
       |
       v
PM — Descoberta e estratégia
       |
       v
PO — Requisitos e critérios de aceite
       |
       v
ARQUITETO — Arquitetura e viabilidade
       |
       v
ESPECIALISTAS — Áudio, DSP, automação e perfis
       |
       v
UX/UI — Protótipo e validação do fluxo
       |
       v
PROVAS DE CONCEITO
       |
       v
DESENVOLVIMENTO DOS MÓDULOS
       |
       v
INTEGRAÇÃO
       |
       v
QA TÉCNICO E FUNCIONAL
       |
       v
VALIDAÇÃO MUSICAL
       |
       v
RELEASE CANDIDATE
       |
       v
BUILD / INSTALAÇÃO / INTEGRIDADE
       |
       v
PUBLICAÇÃO
       |
       v
MONITORAMENTO E MANUTENÇÃO
       |
       v
NOVO CICLO DE EVOLUÇÃO
```

**Em qualquer etapa:** se o problema tiver origem anterior, o trabalho
retorna à etapa responsável. Depois da correção, as etapas afetadas são
executadas novamente, incluindo testes de regressão.

# 11. Regras operacionais da equipe

1.  Nenhuma funcionalidade começa sem requisito e critério de aceite
    identificáveis.
2.  Nenhuma decisão arquitetural relevante fica apenas em conversa; deve
    ser registrada.
3.  Nenhum algoritmo DSP é considerado aprovado apenas porque compila.
4.  Nenhum resultado de masterização é aprovado apenas por atingir um
    valor numérico.
5.  Nenhuma automação pode sobrescrever silenciosamente um parâmetro
    travado pelo usuário.
6.  Toda decisão automática deve ser rastreável no relatório.
7.  Toda informação de perfil de entrega deve ter fonte e versão.
8.  Todo defeito deve possuir evidência e responsável.
9.  Toda correção deve ser seguida por reteste e regressão pertinente.
10. QA não deve aprovar requisito ambíguo por interpretação própria.
11. O músico pode reprovar a qualidade musical de uma entrega.
12. O PM decide prioridade estratégica; o PO define o comportamento
    funcional; o Arquiteto decide a estrutura técnica dentro dos
    requisitos aprovados.
13. O Project Manager controla execução e dependências, mas não
    substitui as aprovações de produto ou técnicas.
14. Mudanças de escopo precisam ser avaliadas antes de entrar no
    desenvolvimento.
15. Releases só podem ser publicadas após os gates obrigatórios.

# 12. Definição de concluído (Definition of Done)

Uma funcionalidade só pode ser considerada concluída quando:

-   [ ] O requisito e os critérios de aceite estão documentados.
-   [ ] A implementação respeita a arquitetura aprovada.
-   [ ] O código foi revisado.
-   [ ] Os testes unitários pertinentes passaram.
-   [ ] Os testes de integração pertinentes passaram.
-   [ ] O comportamento AUTO/MANUAL foi verificado, quando aplicável.
-   [ ] Os parâmetros travados foram preservados, quando aplicável.
-   [ ] As medições e relatórios correspondem ao processamento
    realizado.
-   [ ] QA aprovou os critérios funcionais e técnicos.
-   [ ] A validação musical foi aprovada quando a funcionalidade afeta o
    resultado sonoro.
-   [ ] A documentação foi atualizada.
-   [ ] Não existem defeitos bloqueadores abertos.

Uma versão só pode ser considerada pronta para publicação quando, além
dos itens acima, o release candidate tiver sido instalado e testado nos
ambientes definidos, os pacotes tiverem integridade verificada e as
notas de versão estiverem completas.

# 13. Princípio final de governança

O desenvolvimento será conduzido por ciclos controlados de
especificação, implementação, verificação e validação musical.

O objetivo não é apenas entregar um plugin que funcione tecnicamente. O
objetivo é entregar um sistema de masterização confiável, explicável,
musicalmente útil, multiplataforma e que preserve o controle do usuário.

**O fluxo de trabalho deve proteger três dimensões simultaneamente:** 1.
**Qualidade musical:** o resultado precisa soar adequado e respeitar a
intenção artística. 2. **Qualidade técnica:** o processamento precisa
ser estável, preciso, eficiente e consistente. 3. **Qualidade de
produto:** a experiência precisa ser compreensível, confiável, testável
e distribuível.

Quando uma dessas dimensões falhar, o processo deve retornar à etapa
responsável pela causa, corrigir a origem e repetir as validações
necessárias antes de avançar.
