# BX-REMOTE-PLAY

Projeto independente do BX-HEN para desenvolver uma solução Remote Play com o **serviço nativo no PS4** e um **cliente web no Safari do iPhone**.

- [Painel BX-REMOTE-PLAY](https://ct7-bx.github.io/BX-REMOTE-PLAY/remote/)
- [Integração Native Web v18](docs/BETA-V18-INTEGRACAO.md)
- [Estado de compilação e validação](native-transport/BUILD-STATUS.md)

## Objetivo e limites

- Equipamentos-alvo: PS4 e iPhone.
- O serviço de transporte é executado no PS4; o iPhone acessa o cliente pelo navegador.
- Não é necessário instalar um aplicativo Chiaki separado, usar Mac ou Android.
- O cliente WASM atual é compilado de uma base upstream Chiaki-NG-Web fixada por commit, com as alterações BX, licença e fontes correspondentes. Portanto, não é correto descrevê-lo como uma implementação de protocolo escrita integralmente do zero pela BX.
- A versão stream usa o relay autenticado do projeto BX; não é uma conexão direta PS4→iPhone.
- Pareamento, resposta HTTPS, health check e build aprovado não comprovam uma sessão de jogo funcional.

## Estado técnico atual

- **Painel/integração:** Native Web v18.
- **Transporte PS4 stream:** código v16.
- **Cliente web:** código v17 em WASM.
- **Instalador:** BRPM00002 v0.06 (R6, em validação; trava atômica por diretório).
- **Modo direto LAN:** v11, alternativa separada; não iniciar junto com o modo stream.
- **Release experimental existente:** [Beta R4 de 08/12/2026](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r4).

Essas versões identificam os componentes de código e o painel; não significam que uma nova versão de PKG tenha sido criada pelo painel v18.

## Validação necessária em hardware

A compilação automatizada verifica código, protocolo, empacotamento e fixtures de navegador. Ela não substitui testes com PS4 físico e Safari no iPhone. Antes de declarar a solução funcional, é necessário confirmar:

1. Instalação e inicialização do serviço no PS4.
2. Registro de sessão com a configuração privada correta.
3. Vídeo real em movimento.
4. Áudio audível e sincronizado.
5. Comandos respondendo dentro do jogo.
6. Reconexão e estabilidade em sessão prolongada.

Até esses testes serem concluídos, vídeo, áudio, controle e estabilidade ponta a ponta permanecem **experimentais/não validados**. Não compartilhar senha PSN, PIN, token, chave ou configuração privada.

## Separação dos projetos

BX-REMOTE-PLAY permanece separado do BX-HEN e dos demais projetos BX. Nenhuma alteração neste repositório deve ser apresentada como alteração do BX-HEN.
