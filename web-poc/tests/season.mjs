// Passe da temporada e cartas do caos na página: menu, três abas, dicas, receber prêmios, bilhetes, loja de pontos e a caixa do Chaos Card Master. Uso: node tests/season.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { M, tally } from '../server/season.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-passe-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('passe1', PASS); s.accounts.create(s.accounts.data.passe1, 'Viajante', 1); const c = s.accounts.data.passe1.chars[0]; Object.assign(c, { cls: 1, level: 800, map: 0, x: 133, y: 158, zen: 5e6 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'passe1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.T = h.passport; return 1; })'); const P = [...s.players.values()][0];
    const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(50); } };
    // ---- um passe já andado: nível 8, Gold, com bilhetes
    const o = s.season.state(c); Object.assign(o, { type: 1, exp: 2200, tickets: 30, points: 0 }); tally(P, M.kill, 900); tally(P, M.mage); tally(P, M.repair, 5); tally(P, M.friend); tally(P, M.potion, 7);
    await p.ev('T.toggle();1'); await p.until('T.open && T.data', 20000); await wait(2500); await p.shot('passe-desafio.png');
    // ---- dica do prêmio e receber até o nível 5 pelo botão da tela
    await p.ev(`T.external('onOverRewardIcon', 0, 1, 2, 0, 12, 300, 300, 60, 60);1`); await wait(500); await p.shot('passe-dica.tmp.png'); await p.ev(`T.external('onOutRewardIcon');T.external('onClickRewardReqBtn', 1, 4);1`); await wait(700); await p.shot('passe-receber.png');
    await p.ev(`T.external('onClickCaution2OKBtn');T.w.send('SetVisibleCaution', false);1`); await until(() => o.got[1] === 5, 'receber'); assert.equal(c.case.l.length, 3); await p.ev(`T.external('onClickRewardReqBtn', 0, 7);T.external('onClickCaution2OKBtn');T.w.send('SetVisibleCaution', false);1`); await until(() => o.got[0] === 8, 'receber MU'); assert.equal(s.season.sum(c).life, 120);
    // ---- missões, e o avanço com a tela aberta
    await p.ev(`T.external('onClickMissionTab');1`); await wait(800); await p.shot('passe-missoes.png'); tally(P, M.level); await p.until('T.data.m[11]?.[1] === 1', 4000);
    // ---- bilhetes: dois viram experiência, dez viram pontos, e um item da loja
    const was = o.exp; await p.ev(`T.external('onClickCautionOKBtn', 2);1`); await until(() => o.exp === was + 600, 'bilhetes'); await p.ev(`T.external('onClickPurchaseBtn', 20);1`); await until(() => o.points === 40, 'pontos'); await p.ev(`T.external('onClickSpecialTab');1`); await wait(1000); await p.shot('passe-especial.png'); await p.ev(`T.external('onClickSpecialPurchaseBuyBtn', 12);1`); await until(() => o.points === 10, 'compra'); assert.ok(c.case.l.some(e => e.it?.id === id(14, 42)));
    await p.ev('T.close();1'); await wait(300); assert.equal(await p.ev('T.open'), false); assert.equal(P.passOpen, false);
    // ---- Chaos Card Master: a caixa abre com a ajuda das cartas e a carta vira um item
    for (const k in c.items) if (+k >= 12) delete c.items[k]; c.items[12] = { id: id(14, 92), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; s.purse(P); const npc = P.zone.mobs.list.find(m => m.type - 256 === 375); assert.ok(npc, 'o NPC está em Lorencia'); s.hop?.(P, npc.x - 1, npc.y + 1); P.x = npc.x - 1; P.y = npc.y + 1; await wait(1500); await p.shot('cartas-npc.tmp.png');
    s.talk(P, npc); await wait(2500); await p.shot('cartas-caixa.png'); s.chaos.ask(P, { k: 'box', at: [12], go: true }); await wait(1200); assert.ok(!Object.values(c.items).some(i => i.id === id(14, 92)), 'a carta foi usada'); await p.shot('cartas-saiu.png');
  } catch (e) { failed = 1; console.error(e); await p.shot('passe-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'passe na página: FALHOU' : 'passe na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
