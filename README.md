# BX-REMOTE-PLAY

Projeto de **acesso remoto ao PS4**, desenvolvido por **CT7-BX**. Este repositório é dedicado ao **BX-REMOTE-PLAY**; não é o host de desbloqueio do console.

🌐 **[Abrir BX-REMOTE-PLAY](https://ct7-bx.github.io/BX-REMOTE-PLAY/)**

## Beta R4 — diagnóstico e busca automática de atualizações (08/12/2026)

**[Arquivos experimentais da R4](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r4)** · **[O que funciona e limitações do reparo automático](docs/HEALTH-OTA-R4.md)**

O instalador BRPM00002 **v0.04** lê relatórios locais e gera `/data/bx-rp-health-report.txt` sem dados privados. O site ganhou análise local de logs e consulta automática de novas versões nativas com URL oficial e SHA-256 publicado. Reparações automáticas ficam limitadas a falhas de arquivos temporários e mecanismos já conhecidos; não alteram contas, tokens nem outros aplicativos.

**ATENÇÃO:** checagem automática **não é instalação automática do PKG no console**. O BRPM00002 ainda não possui serviço residente de download/instalação e o site não tem API de instalação no PS4. Instale atualizações manualmente até o mecanismo separado de OTA ser desenvolvido e validado em hardware.

## Beta R3 — diagnóstico do instalador e tela preta (08/12/2026)

**[Release R3 experimental](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r3)**

O instalador BRPM00002 **v0.03** agora informa um código específico de instalação, registra a causa em `/data/bx-rp-install-report.txt`, mantém o ELF anterior caso a atualização falhe e solicita saída para o menu PS4 após apresentar a notificação, em vez de permanecer para sempre na tela preta. O serviço **stream v16** e o cliente **v17** continuam experimentais; o cliente passa a distinguir falta de pacotes de vídeo de falta de quadros decodificados.

**R3 não é garantia de funcionamento em hardware.** Se o instalador não fechar normalmente, use o botão PS para retornar ao menu e fechar o aplicativo. Não execute payloads duplicados nem elimine seu registro salvo. Consulte [o procedimento de diagnóstico](native-transport/README.md).

## Beta R2 — correção de conexão e estabilidade (08/12/2026)

**[Baixar a atualização R2 — PKG v0.02, stream v16, cliente v17](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r2)**

O serviço v16 corrige o modelo de bloqueio de inicialização que gerava `already_running_or_stale_lock`. O novo PKG integra esse mesmo serviço v16; o registro salvo no celular é preservado. Ao migrar do v15, faça um reinício normal do PS4 antes de instalar, depois inicie o novo payload uma única vez. [Guia técnico e limitações](native-transport/README.md).

Esta é uma beta experimental: o código e os builds **não provam** que o jogo, som e controles funcionam em todos os consoles nem que o CE-34878-0 foi inteiramente eliminado. As credenciais privadas e o relay de único proprietário não devem ser distribuídos.

## Beta pública experimental — 08/12/2026

**[Baixar PKG, ELF e cliente web v17 (GitHub Release)](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08)** · **[Abrir guia completo da beta](docs/BETA-PUBLICA-2026-12-08.md)**

O código experimental de transporte nativo foi integrado à `main`: instalador PS4 **BRPM00002**, serviço stream **v15**, modo direto LAN **v11**, cliente browser **v17** (vídeo, áudio, controles e perfis de qualidade). O CI de 08/12 aprovou compilação de PKG/ELF, WASM, testes do relay e do navegador. **Uma compilação aprovada não substitui teste físico de estabilidade ou de firmware.** A versão permanece `prerelease`.

**[Abrir o cliente experimental](https://bx-native-stream.4rt949zpj8.workers.dev/)** — a interface é pública, mas o backend de sessão permanece autenticado e suporta uma única sala lógica de proprietário. Não distribua as chaves globais da sessão para outras pessoas. A beta pública distribui código e binários; uso com vários PS4 exige relays/credenciais isolados ou um futuro modelo multiusuário.

O painel principal do GitHub Pages continua com diagnóstico e pareamento antigos; não confundir com o novo cliente nativo. Nenhuma modificação no BX-HEN.

## Objetivo

Desenvolver um sistema BX Native de Remote Play com execução e operação focadas exclusivamente no PS4, sem Mac, iPhone, Android, Chiaki, P2P externo ou gateways de terceiros como componentes necessários. A prioridade é validar o agente nativo no console, a sessão real, vídeo, áudio e comandos antes de anunciar qualquer recurso como funcional.

## Escopo obrigatório

- O PS4 é a única plataforma de execução e teste do projeto.
- Não usar outros dispositivos ou clientes como fonte, receptor ou ponte de transmissão.
- Não apresentar simuladores, relay de eco ou demonstrações como Remote Play real.
- Só considerar imagem, áudio e controles concluídos após validação no hardware PS4.

## Situação do painel de diagnóstico legado

Os itens abaixo descrevem o painel antigo do GitHub Pages e os PKGs de diagnóstico/vínculo BRPM00001, **não** o novo instalador BRPM00002 da beta. Consulte a seção de beta acima para o cliente nativo.


**Interface 0.8 — controles, diagnóstico LAN, vínculo guiado e checklist de testes.** A página em [remote/](remote/) possui controles de toque automáticos no celular, dois sticks multitoque, suporte a DualShock 4, layout imersivo/tela cheia, metas de qualidade e uma interface para o relay de laboratório. O vídeo do PS4 ainda não está conectado.

**O PKG PS4 de diagnóstico foi aprimorado na v0.21**, com notificação de resultado, ícone próprio, tratamento de erros de rede temporários e testes adicionais de metadados e integridade. Continua sem validação em console físico e não transmite jogos.

**Prova nativa de vínculo PS4 v0.13:** há agora código OpenOrbis para um PKG **separado** em [native-pair/](native-pair/) que realiza vínculo por HTTPS, mostra código no console e pede autorização pelo DualShock 4. As versões anteriores compilaram no OpenOrbis; a v0.12 foi aberta no PS4 físico e mostrou a notificação de configuração faltando, mas depois fechou com erro. A v0.13 mantém o app aberto para instalar a configuração via FTP e sai de forma graciosa em erros esperados. A versão corrigida ainda depende de teste físico. O app não transmite vídeo ou comandos e não tem AutoRun.

**Vínculo em desenvolvimento:** a interface e o relay têm agora solicitação de código de oito dígitos, aprovação por console **simulado** e credencial temporária. Esse fluxo NÃO vincula o PS4 físico, nem substitui o registro do protocolo Remote Play. [Documentação do teste de vínculo](docs/PAIRING-AND-REAL-PS4.md).

**Não funciona ainda como Remote Play:** não transmite vídeo/áudio nem envia comandos ao PS4 real. Existe agora um relay **experimental** com autenticação para ligar o navegador a um **console simulado**; ainda falta um agente PS4 persistente, transporte de mídia e integração do protocolo Remote Play. Nenhuma sessão com console físico foi comprovada.

A raiz do site redireciona para `remote/`; mantemos esse caminho para evitar quebrar links anteriores. O código original da página experimental anterior permanece no histórico do GitHub, sem ser a página inicial.

## Organização

- [remote/index.html](remote/index.html) — interface responsiva preta e vermelha
- [remote/controller-core.js](remote/controller-core.js) — processamento local da Gamepad API
- [remote/tests/](remote/tests/) — testes automatizados
- [remote/README.md](remote/README.md) — requisitos, limitações e arquitetura futura
- [ps4-agent/](ps4-agent/) — PKG v0.21 de diagnóstico HTTPS (inalterado)
- [native-pair/](native-pair/) — novo aplicativo PS4 v0.12 de prova de vínculo HTTPS, separado e sem AutoRun, compatibilidade física ainda pendente
- [relay/](relay/) — servidor Node autenticado de controle e pareamento com console simulado (sem streaming)
- [docs/PAIRING-AND-REAL-PS4.md](docs/PAIRING-AND-REAL-PS4.md) — código temporário, aprovação e próximos passos com o PS4 físico
- [remote/relay-lab.html](remote/relay-lab.html) — laboratório de controle separado
- [remote/game-core.js](remote/game-core.js) — estado de controles, seleção automático/toque/físico e metas de qualidade
- [remote/game.js](remote/game.js) — interação da tela, multitoque, tela cheia e enlace ao relay simulado
- [remote/touch-layout.css](remote/touch-layout.css) — controles translúcidos responsivos inspirados na organização do Remote Play
- [relay/tools/ps4-lan-probe.mjs](relay/tools/ps4-lan-probe.mjs) — teste de alcance TCP 9295 de um IP privado, sem pareamento
- [ps4-agent/AUTORUN-DESIGN.md](ps4-agent/AUTORUN-DESIGN.md) — plano de payload residente após GoldHEN, **não instalável ainda**
- [docs/LOW-LATENCY-AND-NETWORK.md](docs/LOW-LATENCY-AND-NETWORK.md) — estratégia LAN, CGNAT e atraso
- [Pesquisa de alternativas](docs/REMOTE-PLAY-RESEARCH-2026-11-15.md) — opções, limites e arquitetura recomendada
- [.github/workflows/remote-tests.yml](.github/workflows/remote-tests.yml) — CI para controles e navegação

**Importante:** o PKG atual continua sendo somente um diagnóstico HTTPS. O modelo de AutoRun não é um ELF residente e não foi aplicado ao console.

## Revisões técnicas

- **Verificação 1:** relay e botões virtuais agora liberam controles após desconexão, input parado ou perda de foco; limite de fila e testes de regressão para comandos perdidos.
- **Verificação 2:** GitHub Pages publica somente o front-end explicitamente permitido; DDP UDP 987 permite consultar o estado de **um PS4 informado na LAN**, sem escanear redes ou acordar o console. CLI e testes em `relay/`.
- Essas verificações são **automatizadas/simuladas**. A instalação e execução no PS4 físico ainda não foram confirmadas.

## Próximo passo: conexão nativa no PS4

Auditar o agente e o transporte nativo, validar sua inicialização e permanência no console e então integrar mídia e comandos sem depender de clientes ou pontes externas.


## Validação

A pipeline [Build PS4 Probe](https://github.com/CT7-BX/BX-REMOTE-PLAY/actions/workflows/ps4-build.yml) compila `eboot.bin`, gera PKG de diagnóstico e valida os hashes do pacote. O artefato é publicado para **teste de hardware**, não como Remote Play funcional.


```sh
node --test remote/tests/*.test.cjs
```

A leitura do DualShock 4 depende do navegador; validar fisicamente no Safari do iPhone e no MacBook.

## Próximos marcos

1. Testar leitura real de botões e analógicos nos dispositivos.
2. Investigar captura de vídeo/áudio e entrada de controles no PS4 com GoldHEN.
3. Implementar um agente PS4 ou gateway Remote Play com sessão autenticada e transporte de mídia.
4. Criar sinalização/relay seguro, necessário para conexão entre redes em cenários como CGNAT.
5. Validar ponta a ponta controle e vídeo no iPhone e MacBook.

O **GitHub Pages** hospeda apenas o front-end; não substitui o servidor de relay e não permite conexão direta automática ao PS4.

## Host de desbloqueio — separado

O host de desbloqueio é um projeto distinto:
[CT7-BX/BX-CT7.github.io](https://github.com/CT7-BX/BX-CT7.github.io).

Este repositório não publica nem executa cargas de desbloqueio. O host separado não é alterado pelas mudanças deste projeto.

Histórico: [CHANGELOG.md](CHANGELOG.md).

### Preparação de credenciais para teste físico

Há um gerador local que cria um par de configurações privadas para PS4 e backend, sem embutir segredos no aplicativo: [Guia da prova de vínculo](native-pair/README.md). Nenhuma chave é registrada no repositório e nenhum serviço remoto é implantado automaticamente.

### Primeiros testes físicos

Use o [roteiro de testes no PS4 e no iPhone/Mac](docs/FIRST-HARDWARE-TESTS.md) para testar primeiro o PKG de diagnóstico HTTPS e depois o PKG de pareamento experimental. A interface tem checklist e relatório local sem credenciais; nenhum vídeo do console foi transmitido ou validado ainda.

## Servidor BX-REMOTE-LINK experimental (Cloudflare)

Um Worker **separado** chamado `bx-remote-link` foi implantado no Cloudflare, com armazenamento durável para código de pareamento HTTP. O site agora sugere seu endereço automaticamente; o Worker não oferece controle remoto nem mídia. **Ainda não há credencial privada de console instalada no Worker**, portanto o pareamento permanece bloqueado até que o titular da conta configure o Secret `BX_RELAY_CONSOLE_TOKEN` e use o mesmo segredo no PKG PS4. Veja [cloudflare/README.md](cloudflare/README.md) para o passo manual; a URL pública ainda necessita de teste direto. O BX-HEN não foi alterado.

### Usar o servidor HTTPS para pareamento (ajuste de interface)

O formulário **Vincular PS4 — conexão experimental** agora já sugere a URL HTTPS do BX-REMOTE-LINK, em vez de um WSS inexistente. Além de mensagens claras sobre segredo não configurado, o Worker retorna HTTP 503 quando um código é solicitado sem o segredo do PS4 e bloqueia requisições HTTP em texto claro. O relay WSS simulado continua compatível. O serviço continua sem vídeo, áudio ou controle real: [procedimento do Cloudflare](cloudflare/README.md).

### Melhorias no primeiro pareamento (interface 0.8)

O painel de vínculo agora oferece um guia de três passos, consulta o servidor automaticamente uma vez quando aberto, aceita colar um PIN de oito dígitos com espaços ou hífens e mostra o tempo restante para a aprovação. A tela diferencia claramente servidor ainda sem segredo, código inválido e confirmação apenas HTTP. O backend limita também tentativas erradas distribuídas entre vários endereços. **Ainda não há serviço residente nem vídeo/áudio ou controle remoto real do PS4.**

### Correção da primeira abertura — Pair Test v0.13

A v0.12 mostrou a notificação de falta de arquivo no PS4 físico e depois fechou com erro. O código encerrava com status não-zero em falhas esperadas. Na v0.13, a falta de configuração oferece 2 minutos para copiar o `.cfg` por FTP, **X para tentar novamente e OPTIONS para sair**; erros de configuração/rede registram o estágio sem término não-zero. Não habilita transmissão de jogos. Veja [guia do PKG](native-pair/README.md).

### Verificação automática de novas versões no PKG (v0.15)

Ao iniciar com uma configuração HTTPS válida, o app PS4 verifica uma vez o canal público de versão `remote/update.txt` e mostra na TV um aviso de atualização quando houver uma versão mais recente. O manifesto é publicado junto com o lançamento validado no GitHub Releases, sem token privado. **Não há instalação automática silenciosa:** atualizar o PKG ainda exige a instalação do novo arquivo pelo usuário; BGFT/AppInstUtil e atualização do app durante sua execução não foram validados em hardware. Consulte [native-pair/README.md](native-pair/README.md).
