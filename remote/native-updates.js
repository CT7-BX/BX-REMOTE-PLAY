/* Native Remote Play update discovery.
 * Automatically checks the official GitHub Releases feed. A web page cannot
 * install or overwrite a PS4 PKG: no remote-install API exists here.
 * Allow only BRPM00002 assets with their server-provided SHA-256 digest.
 */
(function(root,factory){
  'use strict';
  const api=factory();
  if(typeof module==='object'&&module.exports)module.exports=api;
  if(root)root.BXNativeUpdates=api;
})(typeof globalThis==='object'?globalThis:this,function(){
  'use strict';
  const repo='CT7-BX/BX-REMOTE-PLAY';
  const pkg='IV0000-BRPM00002_00-BXNATIVESTREAM01.pkg';
  const base='https://github.com/'+repo+'/releases/download/';
  const releaseApi='https://api.github.com/repos/'+repo+'/releases?per_page=20';
  function safeRelease(record){
    if(!record||typeof record!=='object'||record.draft||!record.prerelease)return null;
    const tag=record.tag_name;
    if(typeof tag!=='string'||!/^beta-20[2-9][0-9]-(?:0[1-9]|1[0-2])-(?:0[1-9]|[12][0-9]|3[01])-r[1-9][0-9]*$/.test(tag))return null;
    if(!Array.isArray(record.assets))return null;
    const matches=record.assets.filter(x=>x?.name===pkg);
    if(matches.length!==1)return null;
    const a=matches[0],expected=base+tag+'/'+pkg;
    if(a.browser_download_url!==expected||typeof a.digest!=='string'||!/^sha256:[0-9a-f]{64}$/.test(a.digest))return null;
    if(!Number.isSafeInteger(a.size)||a.size<4096||a.size>64*1024*1024)return null;
    if(typeof record.published_at!=='string'||!/^20\d\d-\d\d-\d\dT/.test(record.published_at))return null;
    return Object.freeze({tag,sha256:a.digest.slice(7),bytes:a.size,downloadUrl:expected,
      releaseUrl:'https://github.com/'+repo+'/releases/tag/'+tag,
      publishedAt:record.published_at});
  }
  function latest(list){
    if(!Array.isArray(list))throw Error('releases_invalid');
    const valid=list.map(safeRelease).filter(Boolean);
    valid.sort((a,b)=> b.publishedAt.localeCompare(a.publishedAt)||b.tag.localeCompare(a.tag));
    if(!valid.length)throw Error('no_verified_pkg');
    return valid[0];
  }
  async function check(fetcher,signal){
    const request=fetcher||fetch;
    let response;
    try{response=await request(releaseApi,{method:'GET',credentials:'omit',cache:'no-store',
      redirect:'follow',referrerPolicy:'no-referrer',signal,
      headers:{'Accept':'application/vnd.github+json'}});}
    catch(e){if(signal?.aborted)throw Error('cancelled');throw Error('releases_network');}
    if(!response||response.status!==200)throw Error('releases_http');
    return latest(await response.json());
  }
  return Object.freeze({repo,pkg,releaseApi,safeRelease,latest,check});
});
(function(){
  'use strict';
  if(typeof document==='undefined'||!globalThis.BXNativeUpdates)return;
  const $=id=>document.getElementById(id),root=$('nativeUpdatePanel'),
    text=$('nativeUpdateStatus'),hash=$('nativeUpdateHash'),link=$('nativeUpdateDownload'),
    release=$('nativeUpdateRelease'),checkButton=$('nativeUpdateCheck');
  if(!root||!text||!hash||!link||!release||!checkButton)return;
  let controller=null,lastChecked=0;
  async function refresh(){
    if(controller)controller.abort();
    controller=new AbortController();
    const own=controller;checkButton.disabled=true;
    text.textContent='Verificando automaticamente a última beta no GitHub…';
    const timer=setTimeout(()=>own.abort(),9000);
    try{
      const data=await globalThis.BXNativeUpdates.check(null,own.signal);
      if(controller!==own||own.signal.aborted)return;
      link.href=data.downloadUrl;link.hidden=false;
      release.href=data.releaseUrl;release.hidden=false;
      hash.textContent=data.sha256;
      text.textContent='Última beta encontrada: '+data.tag+
        '. Download oficial disponível com SHA-256 publicado. A instalação no PS4 exige um instalador compatível no console.';
      lastChecked=Date.now();
    }catch(error){
      if(controller!==own)return;
      text.textContent='Verificação automática indisponível ('+(error.message||'erro')+
        '). Nenhum pacote será instalado sem confirmação e verificação.';
      link.hidden=true;release.hidden=true;hash.textContent='Não disponível';
    }finally{
      clearTimeout(timer);
      if(controller===own){controller=null;checkButton.disabled=false;}
    }
  }
  checkButton.addEventListener('click',()=>{void refresh();});
  if(document.readyState==='loading')document.addEventListener('DOMContentLoaded',()=>{void refresh();},{once:true});
  else void refresh();
  window.addEventListener('pageshow',()=>{if(Date.now()-lastChecked>60*60*1000)void refresh();});
  window.addEventListener('pagehide',()=>{if(controller){controller.abort();controller=null;}});
})();
