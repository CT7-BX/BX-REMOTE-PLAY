# Estado de compilação — BX-REMOTE-PLAY

Este documento acompanha a compilação integral da integração nativa experimental. Não representa aprovação para uso estável.

## Alteração R6 em validação (27/12/2026)

- A trava do instalador/transporte foi substituída por criação/remoção atômica de diretório (`mkdir`/`rmdir`) para evitar depender de locks consultivos no `/data` do PS4.
- Marcadores antigos só são recuperados automaticamente quando a data comprova que são de um boot anterior; marcadores atuais/desconhecidos continuam protegidos.
- A workflow desta PR precisa passar novamente. Mesmo com build verde, a instalação ainda precisa ser testada no PS4 físico.

## Componentes que a workflow compila

- Payload PS4 stream v16 (ELF) e instalador BRPM00002 v0.06 (PKG).
- Payload PS4 direto v11 (ELF), separado do modo stream.
- Cliente web v17 em WASM, com os arquivos de origem correspondentes e licença do projeto upstream.
- Testes de protocolo, filas, recuperação, relay e navegador.

## Como interpretar os resultados

- **Build verde** significa que os artefatos foram compilados e passaram nas verificações automatizadas da workflow.
- **PKG validado** significa que a ferramenta de empacotamento aceitou a estrutura; não significa que o instalador foi executado em um PS4.
- **Teste de navegador/fixture** não substitui uma sessão real no console.
- O cliente WASM é compilado a partir do projeto upstream Chiaki-NG-Web, fixado por commit e incluído no pacote do cliente com a licença e o arquivo de fontes correspondentes. Não é necessário instalar um aplicativo Chiaki separado no iPhone, mas a implementação de protocolo do cliente tem essa origem.
- O modo stream usa o relay BX configurado para a sessão; não deve ser descrito como conexão direta PS4→iPhone.
- Os modos stream v16 e direto v11 são alternativas. Não iniciar os dois simultaneamente.

## Critérios ainda dependentes de PS4 físico + Safari no iPhone

1. Instalação e inicialização do PKG/serviço.
2. Registro da sessão com a configuração privada correta.
3. Imagem real em movimento e estabilidade de quadros.
4. Áudio audível e sincronizado.
5. Comandos de controle respondendo dentro do jogo.
6. Reconexão após perda de rede e sessão prolongada.
7. Compatibilidade real com Safari/iOS e rede usada.

Até que todos os critérios sejam verificados em hardware, vídeo, áudio, controle e estabilidade permanecem **não validados ponta a ponta**. Não compartilhar senha PSN, PIN, token, chave ou arquivos de configuração privada.

## Workflow

A compilação completa é executada por `.github/workflows/native-transport.yml` em pushes relevantes para `native-transport/` e `wasm-client/`. Os artefatos ficam anexados à execução do GitHub Actions como beta experimental, sem substituir automaticamente uma release pública já existente.
