# Contrato de parâmetros e preparação beta

IDs e valores atuais são os usados pelo estado serializado versão 1. Alterações futuras exigem migração explícita de sessão.

| ID | Nome | Tipo | Faixa ou opções | Padrão |
| --- | --- | --- | --- | --- |
| `mode` | Mode | Choice | Chorus, Flanger, Phaser | 0 |
| `rateHz` | Rate | Float | 0.020000, 10.000000 | 0.500000 |
| `sync` | Sync | Bool | false, true | false |
| `division` | Division | Choice | 1/1, 1/2, 1/4, 1/8, 1/16 | 2 |
| `depth` | Depth | Float | 0.000000, 1.000000 | 0.500000 |
| `feedback` | Feedback | Float | -0.900000, 0.900000 | 0.000000 |
| `width` | Stereo width | Float | 0.000000, 2.000000 | 1.000000 |
| `mix` | Mix | Float | 0.000000, 1.000000 | 0.500000 |
| `outputDb` | Output | Float | -12.000000, 12.000000 | 0.000000 |
| `bypass` | Bypass | Bool | false, true | false |

Presets de fábrica: Default, Wide Chorus, Moving Phaser. Cada preset parte dos padrões e altera os controles indicados no código. O índice escolhido é salvo no estado; o host recebe as mudanças de parâmetro.

| Preset | Valores alterados em relação ao padrão |
| --- | --- |
| Wide Chorus | `mode` = 0.000000, `depth` = 0.750000, `width` = 1.600000, `mix` = 0.450000 |
| Moving Phaser | `mode` = 2.000000, `rateHz` = 0.350000, `depth` = 0.800000, `feedback` = 0.300000 |

Latência declarada: **0 samples**.

Varredura DSP em Release: 44,1/48/96 kHz, blocos 64/256/1024, mono/estéreo e sinais com silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf e parâmetros finitos fora da faixa. Maior uso medido: **0.96% de um núcleo** nesta VM. A medida cobre apenas o motor DSP, sem custo de host, e deve ser repetida no equipamento de release.

Pico RSS do processo de varredura nesta VM: **4.4 MiB** (inclui runtime e processo).

Resultados completos: [validação de 28/11/2026](validation/2026-11-28/VALIDATION_RESULTS.md).
