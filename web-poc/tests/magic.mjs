// Magias na tela: barra, teclas, lista, lançamento com o botão direito, gasto, dano, ajuda e uma foto de cada efeito.
// SO=5,9 limita as fotos a essas magias.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';

const PASS = 'senha-do-teste', dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-magias-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, only = process.env.SO?.split(',').map(Number), full = !only && !process.env.LOTE || process.env.BARRA;
const GEAR = { 0: { 0: id(5, 0) }, 1: { 0: id(0, 1) }, 2: { 1: id(4, 0), 0: id(4, 15) }, 3: { 0: id(0, 1) }, 4: { 0: id(2, 8) }, 9: { 0: id(0, 1) }, 13: { 0: id(0, 1) }, 15: { 0: id(0, 1) } };
const NEED = { 18: [1, id(6, 0)], 1502: [1, id(6, 0)], 2109: [0, [...s.items.defs.values()].find(d => d.kb === 123)?.id] }; // escudo e martelo de Crusader
const ALL = { 0: [1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 17], 1: [19, 20, 21, 22, 23, 41], 2: [24, 26, 27, 28], 3: [56], 4: [60], 5: [214], 6: [260, 261], 7: [271, 274], 8: [240, 283], 9: [292], 10: [2004, 2006], 11: [241], 12: [245], 13: [2028], 14: [2091], 15: [2105] };
// As demais entram pela classe que as aprende. LOTE=1/8 roda só as classes 0 e 8; LOTE=2/8, as classes 1 e 9, e assim por diante. 15 e 63 pedem grupo (arts.test.mjs); 1125 a 1127, o mal forte do círculo (tree.test.mjs).
// Sem LOTE nem SO, só as da lista acima: as outras pedem o personagem forte do lote.
const old = new Set(Object.values(ALL).flat()), index = JSON.parse(fs.readFileSync('web/magias/indice.json')); for (const d of s.skills.defs.values()) { const cls = d.classes.findIndex(v => v); if ((process.env.LOTE || only) && d.shape && !old.has(d.id) && index[d.id] && cls >= 0 && ![15, 63, 1125, 1126, 1127].includes(d.id)) (ALL[cls] ??= []).push(d.id); }
if (process.env.LOTE) { const [k, n] = process.env.LOTE.split('/').map(Number); for (const cls in ALL) ALL[cls] = +cls % n === k - 1 ? ALL[cls].filter(v => !old.has(v)) : []; }
// Um monstro com campo aberto em volta, imóvel e com vida de sobra. O personagem fica a quatro casas.
const open5 = m => { for (let y = -5; y < 6; y++) for (let x = -5; x < 6; x++) if (s.world.attr(m.x + x, m.y + y) & 13) return false; return true; };
await s.accounts.add('mago', PASS); if (s.accounts.create(s.accounts.data.mago, 'Feiticeiro', 0)) throw new Error('criação'); const c = s.accounts.data.mago.chars[0], foe = s.mobs.list.find(m => m.foe && open5(m)); for (const m of s.mobs.list) { m.next = Infinity; if (m !== foe) m.gone = true; } // só o alvo fica no mapa
const still = () => { Object.assign(foe, { hp: 1e6, max: 1e6, prey: null, next: Infinity, dead: false }); foe.attack = { ...foe.attack, block: 1 }; }; still();
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000); const names = [], bad = [];
  const enter = async () => {
    await p.ev('delete window.pronto;location.reload();1'); await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000);
    await p.ev('telas.then(h => { window.H = h; return 1; })'); await p.until('window.H?.spells.list.length > 0 && cli.m._magic_count(2) >= window.H.spells.list.length', 60000); await wait(1500); return [...s.players.values()][0];
  };
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'mago',password:'${PASS}',server:0})}).then(()=>1)`);
    for (const [cls, list] of Object.entries(ALL).map(([k, l]) => [+k, l.filter(n => !only || only.includes(n))]).filter(([, l]) => l.length)) {
      Object.assign(c, { ...(process.env.LOTE && { evo: 5 }), cls, level: process.env.LOTE ? 400 : 300, ...(process.env.LOTE ? { str: 3000, agi: 3000, vit: 3000, ene: 3000, cmd: 3000 } : { str: 600, agi: 400, vit: 200, ene: 900, cmd: 400 }), life: 3000, mana: 3000, skills: list, spells: undefined, x: foe.x + 4, y: foe.y }); c.items = Object.fromEntries(Object.entries(GEAR[cls] ?? {}).map(([k, n]) => [k, { id: n, lv: 0, dur: 200, opt: 0 }]));
      const P = await enter(); Object.assign(P, { mp: 3000, ag: 500 }); const send = P.ws.send.bind(P.ws); let said = ''; P.ws.send = (b, ...a) => { if (b[0] === 13) said = Buffer.from(b).toString('utf8', 5); return send(b, ...a); };
      if (cls === 0 && full) {
        assert.deepEqual(await p.ev('H.spells.spells'), [17, 1, 2, 3, 4, 5, 7, 8, 9, 10]); await p.shot('magias-barra.png');
        const key = k => p.ev(`(()=>{for(const t of ['keydown','keyup'])dispatchEvent(new KeyboardEvent(t,{key:'${k}',keyCode:${k.charCodeAt(0)},bubbles:true}));return H.spells.chosen.id})()`); assert.equal(await key('5'), 4); await wait(1000); assert.equal(await key('9'), 9); await key('5');
        await p.ev('H.spells.toggle()'); await wait(400); await p.ev(`document.querySelectorAll('.magias canvas')[3].dispatchEvent(new PointerEvent('pointerenter'));1`); await wait(100); await p.shot('magias-lista.png'); await p.ev(`document.querySelectorAll('.magias canvas')[3].dispatchEvent(new PointerEvent('pointerleave'));1`); await p.ev('H.spells.toggle()');
        const at = await p.ev(`(()=>{const o=[];for(let y=.1;y<.75;y+=.01)for(let x=.1;x<.95;x+=.01)if(cli.m._poc_pick(x,y)===${foe.id})o.push([x,y]);return o[o.length>>1]})()`); assert.ok(at, 'monstro fora da tela');
        const mp = P.mp, hp = foe.hp; let low = mp; const spy = setInterval(() => { low = Math.min(low, P.mp); }, 10); await p.ev(`(()=>{window.E={clientX:${at[0]}*innerWidth,clientY:${at[1]}*innerHeight,button:2,pointerId:1,preventDefault(){}};tela.setPointerCapture=()=>{};tela.onpointermove(E);tela.onpointerdown(E);return 1})()`); await wait(4500); await p.ev('tela.onpointerup(E);1'); await wait(1200);
        clearInterval(spy); assert.ok(low < mp, 'não gastou mana'); assert.ok(foe.hp < hp, 'não feriu'); const n = foe.hp; await wait(1500); assert.equal(foe.hp, n, 'continuou sem o botão'); console.log('bola de fogo', hp - foe.hp, 'em 4,5 s');
      }
      const kit = c.items; for (const n of list) {
        c.items = { ...kit, ...(NEED[n] && { [NEED[n][0]]: { id: NEED[n][1], lv: 0, dur: 200, opt: 0 } }) };
        await p.until('!cli.m._magic_count(0)', 9000).catch(async e => { throw new Error(n + ' ' + await p.ev('[0,1,2,3].map(i=>cli.m._magic_count(i))+""')); }); const d = s.skills.defs.get(n), help = ['help', 'self', 'spot'].includes(d.shape.kind) || d.shape.calm; await p.ev(`(()=>{let a=performance.now(),n=${n};window.L={n,k:0,t:a,w:0};const f=b=>{if(L.n!==n)return;L.k++;L.w=Math.max(L.w,b-a);L.e=b;a=b;requestAnimationFrame(f)};requestAnimationFrame(f);return 1})()`); still(); said = ''; Object.assign(P, { mp: 9000, ag: 5000, hp: help ? 500 : 3000, x: P.x, ready: 0, path: [], prey: null, wait: {} }); const hp = foe.hp;
        const aim = help && !d.shape.calm ? P : foe; s.cast(P, d, aim, aim); if (process.env.LOTE && P.nova) { await wait(600); s.cast(P, d, P, P); } if (d.shape.kind === 'one' && n < 24 && n > 18 || n === 41) { await p.until('cli.m._magic_count(3)', 3000); await wait(60); await p.shot(`m-${n}r.tmp.png`); names.push(`m-${n}r.tmp.png`); } let most = 0; for (let i = 0; i < 40 && !most; i++) { await wait(40); most = await p.ev('cli.m._magic_count(1)'); } if (n !== 271 && !most && fs.statSync(`web/magias/${n}.bin.gz`).size > 1000) bad.push(`sem efeito: ${n} ${said}`); // 271 só tem o rastro da arma; os arquivos com menos de 1 KB só têm o gesto e o som
        for (const [k, ms] of [['a', 150], ['b', 350], ['c', 450]]) { await wait(ms); await p.shot(`m-${n}${k}.tmp.png`); names.push(`m-${n}${k}.tmp.png`); } const l = await p.ev('[(L.e-L.t)/L.k,L.w].map(Math.round)'); if (l[0] > 25) console.log('quadros lentos na magia', n, 'média', l[0], 'pior', l[1], 'ms'); if (P.nova) s.cast(P, d, P, P); if (help) assert.ok(n !== 26 || P.hp > 500); else if (d.range >= 4 && !(d.shape.kind === 'around' && d.shape.r < 4) && foe.hp >= hp) bad.push(`sem dano: ${n} ${said}`); await wait(300);
      }
      assert.deepEqual(await p.ev('H.vm.errors.length'), 0); console.log('classe', cls, list.join(' '));
    }
    const lost = await p.ev('cli.info.missing'); console.log('faltando:', JSON.stringify(lost), 'sons:', await p.ev('cli.info.sounds')); assert.deepEqual(lost.filter(f => /Effect|Skill|Sound|magias/.test(f)), []); assert.ok(await p.ev('cli.info.sounds') > 0, 'nenhum som'); assert.deepEqual(p.errors, []);
    // Folha com todas as fotos, recortadas em volta do personagem.
    const g = await open(`http://localhost:${s.port}/README.md`).catch(() => null) ?? p, W = 6; for (let k = 0; k * W * 4 < names.length; k++) { const part = names.slice(k * W * 4, (k + 1) * W * 4).map(n => [n, 'data:image/png;base64,' + fs.readFileSync('results/' + n).toString('base64')]); await g.ev(`(async()=>{document.body.innerHTML='';document.body.style.cssText='margin:0;background:#000;color:#fff;font:12px sans-serif;display:grid;grid-template-columns:repeat(${W},1fr);gap:2px';for(const [n,u] of ${JSON.stringify(part)}){const d=document.createElement('div');d.style.cssText='height:150px;position:relative;background-size:300%;background-position:42% 38%';d.style.backgroundImage='url('+u+')';d.textContent=n.replace('.tmp.png','').slice(2);document.body.append(d)}await new Promise(r=>setTimeout(r,800));return 1})()`); await g.shot(process.env.LOTE ? `magias-l${only?.[0] ?? process.env.LOTE.split('/')[0]}-${k + 1}.tmp.png` : `magias-${k + 1}.png`); }
    assert.deepEqual(bad, []); console.log('magias: tudo certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('magias-erro.png'); return 1; } finally { for (const n of names) fs.rmSync('results/' + n, { force: true }); }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
