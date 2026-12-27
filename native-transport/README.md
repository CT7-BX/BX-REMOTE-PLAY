# BX Native Transport — PKG, payload e navegador

Objetivo: PS4 → iPhone/Android na LAN e pela internet, sem PC/Mac ou celular
em casa como ponte. O PKG instala um processo separado que encaminha o
Remote Play nativo do console. Não captura a GPU nem altera BX-HEN.

## Abrir o player pelo BX-REMOTE-PLAY

A página principal do BX-REMOTE-PLAY é a central de preparação. O botão **Abrir Player BX Native** abre o cliente de transmissão oficial do próprio projeto em:

`https://bx-native-stream.4rt949zpj8.workers.dev/`

O player é aberto em navegação principal, não dentro de um iframe. O Worker entrega os cabeçalhos COOP/COEP necessários para o cliente WebAssembly isolado e o decodificador de vídeo do navegador. O cliente inclui o player Chiaki-NG WebAssembly, decodificação de vídeo e áudio e controles físicos/virtuais. Não é necessário instalar Chiaki, PXPlay ou outro aplicativo de terceiros.

No player BX, a configuração é feita uma vez por aparelho: informar a chave privada de jogador, conectar ao payload do PS4, registrar o Uso remoto com o Account-ID Base64 e o PIN de oito dígitos e então usar **Jogar**. O registro e a chave ficam no armazenamento privado daquele navegador; não os publique nem os envie em capturas de tela.

**Importante:** a presença do player e do Worker publicado não comprova que um PS4 específico esteja conectado. A imagem real só aparece quando o payload BX correto está ativo, a configuração privada corresponde e o registro Remote Play do console é válido. O teste final ainda precisa ser feito com um PS4 real.

## Beta R5 — agente residente automático (26/12/2026)

O instalador BRPM00002 **v0.05** agora registra o ELF do BX na seção
`[AutoRun]` de `/data/GoldHEN/payloads.ini`, preservando as outras entradas
e gravando o arquivo de forma atômica. Assim, depois de ativar o GoldHEN, o
agente é iniciado pelo LaunchPad/AutoRun como processo separado. **Fechar o
PKG não encerra o agente**: o instalador termina e o ELF residente mantém sua
própria conexão e rotina de reconexão.

A instalação do AutoRun é feita pelo PKG BRPM00002 e não inicia o ELF na mesma
hora. Para a primeira ativação, inicie o ELF uma vez pelo LaunchPad ou reative
o GoldHEN/reinicie o console após instalar. A partir daí, o AutoRun tenta
iniciá-lo após cada ativação do HEN. O agente ainda depende de PS4 ligado,
GoldHEN ativo, configuração privada válida e rede disponível. Não funciona
com o console desligado nem implementa wake/suspensão.

Para desativar, remova somente a linha
`/data/payloads/bx-rp-transport.elf = 1` da seção `[AutoRun]` em
`/data/GoldHEN/payloads.ini`; para parar a instância atual, use o mecanismo
de parada documentado abaixo. Não apague outras entradas do GoldHEN.

**Ainda precisa de validação física:** a alteração foi feita no código-fonte,
mas a compilação OpenOrbis/PKG e a execução real após fechar o PKG precisam ser
confirmadas no PS4. AutoRun depende da versão instalada do GoldHEN.

## Atualização Beta R4 — diagnóstico local e protocolo de reparo (08/12/2026)

O instalador BRPM00002 **v0.04** passa a ler os relatórios locais do transporte, da trava e da instalação para gerar `/data/bx-rp-health-report.txt`. O arquivo mostra um código e uma ação segura sugerida, sem chaves ou logs completos. O site oferece análise local desse arquivo e procura automaticamente a release nativa mais recente (sem instalar no console).

**O reparo não é universal.** A R4 recupera apenas arquivos temporários do BX e falhas previamente identificadas; não executa comandos arbitrários recebidos do servidor e não altera os arquivos de conta. O AutoRun do agente residente foi acrescentado na R5; atualização automática do PKG continua pendente e a permanência do agente requer teste físico. Consulte [protocolo e limitações](../docs/HEALTH-OTA-R4.md).

## Atualização Beta R3 — instalador de diagnóstico (08/12/2026)

O novo PKG **BRPM00002 v0.03** instala o mesmo stream **v16** da R2. O instalador R2 mostrava uma mensagem genérica e permanecia aberto com a tela preta. O R3 informa a causa, grava em `/data/bx-rp-install-report.txt` os campos `status`, `status_code`, `os_error` e `bytes` (sem credenciais) e tenta voltar para a tela inicial do PS4 após a notificação. Se o retorno não funcionar no console, pressione PS e feche o app pelo menu. **A tela do PKG não é a transmissão do jogo.**

