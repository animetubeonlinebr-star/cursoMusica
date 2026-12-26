# Objetivo do projeto

- **Fonte:** `AGENTS.md` §1–§2; `docs/REQUIREMENTS.md`; `docs/ROADMAP.md`
- **Classificação:** declarado pelo responsável (documentado no repositório)
- **Atualizado em:** 2026-12-26

## Problema

Quem estuda guitarra sozinho precisa juntar apostila, partitura, áudio de exemplo, metrônomo, afinador e alguém que corrija. Sem isso, não sabe se está tocando certo nem em que ordem estudar.

## Objetivo

Um único aplicativo desktop em que o aluno:

1. lê a explicação **antes** do desafio (REQ-003);
2. ouve o exemplo e vê a partitura (REQ-004);
3. toca e o app **mede** (REQ-001, REQ-009);
4. só passa ao módulo seguinte com **≥90%** no gate (REQ-009);
5. afina a qualquer momento (REQ-017);
6. vê o próprio progresso, por conta (REQ-025/026).

**Requisito nº 1 declarado:** latência baixíssima (ASIO → WASAPI exclusive → shared; buffer 64–128). Isso dita a arquitetura de tempo real.

## O que o projeto **não** se propõe a fazer

- Não é DAW nem gravador multipista: o foco é **ensino medido**.
- Não distribui obras completas de terceiros (`02_REQUISITOS/restricoes/RES-0002.md`).
- Não tem versão web/mobile no escopo atual.
