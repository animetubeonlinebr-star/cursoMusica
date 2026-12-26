# Visão gerencial

- **Data:** 2026-12-26
- **Base:** branch `test` @ `923e08d`

## Onde estamos

| Entrega | Situação |
|---|---|
| App desktop (áudio, afinador, VST3, curso) | pronto nos 13 módulos |
| Curso (20 módulos previstos) | **13 prontos** (65%) |
| Gate de 90% + BPM meta | pronto |
| Contas + dados centralizados | pronto (REQ-025/026) |
| Instalador Windows | publicado em 2026-12-08 (CI) |
| Testes | suite declarada (~12 mil checagens); **não executada** nesta verificação |
| Licks de artista | 7 registrados; 5 músicas aguardando arquivo |

## Riscos principais (de `docs/RISKS.md`)

| Risco | Situação |
|---|---|
| R-01 ASIO (licença) | aberto — ASIO não integrado |
| R-02 latência não medida em Windows | aberto |
| R-03/R-08 direitos autorais de apostilas/repertório | condicional (uso pessoal, sem fim comercial) |
| R-04 ambiente de build perde toolchain | aberto (aconteceu 3× na sessão de 2026-12-26) |

## Decisões que afetam prazo

- Curso é **código compilado** (ADR-0005): cada módulo novo é código, não arquivo externo.
- Dados no **PostgreSQL** (ADR-0010): instalação exige banco e migrador.
- Um módulo só entra com o **painel completo verde** (pipeline de revisão).

## O que precisa do responsável

1. Credencial do repositório para publicar a branch `memoria`.
2. Arquivos (mp3 + `.gp`) das 5 músicas restantes.
3. Decisão sobre publicar ou arquivar `docs/STATUS.md`.
