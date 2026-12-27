/* Minimal PS4 pairing input validation. No controller, gamepad or media code. */
(function(root,factory){
  "use strict";
  const api=factory();
  if(typeof module==="object"&&module.exports)module.exports=api;
  if(root)root.BXPairCore=api;
})(typeof globalThis==="object"?globalThis:this,function(){
  "use strict";
  function validRelayEndpoint(raw){
    let url;try{url=new URL(raw);}catch{return null;}
    const local=["localhost","127.0.0.1","[::1]"].includes(url.hostname);
    if(url.protocol!=="wss:"&&!(local&&url.protocol==="ws:"))return null;
    if(url.pathname!=="/v1/link"||url.search||url.hash||url.username||url.password)return null;
    return url.href;
  }
  function validPairingServer(raw){
    if(typeof raw!=="string"||raw.length>240)return null;
    let url;try{url=new URL(raw.trim());}catch{return null;}
    if(url.search||url.hash||url.username||url.password)return null;
    if(url.pathname!=="/"&&url.pathname!=="/v1/link")return null;
    const local=["localhost","127.0.0.1","[::1]"].includes(url.hostname);
    let ws;
    if(url.protocol==="https:"||(local&&url.protocol==="http:")){
      const protocol=url.protocol;
      url.protocol=protocol==="https:"?"wss:":"ws:";
      url.pathname="/v1/link";ws=validRelayEndpoint(url.href);
    }else ws=validRelayEndpoint(url.href);
    if(!ws)return null;
    const api=new URL(ws);api.protocol=api.protocol==="wss:"?"https:":"http:";api.pathname="/";
    return Object.freeze({apiBase:api.origin,controlEndpoint:ws});
  }
  function normalizePairingCode(raw){
    if(typeof raw!=="string"||raw.length>32)return null;
    const code=raw.replace(/[\s-]/g,"");
    return /^[0-9]{8}$/.test(code)?code:null;
  }
  return Object.freeze({validRelayEndpoint,validPairingServer,normalizePairingCode});
});
