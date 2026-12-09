# BX-REMOTE-PLAY — Beta pública experimental (08/12/2026)

## Atualização R4 — central de diagnóstico e atualização

A [Beta R4](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r4) inclui um protocolo de leitura de erros locais e relatório de saúde em `/data/bx-rp-health-report.txt`. O site pode analisar o arquivo localmente e verificar automaticamente se há uma release nativa nova com URL oficial e digest publicado.

**Não há instalação automática do PKG em segundo plano no PS4.** O download pelo site não executa comandos no console. Veja os detalhes em [Health & Updates](HEALTH-OTA-R4.md).

## Atualização R3 — diagnóstico aprimorado

O [pacote R3](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r3) inclui o instalador **v0.03**, com aviso de status e saída para o menu PS4 após a instalação. Se ocorrer erro, consulte `/data/bx-rp-install-report.txt`; esse relatório não inclui PIN nem tokens. O cliente web distingue tela preta sem vídeo recebido de vídeo recebido sem quadro decodificado. Esses são **diagnósticos**, não uma garantia de que a transmissão ou a instalação já foi validada em seu console.

O PKG não tem uma tela de jogo. Se não retornar ao menu, pressione PS e feche o app. Não execute duas instâncias do payload nem distribua as chaves do relay.

## Atualização R2 — recomendada para novos testes

**[Release R2](https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/tag/beta-2026-12-08-r2)**: PKG BRPM00002 v0.02 inclui stream v16 com guarda contra instâncias duplicadas e recuperação segura de bloqueio após queda/reboot. O cliente v17 e modo direto v11 continuam experimentais. Ao atualizar do v15, reinicie normalmente o PS4, instale o PKG R2, feche o instalador e inicie o arquivo `/data/payloads/bx-rp-transport.elf` uma vez. A tela do cliente hospedado pode ainda mostrar texto da beta anterior; o relatório no PS4 deve indicar `build=v16` após iniciar a atualização.

Não apague arquivos de bloqueio se um serviço pode estar ativo. Para verificar falhas de inicialização, consulte `/data/bx-rp-transport-guard.txt` e `/data/bx-rp-transport-report.txt`. O serviço evita sobrescrever o relatório de uma instância em funcionamento. Não envie configurações, PINs ou segredos.

A beta R2 requer teste em console físico. Se o site ainda mostrar “PS4 não respondeu”, primeiro confira `build=v16` e as fases de diagnóstico. **Não marque a correção como validada somente porque o CI passou.**

---

> **BETA / NÃO É VERSÃO ESTÁVEL.** Uma compilação aprovada pelo GitHub Actions não garante que o software funcione no PS4 físico. Não é um produto oficial Sony/PlayStation.

## O que está disponível nesta beta

- **Cliente web v17**: registro de dispositivo, H.264, áudio PCM, controles virtuais e gamepad; perfis de qualidade com tentativa de 60 fps e recuperação experimental de quadros.
- **Serviço PS4 v15**: candidato experimental de transporte nativo com conexão de saída via relay, separado do BX-HEN.
- **Modo direto v11**: somente na mesma rede, em teste, e exige **payload diferente** do v15. Não execute dois payloads de transporte simultaneamente.
- **Instalador PS4 BRPM00002**: instala componentes do transporte, mas o serviço ainda exige inicialização consciente e configuração privada. Não é uma solução automática de um toque.
- **Modo pela internet**: depende de conectividade, relay e configuração; não é garantia de funcionamento em todas as redes.

**Limitações não resolvidas/sem comprovação suficiente:** firmware/GoldHEN variados, ausência de CE-34878-0 em todas as situações, qualidade de áudio em diferentes dispositivos, 60 fps constantes, latência de ponta a ponta, modo direto em Safari, reconexão em todos os cenários, atualização automática do PKG e testes prolongados com vários consoles. Não anunciar como 100% funcional.

## Downloads e proveniência

Os executáveis experimentais são gerados pelos workflows `.github/workflows/native-transport.yml` e incluem hash e código-fonte correspondente.

