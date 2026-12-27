const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const root = path.resolve(__dirname, "..");
const html = fs.readFileSync(path.join(root, "index.html"), "utf8");
const pairing = fs.readFileSync(path.join(root, "pair-client.js"), "utf8");
const core = fs.readFileSync(path.join(root, "pair-core.js"), "utf8");
const pairCore = require("../pair-core.js");

test("PS4-only site exposes the native pairing controls and no device bridge", () => {
  for (const id of ["pairSection","pairEndpoint","pairCode","pairClaim","pairCancel","pairCheck","pairServerStatus","pairStatus","bridgeProbeRequest","bridgeProbeStatus"]) {
    assert.ok(html.includes('id="' + id + '"'), id);
  }
  assert.match(html, /PS4 ONLY/);
  assert.match(html, /QR Code do PKG|aplicativo BX no PS4/);
  assert.match(html, /iPhone/); // camera/browser is permitted only for QR pairing
  assert.doesNotMatch(html, /iPhone[^.]{0,80}(?:stream|vídeo|áudio|controle)|(?:stream|vídeo|áudio|controle)[^.]{0,80}iPhone|MacBook|Chiaki|Android|simulador|P2P|WHEP|Gateway/i);
  assert.match(html, /src="\.\/pair-core\.js/);
  assert.match(html, /src="\.\/pair-client\.js/);
});

test("pairing client requires explicit PS4 approval and keeps temporary credentials out of storage", () => {
  assert.match(pairing, /\/v1\/pair\/claim/);
  assert.match(pairing, /\/v1\/pair\/status/);
  assert.match(pairing, /authorization: "Bearer "/);
  assert.match(pairing, /credentials: "omit"/);
  assert.match(pairing, /cache: "no-store"/);
  assert.match(pairing, /referrerPolicy: "no-referrer"/);
  assert.match(pairing, /controller\.abort\(\)/);
  assert.doesNotMatch(pairing, /localStorage|sessionStorage|document\.cookie/);
  assert.match(core, /normalizePairingCode/);
});

test("pairing accepts HTTPS origins only and rejects WebSocket or insecure remote URLs", () => {
  assert.equal(pairCore.validPairingServer("https://bx.example/").apiBase, "https://bx.example");
  assert.equal(pairCore.validPairingServer("https://bx.example/v1/link").apiBase, "https://bx.example");
  assert.equal(pairCore.validPairingServer("http://localhost/").apiBase, "http://localhost");
  assert.equal(pairCore.validPairingServer("wss://bx.example/v1/link"), null);
  assert.equal(pairCore.validPairingServer("http://bx.example/"), null);
  assert.equal(pairCore.validPairingServer("https://bx.example/?token=secret"), null);
  assert.equal(pairCore.normalizePairingCode("1234-5678"), "12345678");
  assert.equal(pairCore.normalizePairingCode("1234567"), null);
});
