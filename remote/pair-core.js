/* Minimal HTTPS pairing validation for the PS4 Native dashboard. */
(function(root,factory){
  "use strict";
  const api=factory();
  if(typeof module==="object"&&module.exports)module.exports=api;
  if(root)root.BXPairCore=api;
})(typeof globalThis!=="undefined"?globalThis:this,function(){
  "use strict";
  function validPairingServer(raw){
    if(typeof raw!=="string"||raw.length>240)return null;
    let url;try{url=new URL(raw.trim());}catch{return null;}
    if(url.search||url.hash||url.username||url.password)return null;
    if(url.pathname!=="/"&&url.pathname!=="/v1/link")return null;
    const local=["localhost","127.0.0.1","[::1]"].includes(url.hostname);
    if(url.protocol!=="https:"&&!(local&&url.protocol==="http:"))return null;
    return Object.freeze({apiBase:url.origin});
  }
  function normalizePairingCode(raw){
    if(typeof raw!=="string"||raw.length>32)return null;
    const code=raw.replace(/[\s-]/g,"");
    return /^[0-9]{8}$/.test(code)?code:null;
  }
  return Object.freeze({validPairingServer,normalizePairingCode});
});
