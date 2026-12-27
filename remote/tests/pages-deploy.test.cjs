const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const os = require("node:os");
const path = require("node:path");
const { spawnSync } = require("node:child_process");
const root = path.resolve(__dirname, "../..");

test("GitHub Pages stages only the PS4 Native public dashboard allowlist", () => {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), "bx-remote-pages-"));
  try {
    const run = spawnSync("bash", [path.join(root, ".github/scripts/build-pages.sh"), dir], {cwd:root,encoding:"utf8"});
    assert.equal(run.status, 0, run.stderr || run.stdout);
    for (const asset of ["index.html",".nojekyll","remote/index.html","remote/game-core.js","remote/pair-client.js","remote/native-updates.js","remote/health-center.js","remote/diagnostics.js","remote/site-ui.js","remote/site-v2.css","remote/manifest.webmanifest","remote/icon.svg"]) {
      assert.equal(fs.existsSync(path.join(dir,asset)),true,asset);
    }
    for (const forbidden of ["remote/bridge.html","remote/gateway.html","remote/relay-lab.html","remote/bridge-p2p.js","remote/p2p-sender.js","remote/p2p-viewer.js","remote/media-whep.js","remote/android-readiness.js","remote/input-transport.js","relay/server.mjs","ps4-agent/main.c",".github/workflows/pages.yml"]) {
      assert.equal(fs.existsSync(path.join(dir,forbidden)),false,forbidden);
    }
    assert.deepEqual(fs.readdirSync(path.join(dir,"remote")).sort(),["diagnostics.js","game-core.js","health-center.js","icon.svg","index.html","manifest.webmanifest","native-updates.js","pair-client.js","site-ui.js","site-v2.css"].sort());
    const rerun=spawnSync("bash",[path.join(root,".github/scripts/build-pages.sh"),dir],{cwd:root,encoding:"utf8"});
    assert.equal(rerun.status,3);
  } finally { fs.rmSync(dir,{recursive:true,force:true}); }
});
