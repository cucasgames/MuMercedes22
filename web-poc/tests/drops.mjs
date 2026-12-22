// Itens no chão e poções na tela: mata uma aranha, vê cair, pega com clique e com espaço, larga da mochila, bebe e usa os atalhos. Fotografa cada momento.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-chao-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
for (const m of s.mobs.list) if (m.foe) m.next = Infinity;
await s.accounts.add('chao', PASS); if (s.accounts.create(s.accounts.data.chao, 'Guerreiro', 1)) throw new Error('criação'); const c = s.accounts.data.chao.chars[0]; Object.assign(c, { x: 80, y: 140 });
const id = (g, i) => g * 512 + i, it = (g, i, o = {}) => ({ id: id(g, i), lv: 0, dur: 1, opt: 0, skill: 0, luck: 0, ...o });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'chao',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
    await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await wait(2500);
    const P = [...s.players.values()][0], live = async f => { const end = Date.now() + 15000; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + f); await wait(20); } };
    const fire = (types, [x, y], button = 0) => p.ev(`(()=>{tela.setPointerCapture=()=>{};for(const t of ${JSON.stringify(types)})tela['on'+t]({clientX:${x},clientY:${y},button:${button},pointerId:1,preventDefault(){}});return 1})()`), click = async (at, b) => { await fire(['pointermove', 'pointerdown', 'pointerup'], at, b); await wait(400); };
    const key = (k, code) => p.ev(`['keydown','keyup'].forEach(t=>document.body.dispatchEvent(new KeyboardEvent(t,{key:'${k}',keyCode:${code},bubbles:true,cancelable:true})));1`), toss = (dx, dy, o) => { const l = s.toss(P.x + dx, P.y + dy, o); assert.ok(l, `casa ${dx},${dy}`); return l; };
    const spot = i => p.ev(`(()=>{const o=[];for(let y=.1;y<.8;y+=.005)for(let x=.1;x<.95;x+=.005)if(cli.m._poc_loot_pick(x,y)===${i})o.push([x*innerWidth,y*innerHeight]);return o[o.length>>1]??null})()`), box = n => p.ev(`H.bag.rect(${n})`);
    // Um de cada família, em volta do personagem.
    const show = [[-3, -2, it(0, 3)], [-1, -2, it(8, 5, { lv: 4 })], [1, -2, it(7, 1, { lv: 7 })], [3, -2, it(6, 4, { exc: 32, skill: 1 })], [-3, 0, it(4, 11, { luck: 1 })], [3, 0, it(5, 0)], [-3, 2, it(14, 13)], [-1, 2, it(14, 3, { dur: 5 })], [1, 2, it(12, 8)], [3, 2, it(13, 8, { lv: 2 })], [-2, 4, it(2, 1)], [2, 4, it(10, 2)]];
    const open_ = show.filter(([x, y]) => !(s.world.attr(P.x + x, P.y + y) & 12)); toss(0, 3, { zen: 20 }); toss(-4, 3, { zen: 25000 }); for (const [x, y, i] of open_) toss(x, y, { it: i }); await p.until(`H.drops.list.size===${open_.length + 2}`, 5000); await wait(300); await p.shot('chao-queda.png'); await wait(2500); await p.shot('chao-itens.png');
    assert.equal(await p.ev('cli.info.missing.filter(x=>x.startsWith("item no")).length'), 0);
    await key('Alt', 18); await wait(200); assert.equal(await p.ev('H.drops.names'), false); await p.shot('chao-sem-nomes.png'); await key('Alt', 18);
    // Clique: anda até o zen e pega. Espaço: pega o mais próximo.
    for (const l of [...s.loots.values()]) l.until = 0; await p.until('H.drops.list.size===0', 5000); c.zen = 0; c.items = {}; let l = toss(5, 0, { zen: 300 }); await wait(1500); const at = await spot(l.id); assert.ok(at, 'zen fora da tela'); await click(at); await live(() => c.zen === 300);
    toss(1, 1, { it: it(14, 3, { dur: 4 }) }); await wait(1500); await key(' ', 32); await live(() => c.items[12]?.dur === 4); await wait(500);
    // Atalhos: a poção de vida aparece no Q sem registro. Bebe pela tecla; a vida sobe aos poucos.
    Object.assign(c.items, { 13: it(14, 4, { dur: 3 }), 14: it(14, 0, { dur: 7 }), 15: it(14, 35, { dur: 2 }) }); await key('q', 81); await live(() => c.items[12].dur === 3); await wait(500); assert.deepEqual(await p.ev('[0,1,2,3].map(i=>H.keys.find(i)?.count??0)'), [10, 3, 0, 2]); P.hp = 10; await wait(200); await key('q', 81); await live(() => P.hp > 40); await wait(300); assert.equal(await p.ev(`[...H.S.live].filter(c=>/^_itemSlot/.test(c.name)&&[...H.S.live].some(i=>i.name==='item'&&i.art&&i.parent?.parent===c)).length`), 3); await p.shot('chao-atalhos.png');
    // Com o ponteiro sobre a maçã, a tecla R troca o atalho; botão direito bebe da mochila.
    await key('i', 73); await wait(1500); await fire(['pointermove'], await box(14)); await wait(300); await key('r', 82); await live(() => c.keys?.[3]?.[0] === id(14, 0)); await p.shot('chao-mochila.png'); const n = c.items[14].dur; await click(await box(14), 2); await live(() => c.items[14].dur === n - 1);
    // Larga a poção de mana no chão, e o servidor recusa a joia.
    await click(await box(13)); assert.ok(await p.ev('!!H.bag.held')); await click([420, 330]); await live(() => !c.items[13] && s.loots.size === 1); await wait(1200); await p.shot('chao-largado.png');
    c.items[20] = it(14, 13); await click(await box(14), 2); await wait(400); await click(await box(20)); await click([420, 330]); await wait(400); assert.ok(c.items[20]); assert.equal(await p.ev('!!H.bag.bag[20]'), true);
    // Morte de verdade: aranhas trazidas para perto, uma por vez, até alguma largar algo.
    await key('Escape', 27); for (const l of s.loots.values()) l.until = 0; await wait(300); let fell = false; for (const m of s.mobs.list.filter(m => m.type === 256 + 3).slice(0, 12)) { Object.assign(m, { x: P.x + 1, y: P.y, hp: 1, prey: P }); await wait(200); P.seen.add(m.id); const end = Date.now() + 9000; while (!m.dead && Date.now() < end) { p.ev(`cli.m._poc_attack(${m.id})`); await wait(300); } if (!m.dead) continue; await wait(1000); if (s.loots.size) { fell = true; break; } }
    assert.ok(fell, 'nada caiu'); await wait(900); await p.shot('chao-monstro.png');
    assert.equal(await p.ev('H.vm.errors.length'), 0, await p.ev('JSON.stringify(H.vm.errors.slice(0,3))')); assert.deepEqual(p.errors, []); console.log('itens no chão: tudo certo'); return 0;
  } catch (e) { console.error(e, p.errors, await p.ev('cli.info.missing').catch(() => 0)); await p.shot('chao-erro.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