Códigos: 0 = instalado; 1 = ELF ausente no pacote; 2 = ELF inválido/incompleto; 3 = ELF maior que o limite; 4 = arquivo temporário indisponível; 5 = falha ao copiar; 6 = falha na substituição atômica; 7 = pasta de payloads inacessível; 8 = serviço já ativo; 9 = marcador antigo que precisa de reinício e inspeção; 10 = problema no bloqueio do arquivo. A atualização mantém o ELF antigo se a cópia não concluir.

A correção também deixa de confiar no tamanho de `struct stat` retornado pelo OpenOrbis para reconhecer o marcador. O bloqueio v16 continua conservador: nunca sobrescreva payload ativo; caso apareça código 8 ou 9, reinicie o PS4 normalmente e confirme o estado do serviço antes de tentar novamente. Não apague registro, PIN ou chaves para resolver erro de instalação.

Se a **tela preta for no iPhone** depois de iniciar uma sessão, confira o contador de vídeo e a nova mensagem de diagnóstico do cliente: nenhuma unidade H.264 recebida = problema de transporte; pacotes recebidos sem quadro = possível problema de decodificação, sessão ou origem de vídeo. A distinção ainda não substitui logs do console e testes físicos.

## Atualização Beta R2 — payload v16 e PKG v0.02 (08/12/2026)

A beta R2 corrige a origem do relatório `already_running_or_stale_lock`: o v15 criava um marcador vazio `/data/bx-rp-transport.running` que podia sobreviver a reinicializações. O **v16** adota um bloqueio de arquivo mantido pelo processo (`fcntl`), liberado pelo sistema após queda/reboot; tentativas duplicadas não sobrescrevem o relatório da instância em execução. O instalador **BRPM00002 v0.02** embute o stream v16 e usa o mesmo bloqueio para não substituir o ELF ativo. Nenhum registro do celular, token ou configuração privada é apagado.

**Migração segura do v15:** (1) desligue/reinicie o PS4 normalmente, (2) instale o novo PKG R2, (3) feche o PKG e inicie `/data/payloads/bx-rp-transport.elf` **uma vez** pelo LaunchPad; (4) confira no relatório `build=v16` e `phase=wss_connected`, `relay_idle` ou `session_active`. Se preferir carregar o ELF separado, use `bx-rp-stream-v16.elf` no lugar do anterior. O instalador apaga o marcador de parada apenas depois de instalação bem-sucedida. **Não execute o novo ELF junto do antigo v15 ou do modo direto v11.**

Se um arquivo vazio criado pela versão antiga ainda parecer pertencer à inicialização atual, o v16 **não assume que ele é órfão** e recusa iniciar, para não haver duas instâncias. Ele o recupera automaticamente apenas quando a data do arquivo indica claramente um boot anterior. Caso isso não ocorra, confirme o reinício completo e o estado do serviço antes de fazer qualquer limpeza manual.

Isto **não comprova** a correção do CE-34878-0, compatibilidade de todos os firmwares, vídeo/áudio/controle em todos os aparelhos, reconexão e estabilidade prolongada. Os testes automatizados são separados dos testes físicos.

## Implementação e evidência

- Ponte C binária interoperável com Chiaki-NG-Web, restrita a loopback TCP
  9295 e UDP 9295/9296/9297. Sem listener TCP, destinos LAN, DNS ou shell.
- Payload OpenOrbis com HTTPS de saída e envelopes sequenciados/idempotentes.
- Relay separado `bx-native-stream`, chaves distintas para console/jogador,
  ticket WebSocket de uso único e sessão de até uma hora.
- Cliente Chiaki WASM de revisão fixada, licença AGPL e fonte correspondente.
  Player BX com registro, H.264/WebCodecs, PCM/Web Audio e toque/gamepad.
- Instalador **BRPM00002**, separado do Pair Test BRPM00001. Copia apenas
  `/data/payloads/bx-rp-transport.elf`; a R5 adiciona AutoRun opcionalmente por instalação do proprietário.

Passaram testes de TCP/UDP reais em localhost, framing, destinos proibidos,
backpressure, envio parcial, repetição HTTPS sem duplicação, autenticação e
mapeamento de controles. O PKG/ELF e o cliente WASM compilaram no CI.
O player carregou em navegador e o teste no relay público transportou bytes
sintéticos WebSocket ↔ HTTPS ↔ ponte C ↔ TCP/UDP de eco no computador.
**Esse teste não usou PS4 nem comprova jogo, som ou controles no console.**

Em datas atuais do Cloudflare, mensagens binárias têm padrão Blob. O relay
fixa `binaryType='arraybuffer'` antes de accept; há regressão para esse caso.
O teste público detectou a falha antes dessa correção.

