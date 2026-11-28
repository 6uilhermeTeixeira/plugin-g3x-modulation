# G3X Modulation — Product Requirements Document

| Campo | Definição |
| --- | --- |
| Versão | 0.1.0 |
| Status | Protótipo funcional; validação e preparação para beta em andamento |
| Target | C++20, JUCE com versão fixada, CMake |
| Entrega inicial | VST3 64-bit Windows; Standalone e Linux para desenvolvimento |

## 1. Visão e posição na coleção

Movimento estéreo de sutil a marcante por Chorus, Flanger e Phaser.

**Usuários:** Produtores eletrônicos, guitarristas, sound designers e mixadores.

**Complemento ao catálogo atual:** Nenhum plugin G3X atual cobre a família de modulação.

A referência funcional é [MetaFlanger](https://www.waves.com/plugins/metaflanger). Seu algoritmo, valores,
interface e resultado sonoro não definem o G3X.

## 2. Objetivos

- Entregar a função central com fluxo rápido e resultado controlável.
- Preservar sessões com IDs estáveis, automação e estado versionado.
- Suportar mono e estéreo com comportamento documentado.
- Garantir bypass sem clique, saída finita, latência correta e tempo real.
- Avaliar qualidade por medidas e escuta nivelada, além de validadores.

## 3. Controles públicos da versão 0.1

Os IDs, faixas e padrões da versão 0.1 estão fixados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md). Alterações futuras exigem migração explícita do estado.

- Modo Chorus, Flanger ou Phaser; rate de 0,02 a 10 Hz ou divisão sincronizada ao host.
- Depth de 0 a 100%, feedback de -90 a +90%, stereo width de 0 a 200%.
- Mix, output e bypass; atraso base ou número de estágios como ajuste por modo.

Cada controle terá valor legível, unidade quando aplicável, padrão definido,
automação suavizada e restauração exata de estado.

## 4. Processamento proposto

- LFO contínuo com fase estéreo e sincronização de tempo.
- Atraso fracionário interpolado para Chorus/Flanger; estágios all-pass próprios para Phaser.
- Feedback limitado e crossfade ao trocar modo; buffers preparados fora do áudio.

O callback de áudio não poderá alocar memória, acessar disco/rede, usar mutex,
registrar logs ou chamar UI. Meta inicial: 44,1–192 kHz, buffers de 16–2048
amostras, com testes também para bloco vazio e tamanho variável. Mudança de
topologia ou latência deve ser informada corretamente ao host.

## 5. Interface

Fase e velocidade do LFO visíveis; modos separados com controles compartilhados consistentes.

A janela será redimensionável, HiDPI, navegável por teclado, com foco visível e
nomes acessíveis. A arte e composição serão G3X originais.

## 6. Testes e aceitação

- Medir periodicidade, profundidade da varredura e resposta a mudanças de BPM.
- Testar feedback máximo, DC, silêncio, saída finita e correlação estéreo.
- Automatizar modo, rate e bypass sem cliques.

- Testes DSP em silêncio, impulso, DC, ruído, extremos e parâmetros inválidos,
  em mono e estéreo; nunca produzir NaN ou Inf.
- Builds Linux Debug/Release e Windows Release via MSVC.
- CTest, pluginval strictness 5 e Steinberg VST3 Validator aprovados.
- FL Studio Windows: 44,1/48/96 kHz, buffers 64/256/1024, automação, bypass,
  presets, salvar/reabrir, mono/estéreo e CPU.
- Escuta nivelada documentada com pelo menos três fontes adequadas.

## 7. Limites e riscos

**Fora do primeiro release:** Clonagem do efeito Waves, modelagem de fita e pitch shifting multivoz.

**Riscos do protótipo:** Descontinuidades no atraso fracionário, feedback e cancelamento em mono.

## 8. Marcos e decisões pendentes

1. M0: confirmar PRD, nome, arquitetura, faixas, CPU/latência e métricas.
2. M1: DSP independente de JUCE, sinais de teste e parâmetros estáveis.
3. M2: VST3/Standalone, estado, automação, tempo real e presets originais.
4. M3: UI G3X, medidores, HiDPI e acessibilidade.
5. M4: CI MSVC, artefato Windows e validação no FL Studio.
6. M5: regressão, pluginval, Steinberg, escuta, desempenho e pacote beta.

## 9. Fontes

- [Página oficial do produto de referência](https://www.waves.com/plugins/metaflanger)
- [Imagem oficial usada para pesquisa](https://media.wavescdn.com/images/products/plugins/600/metaflanger.png)
- [Registro de origem e SHA-256](docs/references/README.md)

Consultadas em 28 de novembro de 2026.

## Critérios locais de preparação beta (28/11/2026)

- Três programas: Default e dois presets G3X documentados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md).
- Latência declarada: 0 samples. O alinhamento deve continuar correto em todos os modos.
- Meta provisória de motor DSP nesta VM: até 5% de um núcleo na varredura Release de 44,1/48/96 kHz, 64/256/1024 amostras e mono/estéreo. Pior caso medido: 1.02%.
- Gates de formato: CTest Debug/Release, pluginval strictness 5, Steinberg Validator e CI Windows Release.
- Validação em FL Studio, escuta e revisão manual da interface permanecem necessárias para distribuição beta.
