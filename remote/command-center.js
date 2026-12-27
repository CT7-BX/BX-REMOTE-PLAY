/* BX Command Center v0.33
 * Progressive enhancement; not a Remote Play implementation.
 * No credentials, pairing codes, controller state or private network access.
 * Checklists reflect user-confirmed prep only; never a connection claim.
 */
(function (root, factory) {
  "use strict";
  const core = factory();
  if (typeof module === "object" && module.exports) module.exports = core;
  if (root) root.BXCommandCenter = core;
})(typeof globalThis === "object" ? globalThis : this, function () {
  "use strict";
  const ROUTES = Object.freeze([
    Object.freeze({
      id:"native", label:"BX Native", short:"PS4 → BX", icon:"◇",
      state:"Player BX Native disponível", status:"experimental",
      description:"O streaming real do PS4 é executado no Player BX Native, parte do próprio serviço BX. Abra o player para configurar o console, registrar o Uso remoto e iniciar a transmissão.",
      steps:Object.freeze([
        "No PS4, instale o pacote BX Native e mantenha o GoldHEN ativo.",
        "Configure o arquivo privado do transporte e inicie o serviço BX residente.",
        "Abra o Player BX Native e informe sua chave de jogador.",
        "Registre o PS4 com o Account-ID Base64 e o PIN de Uso remoto; depois toque em Jogar."
      ]),action:"Abrir Player BX Native",target:"https://bx-native-stream.4rt949zpj8.workers.dev/",
      extra:"O player abre em página própria do BX para habilitar WebAssembly e decodificação de vídeo em tempo real. Não é um aplicativo de terceiros."
    })
  ]);
  const DEFAULT = "native";
  function resolveRoute(id) {
    return ROUTES.find(route => route.id === id) || ROUTES[0];
  }
  function connectionSummary({backendState, pairStatus, mediaSource, pkgVersion} = {}) {
    const status = backendState === "ok" ? "Diagnóstico BX disponível" :
      backendState === "failed" ? "Diagnóstico BX indisponível" :
        "Diagnóstico BX não verificado";
    // Do not treat a simulated relay or media attachment as native PS4.
    const approved = typeof pairStatus === "string" &&
      pairStatus.startsWith("Vínculo aprovado com o PS4 (HTTP).");
    const media = "Player BX Native disponível";
    const version = typeof pkgVersion === "string" &&
      /^v\d{1,3}\.\d{1,3}(?:\.\d{1,3})?/.test(pkgVersion)
        ? pkgVersion.match(/^v\d{1,3}\.\d{1,3}(?:\.\d{1,3})?/)[0]
        : "não consultada";
    return Object.freeze({
      backend:status,
      pairing:"Configuração do PS4 no Player BX Native",
      media,
      pkg:"PKG publicado: " + version,
      gameplay:"Abra o Player BX Native para registrar o PS4 e iniciar a imagem e o áudio."
    });
  }
  function progress(checked, total) {
    const count = Array.isArray(checked) ? checked.filter(Boolean).length : 0;
    return Object.freeze({
      count:Math.min(count,total),
      total,
      percent:total > 0 ? Math.round(Math.min(count,total)*100/total) : 0
    });
  }
  return Object.freeze({ROUTES,DEFAULT,resolveRoute,connectionSummary,progress});
});

