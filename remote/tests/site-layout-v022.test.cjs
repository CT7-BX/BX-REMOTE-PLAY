const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const ROOT = path.resolve(__dirname, "..");
const html = fs.readFileSync(path.join(ROOT, "index.html"), "utf8");
const bridge = fs.readFileSync(path.join(ROOT, "bridge.html"), "utf8");
const theme = fs.readFileSync(path.join(ROOT, "site-v2.css"), "utf8");
const logic = fs.readFileSync(path.join(ROOT, "site-ui.js"), "utf8");
const native = fs.readFileSync(path.resolve(ROOT, "../native-pair/native_ui.c"), "utf8");

test("main BX page keeps its theme and legacy Mac route is retired", () => {
  assert.match(html, /href="\.\/site-v2\.css\?v=0\.29"/);
  assert.match(html, /Interface 0\.34/);
  assert.match(bridge, /Esta página foi desativada/);
  assert.match(bridge, /BX Native/);
  assert.doesNotMatch(bridge, /site-v2\.css|bridge-page|startShare|roomCode/);
  assert.match(theme, /\.bx-quicknav/);
  assert.match(theme, /@media\(max-width:720px\)/);
  assert.match(theme, /prefers-reduced-motion/);
  assert.match(theme, /:focus-visible/);
});

test("quick actions open the real BX Native player and expose no retired alternatives", () => {
  for (const id of ["stage", "pairSection", "pkgUpdatesSection", "openNativePlayer"]) {
    assert.match(html, new RegExp('id="' + id + '"'));
  }
  assert.ok(html.includes('href="https://bx-native-stream.4rt949zpj8.workers.dev/"'));
  assert.match(html, /streaming direto dos jogos ainda está em desenvolvimento/i);
  assert.match(html, /id="streamVideo"/);
  assert.match(html, /id="touchOverlay"/);
  assert.match(html, /id="bridgeProbeRequest"/);
  assert.doesNotMatch(html, /href="\.\/gateway\.html"|href="\.\/bridge\.html"/);
  assert.doesNotMatch(html, /id="androidGatewaySection"|id="mediaEndpoint"|id="p2pRoomCode"/);
  assert.match(bridge, /Esta página foi desativada/);
  assert.doesNotMatch(bridge, /id="startShare"|id="stopShare"|id="copyCode"/);
  assert.match(native, /LIVE STATUS/);
  assert.match(native, /STATUS NAO E PROVA DE VIDEO/);
});

test("navigation opens closed accordions but does not mutate gamepad or transport state", () => {
  const handlers = new Map();
  const elements = new Map([
    ["pairSection", { tagName:"DETAILS", open:false, closest: () => null }],
    ["pkgUpdatesSection", { tagName:"DETAILS", open:false, closest: () => null }],
    ["stage", { tagName:"SECTION", closest: () => null }]
  ]);
  const makeLink = hash => ({
    attrs: { href: hash },
    callbacks: {},
    getAttribute(name) { return this.attrs[name] || null; },
    setAttribute(name, value) { this.attrs[name] = value; },
    removeAttribute(name) { delete this.attrs[name]; },
    addEventListener(event, cb) { this.callbacks[event] = cb; }
  });
  const first = makeLink("#stage");
  const second = makeLink("#pairSection");
  const third = makeLink("#pkgUpdatesSection");
  const links = [first, second, third];
  const document = {
    querySelectorAll(selector) {
      if (selector === ".bx-toplinks a") return links;
      return links;
    },
    getElementById(id) { return elements.get(id) || null; }
  };
  const window = {
    location: {hash:""},
    addEventListener(event, cb) { handlers.set(event, cb); }
  };
  vm.runInNewContext(logic, {document, window}, {filename:"site-ui.js"});
  assert.equal(elements.get("pairSection").open, false);
  second.callbacks.click();
  assert.equal(elements.get("pairSection").open, true);
  assert.equal(second.attrs["aria-current"], "location");
  assert.equal(first.attrs["aria-current"], undefined);
  window.location.hash = "#pkgUpdatesSection";
  handlers.get("hashchange")();
  assert.equal(elements.get("pkgUpdatesSection").open, true);
  assert.equal(third.attrs["aria-current"], "location");
  window.location.hash = "#invalid-not-in-document";
  handlers.get("hashchange")();
  assert.equal(elements.get("stage").tagName, "SECTION");
});
