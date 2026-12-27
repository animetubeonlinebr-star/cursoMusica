# Rotina de testes — CursoMusica

| Campo | Valor |
|---|---|
| Dono | `qa` (co-own: `set`) |
| Versão | 1.0 |
| Criado em | 2026-12-26 |
| Última atualização | 2026-12-26 (movido para a branch `main`) |
| Base | branch `main` @ `602c6c5` (o código do app vive na branch `test`) |
| Memória | `MEMORIA-PROJETO/` na branch `memoria` (ver `06_PROCEDIMENTOS/PROC-0004` e `PROC-0006`) |

> **Regra deste arquivo (requisito do responsável):**
> 1. **A cada erro encontrado** em teste, registrar em §6 e, se o erro revelar uma
>    lacuna de cobertura, criar o caso de teste correspondente em §5.
> 2. **A cada resultado não esperado**, registrar em §7 e transformá-lo em caso de
>    teste (regra de regressão).
> 3. **Antes de iniciar um ciclo**, revisar §3 (viabilidade do ambiente) e §4
>    (inventário) — o que não é possível rodar hoje deve ser marcado, não ignorado.
> 4. Nenhum resultado entra como "PASSOU" sem evidência em
>    `MEMORIA-PROJETO/09_EVIDENCIAS/`.

---

## 1. Princípios

1. **Teste escrito não é teste executado.** Só `PASSOU` com log anexado.
2. **`compila` não é `funciona`.**
3. **Sem mocks** para lógica de produto: exercitar as classes reais
   (`CursoMusicaUsageTest` já assume banco e áudio de verdade).
4. Estados permitidos: `NAO_EXECUTADO` · `PASSOU` · `FALHOU` · `BLOQUEADO` ·
   `NAO_APLICAVEL`.
5. Toda falha ganha **ID** (`E-nnn` para erro, `R-nnn` para resultado não esperado)
   e vira caso de teste quando possível.
6. Teste que descobre defeito **não** é apagado depois da correção: vira regressão.

---

## 2. Ambientes e o que é possível testar em cada um

| Ambiente | Como | O que dá para validar | O que **não** dá |
|---|---|---|---|
| **A — Linux (container de desenvolvimento)** | este sandbox | build, suíte unitária (se libpq presente), ferramentas python (licks, diagramas), validador da memória, smoke de GUI sob Xvfb | áudio real, latência, VST3 de terceiros, instalação Windows |
| **B — CI Linux** | `.github/workflows/ci.yml` (PR/main) e `usage-test.yml` | build + suíte + teste de uso com PostgreSQL 17 e JACK `dummy` | idem A |
| **C — CI Windows (instalação limpa)** | `usage-test.yml`, job Windows | instalador, `libpq.dll`, migrador, fluxo completo em máquina sem nada instalado | latência fina (runner sem ASIO) |
| **D — Windows com interface de áudio** | máquina do responsável | latência real (RNF-0001), ASIO, VST3 reais, VoiceMeeter (REQ-023) | — |

**Regra:** antes de cada ciclo, dizer em qual ambiente ele roda e, no relatório, o que
ficou `NAO_APLICAVEL` por ambiente.

---

## 3. Checklist de pré-ciclo (obrigatório)

Executar e anotar o resultado de cada item **antes** de rodar qualquer teste:

| # | Verificação | Comando | Se falhar |
|---|---|---|---|
| 3.1 | toolchain (cmake, ninja, compilador) | `cmake --version && ninja --version` | instalar; ciclo limitado a ferramentas python |
| 3.2 | dependências do JUCE no Linux | `pkg-config --exists freetype2 fontconfig && echo ok` | instalar `libfreetype6-dev libfontconfig1-dev libasound2-dev` |
| 3.3 | JUCE presente | `test -f External/JUCE/CMakeLists.txt` | clonar JUCE 8.0.4 (`--depth 1`) |
| 3.4 | **libpq disponível** | `ldconfig -p \| grep libpq` | sem libpq: binário de teste **não abre** (E-001) → usar build sem PostgreSQL ou marcar `BLOQUEADO` |
| 3.5 | PostgreSQL acessível | `pg_isready -h localhost -p 5432` | testes de banco → `BLOQUEADO` |
| 3.6 | servidor JACK `dummy` | `jackd -d dummy -r 48000 -p 512` | áudio do teste de uso → `BLOQUEADO` |
| 3.7 | `git-lfs` presente (PDFs em LFS) | `git lfs version` | push falha (E-002) |
| 3.8 | credencial de push | `[ -n "$GITHUB_TOKEN" ]` | só validação local; registrar |
| 3.9 | pasta de VST3 de teste | `tools/usage-test.sh` cria | testes de plugin → `BLOQUEADO` |

---

## 4. Inventário de testes

### 4.1 Build limpo

```bash
rm -rf build-teste && cmake -B build-teste -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-teste
```

- **Esperado:** build completa, **sem avisos novos**.
- **Critério:** exit 0 e nenhum `warning:` novo no log.

### 4.2 Suíte unitária (`course_logic`)

```bash
./build/CursoMusicaTests_artefacts/Release/CursoMusicaTests
# ou
ctest --test-dir build --output-on-failure
```

