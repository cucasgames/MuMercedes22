// Artefatos na página: botão Artefato do inventário, tela ArtifactFrame, pôr, mover e tirar peças e o tabuleiro cheio. Uso: node tests/artifacts.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-artefato-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, N = 255;
const art = (t, sets, lv = 0) => ({ id: id(20, 95 + t), lv, skill: 0, luck: 0, opt: 0, dur: 1, art: sets });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('arte1', PASS); s.accounts.create(s.accounts.data.arte1, 'Aracnida', 1); const a = s.accounts.data.arte1, c = a.chars[0]; Object.assign(c, { cls: 1, level: 800, map: 0, x: 130, y: 130, zen: 5e6 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'arte1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.R = h.relic; return 1; })'); const P = [...s.players.values()][0];
    const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(50); } };
    const tap = async (x, y, button = 'left') => { for (const [type, extra] of [['mouseMoved', {}], ['mousePressed', { button, clickCount: 1 }], ['mouseReleased', { button, clickCount: 1 }]]) { await p.mouse(type, x, y, extra); await wait(110); } };
    const xy = e => p.ev(e);
    for (const k in c.items) if (+k >= 12) delete c.items[k];
    Object.assign(c.items, { 12: art(1, [1, 7, N, N, N, N], 3), 13: art(2, [5, 9, N, N, N, N]), 14: art(3, [10, 6, N, N, N, N]), 15: art(4, [14, 5, N, N, N, N]), 16: art(5, [18, 4, N, N, N, N]), 17: art(7, [29, 8, N, N, N, N], 5), 20: art(2, [6, 3, N, N, N, N]) }); s.purse(P);
    // ---- o botão Artefato abre a tela, ao lado do inventário
    await p.ev('H.bag.toggle(true);1'); await wait(800); await p.ev(`H.bag.external('onClickArtifact');1`); await p.until('R.open && R.data && R.rects.size >= 22', 15000); await wait(1500);
    assert.equal(await p.ev('R.data.slots.length'), 22); await p.shot('artefato-vazio.png');
    // ---- levar o tipo 1 da mochila até uma casa do tabuleiro
    await tap(...await xy('H.bag.rect(12)')); await wait(200); await tap(...await xy('R.rect(73)')); await until(() => c.arts?.[0]?.pos === 73, 'pôr o tipo 1'); assert.ok(!c.items[12]);
    // ---- o tipo 2 numa casa que não cabe é recusado
    await tap(...await xy('H.bag.rect(13)')); await wait(200); await tap(...await xy('R.rect(22)')); await wait(800); assert.ok(!c.arts[1]);
    // ---- mover: clicar na peça e depois na casa nova
    await tap(...await xy('R.rect(73)')); await wait(300); assert.equal(await p.ev('R.chosen'), 1); await tap(...await xy('R.rect(22)')); await until(() => c.arts[0].pos === 22, 'mover o tipo 1');
    // ---- botão direito devolve à mochila
    await tap(...await xy('R.rect(22)'), 'right'); await until(() => !c.arts[0] && Object.values(c.items).some(o => o.id === id(20, 96) && o.lv === 3), 'tirar o tipo 1');
    // ---- tabuleiro cheio: tipos 1, 2, 3, 4, 5 e 7 nas casas do formato original
    const at = (i) => +Object.entries(c.items).find(([, o]) => o.id === id(20, 95 + i) && (i !== 2 || o.art[1] === 9))[0];
    for (const [t, pos] of [[1, 73], [2, 82], [3, 87], [4, 34], [5, 64], [7, 65]]) s.artifacts.place(P, at(t), pos);
    await until(() => Object.keys(c.arts).length === 6 && s.artifacts.full(c), 'tabuleiro cheio'); await p.until('R.data.full && R.icons.size === 6', 8000); await wait(800);
    await p.mouse('mouseMoved', ...await xy('R.rect(65)')); await wait(900); await p.shot('artefato-cheio.png');
    const st = s.combat.stats(c).tree; assert.ok(st.str >= 100 && st.agi >= 100, 'o tabuleiro cheio soma os atributos');
    // ---- a lista da tela aberta mostra os artefatos da mochila
    await p.ev(`H.relic.w.send('ExpandBG'); H.relic.external('OnClickExpand');1`); await wait(1200); await p.shot('artefato-lista.png');
  } catch (e) { failed = 1; console.error(e); await p.shot('artefato-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'artefatos na página: FALHOU' : 'artefatos na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
