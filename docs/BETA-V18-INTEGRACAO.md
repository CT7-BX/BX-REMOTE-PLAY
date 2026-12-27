# BX-REMOTE-PLAY — integração Native Web v18

**Status: beta experimental.** Esta atualização reorganiza a entrada do projeto para aproximar o painel do cliente Remote Play real, sem declarar estabilidade que ainda não foi demonstrada.

## Componentes recuperados

- **Transporte PS4 stream v16:** payload nativo independente, baseado no transporte persistente autenticado e no relay WSS.
- **Cliente web v17:** cliente WASM com recepção H.264, áudio PCM, controles virtuais/gamepad, filas limitadas e recuperação de quadros.
- **Instalador:** BRPM00002 v0.04, que instala o payload stream v16. O serviço precisa ser iniciado conscientemente; não há AutoRun.
- **Cliente público:** https://bx-native-stream.4rt949zpj8.workers.dev/
- **Página BX:** https://ct7-bx.github.io/BX-REMOTE-PLAY/remote/

## O que esta integração muda

- Coloca o acesso ao player experimental em destaque no painel principal.
- Distingue o pareamento de diagnóstico BRPM00001 do registro Remote Play BRPM00002.
- Expõe claramente a combinação de componentes e o estado de validação.
- Mantém o uso pretendido PS4 + Safari no iPhone, sem exigir Mac, Android ou um aplicativo externo de streaming.
- Não altera BX-HEN, credenciais, registros salvos ou configuração privada.

## Evidência existente

A execução de CI de 18/11/2026 (run 44300184016) aprovou os jobs de compilação do payload PS4, cliente WASM, empacotamento, testes de transporte e fixture WebRTC navegador↔transporte nativo. Os artefatos incluíram o instalador experimental, o payload e o cliente web.

Há também um registro anterior de teste físico do transporte v15 com métricas de RTT e observação próxima de 60 fps. Esse relato é evidência de progresso, mas não substitui uma nova validação da combinação stream v16 + cliente v17.

## Limites que continuam explícitos

- A execução de CI não testa um PS4 físico.
- O histórico de v15 não comprova que v16 mantém o mesmo comportamento.
- Vídeo real, áudio audível, entrada de controle em jogo, reconexão, Safari no iPhone e estabilidade prolongada precisam ser verificados na combinação atual.
- O modo direto v11 é uma alternativa LAN separada; não executar junto com o serviço stream.
- O transporte não acorda o PS4 da suspensão e não instala atualizações automaticamente.
- Não inserir senha PSN nem compartilhar configuração, PIN, tokens ou chaves.

## Critério para a próxima versão

A próxima validação deve registrar separadamente: inicialização do payload v16, registro Remote Play, imagem real em movimento, áudio, resposta de controles no jogo, reconexão e sessão prolongada. Só depois disso a beta pode receber um status de funcionamento mais forte.

## Referências

- [CI da beta de 18/11/2026](https://github.com/CT7-BX/BX-REMOTE-PLAY/actions/runs/44300184016)
- [Implementação experimental integrada](https://github.com/CT7-BX/BX-REMOTE-PLAY/commit/10c1b8f3ade49a654a3a0556a081b93e80ff8f78)
- [Documentação do transporte](../native-transport/README.md)
- [Documentação do cliente v17](../wasm-client/CLIENT-V17.md)
