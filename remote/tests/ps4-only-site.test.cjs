const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const root = path.resolve(__dirname, "../..");
const html = fs.readFileSync(path.join(root, "remote/index.html"), "utf8");
const pages = fs.readFileSync(path.join(root, ".github/scripts/build-pages.sh"), "utf8");

test("public interface is PS4-only and contains no mixed-device routes", () => {
  assert.match(html, /PS4 ONLY/);
  assert.match(html, /Central BX Native/);
  assert.match(html, /Vincular o PS4/);
  assert.match(html, /Atualização do PKG nativo/);
  assert.match(html, /iPhone/); // only the camera/browser QR step
  assert.doesNotMatch(html, /iPhone[^.]{0,80}(?:stream|vídeo|áudio|controle)|(?:stream|vídeo|áudio|controle)[^.]{0,80}iPhone|iPad|MacBook|Chiaki|Android Gateway|simulador|P2P|WHEP|Gateway Android/i);
  assert.doesNotMatch(html, /getDisplayMedia|mediaDevices/);
});

test("site keeps the real PS4 pairing, diagnostics and release-check controls", () => {
  for (const id of ["stage","pairSection","pairEndpoint","pairCheck","pairServerStatus","pairCode","pairClaim","pairCancel","pairStatus","bridgeProbeRequest","bridgeProbeStatus","nativeUpdatePanel","nativeUpdateStatus","nativeUpdateHash","nativeUpdateCheck","nativeUpdateDownload","nativeUpdateRelease","healthLogUpload","healthLogAnalysis","systemDiagnostics","runDiagnostics","copyDiagnostics","diagnosticsStatus","diagnosticsOutput"]) {
    assert.ok(html.includes('id="' + id + '"'), id);
  }
  assert.match(html, /src="\.\/pair-core\.js/);
  assert.match(html, /src="\.\/pair-client\.js/);
  assert.match(html, /src="\.\/native-updates\.js/);
  assert.match(html, /src="\.\/health-center\.js/);
  assert.match(html, /src="\.\/diagnostics\.js/);
});

test("Pages allowlist excludes all external-player and simulator pages", () => {
  for (const asset of ["pair-core.js","pair-client.js","native-updates.js","health-center.js","diagnostics.js","site-ui.js","site-v2.css","manifest.webmanifest","icon.svg"]) {
    assert.ok(pages.includes(asset), asset);
  }
  for (const forbidden of ["bridge.html","gateway.html","relay-lab.html","bridge-p2p.js","p2p-sender.js","p2p-viewer.js","media-whep.js","android-readiness.js","input-transport.js"]) {
    assert.doesNotMatch(pages, new RegExp("(^|\\s)" + forbidden.replace(/[.*+?^${}()|[\]\\]/g,"\\$&"),"m"));
  }
});
