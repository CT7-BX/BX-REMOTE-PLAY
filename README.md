# BX-REMOTE-PLAY

Projeto dedicado ao **BX Native para PS4**. Este repositório não deve misturar o BX-REMOTE-PLAY com o BX-HEN.

🌐 **[Abrir o painel BX Native](https://ct7-bx.github.io/BX-REMOTE-PLAY/)**

## Escopo obrigatório

- O PS4 é a única plataforma-alvo e o único equipamento de validação.
- A solução final deve usar o serviço BX Native no PS4, sem clientes de streaming para Mac/iPhone/Android, Chiaki, P2P de terceiros, simuladores ou gateways externos. O iPhone pode ser usado exclusivamente como câmera/navegador para ler o QR temporário de pareamento; não é cliente de jogo nem recebe a transmissão.
- O site é um painel de vínculo, atualização e diagnóstico para uso no fluxo PS4; não é apresentado como cliente de streaming.
- Pareamento, resposta HTTPS ou porta TCP acessível não comprovam sessão de jogo.
- Vídeo, áudio e comandos só serão considerados funcionais depois de teste real no PS4.

## Estado atual verificado

A release [Beta R4](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r4) contém o instalador BRPM00002 v0.04, o payload stream v16, o payload direto v11 e outros artefatos experimentais. A release avisa que esses componentes não foram validados ponta a ponta em hardware.

O PKG R4 não é uma atualização funcional nova criada nesta alteração. O payload stream v16 ainda pertence à arquitetura experimental anterior; não vou republicá-lo como se fosse a solução BX Native final enquanto ele depender de um cliente externo/terceiro ou de uma ponte fora do PS4.

O pacote `ps4-agent` é somente um diagnóstico HTTPS e **não** implementa Remote Play. O pacote `native-pair` é uma prova de vínculo e também não transmite jogos.

## Painel publicado

A página `remote/` foi simplificada para conter somente:

- estado honesto da transmissão;
- vínculo com o PS4 e aprovação no console;
- verificação da release BRPM00002 e SHA-256;
- leitura local de relatórios de diagnóstico;
- verificações públicas de HTTPS e do navegador.

As antigas páginas de Mac, Android, Chiaki, P2P, WHEP e simulador não fazem parte do site publicado. Código legado pode permanecer no histórico/repositório enquanto é auditado, mas não é uma rota suportada nem deve ser usado como caminho oficial.

## Próximas etapas técnicas

1. Auditar o código residente do BX Native e remover dependências de clientes/bridges externos.
2. Definir um caminho nativo compatível com as APIs e limitações reais do PS4.
3. Integrar sessão, imagem, áudio e comandos dentro do escopo PS4-only.
4. Compilar um novo PKG com versão, hash e manifesto consistentes.
5. Validar inicialização, estabilidade, vídeo, áudio e comandos no PS4 físico antes de publicar como funcional.

**Limitação importante:** os workflows podem compilar artefatos e executar testes automatizados, mas não conseguem substituir o teste físico no console. Até a validação, o projeto permanece experimental.
