// MU Helper no servidor, sem navegador. Números: MuHelper.xml; regras: OfflineLevelling.cpp e gObjMuBotPayForUse.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs'; import { M, N, fresh } from '../server/helper.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-helper-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), H = s.helper, id = (g, i) => g * 512 + i, wait = ms => new Promise(r => setTimeout(r, ms));
const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
for (const m of s.mobs.list) if (m.foe) { m.next = Infinity; m.gone = true; }
async function hero(name, cls, level, x, y, more = {}) {
  const PASS = 'senha-do-teste'; await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie, a = s.accounts.data[name.toLowerCase()], r = s.accounts.rules.classes[cls], c = { name, cls, level, str: 500, agi: 500, vit: 500, ene: 800, cmd: r.cmd, life: r.life, mana: r.mana, x, y, map: 0, zen: 0, items: {}, ...more }; a.chars.push(c);
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(p => p.name === name);
  return { p, c, ws, got, json: k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(o => o.k === k), said: r => got.filter(d => d[0] === 13).some(d => r.test(d.toString('utf8', 5))), casts: (n, from = 0) => got.slice(from).filter(d => d[0] === 19 && d.readUInt16LE(5) === n).length };
}
let next = 7e5; const mob = (z, x, y, hp = 1e9, more = {}) => { const m = z.mobs.spawn(3, x, y, 1, 0, { still: true }); Object.assign(m, { id: next++, zone: z, next: Infinity, hp, max: hp, ...more }); s.hop(m, x, y); return m; }, clean = z => { for (const m of z.mobs.list) if (m.id >= 7e5) { m.dead = true; m.gone = true; m.next = Infinity; } };
const spot = (() => { const w = s.world; for (let y = 60; y < 250; y++) for (let x = 60; x < 250; x++) { let ok = true; for (let j = -9; j <= 9 && ok; j++) for (let i = -9; i <= 9; i++) if (w.attr(x + i, y + j) & 13) { ok = false; break; } if (ok) return [x, y]; } throw new Error('sem campo'); })();
try {
  const [X, Y] = spot, h = await hero('Ajudante', 0, 79, X, Y, { skills: [4, 9, 3, 16] }), { p, c } = h, set = o => { c.helper = { ...fresh(), ...o }; return c.helper; };
  // ---- recusas e custo
  H.start(p); assert.equal(p.bot, undefined); await until(() => h.said(/nível 80/), 'nível'); c.level = 80; assert.equal(H.price(c, 5), 560); assert.equal(H.price(c, 205), 1120); assert.equal(H.price(c, 1000), 2800); assert.equal(H.rules.max, 1000);
  { const S = set({}); S.main[M.punch] = 0; assert.match(H.refuse(p), /magia/); S.main[M.punch] = 1; assert.equal(H.refuse(p), ''); const at = [p.x, p.y]; s.hop(p, 135, 125); assert.match(H.refuse(p), /segura/); s.hop(p, ...at); }
  // ---- golpe comum: vai até o monstro da área e ignora o de fora
  const a = mob(p.zone, X + 5, Y, 1), far = mob(p.zone, X + 12, Y); set({}).main[M.hunt] = 6; H.start(p); assert.ok(p.bot); await until(() => a.dead, 'matar'); await wait(600); assert.equal(far.hp, 1e9); assert.ok(p.x <= X + 6);
  // Volta ao ponto de partida depois do tempo marcado.
  c.helper.main[M.wait] = 1; await until(() => p.x === X && p.y === Y, 'voltar'); clean(p.zone);
  // Cobrança: 5 minutos, 560 de zen; sem zen, para.
  c.zen = 1000; for (let i = 0; i < 5; i++) { p.bot.paid = 0; p.bot.next = 0; H.tick(p, Date.now()); } assert.equal(p.bot.min, 5); assert.equal(c.zen, 440); for (let i = 0; i < 5; i++) { p.bot.paid = 0; p.bot.next = 0; H.tick(p, Date.now()); } assert.equal(p.bot, null); assert.equal(c.zen, 0);
  // ---- magias: básica, condição de monstros e de tempo
  let S = set({ skills: [4, 9, 3] }); S.sub[N.cond1] = 1; S.sub[N.many1] = 0; S.sub[N.late2] = 1; S.sub[N.delay2] = 1; const b1 = mob(p.zone, X + 3, Y); H.start(p); p.mp = 1e6; let from = h.got.length; p.ag = 1e6; await until(() => h.casts(4, from) >= 1 && h.casts(3, from) >= 1, 'básica e de tempo'); assert.equal(h.casts(9, from), 0, 'um monstro só não basta'); mob(p.zone, X, Y + 3); p.mp = p.ag = 1e6; await until(() => { p.mp = p.ag = 1e6; return h.casts(9, from) >= 1; }, 'dois monstros'); H.stop(p); assert.ok(b1.hp < 1e9);
  clean(p.zone); await wait(1500); s.hop(p, X, Y); S = set({ skills: [4, 0, 0] }); S.main[M.approach] = 1; mob(p.zone, X + 5, Y); p.mp = p.ag = 1e6; from = h.got.length; H.start(p); await until(() => h.casts(4, from) >= 1, 'magia de perto'); assert.equal(Math.trunc(Math.hypot(p.x - p.bot.aim.m.x, p.y - p.bot.aim.m.y)), 1, 'aproximou'); H.stop(p); s.hop(p, X, Y);
  // Sem mana: bebe a poção de mana; sem poção, golpe comum.
  clean(p.zone); S = set({ skills: [4, 0, 0] }); const b2 = mob(p.zone, X + 2, Y); p.mp = 0; c.items = { 12: { id: id(14, 6), lv: 0, skill: 0, luck: 0, opt: 0, dur: 2 } }; H.start(p); await until(() => b2.hp < 1e9, 'golpe sem mana'); H.stop(p); S.main[M.punch] = 0; p.mp = 0; p.prey = null; from = h.got.length; H.start(p); await until(() => h.casts(4, from), 'poção de mana'); assert.equal(c.items[12].dur, 1); H.stop(p); clean(p.zone);
  // ---- vida baixa: poção
  S = set({ skills: [4, 0, 0] }); c.items = { 13: { id: id(14, 3), lv: 0, skill: 0, luck: 0, opt: 0, dur: 5 } }; p.hp = Math.trunc(s.buffs.top(p) * .3); H.start(p); await until(() => c.items[13].dur < 5, 'poção'); await until(() => p.hp > s.buffs.top(p) * .5, 'vida'); H.stop(p);
  // ---- ajuda que falta
  S = set({ skills: [4, 0, 0], buffs: [16, 0, 0, 0, 0, 0] }); S.main[M.buff] = 1; p.mp = p.ag = 1e6; c.level = 200; H.start(p); await until(() => { p.mp = p.ag = 1e6; return p.buffs[4]; }, 'Soul Barrier'); await wait(100); from = h.got.length; await wait(700); assert.equal(h.casts(16, from), 0, 'não repete'); H.stop(p);
  // ---- chão: só o escolhido
  const drop = (it, x, y) => s.toss(x, y, it), plain = id(0, 0), gem = id(14, 13); S = set({ skills: [4, 0, 0] }); c.items = {}; const junk = { it: { id: plain, lv: 0, skill: 0, luck: 0, opt: 0, dur: 10 } }; drop(junk, X + 2, Y); drop({ it: { id: gem, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, X + 4, Y); drop({ zen: 77 }, X, Y + 4); c.zen = 0; H.start(p); const has = i => Object.values(c.items).some(t => t.id === i);  await until(() => has(gem) && c.zen >= 77, 'joia e zen'); assert.equal(has(plain), false);
  S.main[M.listed] = 1; S.names = ['kris']; p.bot.skip.clear(); await until(() => has(plain), 'item da lista'); H.stop(p);
  assert.equal(H.wanted(p, { main: Object.assign([...fresh().main], { [M.all]: 1 }), names: [] }, { rolls: new Map() }, { zen: 5, id: 1 }), false, '"todos" não inclui zen');
  // ---- andar por conta própria muda a área; morrer desliga
  S = set({}); H.start(p); h.ws.send(Buffer.from([1, X + 6, Y])); await until(() => p.x === X + 6, 'andar'); await until(() => p.bot.x === X + 6, 'nova área'); s.perish(p, p); assert.equal(p.bot, null); p.dead = false; p.hp = 100;
  // ---- opções vindas da página
  const main = fresh().main; main[M.hunt] = 3; H.ask(p, { op: 'main', a: main }); assert.equal(c.helper.main[0], 3); H.ask(p, { op: 'main', a: [1, 2] }); assert.equal(c.helper.main[0], 3); H.ask(p, { op: 'slots', s: [4, 777, 0], b: [16, 27, 0, 0, 0, 0], h: [0, 0] }); assert.deepEqual(c.helper.skills, [4, 0, 0]); assert.deepEqual(c.helper.buffs, [16, 0, 0, 0, 0, 0]); H.ask(p, { op: 'names', l: ['Bless', ' x<y> '], last: 1 }); assert.deepEqual(c.helper.names, ['Bless', 'xy']); await until(() => h.json('botset').at(-1)?.names.length === 2, 'guardado');
  // ---- grupo: aceita sozinho quem é amigo e a elfa cura e ajuda
  const e = await hero('Elfinha', 2, 200, X + 6, Y + 1, { skills: [26, 27, 28] }); s.friends.data.Elfinha = { list: ['Ajudante'], waits: [], mails: [], next: 1 }; s.friends.data.Ajudante = { list: ['Elfinha'], waits: [], mails: [], next: 1 }; s.hop(p, X + 6, Y); c.helper.main[M.friend] = 1; c.level = 200; H.start(p); assert.ok(p.bot, H.refuse(p)); s.party.invite(e.p, p); await until(() => p.party && p.party === e.p.party, 'grupo'); H.stop(p); assert.equal(H.welcome(p, e.p), false);
  e.c.helper = { ...fresh(), buffs: [27, 0, 0, 0, 0, 0] }; e.c.helper.main[M.party] = 1; e.c.helper.sub[N.partyHeal] = 1; e.p.mp = 1e6; p.hp = 1; H.start(e.p); await until(() => p.buffs[2], 'defesa no grupo'); await until(() => e.casts(26) >= 1, 'cura no grupo'); assert.equal(e.p.buffs[2], undefined); H.stop(e.p);
  console.log('MU Helper no servidor ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