Firmware 13.52/GoldHEN é informação do usuário, não validação de compatibilidade.
Permanência do ELF durante jogos, registro local, áudio audível, Safari,
latência, recuperação e CE-34878-0 continuam dependendo de teste físico.
O transporte por lotes HTTPS pode ser limitado por RTT, banda e quotas do relay.
Nenhum plano Cloudflare foi alterado. Fonte de referência:
https://developers.cloudflare.com/workers/runtime-apis/websockets/#binary-messages

## Instalação para teste físico

1. Copiar a configuração privada `bx-rp-transport.cfg` para
   `/user/data/bx-rp-transport.cfg` no PS4. Não substituir `bx-remote-pair.cfg`.
2. Encerrar qualquer instância anterior do novo payload; instalar e abrir o
   novo PKG BRPM00002. Fechar o PKG pelo menu PS depois da notificação.
3. Na primeira instalação, iniciar `/data/payloads/bx-rp-transport.elf` pelo GoldHEN LaunchPad ou reativar o GoldHEN/reiniciar o PS4 para disparar o AutoRun. Depois disso, o agente inicia separado do PKG.
4. Abrir https://bx-native-stream.4rt949zpj8.workers.dev/ no celular e usar
   a chave de jogador do pacote privado. Não usar a chave do console no player.
5. No PS4, habilitar Uso remoto e obter o PIN em Configurações → Configurações
   de conexão do Uso remoto → Adicionar dispositivo. Registrar no player com
   esse PIN e o Account-ID Base64 da conta local. O código de vínculo BX é outro.
6. O instalador tenta mostrar esse Account-ID e gravá-lo somente em
   `/user/data/bx-rp-account-id.txt`. Não ativa ou modifica contas PS4.
7. Salvar o registro no próprio celular, iniciar a sessão e confirmar imagem
   exclusiva do PS4 em movimento, som audível e ação dos controles. Testar
   primeiro na LAN e depois com o celular em outra rede.

A arquitetura usa HTTPS de saída e não exige encaminhamento de portas do
roteador. A operação real nas redes do usuário ainda precisa ser validada.
O PS4 deve continuar ligado com o payload ativo e GoldHEN habilitado; suspensão/wake não estão implementados no transporte atual.

## Parada e recuperação

“Desconectar” encerra a sessão do relay e fecha os sockets. Para parar o processo
local, criar `/data/bx-rp-transport.stop`. Depois de fechar os recursos, o processo
fica ocioso para evitar o caminho libc de saída ainda não validado. Remover `.stop`
antes de iniciar outra instância, após encerrar a antiga.

`/data/bx-rp-transport.running` impede duas instâncias e bloqueia sobrescrever
um ELF ativo. Após reinício/crash, remover o marcador antigo somente depois de
confirmar que não existe instância rodando. Não encerrar payloads de outros projetos.

Relatório de etapa: `/data/bx-rp-transport-report.txt`, sem pacotes, chaves,
contas, PINs ou endereços privados. Revisar antes de compartilhar.

## Fonte e implantação

`wasm-client/upstream.json` fixa revisão e Emscripten; `patch-auth.py` adiciona
somente autenticação via subprotocolo. Artefatos incluem fonte modificada,
submódulos e COPYING. A licença/atribuições originais são mantidas.

`relay/worker.mjs` é independente de `cloudflare/pairing-worker.mjs`. Secrets
novos ficam na configuração privada do serviço, nunca no Git. O arquivo
`relay/assets.mjs` versionado é um placeholder: `build-assets.py` gera os assets
públicos do cliente compilado para upload via API, sem incluir credenciais.

## Correção de inicialização do LaunchPad

Na inspeção FTP do PS4 do usuário, a configuração e o ELF eram iguais aos
entregues, mas não havia relatório nem marcador de execução. “Carregou” no
LaunchPad não confirmou entrada em main(). O ELF anterior usava o CRT de app
OpenOrbis. O serviço agora usa ps4-payload-sdk v0.9 com CRT fixado em
573b4a0d0d5fa8695cfeee5f5e2f0447c550035d, que inclui suporte 13.52. O PKG
continua OpenOrbis. Apenas as declarações orbis são reutilizadas no payload;
libc, entrada, resolvedor e link são do SDK de payloads. O artefato inclui a
licença GPL e a fonte do SDK. A mudança ainda exige teste físico de inicialização.
Referência: https://github.com/ps4-payload-dev/sdk/tree/573b4a0d0d5fa8695cfeee5f5e2f0447c550035d

### Physical diagnostic v04 candidate