- **Cobre:** PitchDetector (YIN), FIFO lock-free, PluginChain, exercícios
  (LCS/acorde/intervalo/progressão), grade rítmica, repouso×tensão, gate de 90%,
  catálogo dos módulos, coerência partitura↔áudio, migrações de dados.
- **Esperado:** todas as checagens verdes (a contagem é declarada em `AGENTS.md`;
  **não** use a contagem como critério — use "0 falhas").
- **Armadilha:** o binário ligado ao PostgreSQL exige `libpq.so.5` (E-001).

### 4.3 Teste de uso (aceitação ponta a ponta)

```bash
tools/usage-test.sh
```

Etapas e o que cada uma prova:

| # | Etapa | Prova |
|---|---|---|
| 1 | banco | `ensureSchema` cria schema `curso-musica` + tabelas; grava/lê/reseta |
| 2 | VST3 | pasta → `PluginSearchPaths` → scan lista o plugin → "Add input chain" tira do painel |
| 3 | áudio/afinador | dispositivo aberto; E2/A2/D3 reconhecidos; silêncio → 0 Hz |
| 4 | módulos | `EX-2.B.2` e o 1º/último tópico do último módulo implementado abrem e avaliam |

- **Esperado:** todas as checagens verdes (o script imprime o total).
- **Pré-requisitos:** itens 3.5 e 3.6 do pré-ciclo.

### 4.4 Smoke de GUI (Linux)

```bash
xvfb-run -s "-screen 0 1040x680x24" ./build/CursoMusica_artefacts/Release/CursoMusica &
# esperar 5 s, capturar tela, clicar nos fluxos principais
```

- **Esperado:** app abre, lista de módulos carrega, tópico abre sem crash (regressão
  de QA-003), overlay de Configurações/Afinador redimensiona (regressão de layout),
  botões de áudio/partitura aparecem (regressão de QA-003/`PairedSlots`).
- **Imagens:** guardar em `MEMORIA-PROJETO/09_EVIDENCIAS/capturas/`.

### 4.5 Banco de dados

```bash
psql "$PGURL" -c '\dt curso-musica.*'      # tabelas do schema
# migrador
./build/CursoMusicaMigrator_artefacts/Release/CursoMusicaMigrator --export
```

- **Esperado:** schema e tabelas criados (idempotente); `--export` devolve o
  `CursoMusica.settings` **byte a byte** (REQ-026).
- **Regressão:** duas execuções seguidas de `ensureSchema` não podem falhar.

### 4.6 VST3 (scan e cadeia)

- Pasta configurada → scan **só** varre aquela pasta (regressão QA-002).
- Plugin na cadeia **sai** do painel superior (regressão QA-005, `stableKey`).
- Editor abre e fecha sem derrubar a UI.
- **Máximo 8** plugins: o nono é rejeitado.

### 4.7 Afinador

- Referência A4 padrão **440 Hz**; faixa 400–480; valor persiste.
- Sinal de 440 Hz → leitura dentro de ±5 cents.
- Silêncio → estado vazio (sem NaN, sem valor falso).

### 4.8 Conteúdo do curso (invariantes)

| Invariante | Esperado hoje |
|---|---|
| módulos implementados | 13 (`makeModule1`…`makeModule13`) |
| exercícios no catálogo | 432, ids `EX-<módulo>.<tópico>.<n>` |
| exercícios por tópico | 3–5 |
| páginas por tópico | ≥5 (`content::minTopicChars`) |
| todo tópico tem ≥1 exercício | sim |
| todo módulo tem gate ≥90% | sim |
| partitura tem áudio equivalente | sim (teste de coerência) |

### 4.9 Licks

```bash
python3 tools/licks_inventory.py --check   # esperado: exit 0, "licks: N | ok: N | com pendência: 0"
python3 tools/licks_inventory.py --json
python3 tools/apostila_licks.py --help
```

- **Esperado hoje:** 28 licks do sistema, 28 ok, 0 pendências.
- **Lick de artista:** precisa de fonte (arquivo + trecho) e de verificação de áudio
  ou marcação explícita "transcrito da partitura, não verificado".

### 4.10 Mídia

```bash
python3 tools/make_diagrams.py        # idempotente: rodar 2x e comparar hashes
python3 tools/make_app_icon.py
```

- **Esperado:** segunda execução não altera nenhuma imagem (diff vazio).

### 4.11 Memória do projeto

```bash
python3 MEMORIA-PROJETO/validar_memoria.py   # esperado: 0 avisos, 0 erros
```

- **Cobre:** links relativos, IDs duplicados, registros sem status, requisito sem
  origem, manifest.

---

## 5. Casos de teste (catálogo)

