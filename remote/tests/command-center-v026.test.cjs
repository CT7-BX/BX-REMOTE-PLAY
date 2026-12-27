const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const cc = require("../command-center.js");

const BASE = path.resolve(__dirname, "../..");
const read = name => fs.readFileSync(path.join(BASE,name),"utf8");
const html = read("remote/index.html");
const css = read("remote/command-center.css");
const js = read("remote/command-center.js");

test("BX exposes one native route that opens the real BX player",()=>{
  assert.deepEqual(cc.ROUTES.map(mode=>mode.id),["native"]);
  const route=cc.resolveRoute("native");
  assert.equal(route.target,"https://bx-native-stream.4rt949zpj8.workers.dev/");
  assert.equal(route.action,"Abrir Player BX Native");
  assert.equal(route.steps.length,4);
  assert.match(route.description,/Player BX Native/);
  assert.ok(route.steps.every(step=>typeof step==="string"&&step.length>18));
  assert.equal(cc.resolveRoute("old-route").id,"native");
});

test("status summary separates diagnostics from the actual player session",()=>{
  const before=cc.connectionSummary({});
  assert.match(before.backend,/não verificado/);
  assert.equal(before.pairing,"Configuração do PS4 no Player BX Native");
  assert.equal(before.media,"Player BX Native disponível");
  assert.match(before.gameplay,/iniciar a imagem e o áudio/);
  assert.equal(before.pkg,"PKG publicado: não consultada");
  const next=cc.connectionSummary({backendState:"ok",pkgVersion:"v0.22 (published)"});
  assert.equal(next.backend,"Diagnóstico BX disponível");
  assert.equal(next.media,"Player BX Native disponível");
  assert.equal(next.pkg,"PKG publicado: v0.22");
  const failed=cc.connectionSummary({backendState:"failed",pkgVersion:"<script>123</script>"});
  assert.match(failed.backend,/indisponível/);
  assert.equal(failed.pkg,"PKG publicado: não consultada");
});

test("checklist progress remains manual and does not claim a connection",()=>{
  assert.deepEqual(cc.progress([false,true,false,true],4),{count:2,total:4,percent:50});
  assert.deepEqual(cc.progress([true,true,true,true,true],4),{count:4,total:4,percent:100});
  assert.deepEqual(cc.progress([],0),{count:0,total:0,percent:0});
  assert.match(js,/checkbox\.addEventListener\("change", updateProgress\)/);
  assert.match(js,/manual\.set\(selected, readChecks\(\)\)/);
  assert.doesNotMatch(js,/localStorage|sessionStorage|console_token/);
});

test("main page has a direct BX Native launch and keeps legacy diagnostics separate",()=>{
  for(const id of ["bxCommandCenter","bxModeOptions","bxModeTitle","bxModeState","bxModeSteps",
    "bxModeProgress","bxProgressBar","bxModeAction","bxCopyChecklist","bxLiveSummary",
    "bxGameplayWarning","bxCopyStatus","bxChecklistFallback","openNativePlayer","streamVideo"])
    assert.ok(html.includes('id="'+id+'"'),id);
  assert.match(html,/Interface 0\.34/);
  assert.match(html,/command-center\.css\?v=0\.34/);
  assert.match(html,/command-center\.js\?v=0\.34/);
  assert.match(html,/href="https:\/\/bx-native-stream\.4rt949zpj8\.workers\.dev\//);
  assert.match(html,/role="progressbar"/);
  assert.match(html,/aria-label="Navegação rápida no celular"/);
  assert.match(css,/@media\(max-width:700px\)/);
  assert.match(css,/env\(safe-area-inset-bottom\)/);
  assert.match(css,/prefers-reduced-motion/);
  assert.match(css,/:focus-visible/);
  assert.ok(html.indexOf("command-center.js")>html.indexOf("game.js"));
  assert.match(html,/Diagnóstico legado de vínculo/);
  assert.doesNotMatch(html,/href="\.\/gateway\.html"|href="\.\/bridge\.html"/);
  assert.doesNotMatch(html,/media-controls\.js|p2p-viewer\.js|bridge-p2p\.js/);
  assert.doesNotMatch(html,/id="mediaConnect"|id="p2pJoin"/);
});

test("retired pages no longer expose Mac or Android alternatives",()=>{
  for(const file of ["remote/bridge.html","remote/gateway.html"]){
    const page=read(file);
    assert.match(page,/Esta página foi desativada/);
    assert.match(page,/BX Native/);
    assert.doesNotMatch(page,/Chiaki|PXPlay|androidShareLink|noMacPlay|MediaProjection/);
  }
});