- Código-fonte: [branch experimental](https://github.com/CT7-BX/BX-REMOTE-PLAY/tree/feat/native-remoteplay-transport).
- [Execução CI com testes aprovados (18/11/2026)](https://github.com/CT7-BX/BX-REMOTE-PLAY/actions/runs/44300184016) — download de artefatos `bx-native-remoteplay-transport-untested`, `bx-native-payload-sdk-build` e `bx-real-remoteplay-wasm-experimental`.
- [Página web do cliente experimental](https://bx-native-stream.4rt949zpj8.workers.dev/) — a disponibilidade atual deve ser confirmada pelo organizador antes de divulgar.
- [Registro da implementação experimental (PR #60)](https://github.com/CT7-BX/BX-REMOTE-PLAY/pull/60).

**Não distribua arquivo .cfg preenchido, tokens privados, Account-ID, PIN, registro exportado nem informações da conta PSN.** Só compartilhe binários, hashes, fontes e instruções públicas. A versão de diagnóstico `pair-test-v0.25` **não** é o mesmo instalador de transporte.

## Importante: o relay hospedado não é multiusuário

A interface web é pública, mas **as sessões de jogo continuam protegidas** por `BX_CONSOLE_KEY` e `BX_PLAYER_KEY`. O relay atual usa uma única sala lógica `owner-console`, com chaves globais de um proprietário; ele **não é uma plataforma multitenant para todos conectarem seus PS4s ao mesmo servidor**.

**Não compartilhe a chave de jogador do proprietário com testadores públicos.** O acesso aberto à página não autoriza usar a sessão do console do dono do serviço. Para testes com outros consoles, cada participante precisa de credenciais e ambiente de relay isolados, ou de um fluxo de convites individualizado que ainda não foi implementado. Não publique essas credenciais em comentários, issues, lives ou vídeos.

Por isso, esta distribuição é **uma beta técnica pública com binários e código-fonte**, não uma promessa de conexão imediata para qualquer usuário sem configuração.

## Condições para participação e segurança

- Faça backup dos dados de jogos e das configurações importantes antes de testar software experimental.
- Teste exclusivamente em seu próprio console ou com autorização do dono.
- Não envie senha PSN nem credenciais a sites de terceiros. Este cliente não deve pedir sua senha PSN.
- Evite usar o app para sessões importantes ou tarefas em que uma desconexão possa causar perda de dados.
- A beta não exige modificar o BX-HEN e não oferece desbloqueio do console.
- Para parar, desconecte pelo cliente; consulte [parada e recuperação](../native-transport/README.md). O PS4 deve continuar ligado, com serviço ativo; não há wake/suspensão garantidos.
- Se o console congelar ou apresentar CE-34878-0, interrompa o teste e registre somente informações de diagnóstico sem segredos.

## Roteiro de aprovação antes de chamar de estável

| Verificação | Situação pública |
|---|---|
| Compilação do PKG/ELF, cliente WASM e testes automatizados | Aprovados na execução CI vinculada acima; não equivalem a teste de hardware |
| Inicialização do payload v15 sem crash | Requer confirmação no PS4 de cada testador |
| Registro e vídeo real do PS4 | Relato limitado anterior; v17 ainda não validado fisicamente |
| Áudio audível e controle real em jogo | Necessitam validação em diferentes aparelhos |
| LAN e rede externa móvel (4G/5G) | Necessitam confirmação por rede/dispositivo |
| Modo direto v11 no Safari | Experimental, não validado como opção geral |
| Longa sessão/reconexão/estabilidade | Não validado de forma suficiente |
| OTA instalando atualização do PKG sem problemas | Não validado fisicamente |

## Como relatar bugs

Abra uma [issue](https://github.com/CT7-BX/BX-REMOTE-PLAY/issues/new) com:
1. Versão do PS4 e, se aplicável, versão do ambiente homebrew.
2. Arquivo/payload usado (v15/v13/v11), versão cliente (v17), navegador e aparelho.
3. Rede LAN ou móvel, opção relay ou direto, qualidade selecionada.
4. Passos para reproduzir, comportamento esperado, comportamento visto e mensagem/código de erro.
5. Métricas visíveis (FPS, quadros perdidos, RTT) e se o jogo tinha áudio e controles reais.

**Nunca** cole tokens, chaves, PINs, IP público, `.cfg`, dados de registro, dados de conta ou arquivos de credenciais numa issue. Se houver log, confira e remova dados privados antes de anexá-lo.

## Critério de publicação

A designação correta é **beta experimental / hardware não homologado** até confirmação de testes reais e repetidos. Uma release de GitHub deve usar `prerelease` e não substituir a versão de diagnóstico identificada como tal. Se o CI falhar, não publique um binário novo como se tivesse sido validado.