| ID | Caso | Onde é coberto | Estado em 2026-12-26 |
|---|---|---|---|
| TC-001 | build limpo sem avisos | §4.1 | NAO_EXECUTADO |
| TC-002 | suíte unitária completa | §4.2 | BLOQUEADO (E-001) |
| TC-003 | teste de uso ponta a ponta (banco→VST3→áudio→módulos) | §4.3 | NAO_EXECUTADO |
| TC-004 | tópico de módulo ≠ 1 abre sem crash | regressão QA-003 | NAO_EXECUTADO |
| TC-005 | plugin sai do painel superior ao entrar na cadeia | regressão QA-005 | NAO_EXECUTADO |
| TC-006 | scan confinado às pastas configuradas | regressão QA-002 | NAO_EXECUTADO |
| TC-007 | afinador sem sinal = estado vazio | regressão QA-001 | NAO_EXECUTADO |
| TC-008 | gate: 90,0% libera / 89,9% não libera | isolado | NAO_EXECUTADO |
| TC-009 | migrador exporta byte a byte | §4.5 | NAO_EXECUTADO |
| TC-010 | invariantes do catálogo (13 módulos/432 exercícios) | §4.8 | NAO_EXECUTADO |
| TC-011 | `licks_inventory --check` = 0 pendências | §4.9 | **PASSOU** (exit 0, 28/28) |
| TC-012 | validador da memória = 0 erros | §4.11 | **PASSOU** (0 avisos, 0 erros) |
| TC-013 | diagramas idempotentes | §4.10 | NAO_EXECUTADO |

---

## 6. Registro de erros encontrados em teste

| ID | Data | Erro | Ambiente | Estado | Correção |
|---|---|---|---|---|---|
| E-001 | 2026-12-26 | `CursoMusicaTests` não abre: `libpq.so.5: cannot open shared object file` | A (container) | ABERTO (ambiente) | instalar `libpq5` **ou** compilar sem PostgreSQL; registrar `BLOQUEADO` |
| E-002 | 2026-12-26 | `git push` pede usuário/senha e falha; hooks de LFS ausentes | A | ABERTO (ambiente) | instalar `git-lfs` e fornecer `GITHUB_TOKEN`; nunca remover hooks em produção |
| E-003 | 2026-12-26 | `docs/REQUIREMENTS.md` (matriz) declara REQ-001/002/003/004/009/015 "pendente" com o código implementado | auditoria | ABERTO (documentação) | `CONFLITO-0002` na memória; regenerar a matriz |

> Todo erro novo entra aqui **no mesmo dia**, com ambiente e estado; erro de
> **produto** também ganha `BUG-nnn` na memória (`07_ESTADO/bugs.md`).

---

## 7. Registro de resultados não esperados (viram caso de teste)

| ID | Data | O que se esperava | O que aconteceu | Virou |
|---|---|---|---|---|
| R-001 | 2026-12-26 | `mp3/Glasgow Kiss.mp3` era a gravação do `.gp3` | mp3 7:48 × `.gp3` 5:23 — versões diferentes | `TENT-0002` + regra: **antes de alinhar áudio×partitura, comparar duração e andamento** (TC-TBD) |
| R-002 | 2026-12-26 | `docs/STATUS.md` refletiria o estado atual | parado em 2026-11-07, 12 módulos atrás | `CONFLITO-0001` + regra: **teste de documentação** compara estado citado × código |
| R-003 | 2026-12-26 | 240 candidatos de licks de apostila com boa extração | só 1 aprovado no gate de qualidade | `TENT-0001` + regra: exigir amostra de controle ao mexer no extrator |

> **Regra:** o resultado não esperado **altera este arquivo** — ou entra como caso de
> teste novo, ou como pré-condição nova no §3.

---

## 8. Evidência

| O que | Onde |
|---|---|
| Registro de execução | `MEMORIA-PROJETO/09_EVIDENCIAS/testes/TEST-nnn.md` |
| Log bruto | `MEMORIA-PROJETO/09_EVIDENCIAS/logs/<suite>-<data>.log` |
| Capturas de GUI | `MEMORIA-PROJETO/09_EVIDENCIAS/capturas/` |
| Validações de auditoria | `MEMORIA-PROJETO/09_EVIDENCIAS/validacoes/` |

Formato mínimo do registro: comando, ambiente, data, resultado, estado, saída
relevante, o que isso **não** prova.

---

## 9. Ciclo mínimo obrigatório antes de cada push

```
1. §3 pré-ciclo (anotar ambiente e bloqueios)
2. §4.1 build limpo ......................... TC-001
3. §4.2 suíte unitária ...................... TC-002
4. §4.3 teste de uso (se tocou áudio/VST3/banco) ... TC-003
5. §4.8 invariantes do catálogo (se tocou conteúdo) . TC-010
6. §4.9 licks (se tocou licks) .............. TC-011
7. §4.11 memória (se atualizou a memória) ... TC-012
8. Anexar evidências, atualizar §5/§6/§7 deste arquivo
9. Só então: commit → push → atualizar a memória (branch `memoria`)
```

**Critério de saída:** nenhum `FALHOU` sem registro; todo `BLOQUEADO` justificado por
ambiente; evidência anexada.

---

## 10. Histórico deste arquivo

| Data | Mudança |
|---|---|
| 2026-12-26 | criação (v1.0); **mesmo dia: arquivo movido para a base `main`** a pedido do responsável |: ambientes, pré-ciclo, 11 grupos de teste, catálogo TC-001…TC-013, registros E/R |
