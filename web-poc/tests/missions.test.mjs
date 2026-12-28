// Missões comuns e missões guia no servidor, sem navegador. Números esperados: MuQuest.xml, GuideQuest.xml, MuQuest.cpp e GuideQuest.cpp.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs'; import { EV } from '../server/missions.mjs'; import { findPath } from '../server/world.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-missoes-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), M = s.missions, id = (g, i) => g * 512 + i, wait = ms => new Promise(r => setTimeout(r, ms));
const until = async (f, what, ms = 5000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
for (const m of s.mobs.list) if (m.foe) m.next = Infinity;
async function hero(name, cls, level, x = 168, y = 129) {
  const PASS = 'senha-do-teste'; await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie, a = s.accounts.data[name.toLowerCase()], r = s.accounts.rules.classes[cls], c = { name, cls, level, str: r.str, agi: r.agi, vit: r.vit, ene: r.ene, cmd: r.cmd, life: r.life, mana: r.mana, x, y, map: 0, zen: 0, items: {} }; a.chars.push(c);
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(p => p.name === name);
  return { p, c, ws, json: k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(o => o.k === k), said: r => got.filter(d => d[0] === 13).some(d => r.test(d.toString('utf8', 5))), do: o => ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])) };
}
const npc = (h, n) => h.p.zone.mobs.list.find(m => m.type - 256 === n && Math.hypot(m.x - h.p.x, m.y - h.p.y) < 12), face = (h, n) => { const m = npc(h, n); assert.ok(m, 'NPC ' + n); assert.equal(M.speak(h.p, m), true); return h.p; };
const kill = (p, n, map = p.zone) => M.slain(p, { type: 256 + n, zone: map });
try {
  // ---- dados: todo alvo, item, fala e portão existem
  for (const [book, l] of [['comum', M.main], ['guia', M.guide]]) for (const q of l.values()) {
    const at = `missão ${book} ${q.i}`; assert.ok(M.goal(q), at); for (const g of q.gifts) assert.ok(s.items.defs.has(g.id), at + ': prêmio ' + g.id); if (q.kind === 1) assert.ok(s.items.defs.has(id(q.a, q.b)), at + ': item'); if (q.kind === 2) assert.ok(M.goal(q).length > 1, at + ': monstro ' + q.a);
    if (q.gate > 0) assert.ok(s.maps.gates.has(q.gate), at + ': portão ' + q.gate); if (q.kind === 5) { assert.ok(s.maps.has(q.map), at + ': mapa'); assert.ok(!(s.maps.world(q.map).attr(q.x, q.y) & 12), `${at}: ponto fechado ${q.map} ${q.x},${q.y}`); }
  }
  { const web = await (await fetch(`http://127.0.0.1:${s.port}/api/missions`)).json(); assert.equal(web.main.length, 484); assert.equal(web.guide.length, 186); assert.equal(web.main.find(q => q.i === 2).say.title, 'Welcome to the world of Mu.'); assert.ok(web.main.every(q => q.say.title && (!q.npc || q.say.talk.length))); assert.deepEqual([2, 440, 217].map(i => web.main.find(q => q.i === i).tab), [2, 4, 3]); assert.equal(web.chapters[0], 'Travelers of the Continent'); }
  // ---- começo: a do nível 50 (a do nível 5 está desligada para todas as classes) e a guia da classe
  const h = await hero('Novato', 1, 4), { p, c } = h; assert.deepEqual(Object.keys(c.mq ?? {}), []); assert.equal(c.gq.i, 11); c.level = 5; M.pulse(p); assert.equal(c.mq, undefined); c.level = 50; M.pulse(p); assert.equal(c.mq[18].s, 1); assert.ok(h.said(/Nova missão/) || await wait(60) || h.said(/Nova missão/));
  // Chegar ao ponto exato cumpre as duas.
  s.travel(p, { map: 0, x: 166, y: 129, dir: 1 }); await until(() => !p.travel, 'viagem'); const b = Buffer.from([1, 167, 129]); h.ws.send(b); await until(() => c.mq[18].n === 1, 'chegar'); assert.equal(c.gq.s, 2);
  M.claim(p); assert.equal(c.gq.i, 14); assert.equal(c.zen, 100 * 50); /* missoes do precos.json */ for (const l of [M.main, M.guide]) assert.ok(Math.max(...[...l.values()].map(q => q.zen)) < 2e9, 'prêmio não cabe no limite de zen'); assert.equal(M.finish(p, 18), true); assert.equal(c.mq[18].s, 2); c.level = 5;
  // Conversa: só uma por capítulo, e a de falar com o soldado se cumpre falando de novo.
  face(h, 257); assert.deepEqual(M.offers(c, 257).map(l => l[0]), [2, 440]); assert.equal(M.accept(p, 3), true, 'o original aceita fora da ordem'); assert.equal(M.accept(p, 2), false); face(h, 257); assert.equal(c.mq[3].n, 1); assert.equal(M.offers(c, 257)[0][1], 2); assert.equal(M.finish(p, 3), true); assert.deepEqual(M.offers(c, 257)[0], [2, 0]);
  // Itens: contados na mochila e entregues.
  assert.equal(M.accept(p, 5), true); s.items.put(c, { id: id(14, 0), lv: 0, skill: 0, luck: 0, opt: 0, dur: 3 }); assert.equal(M.finish(p, 5), false); s.items.put(c, { id: id(14, 0), lv: 0, skill: 0, luck: 0, opt: 0, dur: 4 }); const apples = () => Object.values(c.items).filter(i => i.id === id(14, 0)).reduce((n, i) => n + i.dur, 0), had = apples(); assert.equal(M.finish(p, 5), true); assert.equal(apples(), had - 5);
  // Repetível: some ao concluir e volta a ser oferecida.
  c.level = 10; assert.equal(M.accept(p, 440), true); for (let i = 0; i < 12; i++) kill(p, 3); assert.equal(c.mq[440].n, 10); assert.equal(c.gq.n, 3); assert.equal(c.gq.s, 2); assert.equal(M.finish(p, 440), true); assert.equal(c.mq[440], undefined); assert.ok(c.level > 11); c.level = 10; c.exp = s.hud.exp(9); assert.ok(M.offers(c, 257).some(l => l[0] === 440));
  // Desistir marca e não volta; a repetível volta.
  M.accept(p, 440); M.quit(p, 440); assert.equal(c.mq[440], undefined); assert.equal(M.accept(p, 2), true); M.quit(p, 2); assert.equal(c.mq[2].s, 3); assert.ok(!M.offers(c, 257).some(l => l[0] === 2));
  // Longe do NPC não aceita.
  s.hop(p, 150, 129); assert.equal(M.accept(p, 4), false); s.hop(p, 168, 129);
  // ---- guia: pular uma e pular o capítulo
  M.claim(p); const now = c.gq.i; M.skip(p, false); assert.ok(c.gq.i > now); assert.equal(M.guide.get(c.gq.i).ch, 1); M.skip(p, true); assert.equal(M.guide.get(c.gq.i).ch, 2); assert.equal(c.gq.s, 1);
  // ---- grupo: quem está vivo e a até 9 casas
  const h2 = await hero('Parceiro', 1, 10); M.accept(p, 440); face(h2, 257); h2.c.mq = { 440: { s: 1, n: 0, d: 0 } }; if (!c.mq[440]) { face(h, 257); assert.equal(M.accept(p, 440), true); } const list = [p, h2.p]; p.party = h2.p.party = { list }; kill(p, 3); assert.deepEqual([c.mq[440].n, h2.c.mq[440].n], [1, 1]); s.hop(h2.p, 150, 129); kill(p, 3); assert.deepEqual([c.mq[440].n, h2.c.mq[440].n], [2, 1]); p.party = h2.p.party = null;
  // ---- eventos: a mesma faixa de entrada
  c.level = 60; c.mq = { 21: { s: 1, n: 0, d: 0 } }; const q21 = M.main.get(21); assert.equal(q21.kind, 16); M.event(p, EV.ccMonster); assert.equal(c.mq[21].n, 1); { const q = [...M.main.values()].find(q => q.kind === 15 && q.min >= 200); c.mq = { [q.i]: { s: 1, n: 0, d: 0 } }; M.event(p, EV.dsScore, 5); assert.equal(c.mq[q.i].n, 0); c.level = q.min; M.event(p, EV.dsScore, 1e9); assert.equal(c.mq[q.i].n, q.need); }
  // ---- prêmio: zen no limite, sem espaço e ciclo de dias
  c.mq = { 440: { s: 1, n: 10, d: 0 } }; face(h, 257); c.zen = 2e9; assert.equal(M.finish(p, 440), false); assert.equal(c.mq[440].n, 10); c.zen = 0; const q20 = M.main.get(20); c.level = 60; c.mq = { 20: { s: 1, n: 40, d: 0 } }; const full = structuredClone(c.items); while (s.items.put(c, { id: id(14, 13), lv: 0, skill: 0, luck: 0, opt: 0, dur: 30 }) >= 0); assert.equal(M.finish(p, 20), false); c.items = full; assert.equal(M.finish(p, 20), true); assert.ok(Object.values(c.items).some(i => i.id === id(14, 35))); assert.equal(q20.gifts.length, 3);
  { const day = 86400000, c2 = { cls: 1, level: 400, ml: 800, items: {}, mq: { 433: { s: 2, n: 1, d: Date.now() - 5 * day }, 436: { s: 2, n: 1, d: Date.now() - 6 * day }, 5: { s: 2, n: 5, d: 0 } } }; assert.equal(M.renew(c2), true); assert.deepEqual(Object.keys(c2.mq), ['5', '433']); }
  // Dia da semana e missão anterior: 515 é de segunda e pede a 513.
  { const q = M.main.get(515), who = { cls: 1, level: 380, zen: 1e6, items: {}, mq: { 513: { s: 2 } } }, monday = new Date(2026, 11, 21, 12).getTime(); assert.equal(M.fits(who, q, monday), true); assert.equal(M.fits(who, q, monday + 86400000), false); who.mq = {}; assert.equal(M.fits(who, q, monday), false); }
  // Item que só cai para quem tem a missão.
  { const q = [...M.main.values()].find(q => q.kind === 1 && q.mob !== -1); c.mq = {}; assert.equal(M.wants(c, { id: id(q.a, q.b) }), false); c.mq = { [q.i]: { s: 1, n: 0, d: 0 } }; assert.equal(M.wants(c, { id: id(q.a, q.b) }), true); let n = 0; for (let i = 0; i < 60000 && !n; i++) if (M.drop(p, { type: 256 + q.mob, zone: { n: q.map === -1 ? 0 : q.map } })) n++; assert.equal(n, 1); }
  // ---- soldado: ajuda até o nível 220
  face(h, 257); c.level = 60; M.ask(p, { op: 'help' }); assert.deepEqual([p.sum.atk, p.sum.def], [65, 62]); s.buffs.clear(p); c.level = 230; M.ask(p, { op: 'help' }); assert.ok(!p.sum.atk); c.level = 60;
  // ---- ir ao lugar e voltar ao NPC
  c.level = 60; c.mq = { 20: { s: 1, n: 0, d: 0 } }; M.ask(p, { op: 'go', i: 20 }); await until(() => !p.travel && p.zone.n === 1, 'ir'); assert.ok(p.path.length > 5); assert.deepEqual(p.path.at(-1), [84, 190]); c.mq[20].n = 40; M.ask(p, { op: 'job' }); M.ask(p, { op: 'days' }); await until(() => h.json('mqdays').length && h.json('mqjob').length, 'abas'); M.ask(p, { op: 'go', i: 20 }); await until(() => !p.travel && p.zone.n === 0, 'voltar'); assert.ok(Math.abs(p.x - 173) <= 1 && p.y >= 125 && p.y <= 130);
  // No mesmo mapa, anda de onde está: nada de portão. O MU Helper se desliga. Em cima do ponto, não sai do lugar.
  { const q = M.main.get(20), home = p.zone.n; c.level = 60; c.mq = { 20: { s: 1, n: 0, d: 0 } }; M.ask(p, { op: 'go', i: 20 }); await until(() => !p.travel && p.zone.n === 1, 'outro mapa passa pelo portão'); assert.notEqual(home, 1); p.path = []; await wait(700);
    const w = p.zone.world, far = [[230, 126], [215, 45], [200, 60]].map(([x, y]) => { for (let r = 0; r < 20; r++) for (let i = -r; i <= r; i++) if (w.walkable(x + i, y + r) && findPath(w, x + i, y + r, q.x, q.y, 65536)) return [x + i, y + r]; }).find(Boolean); s.hop(p, ...far); const from = [p.x, p.y];
    c.level = 80; s.helper.start(p); c.level = 60; assert.ok(p.bot, "Helper não ligou: " + s.helper.refuse(p)); M.ask(p, { op: 'go', i: 20 }); assert.ok(!p.bot); assert.ok(Math.abs(p.x - from[0]) <= 1 && Math.abs(p.y - from[1]) <= 1, 'saiu do lugar de uma vez'); assert.equal(p.travel, false); assert.deepEqual(p.path.at(-1), [q.x, q.y]); const n = p.path.length; await until(() => p.path.length < n - 1, 'andar'); assert.ok(Math.max(Math.abs(p.x - from[0]), Math.abs(p.y - from[1])) <= 4);
    p.path = []; await wait(700); s.hop(p, q.x, q.y); M.ask(p, { op: 'go', i: 20 }); await wait(100); assert.deepEqual([p.x, p.y, p.path.length], [q.x, q.y, 0]); await until(() => h.said(/já está no lugar/), 'aviso'); }
  console.log('Missões no servidor ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
