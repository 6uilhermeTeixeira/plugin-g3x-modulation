# Estado da implementação

**Etapa:** protótipo M1 concluído; M2 em validação.

## Implementado

- Chorus, Flanger e Phaser, LFO sincronizável e feedback limitado.
- Biblioteca DSP C++20 separada do JUCE, com teste CTest.
- Processor JUCE com parâmetros automatizáveis, estado versionado, suporte mono/estéreo, VST3 e Standalone.
- Editor genérico do JUCE para operar o protótipo e testar integração com host.

## Antes de M3 e beta

- Medição de cancelamento mono, transição de modo por crossfade e UI própria.
- Validar Windows/MSVC e matriz FL Studio, desempenho, acessibilidade e escuta nivelada.
- Cumprir todos os itens restantes do [checklist](RELEASE_CHECKLIST.md).

A interface genérica é provisória. As imagens em `references/` são materiais de pesquisa; a interface final será original G3X.
