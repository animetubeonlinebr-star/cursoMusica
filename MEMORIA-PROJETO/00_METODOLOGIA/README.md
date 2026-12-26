# 00_METODOLOGIA — a norma desta memória

- **Fonte:** `00_METODOLOGIA/memoria.md` (SMPP v1.0). Cópia **canônica** aqui, subida intacta.
- **Arquivo entregue pelo solicitante:** `memoria.md` na raiz do repositório (mesmo conteúdo). **Não editar as duas cópias**: a canônica é a desta pasta. SHA-256: `2fccaffd47fe15e04f26c409c3957f9dbb7603e64152d51b51c8c4aaecf4c7ea`
- **Papel:** é a norma que rege a memória; não é conteúdo do produto.
- **Criado em:** 2026-12-26
- **Responsável:** agente openhands (a pedido do responsável do projeto)

## Desvios conscientes da estrutura proposta (§4)

| Desvio | Motivo | Registro |
|---|---|---|
| `00_METODOLOGIA/` (novo) | guardar o próprio SMPP junto da memória que ele rege | CHANGELOG 2026-12-26 |
| `12_CONFLITOS/` (novo) | o §7.6 exige registro de conflito e a árvore do §4 não prevê onde guardá-lo | CHANGELOG 2026-12-26 |
| IDs `REQ-001`…`REQ-026` (3 dígitos) | é o identificador já usado em `docs/REQUIREMENTS.md`; renumerar quebraria a rastreabilidade | `10_METADADOS/schema.json` |
| `02_REQUISITOS/nao-funcionais/` com `RNF-*` | qualidade exigida na documentação do projeto **sem** REQ numerado | `02_REQUISITOS/nao-funcionais/` |

A árvore canônica do §4 foi seguida nos 11 diretórios numerados; os extras estão declarados acima, como manda a regra 6 do §4.
