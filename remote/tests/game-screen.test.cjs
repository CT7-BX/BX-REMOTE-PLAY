const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");

const root = path.resolve(__dirname, "..");
const html = fs.readFileSync(path.join(root, "index.html"), "utf8");
const engine = fs.readFileSync(path.join(root, "game.js"), "utf8");

test("main screen provides physical and virtual control entry points", () => {
  assert.match(html, /id="touchMode"/);
  assert.match(html, /id="touchOverlay"/);
  assert.match(html, /id="leftStick"/);
  assert.match(html, /id="rightStick"/);
  for (const index of Array.from({ length: 18 }, (_, i) => i)) {
    assert.match(html, new RegExp('data-button="' + index + '"'));
  }
  assert.match(html, /src="\.\/game-core\.js(?:\?v=[\d.]+)?"/);
  assert.match(html, /src="\.\/controller-core\.js"/);
  assert.match(html, /src="\.\/game\.js(?:\?v=[\d.]+)?"/);
});

test("player has video seam and both native and CSS fullscreen controls", () => {
  assert.match(html, /id="streamVideo"/);
  assert.match(html, /autoplay (?:muted )?playsinline/);
  assert.match(html, /id="fullscreenBtn"/);
  assert.match(html, /id="exitFullscreenInStage"/);
  assert.match(engine, /attachMediaStream/);
  assert.match(engine, /requestFullscreen/);
  assert.match(engine, /localCinema/);
  assert.match(engine, /navigator\.wakeLock/);
});

test("main page clearly launches the deployed BX Native player for real video", () => {
  assert.match(html, /<h2>Player BX Native<\/h2>/);
  assert.match(html, /PS4 não conectado/);
  assert.match(html, /Player BX Native/);
  assert.ok(html.includes('id="openNativePlayer" href="https://bx-native-stream.4rt949zpj8.workers.dev/"'));
  assert.match(html, /central de preparação/);
  assert.match(html, /player dedicado do serviço BX/);
  assert.match(engine, /RTT BX/);
  assert.doesNotMatch(engine, /localStorage|sessionStorage/);
  assert.doesNotMatch(html, /autoplay.*https?:\/\/.*video/);
  assert.doesNotMatch(html, /iframe.*bx-native-stream/);
});

test("relay session discards stale socket callbacks and clears sequence", () => {
  assert.match(engine, /existing\.onopen = null;/);
  assert.match(engine, /existing\.onmessage = null;/);
  assert.match(engine, /existing\.onerror = null;/);
  assert.match(engine, /client\.onopen = \(\) => \{\s*if \(ws !== client\) return;/);
  assert.match(engine, /client\.onmessage = event => \{\s*if \(ws !== client\) return;/);
  assert.match(engine, /nextSeq = 0;/);
});
