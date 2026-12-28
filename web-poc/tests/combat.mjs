// Combate na tela: ataca uma aranha com clique, mata, ganha experiência e nível, apanha, morre e volta à praça. Fotografa cada momento.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { findPath } from '../server/world.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-luta-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const of = n => s.mobs.list.filter(m => m.type === 256 + n), open5 = m => findPath(s.world, m.x, m.y, m.x + 4, m.y)?.length === 4 && [0, 1, 2, 3, 4].every(k => !(s.world.attr(m.x + k, m.y) & 1));
for (const m of s.mobs.list) if (m.foe) m.next = Infinity; // só luta quem o teste escolhe
const spider = of(3).find(open5), extra = of(3).find(m => m !== spider && open5(m)), bones = of(14).find(open5);
await s.accounts.add('luta', PASS); if (s.accounts.create(s.accounts.data.luta, 'Guerreiro', 1)) throw new Error('criação'); const c = s.accounts.data.luta.chars[0]; Object.assign(c, { x: spider.x + 4, y: spider.y });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'luta',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
    await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await wait(2500);
    const P = [...s.players.values()][0], live = f => { const end = Date.now() + 30000; return (async () => { while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + f); await wait(20); } })(); };
    const chat = t => p.until(`(()=>{let n=0;const w=k=>{if(k.plain?.includes(${JSON.stringify(t)}))n++;if(k.isClip)k.order.forEach(w)};w(H.S.root);return n})()`, 10000);
    const state = id => p.ev(`cli.m._poc_state(${id})`), spot = id => p.ev(`(()=>{for(let y=.15;y<.75;y+=.01)for(let x=.1;x<.95;x+=.01)if(cli.m._poc_pick(x,y)===${id}){const o=[];for(let v=y;v<.75;v+=.01)for(let h=.1;h<.95;h+=.01)if(cli.m._poc_pick(h,v)===${id})o.push([h,v]);return o[o.length>>1]}return null})()`);
    const click = async id => { const at = await spot(id); assert.ok(at, 'monstro fora da tela'); await p.ev(`(()=>{const e={clientX:${at[0]}*innerWidth,clientY:${at[1]}*innerHeight,button:0,pointerId:1,preventDefault(){}};tela.onpointermove(e);tela.onpointerdown(e);tela.onpointerup(e);return 1})()`); };
    // Um clique basta: anda, bate e repete sozinho. A aranha recebe vida extra para dar tempo de ver a barra.
    spider.max = spider.hp = 4000; c.exp = 99; await click(spider.id); await live(() => spider.hp < 4000); const n = Date.now(); await p.ev('tela.onpointerleave();1'); await wait(120); await p.shot('combate-golpe.png'); assert.equal(Math.trunc(await state(P.id) / 1000), 1, 'sem golpe'); assert.ok(await p.ev('cli.m._fx_damages()') > 0, 'sem número de dano');
    const from = spider.hp; await wait(5000); const pace = (from - spider.hp) / 5; assert.ok(spider.hp < from, 'não repetiu'); console.log('dano por segundo', pace, 'intervalo', P.ready - Date.now(), Date.now() - n); await p.shot('combate-barra.png');
    { const real = spider.attack; spider.attack = { ...real, block: 1e6 }; const w = spider.hp; await wait(1100); await p.shot('combate-erro-de-golpe.png'); assert.ok(w - spider.hp < pace * .9, 'devia errar'); /* o erro tira 30% do golpe */ spider.attack = real; }
    spider.hp = 3; await live(() => spider.dead); await p.until(`Math.trunc(cli.m._poc_state(${spider.id})/1000)===3`, 3000); await wait(900); await p.shot('combate-morte.png'); await chat('de experiência'); await chat('nível 2'); assert.equal(c.level, 2); assert.equal(await p.ev('H.S && cli.m._poc_prey()'), 0);
    await p.until(`cli.m._poc_state(${spider.id})===-1`, 6000); await p.shot('combate-nivel.png');
    // Esqueleto: usa os movimentos do jogador, com espada e escudo.
    // Aqui ele "renasce" perto do personagem.
    s.mobs.kill(bones, 0); Object.assign(bones, { gone: true, back: 0, x0: P.x - 2, y0: P.y }); await wait(1500); P.hp = 60; bones.max = bones.hp = 9000; bones.attack = { ...bones.attack, rate: 9999, min: s.combat.stats(c).defense + 20, max: s.combat.stats(c).defense + 26 }; c.items = { ...c.items }; bones.next = Date.now(); await live(() => P.hp < 60); await wait(150); await p.shot('combate-revide.png'); assert.equal(Math.trunc(await state(bones.id) / 1000), 1, 'esqueleto não bateu'); assert.ok([113, 114].includes(await state(bones.id) % 1000), 'golpe do esqueleto');
    // Quem apanha geme e quem morre grita, com o som da classe. Os arquivos existem e abrem.
    await p.until('cli.info.shouts.hurt > 0', 8000); assert.match(await p.ev('cli.info.shouts.last'), /pMaleScream[123]/); assert.equal(await p.ev('cli.info.shouts.dead'), 0); assert.deepEqual(await p.ev(`Promise.all(['pMaleScream1','pMaleScream2','pMaleScream3','pMaleDie','pFemaleScream1','pFemaleScream2','pDarkPain','pDarkDeath','pWpain1','pWpain2','pWdeath','eMonsterBoom1','eMonsterBoom2'].map(f=>fetch('/assets/Sound/'+f+'.wav').then(r=>r.arrayBuffer()).then(b=>new AudioContext().decodeAudioData(b)).then(b=>b.duration>.1))).then(l=>l.filter(v=>!v).length)`), 0);
    P.hp = 1; await live(() => P.dead); await wait(1800); assert.equal(await state(P.id), 3349); assert.deepEqual(await p.ev('[cli.info.shouts.dead, cli.info.shouts.last]'), [1, 'Sound/pMaleDie.wav']); await chat('Você morreu'); await p.shot('combate-queda.png'); await live(() => !P.dead); await wait(1500); await p.shot('combate-volta.png');
    assert.equal(Math.trunc(await state(P.id) / 1000), 0); assert.ok(await p.ev('cli.m._poc_stat(17)'), 'fora da praça'); assert.equal(await p.ev('H.vm.errors.length'), 0); assert.deepEqual(p.errors, []); console.log('combate: tudo certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('combate-erro.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