(function () {
  "use strict";
  if (typeof document === "undefined") return;
  const $ = id => document.getElementById(id);
  const core = window.BXCommandCenter;
  const root = $("bxCommandCenter");
  const modeItems = $("bxModeOptions");
  const title = $("bxModeTitle"), description = $("bxModeDescription");
  const state = $("bxModeState"), steps = $("bxModeSteps");
  const action = $("bxModeAction"), note = $("bxModeNote");
  const progressText = $("bxModeProgress"), progressBar = $("bxProgressBar");
  const summary = $("bxLiveSummary"), checklistCopy = $("bxCopyChecklist");
  if (!root || !core || !modeItems || !title || !description ||
      !state || !steps || !action || !note || !progressText || !progressBar ||
      !summary || !checklistCopy) return;

  let selected = core.DEFAULT;
  const manual = new Map();
  let latestReport = "";
  const routeButtons = new Map();
  const make = (tag, className, content) => {
    const el = document.createElement(tag);
    if (className) el.className = className;
    if (content !== undefined) el.textContent = content;
    return el;
  };
  function readChecks() {
    return Array.from(steps.querySelectorAll('input[type="checkbox"]'),
      checkbox => checkbox.checked);
  }
  function updateProgress() {
    const current = core.progress(readChecks(),core.resolveRoute(selected).steps.length);
    progressText.textContent = current.count + " de " + current.total +
      " etapas marcadas manualmente";
    progressBar.style.width = current.percent + "%";
    progressBar.setAttribute("aria-valuenow",String(current.percent));
    manual.set(selected, readChecks());
  }
  function render(id) {
    const data = core.resolveRoute(id);
    selected = data.id;
    title.textContent = data.label;
    description.textContent = data.description;
    state.textContent = data.state;
    state.dataset.kind = data.status;
    note.textContent = data.extra;
    action.textContent = data.action;
    action.setAttribute("href",data.target);
    steps.textContent = "";
    const remembered = manual.get(data.id) || [];
    data.steps.forEach((step,index) => {
      const label = make("label","bx-step");
      const checkbox = make("input");
      checkbox.type = "checkbox";
      checkbox.checked = remembered[index] === true;
      checkbox.setAttribute("aria-label","Etapa "+(index+1)+": "+step);
      checkbox.addEventListener("change", updateProgress);
      const number = make("span","bx-step-number",String(index+1).padStart(2,"0"));
      const content = make("span","bx-step-copy",step);
      label.append(checkbox,number,content);
      steps.appendChild(label);
    });
    for (const [key,button] of routeButtons) {
      const active = key === selected;
      button.setAttribute("aria-pressed", String(active));
      button.classList.toggle("selected",active);
    }
    updateProgress();
    latestReport = "";
    const backup = $("bxChecklistFallback");
    if (backup) { backup.hidden = true; backup.value = ""; }
    const message = $("bxCopyStatus");
    if (message) message.textContent = "";
  }
  function syncStatus() {
    const health = $("pairServerStatus");
    const pair = $("pairStatus");
    const pkg = $("pkgLatestVersion");
    const info = core.connectionSummary({
      backendState:health?.dataset.bxCheck === "ok" ? "ok" :
        health?.dataset.bxCheck === "failed" ? "failed" : "unknown",
      pairStatus:pair?.textContent || "",
      pkgVersion:pkg?.textContent || "",
      mediaSource:window.BXRemotePlayer?.activeMediaSource?.() || null
    });
    const entries = [
      ["Diagnóstico", info.backend], ["Configuração",info.pairing],
      ["Player",info.media],["Pacote",info.pkg]
    ];
    summary.textContent = "";
    for (const [label,value] of entries) {
      const div=make("div","bx-state-item");
      const heading=make("strong","",label);
      const detail=make("span","",value);
      div.append(heading,detail);
      summary.appendChild(div);
    }
    $("bxGameplayWarning").textContent=info.gameplay;
  }
  for(const data of core.ROUTES) {
    const button=make("button","bx-mode-tab");
    button.type="button";
    button.dataset.mode=data.id;
    button.setAttribute("aria-pressed",String(data.id===selected));
    button.setAttribute("aria-label",data.label+", "+data.state);
    button.append(make("span","bx-mode-icon",data.icon),
      make("strong","",data.label),make("small","",data.short));
    button.addEventListener("click",()=>render(data.id));
    modeItems.appendChild(button);
    routeButtons.set(data.id,button);
  }
  render(selected);
  syncStatus();
  checklistCopy.addEventListener("click",async()=>{
    const data=core.resolveRoute(selected);
    latestReport=[
      "BX-REMOTE-PLAY · Preparação "+data.label,
      ...data.steps.map((v,index)=>{
        const checked=readChecks()[index]===true?"[x]":"[ ]";
        return checked+" "+v;
      }),
      data.extra,
      "Marcações feitas pelo usuário; não são testes ou conexões comprovadas.",
      "Nenhum PIN, token, endereço do PS4 ou credencial coletado."
    ].join("\n");
    try {
      if(typeof navigator.clipboard?.writeText!=="function")
        throw Error("clipboard_unavailable");
      await navigator.clipboard.writeText(latestReport);
      $("bxCopyStatus").textContent="Checklist copiado sem credenciais.";
    }catch{
      const backup=$("bxChecklistFallback");
      backup.value=latestReport;
      backup.hidden=false;
      backup.focus();
      backup.select();
      $("bxCopyStatus").textContent="Copie o checklist selecionado.";
    }
  });
  window.addEventListener("pagehide",()=>{latestReport="";});
  if(typeof MutationObserver==="function") {
    const obs=new MutationObserver(syncStatus);
    for(const id of ["pairServerStatus","pairStatus","pkgLatestVersion","mediaLabel"]) {
      const el=$(id);
      if(el)obs.observe(el,{childList:true,characterData:true,subtree:true,attributes:id==="pairServerStatus",attributeFilter:id==="pairServerStatus"?["data-relay-check"]:undefined});
    }
    // Media source changes are emitted by the actual player, not inferred.
    window.addEventListener("bxremote:media-preempt",syncStatus);
  }
})();
