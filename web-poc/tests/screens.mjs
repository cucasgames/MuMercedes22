// Percorre login, criação, seleção, entrada em Lorencia, retorno e exclusão, com contas temporárias. Uso: node tests/screens.mjs
import assert from 'node:assert/strict';
import { randomBytes } from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';

const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-telas-')), PASS = randomBytes(6).toString('hex');
const s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }); await s.accounts.add('teste', PASS);
let code = 1;
await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`), J = JSON.stringify, here = q => `!!document.querySelector(${J(q)})`;
  const click = async t => { await p.until(`[...document.querySelectorAll('#ui button')].some(b=>b.textContent.includes(${J(t)})&&!b.disabled)`, 40000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent.includes(${J(t)})).click();1`); };
  const fill = (i, v) => p.ev(`document.querySelectorAll('#ui input')[${i}].value=${J(v)};1`), submit = () => p.ev(`document.querySelector('#ui form').requestSubmit();1`), note = () => p.ev(`document.querySelector('#ui .aviso').textContent`);
  try {
    await p.until('window.pronto', 60000); await wait(700); await p.shot('login-servidores.png');
    await click('Regular'); await fill(0, 'teste'); await fill(1, 'errada'); await submit(); await p.until(here('.aviso.erro')); assert.match(await note(), /incorreta/); await p.shot('login.png');
    await fill(1, PASS); await submit(); await p.until(here('.lista'), 60000); assert.equal(await p.ev(`document.querySelectorAll('.slot:disabled').length`), 10);

    await click('Criar'); assert.equal(await p.ev(`document.querySelectorAll('.cls').length`), 16); assert.equal(await p.ev(`document.querySelectorAll('.fechada').length`), 13);
    await wait(600); await p.shot('criacao.png'); await click('Crusader'); assert.match(await note(), /nível 1 /); await wait(500); await p.shot('criacao-fechada.png');
    await click('Dark Knight'); await fill(0, 'a b'); await submit(); await p.until(here('.aviso.erro')); await fill(0, 'Mercedes'); await submit(); await p.until(here('.lista'));
    await click('Criar'); assert.equal(await p.ev(`document.querySelectorAll('.fechada').length`), 4); await click('Summoner'); await fill(0, 'Invocadora'); await submit(); await p.until(here('.lista')); await wait(700); await p.shot('selecao.png');

    await click('Entrar'); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await wait(1000); await p.shot('no-jogo.png'); assert.equal(await p.ev(`document.querySelector('#ui').childElementCount`), 0);
    const at = await p.ev('[cli.m._poc_stat(9), cli.m._poc_stat(10)]'), gpu = await p.ev('cli.m._poc_stat(6)/1048576');
    await p.ev('location.reload();1'); await wait(500); await p.until('window.pronto', 60000); assert.ok(await p.ev(here('.lista'))); // a sessão continua
    await click('Invocadora'); await click('Entrar'); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); assert.deepEqual(await p.ev('[cli.m._poc_stat(9), cli.m._poc_stat(10)]'), at); // mesmo lugar
    for (const c of s.players.values()) c.ws.close(1008, "teste"); await p.until(here('.server'), 60000); assert.match(await p.ev(`[...document.querySelectorAll('.aviso')].at(-1).textContent`), /caiu/); // desconectado pela administração volta ao login; a volta automática está em volta.mjs
    await click('Regular'); await fill(0, 'teste'); await fill(1, PASS); await submit(); await p.until(here('.lista'), 60000); await click('Mercedes'); await click('Apagar'); await fill(0, PASS); await submit(); await p.until(here('.lista')); assert.equal(await p.ev(`document.querySelectorAll('.slot:not(:disabled)').length`), 1);
    assert.deepEqual(p.errors, []); console.log(`telas ok: 16 classes, criação, seleção, entrada, retorno e exclusão; GPU estimada ${gpu.toFixed(1)} MB; ausentes: ${await p.ev('cli.info.missing.join()')}`); code = 0;
  } catch (e) { console.log(e, p.errors); await p.shot('erro.tmp.png'); }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
