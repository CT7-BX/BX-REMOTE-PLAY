# BX-REMOTE-PLAY — Health & Updates (R4)

## Mecanismos implementados na R4

1. O instalador BRPM00002 v0.04 lê **apenas campos explícitos** dos relatórios locais de instalação, trava e transporte. Gera `/data/bx-rp-health-report.txt` sem copiar chaves, PINs, account ID, IP ou conteúdo completo dos logs.
O serviço **stream v16** também atualiza o relatório de saúde conforme muda de fase (conectando, aguardando sessão, ativo ou em reconexão). Assim, o status não depende exclusivamente de reabrir o instalador.

2. O protocolo classifica estados como `configuration_required`, `already_running_or_stale_lock`, `legacy_lock_needs_restart`, `network_retry`, `wss_connect_retry`, `stream_ack_timeout`, `invalid_stream_response` e erros de cópia/instalação. Campos desconhecidos não causam execução de comandos.
3. As **ações automáticas seguras já existentes** são: copiar ELF para `.part` e substituir por `rename` só depois da cópia válida; remover `.part` criado pelo próprio BX em caso de erro; limpar o marcador `.stop` somente quando o pacote é instalado com êxito e o bloqueio de transporte não está ativo; liberar o bloqueio ao encerrar o processo. Configuração/registro do jogador não são apagados.
4. O site `remote/` ganhou um analisador opcional de relatórios de até 8 KB, que funciona **inteiramente no navegador**, e uma consulta automática às releases de `BRPM00002`. Só aceita URL canônica do repositório e digest `sha256` fornecido pelo GitHub.
5. O cliente web, que é distribuído como arquivo estático, pode ser atualizado quando a versão hospedada for publicada. Isso **não** implica que o app PS4 será atualizado.

## O que ainda não está implementado

**Não existe instalador totalmente autônomo de PKG para o BRPM00002.** O site não tem uma API para instalar um PKG no PS4; o instalador atual não roda permanentemente e não tem rotina de download do novo PKG. A atualização do aplicativo no console ainda precisa de um instalador local autorizado. A funcionalidade OTA anterior em `native-pair/` é exclusiva do diagnóstico **BRPM00001**: não deve ser reutilizada sem validar o Title-ID, o manifesto e os privilégios do BRPM00002.

Para uma atualização realmente automática no console, o próximo componente será um agente **separado** e explicitamente autorizado pelo usuário que:

- consulta somente uma fonte oficial de releases, com transporte HTTPS validado;
- verifica versão nova, Title-ID `BRPM00002`, tamanho máximo, SHA-256 do arquivo **baixado** e evita versões anteriores;
- faz download para uma pasta temporária limitada, sem sobrescrever o PKG atual;
- instala apenas quando o jogo/serviço BX estiver parado, preservando a versão anterior e registrando retorno;
- usa uma interface do PS4 compatível com a versão de firmware e oferece recuperação/rollback se a instalação falhar;
- jamais aceita URL, shell, comando, chave ou script arbitrários vindos de logs ou do servidor;
- confirma em um PS4 físico que a API de instalação funciona antes de autorizar atualizações sem intervenção.

O agente não deve ser anunciado como pronto antes de passar por esses testes.

## Como usar agora

1. Feche o instalador antigo pelo botão PS e reinicie o console normalmente.
2. Abra o PKG R4, verifique a notificação, depois leia `/data/bx-rp-health-report.txt` e `/data/bx-rp-install-report.txt` por FTP.
3. No site principal, abra **BX Native — atualização e diagnóstico automáticos** para procurar a versão nativa mais recente ou analisar um relatório local.
4. Instale uma nova versão pelo gerenciador de pacotes do PS4 com autorização. Não altere tokens/registro do cliente web.
5. Se `action=launch_installed_payload_once_then_check_transport`, o ELF foi instalado, mas o serviço **ainda não foi comprovado ativo**. Abra apenas uma instância pelo LaunchPad e confira `/data/bx-rp-transport-report.txt`.

Relatórios de segurança não são transmissões de vídeo ou garantia de correção de CE-34878-0. Falhas que não sejam reconhecidas são classificadas como desconhecidas e não acionam alterações automáticas.
