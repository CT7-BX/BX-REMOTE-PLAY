# BX-REMOTE-PLAY — próximo teste de imagem real

## Objetivo

Confirmar que uma imagem **real do PS4** chega ao player BX no iPhone/Mac usando o caminho provisório:

`PS4 → Chiaki-NG no Mac → captura de janela autorizada → WebRTC P2P → player BX`

Este teste valida a captura e a recepção de vídeo/áudio no BX. **Não valida** o transporte nativo do PKG, o agente residente do PS4 nem controles do BX no console.

## Preparação

- PS4 ligado, com Uso remoto configurado.
- Mac na mesma rede Wi-Fi/LAN do PS4, com Chiaki-NG já conectado e exibindo o jogo.
- Safari ou navegador atualizado no aparelho que receberá a imagem.
- Abra o painel BX publicado em HTTPS nos dois aparelhos.

## Sequência

1. No Mac, abra `/remote/bridge.html` pelo painel BX ou pelo link **Abrir transmissor no Mac**.
2. Pressione **Iniciar transmissão**. Na caixa de compartilhamento do navegador, selecione apenas a janela do Chiaki-NG e autorize a captura.
3. Aguarde o código privado temporário de 64 caracteres e copie-o.
4. No iPhone, abra o painel BX e vá para **Teste de imagem**.
5. Cole o código e pressione **Receber imagem**.
6. Confirme se a imagem do jogo aparece em movimento. Se o botão ficar disponível, toque em **Ativar áudio** e confirme o som.
7. Ao terminar, pressione **Desconectar** no iPhone e **Parar transmissão** no Mac.

## Critérios de aprovação

- O player BX recebe uma trilha de vídeo e apresenta quadros reais em movimento.
- A conexão WebRTC permanece estável por alguns minutos na mesma rede.
- O áudio chega e pode ser ouvido, quando a captura do navegador/macOS disponibilizar a trilha.
- Desconectar encerra a sessão e o transmissor deixa de compartilhar a janela.

Uma conexão WebRTC estabelecida sem quadros decodificados **não** é aprovação de vídeo. Uma trilha de áudio recebida também não prova que o áudio está audível.

## Limitações conhecidas

- O Mac precisa permanecer ligado, com Chiaki conectado e a janela compartilhada.
- O Worker BX-REMOTE-LINK só faz sinalização temporária; o vídeo é enviado diretamente entre navegadores por WebRTC. Não há gravação ou relay de mídia.
- A configuração atual usa STUN público e não inclui TURN. Redes móveis, CGNAT, firewall ou isolamento de clientes Wi-Fi podem impedir a conexão.
- O teste não envia os controles virtuais do BX ao PS4 e não substitui o objetivo final de transmissão nativa sem Mac.
- A captura depende das permissões do navegador e das opções de compartilhamento de áudio oferecidas pelo macOS.

## Privacidade

O código temporário é uma credencial de acesso àquela transmissão. Não o publique, não o envie em issues e não compartilhe capturas de tela que o revelem. Escolha explicitamente a janela do Chiaki; não compartilhe a tela inteira se não for necessário. Encerre a transmissão ao concluir o teste.

## Se falhar

Anote somente: navegador e versão, se os dois aparelhos estavam na mesma rede, mensagem mostrada no BX, estado WebRTC e se houve trilha de vídeo/áudio. Não envie PIN do PS4, credenciais Chiaki, tokens, arquivos de configuração ou códigos temporários.