v03 reached `sceHttpSendRequest` on the user's PS4 but returned `0x8095f006` (invalid SSL ID), before any HTTP status. v04 links HTTP first and the modern `libSceSsl2` backend rather than SSL1, keeping all certificate verification enabled. This addresses a suspected SSL context/backend mismatch; the cause and connection fix require confirmation on that console. It does not establish registration or gameplay. The report includes the build/backend to distinguish old copies.

### Physical diagnostic v05 candidate

v04 replaced the previous invalid-ID error with `0x8095f00c` during send. v05 explicitly loads official ISRG Root X1/X2 into each HTTP context, before creating its template, and fails closed if loading fails. Both anchors were obtained from Let's Encrypt over verified HTTPS; their DER fingerprints are pinned in `tls_roots.h`. A desktop TLS connection to the configured public BX host succeeded using only those roots and hostname validation. That is not PS4 TLS validation. No certificate-ignore callback or verification-disable call is added. Report SSL detail fields are numeric and contain no credentials. Retesting the PS4 is required.

### v06 certificate-format compatibility candidate

v05 physically entered but `sceHttpsLoadCert` returned `0x8095f006`; no authenticated relay exchange occurred. v06 preserves the official pinned roots and uses CRLF PEM line endings, following the hardware-compatible serialization documented in Xyhlo/SSPI `app/NativeHttp.cs` (read-only reference; no application code copied). It reports the numeric owned SSL/HTTP context IDs and `relay_idle` after a successful no-session HTTP 200. Whether formatting causes the v05 error remains unconfirmed until hardware retest. No keys, identities or packet contents enter the report.

### v07 isolated HTTPS client

v06 physically returned invalid-ID from native `sceHttpsLoadCert` even with CRLF PEM (SSL ID 263, HTTP ID 894). v07 switches the exchange to bounded libcurl/OpenSSL from payload PacBrew v0.3.3. Native SCE HTTP code remains behind the non-default build path for diagnosis; default ELF must not import SCE HTTP/SSL. Socket bridging and BX-HEN remain unchanged.

The isolated client verifies certificates and hostname with the embedded official roots, permits HTTPS only, disables redirects/proxy discovery, limits the response to 256 KiB, and has a five-second request deadline. It resets request pointers and frees authentication headers after each poll while retaining libcurl's connection cache. Never enable verbose logging. Protocol sequence/retry handling remains in the existing transport.

`tls-dependencies.json` pins the prebuilt test bundle and its exact dependency sources. This is an experimental candidate, not a claim that these package versions have completed a production dependency/security review. CI includes the source/license archives and package recipes. Host TLS tests use synthetic data and temporary certificates: binary roundtrip, wrong CA, wrong hostname, no redirect, oversized response and header injection rejection. Hardware confirmation still required.

### v08 registration loopback wire-order correction

Physical v07 report confirms `session_active`, HTTP 200, no transport error. The player reports R01 while preparing registration search. A regression test using the actual WASM client's `sin_addr.s_addr` wire bytes (`7f 00 00 01`) reproduces a local bridge rejection before the fix. The bridge had treated a network-order address as a host-order number and accepted the reversed octets instead.

v08 requires numeric wire value `0x0100007f`, corrects DNS reply bytes and socket name/data push addresses, and rejects reversed `01 00 00 7f` as well as LAN destinations. The adapter itself still connects only to the console loopback. Updated host TCP/UDP tests derive address fields from `inet_aton` and verify return addresses. This fixes the reproduced interoperability defect; real PS4 registration remains pending.

### v09 stability candidate and external-network status

Both phone and console use outbound TLS to the public relay; the phone does not need a route to the console's private address. This supports the external-network design, but a real 4G/5G gameplay test is still required. No port forwarding or BX-HEN changes are introduced.

The current native exchange is synchronous HTTPS polling. Even on LAN, media and input traverse the relay, and each batch waits for a request/response round trip. That architecture imposes a latency/throughput cost; WebRTC with UDP/DTLS plus TURN fallback is a future transport redesign, not implemented or validated here.

v09 bounds socket draining to the remaining authenticated batch capacity instead of reading until emission overflows and closes the session. TCP bytes are split across batches; datagrams are not shortened to fit a batch remainder. Socket draining rotates its starting slot for fairness. Host tests echo a 48 KiB TCP burst through a 32 KiB per-poll budget and check every emitted packet's budget and address. Protocol/backpressure validation remains strict. Console reports add measured HTTPS poll time and batch byte counts every two seconds; these are transport measurements, not end-to-end input latency.

The player defaults to 360p/30fps at 800 kbps, with optional 540p/1500 and 720p/3000 profiles. It uses the actual Chiaki enum preset IDs (1/2/3), throttles counter rendering, and waits for a keyframe after decoder backlog instead of feeding dependent delta frames after dropping references. Tests use synthetic media/control state. Hardware stability and lag improvement remain unconfirmed until v09 is launched and compared.
