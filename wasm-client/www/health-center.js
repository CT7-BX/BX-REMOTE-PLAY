/* BX repair assistant — local-only report analysis.
 * This module never uploads a report, credential or private endpoint.
 * No arbitrary repair commands: only documented known-safe suggestions.
 */
(function(root,factory){
  'use strict';const api=factory();
  if(typeof module==='object'&&module.exports)module.exports=api;
  if(root)root.BXHealthCenter=api;
})(typeof globalThis==='object'?globalThis:this,function(){
  'use strict';
  const fixes=Object.freeze({
    session_active:'Transporte ativo. Teste vídeo e controles. Se a tela estiver preta, verifique os contadores de pacotes e decodificação.',
    relay_idle:'Relay conectado, aguardando sessão. Confira o cliente e o registro salvo.',
    wss_connected:'Canal de transporte aberto. Verifique se o cliente cria uma sessão.',
    already_running:'Existe um serviço BX ativo. Não inicie outro payload nem apague o marcador.',
    already_running_or_stale_lock:'Bloqueio legado. Reinicie o PS4 normalmente e confirme que o serviço antigo não ficou ativo.',
    legacy_lock_needs_restart:'Marcador antigo. Reinicie normalmente e confira o serviço antes de tentar novamente.',
    configuration_required:'Configuração necessária. Verifique o arquivo privado no PS4. Não compartilhe senhas, PIN ou tokens.',
    wss_connect_retry:'Falha ao ligar ao relay. Confira a conexão de rede do PS4 e o endereço configurado, sem expor credenciais.',
    wss_disconnected:'Transporte perdeu conexão. Verifique a rede e tente reiniciar uma única instância.',
    network_retry:'Rede não inicializada. Verifique a conexão no PS4.',
    stream_ack_timeout:'O relay não confirmou pacotes a tempo. Encerre a sessão e tente uma única reconexão.',
    bridge_backpressure:'Fila de transporte sobrecarregada. Encerre a sessão e reduza a qualidade de vídeo para testar.',
    invalid_stream_response:'Resposta inválida do transporte. Encerre a sessão e reúna um novo relatório.',
    installed:'Instalação do ELF concluída. O instalador não inicia o serviço automaticamente.',
    transport_already_running:'Instalação bloqueada: serviço já ativo. Feche-o antes de atualizar.',
    payload_missing_in_pkg:'O pacote não contém o ELF esperado. Não force a instalação. Baixe o PKG oficial novamente.',
    payload_invalid_or_incomplete:'ELF incompleto/inválido. Não execute; descarte este arquivo e use um pacote íntegro.',
    copy_or_sync_failed:'Falha de leitura/escrita. Confira o armazenamento livre e o relatório local sem apagar seus registros.',
    temporary_file_unavailable:'Não foi possível criar o arquivo temporário. Confira armazenamento e permissões.',
    atomic_rename_failed:'Não foi possível concluir a instalação. O ELF antigo foi preservado.',
    payload_directory_unavailable:'A pasta de payloads não pôde ser criada. Confira o ambiente homebrew.',
    guard_filesystem_error:'Falha no bloqueio do serviço. Não force duas instâncias; preserve o relatório.',
    launch_installed_payload_once_then_check_transport:'Instalação concluída; inicie o serviço uma única vez pelo LaunchPad e confira o relatório de transporte.'
  });
  function parse(text){
    if(typeof text!=='string'||text.length>8192)throw Error('invalid_report');
    const allowed=new Set(['phase','status','code','action','build','status_code','error_code','version','install_status']);
    const fields=Object.create(null);
    for(const line of text.split(/\r?\n/)){
      const i=line.indexOf('=');
      if(i<=0)continue;
      const key=line.slice(0,i),val=line.slice(i+1);
      if(!allowed.has(key)||!/^[-A-Za-z_0-9]{1,64}$/.test(val))continue;
      if(!Object.hasOwn(fields,key))fields[key]=val;
    }
    const current=fields.status||fields.phase||fields.action||'unknown';
    let action=fixes[current]||'Erro não reconhecido. Preserve os dados e envie somente um relatório sem credenciais para análise.';
    if(fields.status_code==='0')action=fixes.installed;
    return Object.freeze({phase:fields.phase||null,build:fields.build||null,
      status:current,installCode:fields.status_code||fields.install_status||null,
      recognized:Boolean(fixes[current]),action});
  }
  return Object.freeze({parse});
});
(function(){
 'use strict';
 if(typeof document==='undefined'||!globalThis.BXHealthCenter)return;
 const file=document.getElementById('healthLogUpload'),out=document.getElementById('healthLogAnalysis');
 if(!file||!out)return;
 file.addEventListener('change',async()=>{
   try{
     const selected=file.files?.[0];
     if(!selected||selected.size>8192)throw Error('too_large');
     const data=globalThis.BXHealthCenter.parse(await selected.text());
     out.textContent='Estado: '+data.status+(data.build?' · Build: '+data.build:'')+
       '. Orientação: '+data.action+
       ' Análise feita somente neste navegador, sem envio do relatório.';
   }catch{
     out.textContent='Relatório ausente, inválido ou grande demais. Aceitos apenas textos de diagnóstico BX com até 8 KB.';
   }finally{file.value='';}
 });
})();
