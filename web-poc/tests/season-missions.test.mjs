// As 25 missões do passe, uma a uma: aqui as que nascem de uma ação do jogo; as outras têm prova no teste do seu sistema (lista no fim).
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
const real = Date.now, shift = new Date(2027, 1, 1, 12).getTime() - real(); Date.now = () => real() + shift; // sempre dentro da temporada 2 do cliente
const { start } = await import('../server/server.mjs'), { M } = await import('../server/season.mjs'), { fresh } = await import('../server/helper.mjs');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-missoes-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, wait = ms => new Promise(r => setTimeout(r, ms)), PASS = 'senha-do-teste', luck = Math.random;
const until = async (f, what, ms = 8000) => { const end = real() + ms; while (!f()) { if (real() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
const quiet = z => { for (const m of z.mobs.list) if (m.foe) { m.next = Infinity; m.gone = true; } }, it = (i, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more });
const BLESS = id(14, 13), SOUL = id(14, 14), LIFE = id(14, 16);
try {
  quiet(s.zone(0)); await s.accounts.add('Missoes', PASS); const r = s.accounts.rules.classes[1]; s.accounts.data.missoes.chars.push({ name: 'Missoes', cls: 1, level: 100, str: 500, agi: 500, vit: 500, ene: 500, cmd: 0, life: r.life, mana: r.mana, x: 140, y: 125, map: 0, zen: 1e9, items: {} });
  const C = (await call('login', { account: 'Missoes', password: PASS, server: 0 })).cookie, e = await call('enter', { name: 'Missoes' }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), said = []; ws.on('message', d => { if (d[0] === 22) ws.send(Buffer.from([18])); if (d[0] === 13) said.push(d.toString('utf8', 5)); });
  await until(() => [...s.players.values()].some(p => p.name === 'Missoes'), 'entrar'); const p = [...s.players.values()][0], c = p.char, done = n => { const m = c.pass?.m?.[n] ?? [0, 0]; return m[0] + m[1] * s.season.missions.get(n).ReqAmount; };
  const seen = []; const one = async (n, name, f, by = 1) => { const was = done(n); await f(); await until(() => done(n) >= was + by, `${name} não contou (${said.slice(-3).join(' / ')})`); seen.push(n); }, use = k => ws.send(Buffer.from([12, k]));
  let next = 9e5; const mob = type => { const m = p.zone.mobs.spawn(type, p.x + 1, p.y, 1, 0, { still: true }); Object.assign(m, { id: next++, zone: p.zone, next: Infinity, hp: 1, max: 100 }); m.attack = { ...m.attack, block: 0, defense: 0, absorb: 0 }; s.hop(m, p.x + 1, p.y); return m; };
  const slay = m => { for (let i = 0; i < 80 && !m.dead; i++) s.wound(p, m, { kind: 0, dmg: 50, cost: 0 }, 0); assert.ok(m.dead); }; Object.assign(p, { hp: 1e9 });

  await one(M.kill, 'matar monstro', () => slay(mob(3)));
  await one(M.mage, 'Mago Branco', () => slay(mob(135)));
  const lv = c.level; c.level = 1; c.exp = 0; // a experiência chega 0,8 s depois da morte
  await one(M.level, 'subir de nível', async () => { for (let i = 0; i < 8; i++) { const m = mob(3); m.level = m.attack.level = 100; m.hp = m.max = 40; slay(m); } await until(() => c.level > 1, 'subir'); }); c.level = lv;
  await one(M.potion, 'poção', () => { p.hp = 10; c.items[20] = it(id(14, 3), { dur: 3 }); use(20); }); Object.assign(p, { hp: 1e9 });
  await one(M.vacancy, 'Three Vacancy Box', () => { c.items[21] = it(id(14, 441)); use(21); });
  await one(M.dismantle, 'desmontar', () => { c.items[30] = it(id(20, 96)); s.satchel.message(p, { k: 'apart', at: 30 }); assert.ok(!c.items[30]); });
  await one(M.guard, 'consertar o Guardião', () => { c.items[22] = it(BLESS); c.items[40] = it(id(12, 471), { gua: { o: [0], e: 1 }, dur: 10 }); assert.equal(s.trainer.mend(p, 22, 40), ''); });
  await one(M.muun, 'consertar MUUN', () => { const m = [...s.muuns.infos.keys()].find(i => s.muuns.is(i)); c.muun = { 20: { ...it(m), dur: 5 } }; c.items[23] = it(LIFE); s.herd(p, { op: 'life', a: 23, b: 20 }); assert.equal(c.muun[20].dur, 255); });
  await one(M.soul, 'Poção de Soul', () => { for (const k of Object.keys(c.items)) if (+k >= 12) delete c.items[k]; const r = s.chaos.REGULAR.find(r => r.name === 'Poção de Soul'), at = r.need.map(([i], k) => { c.items[24 + k] = it(i, { dur: 1 }); return 24 + k; }); p.box = { type: 256 + 238, zone: p.zone, x: p.x, y: p.y }; s.chaos.ask(p, { k: 'box', at, go: true }); });
  await one(M.helper, 'MU Helper ligado', async () => { const w = p.zone.world; let at = null; for (let y = 60; y < 250 && !at; y++) for (let x = 60; x < 250 && !at; x++) if (!(w.attr(x, y) & 13)) at = [x, y]; s.hop(p, ...at); /* fora da área segura */ c.helper = fresh(); s.helper.start(p); assert.ok(p.bot, 'não ligou: ' + said.at(-1)); await wait(1200); }); s.helper.stop(p);
  await one(M.pick, 'picareta', async () => { const o = s.mining.holes[0]; s.travel(p, { map: o.map, x: o.x + 1, y: o.y, dir: 1 }); await until(() => p.zone.n === o.map && !p.travel, 'viajar'); quiet(p.zone); s.hop(p, o.x + 1, o.y); c.items[0] = it(id(0, 41), { dur: 255 }); Math.random = () => 0; p.box = null; s.mining.dig(p, o); Math.random = luck; });
  assert.deepEqual(seen.sort((a, b) => a - b), [0, 1, 3, 5, 6, 11, 12, 13, 19, 22, 23]);
  // As outras 14: mana e joia em helper; buff em cash; conserto, loja, amizade e carta em daily; Varca, Chaos, Blood e Devil em events; chefe em bosses; Crywolf em crywolf.
  console.log('missões do passe: ok (' + seen.length + ')'); ws.close();
} finally { Math.random = luck; await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); }
