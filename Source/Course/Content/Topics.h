#pragma once

#include <initializer_list>
#include <vector>

#include "Course/Module.h"

// The detailed explanation of each module-1 topic (A..I), one function per
// topic. Content lives in the Topic*.cpp files next to this header; the source
// of truth for the wording is docs/MUSIC.md (owner: musician).
//
// A topic must carry at least `content::minPages` "pages" of explanation (see
// minTopicChars) so the central panel really teaches the subject instead of
// showing a one-line summary. tests/TestMain.cpp enforces it.
namespace cursomusica::content
{

// One rendered page of the central panel, in characters of body text. Used to
// turn the client's "at least five pages per topic" into a checkable rule.
inline constexpr int charsPerPage = 1800;
inline constexpr int minPages = 5;
inline constexpr int minTopicChars = charsPerPage * minPages;
// The client also capped the explanation (2026-11-17): a topic must not
// turn into a book — five to ten pages is the range the panel checks.
inline constexpr int maxPages = 10;
inline constexpr int maxTopicChars = charsPerPage * maxPages;

juce::String U (const char* text);

// Shorthands so the content files read like the text they carry.
inline ContentItem h (const char* t) { return ContentItem::heading (U (t)); }
inline ContentItem p (const char* t) { return ContentItem::paragraph (U (t)); }
inline ContentItem b (const char* t) { return ContentItem::bullet (U (t)); }
inline ContentItem c (const char* t) { return ContentItem::callout (U (t)); }

// A JPG diagram embedded in the binary, by its file stem (see Diagrams.h and
// tools/make_diagrams.py). `caption` is optional and shown under the image.
inline ContentItem img (const char* name, const char* caption = "")
{
    return ContentItem::image (U (name), U (caption));
}

ContentItem tbl (std::initializer_list<const char*> header,
                 std::initializer_list<std::initializer_list<const char*>> rows);

// MIDI notes from pitch names ("C4", "E4"), for the playable examples below.
std::vector<int> midiNotes (std::initializer_list<const char*> names);

// A playable audio example (REQ-004): the app plays the notes when the student
// presses the button under `caption`. Used to demonstrate an interval by ear.
ContentItem aud (std::initializer_list<const char*> names, const char* caption);

// A score with its audio (REQ-004): `imageName` is the embedded score image, the
// notes are what the app plays for it. Every score in the course carries audio.
ContentItem part (const char* imageName, std::initializer_list<const char*> names, const char* caption);

std::vector<ContentItem> topicA();  // Partes da guitarra e do violão
std::vector<ContentItem> topicB();  // Notas musicais
std::vector<ContentItem> topicC();  // Sustenidos e bemóis
std::vector<ContentItem> topicD();  // Localização das notas no braço
std::vector<ContentItem> topicE();  // Pestanas
std::vector<ContentItem> topicF();  // Sistema 5 (CAGED)
std::vector<ContentItem> topicG();  // Organização das tonalidades
std::vector<ContentItem> topicH();  // Introdução ao cifrado
std::vector<ContentItem> topicI();  // Rítmica: pulsação e figuras

// Module 2 (Etapa 2 — teoria dos intervalos e percepção musical).
std::vector<ContentItem> topic2A();  // Intervalos musicais
std::vector<ContentItem> topic2B();  // Quadro móvel de intervalos
std::vector<ContentItem> topic2C();  // Maiores, menores, justos, aumentados e diminutos
std::vector<ContentItem> topic2D();  // Percepção de intervalos
std::vector<ContentItem> topic2E();  // Terças, quartas, quintas, sextas, sétimas e nonas
std::vector<ContentItem> topic2F();  // Relação entre intervalos e construção de acordes
std::vector<ContentItem> topic2G();  // Cantar e tocar os intervalos
std::vector<ContentItem> topic2H();  // Identificar intervalos no instrumento e de ouvido

// Module 3 (Etapa 3 — ritmo, leitura e levadas).
std::vector<ContentItem> topic3A();  // Leitura rítmica e convenções de escrita
std::vector<ContentItem> topic3B();  // Pulsação e subdivisão
std::vector<ContentItem> topic3C();  // Cifrado com divisão
std::vector<ContentItem> topic3D();  // Células rítmicas e acentuações
std::vector<ContentItem> topic3E();  // Levadas com palheta
std::vector<ContentItem> topic3F();  // Levadas com os dedos e mapa da mão direita
std::vector<ContentItem> topic3G();  // Compassos simples, compostos e fórmulas incomuns
std::vector<ContentItem> topic3H();  // Sílabas rítmicas (Konokol), percussões e efeito sanfona
// Module 4 (Etapa 4 — construção de acordes: tríades e tétrades).
std::vector<ContentItem> topic4A();  // Tríades maiores e menores
std::vector<ContentItem> topic4B();  // Tríades aumentadas e diminutas
std::vector<ContentItem> topic4C();  // Tríades abertas e fechadas
std::vector<ContentItem> topic4D();  // Inversões
std::vector<ContentItem> topic4E();  // Tétrades
std::vector<ContentItem> topic4F();  // Formação de acordes
std::vector<ContentItem> topic4G();  // Sistema 5 (CAGED) e famílias de acordes
std::vector<ContentItem> topic4H();  // As cinco fases das famílias
std::vector<ContentItem> topic4I();  // Acordes clean e distribuição pelo braço
// Module 5 (Etapa 5 — campo harmônico maior e funções harmônicas).
std::vector<ContentItem> topic5A();  // Escala maior
std::vector<ContentItem> topic5B();  // Campo harmônico maior e graus da escala
std::vector<ContentItem> topic5C();  // Função tônica
std::vector<ContentItem> topic5D();  // Função subdominante
std::vector<ContentItem> topic5E();  // Função dominante
std::vector<ContentItem> topic5F();  // Acordes relativos
std::vector<ContentItem> topic5G();  // Armaduras de clave e tonalidades
std::vector<ContentItem> topic5H();  // Cadências e progressões harmônicas
std::vector<ContentItem> topic5I();  // Modos gerados pela escala maior
std::vector<ContentItem> topic5J();  // Harmonização da escala maior
// Module 6 (Etapa 6 — escalas menores e campos harmônicos).
std::vector<ContentItem> topic6A();  // Escala menor natural
std::vector<ContentItem> topic6B();  // Escala menor harmônica
std::vector<ContentItem> topic6C();  // Modos da menor harmônica
std::vector<ContentItem> topic6D();  // Escala menor melódica
std::vector<ContentItem> topic6E();  // Modos da menor melódica
std::vector<ContentItem> topic6F();  // Campos harmônicos menores e funções
std::vector<ContentItem> topic6G();  // Subdominantes menores
std::vector<ContentItem> topic6H();  // Relações entre os campos maior e menor
std::vector<ContentItem> topic6I();  // Modos dórico, frígio, lídio, mixolídio e lócrio
// Module 7 (Etapa 7 — empilhamentos, estruturas modais e sonoridades).
std::vector<ContentItem> topic7A();  // Empilhamentos de terças
std::vector<ContentItem> topic7B();  // Empilhamentos quartais
std::vector<ContentItem> topic7C();  // Outros empilhamentos
std::vector<ContentItem> topic7D();  // Estruturas modais e tríades do meio
std::vector<ContentItem> topic7E();  // Acordes e famílias modais
std::vector<ContentItem> topic7F();  // Modos estruturais pelo CAGED
std::vector<ContentItem> topic7G();  // Dórico, Lídio e Mixolídio
std::vector<ContentItem> topic7H();  // Mixolídio sus e Mixolídio #4
std::vector<ContentItem> topic7I();  // Lócrio 9 e Alterado (Alt.7)
std::vector<ContentItem> topic7J();  // Aplicações modais no rock e pop-rock
// Module 8 (Etapa 8 — dominantes, cadências e substituições harmônicas).
std::vector<ContentItem> topic8A();  // Dominante V7
std::vector<ContentItem> topic8B();  // Dominantes secundários
std::vector<ContentItem> topic8C();  // Dominantes alterados e resoluções
std::vector<ContentItem> topic8D();  // SubV7
std::vector<ContentItem> topic8E();  // SubIIm
std::vector<ContentItem> topic8F();  // Empréstimos modais
std::vector<ContentItem> topic8G();  // Dilatação do campo harmônico maior
std::vector<ContentItem> topic8H();  // Dilatação do campo harmônico menor
std::vector<ContentItem> topic8I();  // Progressão II-V-I maior e menor
std::vector<ContentItem> topic8J();  // Identificação de situações que não são II-V-I
// Module 9 (Etapa 9 — harmonia avançada e estruturas especiais).
std::vector<ContentItem> topic9A();  // Acordes diminutos e suas funções
std::vector<ContentItem> topic9B();  // Dominantes diminutos (DomDim)
std::vector<ContentItem> topic9C();  // Ciclos diminutos
std::vector<ContentItem> topic9D();  // Campos harmônicos diminutos
std::vector<ContentItem> topic9E();  // Acorde m7(#5)
std::vector<ContentItem> topic9F();  // Policordes
std::vector<ContentItem> topic9G();  // Simetria e escalas simétricas
std::vector<ContentItem> topic9H();  // Relações entre campos harmônicos
std::vector<ContentItem> topic9I();  // Sonoridades especiais
// Module 10 (Etapa 10 — análise harmônica, verticalização e reharmonização).
std::vector<ContentItem> topic10A();  // Análise harmônica
std::vector<ContentItem> topic10B();  // Análise melódica
std::vector<ContentItem> topic10C();  // Escolha modal
std::vector<ContentItem> topic10D();  // Verticalização
std::vector<ContentItem> topic10E();  // Conexão entre campos harmônicos
std::vector<ContentItem> topic10F();  // Estudo das vozes internas
std::vector<ContentItem> topic10G();  // Reharmonização
std::vector<ContentItem> topic10H();  // Harmonia-alvo
std::vector<ContentItem> topic10I();  // Ferramentas de reharmonização
std::vector<ContentItem> topic10J();  // Relação entre estilos e sonoridades
// Module 11 (Etapa 11 — referências de escalas e domínio do braço).
std::vector<ContentItem> topic11A();  // Desenhos de escalas por regiões
std::vector<ContentItem> topic11B();  // Escalas ascendentes e descendentes
std::vector<ContentItem> topic11C();  // Pentatônica menor 7
std::vector<ContentItem> topic11D();  // Pentatônica menor 6
std::vector<ContentItem> topic11E();  // Cinco desenhos da pentatônica
std::vector<ContentItem> topic11F();  // Trilhas abertas e fechadas
std::vector<ContentItem> topic11G();  // Sistema 5 (CAGED)
std::vector<ContentItem> topic11H();  // Escala menor harmônica
std::vector<ContentItem> topic11I();  // Escala menor melódica
std::vector<ContentItem> topic11J();  // Relação entre escalas e acordes

std::vector<ContentItem> topic12A();  // Arpejos maiores e menores
std::vector<ContentItem> topic12B();  // Arpejos de tétrades
std::vector<ContentItem> topic12C();  // Maneiras de arpejar e desmontagem
std::vector<ContentItem> topic12D();  // Frases sobre pentatônicas
std::vector<ContentItem> topic12E();  // Frases sobre arpejos
std::vector<ContentItem> topic12F();  // Tensão e resolução
std::vector<ContentItem> topic12G();  // Exercício das dez frases
std::vector<ContentItem> topic12H();  // Frases blues e cromatismos
std::vector<ContentItem> topic12I();  // Agudo para grave; tocar e cantar
std::vector<ContentItem> topic12J();  // Vocabulário por estilos

// Module 13 (Etapa 13 — intenções e abordagens melódicas).
std::vector<ContentItem> topic13A();  // Intenção menor e intenção híbrida
std::vector<ContentItem> topic13B();  // Intenção blues
std::vector<ContentItem> topic13C();  // Mistura de escalas maiores e menores
std::vector<ContentItem> topic13D();  // Escalas harmônicas e melódicas
std::vector<ContentItem> topic13E();  // Sonoridades espanholas
std::vector<ContentItem> topic13F();  // Aproximações cromáticas e cromatismo
std::vector<ContentItem> topic13G();  // Tensão diminuta e escalas simétricas
std::vector<ContentItem> topic13H();  // Relação entre intenção, acorde e melodia

} // namespace cursomusica::content
