'use strict';
const test = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');

const html = fs.readFileSync(path.join(__dirname, 'www', 'index.html'), 'utf8');
const guide = fs.readFileSync(path.join(__dirname, '..', 'docs', 'BETA-PUBLICA-2026-12-08.md'), 'utf8');

test('beta pública mostra riscos e limitações antes do pareamento', () => {
  assert.match(html, /Beta pública experimental/);
  assert.match(html, /não funcion[a-z]* em alguns PS4/);
  assert.match(html, /não compartilhe tokens, PIN/);
  assert.ok(html.indexOf('Beta pública experimental') < html.indexOf('id="playerKey"'));
});

test('guia público inclui código-fonte, release experimental e privacidade', () => {
  assert.match(html, /docs\/BETA-PUBLICA-2026-12-08\.md/);
  assert.match(guide, /prerelease/);
  assert.match(guide, /Não distribua arquivo \.cfg preenchido/);
  assert.match(guide, /GitHub Actions/);
  assert.match(guide, /CE-34878-0/);
  assert.match(guide, /4G\/5G/);
});
