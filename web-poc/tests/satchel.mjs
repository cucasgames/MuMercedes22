// Botões da mochila na página: inventário expandido, dividir, juntar, desmontar e a segunda página do baú. Uso: node tests/satchel.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-bolsa-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const it = (g, i, dur = 1, more = {}) => ({ id: id(g, i), lv: 0, skill: 0, luck: 0, opt: 0, dur, ...more });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('bolsa1', PASS); s.accounts.create(s.accounts.data.bolsa1, 'Mochileira', 1); const a = s.accounts.data.bolsa1, c = a.chars[0]; Object.assign(c, { cls: 1, level: 350, map: 0, x: 130, y: 130, zen: 5e6 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'bolsa1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.V = h.vaults; return 1; })'); const P = [...s.players.values()][0];
    const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(50); } };
    const tap = async (x, y, button = 'left') => { for (const [type, extra] of [['mouseMoved', {}], ['mousePressed', { button, clickCount: 1 }], ['mouseReleased', { button, clickCount: 1 }]]) { await p.mouse(type, x, y, extra); await wait(110); } };
    const press = async (box, name) => { const at = await p.ev(`(async()=>{const {path}=await import('/avm1.js');const o=path(${JSON.stringify(name)},${box}.o);const n=[...H.S.live].find(n=>n.o===o);const m=n.world();return [ (m[4]+m[0]*(o._width/ (o._xscale/100))/2)*H.S.fit,(m[5]+m[3]*(o._height/(o._yscale/100))/2)*H.S.fit ]})()`); await tap(...at); };
    const fill = o => { for (const k in c.items) if (+k >= 12) delete c.items[k]; Object.assign(c.items, o); s.purse(P); }, say = o => p.ev(`cli.withBytes(new TextEncoder().encode('\\x15' + ${JSON.stringify(JSON.stringify(o))}), (a, n) => cli.m._poc_send(a, n));1`);

    // ---- duas expansões e a janela delas
    fill({ 12: it(14, 162), 13: it(14, 162), 14: it(14, 163), 20: it(14, 290, 50), 21: it(14, 13, 10), 22: it(14, 13, 15), 30: it(20, 96) }); s.satchel.use(P, 12); s.satchel.use(P, 13); assert.equal(c.ext, 2);
    c.items[76] = it(14, 14, 20); c.items[108] = it(7, 1, 1, { lv: 9 }); c.items[100] = it(14, 13, 5); s.purse(P);
    await p.ev('H.bag.toggle(true);1'); await wait(800); await p.ev('H.bag.extend(true);1'); await p.until('H.bag.extOpen', 15000); await wait(1800); await p.shot('mochila-expandida.png');
    // Pegar do inventário principal e soltar na expansão.
    const xy = e => p.ev(e); await p.ev(`window.sons=[];const f=Audio.prototype.play;Audio.prototype.play=function(){sons.push(this.src.split('/').pop());return f.call(this)};1`); await tap(...await xy('H.bag.rect(21)')); await wait(200); await tap(...await xy('H.bag.rect(84)')); await until(() => c.items[84]?.id === id(14, 13), 'mover para a expansão');

    // ---- dividir: a janela pede a quantidade
    await p.ev(`H.bag.external('onClickbtnDivide');1`); assert.equal(await p.ev('H.bag.mode'), 3);
    await p.ev(`H.bag.external('requestItemSlotClick', 8);1`); await p.until('document.querySelector("canvas")', 3000); await wait(1800); await p.shot('mochila-dividir.png');
    await p.ev(`H.bag.external('OnClickDivide', 20);1`); await until(() => c.items[20]?.dur === 30, 'dividir'); assert.ok(Object.values(c.items).some(o => o.id === id(14, 290) && o.dur === 20)); await p.ev(`H.bag.mode && H.bag.external('onClickbtnDivide');1`);

    // ---- juntar
    await p.ev(`H.bag.external('onClickbtnBundle');1`); await until(() => Object.values(c.items).filter(o => o.id === id(14, 13)).length === 1, 'juntar'); assert.equal(Object.values(c.items).find(o => o.id === id(14, 13)).dur, 30);

    // ---- desmontar: pergunta e resposta
    await p.ev(`H.bag.external('onClickbtnDisassemble');1`); const aim = () => p.ev(`(b=>b.classList.contains('modo')?b.style.getPropertyValue('--ponteiro'):'')(document.body)`), seen = k => p.until(`/^url\\(/.test(getComputedStyle(document.documentElement).getPropertyValue('--ponteiro-${k}').trim())`, 8000);
    await seen(2); await seen('nao'); assert.match(await aim(), /ponteiro-2/); assert.match(await p.ev('getComputedStyle(document.querySelector("canvas")).cursor'), /blob:/);
    const [bx, by] = await xy('H.bag.rect(30)'); await p.mouse('mouseMoved', bx, by); await wait(300); assert.match(await aim(), /ponteiro-2/, 'este se desmonta');
    const solid = +Object.keys(c.items).find(k => +k >= 12 && +k < 76 && s.satchel.whole(c.items[k])), [sx, sy] = await xy(`H.bag.rect(${solid})`); await p.mouse('mouseMoved', sx, sy); await wait(300); assert.match(await aim(), /ponteiro-nao/, 'este não se desmonta');
    await p.ev(`H.bag.external('requestItemSlotClick', 18);1`); await wait(1500); await p.shot('mochila-desmontar.png');
    await tap(665, 315); await wait(300); await say({ k: 'apart', at: 30 }); await until(() => !c.items[30] && Object.values(c.items).some(o => o.id === id(20, 94)), 'desmontar'); await p.ev(`H.bag.external('onClickbtnDisassemble');1`); await p.ev('H.bag.toggle(false);1'); await wait(300);

    // ---- baú: a segunda página
    s.satchel.use(P, 14); assert.equal(a.vault.ext, 1); a.vault.items = { 0: it(7, 1, 1, { lv: 11 }), 125: it(8, 1, 1, { lv: 13 }), 200: it(14, 13, 7) };
    const n = s.mobs.list.find(m => m.type === 256 + 240); s.travel(P, { map: 0, x: n.x, y: n.y - 1, dir: 1 }); await until(() => !P.travel, 'viagem'); await wait(300); await p.ev(`H.talk(${n.id});1`); await p.until('V.chest.on && V.safe', 15000); await wait(1000);
    await press('V.chest.frame', 'mcStorageInven.mcCharge.btnExtend'); await p.until('V.more.on', 15000); await wait(1800); await p.shot('bau-expandido.png');
    const pile = +Object.entries(c.items).find(([k, o]) => o.id === id(14, 290))[0]; await tap(...await xy(`H.bag.rect(${pile})`)); await wait(200); await tap(...await xy('V.more.rect(0, 40)')); await until(() => a.vault.items[160]?.id === id(14, 290), 'guardar na segunda página');
    // ---- baú: o item sai do lugar, segue o ponteiro e marca as casas em que cairia: 2 cabe, 4 ocupada, 5 não cabe
    { const over = async (e, dx = 0, dy = 0) => { const [x, y] = await xy(e); await p.mouse('mouseMoved', x + dx, y + dy); await wait(350); }, marks = (b, h = 0) => p.ev(`V.${b}.marks[${h}].split(',').map((v, i) => +v === 1 || +v === 3 ? null : i + ':' + v).filter(Boolean)`);
      a.vault.items[4] = it(8, 1, 1, { lv: 13 }); await p.ev(`V.external('CloseWindow') || 1`); await p.until('V.more.on === false', 5000).catch(() => {}); await say({ k: 'vbye' }); await p.ev('V.chest.on && V.close()'); await wait(400); await p.ev(`H.talk(${n.id});1`); await p.until('V.chest.on && V.safe?.items[4]', 15000); await wait(900);
      await tap(...await xy('V.chest.rect(0, 0)')); await p.until('!!V.carry', 5000); assert.equal(await p.ev('V.chest.icons.has(0)'), false, 'saiu do lugar'); await over('V.chest.rect(0, 34)', 10, 10); const ok = await marks('chest'); assert.equal(ok.length, 4); assert.ok(ok.every(t => t.endsWith(':2')), String(ok)); await p.shot('bau-levantar.png');
      await over('V.chest.rect(0, 4)', 10, 10); const no = await marks('chest'); assert.ok(no.length === 4 && no.every(t => t.endsWith(':2')), String(no)); // um só item embaixo: troca await p.shot('bau-nao-cabe.tmp.png');
      await over('H.bag.rect(60)', 8, 8); assert.deepEqual(await marks('chest'), []); await p.shot('bau-para-mochila.png');
      await tap(...await xy('V.chest.rect(0, 60)'), 'right'); assert.equal(await p.ev('!!V.carry'), false); assert.equal(await p.ev('V.chest.icons.has(0)'), true, 'botão direito devolve'); assert.deepEqual(await marks('chest'), []);
      await tap(...await xy('V.chest.rect(0, 0)')); await p.until('!!V.carry', 5000); await over('V.chest.rect(0, 34)', 10, 10); { const [x, y] = await xy('V.chest.rect(0, 34)'); await tap(x + 10, y + 10); } await until(() => !a.vault.items[0] && a.vault.items[34]?.id === id(7, 1), 'mudar de lugar no baú'); await wait(300);
      // Da mochila para o baú as casas também aparecem.
      const mine = +Object.entries(c.items).find(([k, o]) => +k >= 12 && +k < 76 && o.id === id(14, 13))[0]; await tap(...await xy(`H.bag.rect(${mine})`)); await over('V.chest.rect(0, 80)'); assert.deepEqual(await marks('chest'), ['80:2']); await p.ev('H.bag.release()'); await wait(200);
      await say({ k: 'vmove', at: 34, to: 0, tab: 0 }); await until(() => a.vault.items[0], 'voltar'); delete a.vault.items[4]; await say({ k: 'vtab', n: 0 }); await wait(300); }
    // ---- trocar o item da mão pelo que está na casa, na mochila e no baú
    { const bagWas = { ...c.items }, chestWas = a.vault.items; for (const k in c.items) if (+k >= 12) delete c.items[k]; Object.assign(c.items, { 12: it(7, 1, 1, { lv: 3 }), 30: it(8, 1, 1, { lv: 5 }) }); a.vault.items = { 0: it(7, 1, 1, { lv: 7 }), 20: it(8, 1, 1, { lv: 9 }) }; s.purse(P); await say({ k: 'vtab', n: 0 }); await wait(700); await p.ev('sons.length=0;1');
      await tap(...await xy('H.bag.rect(12)')); await p.until('H.bag.held?.it.lv === 3', 5000); await tap(...await xy('H.bag.rect(30)')); await until(() => c.items[30]?.lv === 3, 'trocar na mochila'); await p.until('H.bag.held?.it.lv === 5', 5000); assert.equal(await p.ev('H.bag.held.from'), 12); assert.ok(await p.ev(`sons.includes('pGetItem.wav')`), 'som da troca'); await wait(400); await p.shot('troca-na-mao.png'); assert.equal(await p.ev('H.bag.held?.it.lv'), 5);
      { const [x, y] = await xy('H.bag.rect(50)'); await tap(x + 9, y + 9); } await until(() => !c.items[12] && Object.values(c.items).some(o => o.lv === 5 && o.id === id(8, 1)), 'soltar o outro'); await wait(300);
      await tap(...await xy('V.chest.rect(0, 0)')); await p.until('V.carry?.it.lv === 7', 5000); await p.ev('sons.length=0;1'); await tap(...await xy('V.chest.rect(0, 20)')); await until(() => a.vault.items[20]?.lv === 7 , 'trocar no baú'); await p.until('V.carry?.it.lv === 9', 5000); assert.ok(await p.ev(`sons.includes('pGetItem.wav')`), 'som no baú'); assert.equal(Object.keys(a.vault.items).length, 2); await tap(...await xy('V.chest.rect(0, 60)'), 'right'); await wait(200);
      { const k = +Object.keys(a.vault.items).find(k => a.vault.items[k].lv === 9); await tap(...await xy(`V.chest.rect(0, ${k})`)); await p.until('V.carry?.it.lv === 9', 5000); const [x, y] = await xy(`V.chest.rect(0, ${k + 1})`); await tap(x + 9, y + 9); await until(() => a.vault.items[k + 1]?.lv === 9, 'andar uma casa por cima do próprio lugar'); }
      for (const k in c.items) if (+k >= 12) delete c.items[k]; Object.assign(c.items, Object.fromEntries(Object.entries(bagWas).filter(([k]) => +k >= 12))); a.vault.items = chestWas; s.purse(P); await say({ k: 'vtab', n: 0 }); await wait(400); }
    // ---- baú: as abas
    await p.ev(`V.more.on && V.external('CloseWindow');1`); await p.until('V.more.on === false', 5000).catch(() => {}); const knob = n => p.ev(`document.querySelectorAll('#abas-bau button')[${n}].click();1`); assert.equal(await p.ev(`document.querySelectorAll('#abas-bau button:not(.presa)').length`), 3); await knob(1); await p.until('V.safe.tab === 1', 5000); await wait(600); assert.equal(await p.ev('Object.keys(V.safe.items).length'), 0); await p.shot('bau-abas.png');
    await knob(0); await p.until('V.safe.tab === 0', 5000); await wait(400); await tap(...await xy('V.chest.rect(0, 0)')); await p.until('!!V.carry', 5000); await knob(2); await p.until('V.safe.tab === 2', 5000); await tap(...await xy('V.chest.rect(0, 20)')); await until(() => Object.keys(a.vault.more?.[2] ?? {}).length === 1, 'levar para a aba 3'); await knob(6); await wait(400); assert.equal(await p.ev('V.safe.tab'), 2);
  } catch (e) { failed = 1; console.error(e); await p.shot('mochila-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'mochila na página: FALHOU' : 'mochila na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
