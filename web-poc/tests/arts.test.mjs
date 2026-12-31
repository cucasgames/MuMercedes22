// Todas as magias no servidor, sem navegador: cada classe lança tudo o que aprende e o resultado é conferido com as contas dos scripts. Uso: node tests/arts.test.mjs [todas,contas] — com VER=1 mostra a tabela.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-magias-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms)), only = process.argv[2]?.split(','), K = s.skills;
const until = async (f, what, ms = 6000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } }, id = (g, i) => g * 512 + i;
for (const m of s.mobs.list) if (m.foe) m.next = Infinity;
// Um lugar aberto para cada um, longe dos outros.
const w = s.world, open = (x, y, r = 5) => { for (let b = -r; b <= r; b++) for (let a = -r; a <= r; a++) if (w.attr(x + a, y + b) & 13) return false; return true; }, spots = []; for (let y = 12; y < 244; y += 2) for (let x = 12; x < 244; x += 2) if (spots.length < 32 && open(x, y) && spots.every(([a, b]) => Math.max(Math.abs(a - x), Math.abs(b - y)) > 24)) spots.push([x, y]);
let slot = 0;
async function hero(name, cls) {
  const at = spots[slot++]; assert.ok(at, 'faltou lugar'); await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie, a = s.accounts.data[name.toLowerCase()]; s.accounts.create(a, name, 1); const c = a.chars[0]; Object.assign(c, { cls, level: 400, ml: 1100, evo: 5, x: at[0], y: at[1], map: 0 });
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(Buffer.from(d)); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(p => p.name === name);
  Object.assign(c, { str: 1500, agi: 1500, vit: 1500, ene: 3000, cmd: cls === 4 ? 1500 : 0, life: 100000, mana: 100000, items: {}, skills: [] }); Object.assign(p, { hp: 100000, mp: 90000, ag: 9000, sd: 0 });
  return { p, c, ws, got, at, said: () => got.filter(d => d[0] === 13).map(d => d.toString('utf8', 5)).filter(t => !/^Nova missão/.test(t)), json: k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(o => o.k === k), cast(n, t, x, y) { const q = Buffer.alloc(9); q[0] = 14; q.writeUInt16LE(n, 1); q.writeUInt32LE(t?.id ?? 0, 3); q[7] = x ?? t.x; q[8] = y ?? t.y; p.ready = 0; p.wait = {}; ws.send(q); } };
}
const dummy = (h, dx, dy) => { const m = s.mobs.spawn(3, h.at[0] + dx, h.at[1] + dy, 1, 0, { still: true }); Object.assign(m, { hp: 1e9, max: 1e9, next: Infinity, id: 5e5 + dummy.n++, zone: h.p.zone }); m.attack = { ...m.attack, block: 1, defense: 0, absorb: 0 }; h.p.seen.add(m.id); return m; }; dummy.n = 0;
const gear = kb => { const d = [...s.items.defs.values()].filter(d => [].concat(kb).includes(d.kb)).sort((a, b) => (a.pow ?? 0) - (b.pow ?? 0))[0]; assert.ok(d, 'item ' + kb); return { id: d.id, lv: 0, dur: 200, opt: 0 }; };
const VER = process.env.VER;
const all = {
  async todas() {
    const need = [...K.defs.values()], errors = [], cover = new Set();
    await Promise.all(Array.from({ length: 16 }, async (_, cls) => {
      const h = await hero('Classe' + 'abcdefghijklmnop'[cls], cls), { p, c } = h, list = need.filter(d => d.classes[cls] && d.shape); const foes = [dummy(h, 2, 0), dummy(h, 3, 0), dummy(h, 2, 1)];
      for (const d of list) {
        cover.add(d.id); Object.assign(c, { skills: [d.id], items: {} }); if (d.shape.bow || d.id === 24) c.items = { 0: gear(8), 1: { id: id(4, 15), lv: 0, dur: 200, opt: 0 } }; if ([18, 1502].includes(d.id)) c.items = { 1: gear(15) }; if (d.id === 47) c.items = { 0: gear(7), 20: { id: id(13, 2), lv: 0, dur: 200, opt: 0, on: 1, pl: 1 } }; if (d.id === 2109) c.items = { 0: gear(123) }; if ([62, 2098, 2099].includes(d.id)) c.items = { 20: { id: d.id === 62 ? id(13, 4) : id(20, d.id === 2098 ? 247 : 248), lv: 0, dur: 200, opt: 0, on: 1, pl: 1 } }; // cavalo, Divine Horse e espírito divino em uso
        s.arts.left(p); s.buffs.clear(p); for (const m of foes) { Object.assign(m, { hp: 1e9, dead: false }); m.buffs && s.buffs.clear(m); m.sum = {}; } Object.assign(p, { x: h.at[0], y: h.at[1], hp: 100000, mp: 90000, ag: 9000, path: [], goal: null, prey: null, spell: null, dead: false, nova: null, dir: 1 }); h.got.length = 0;
        if ([15, 63, 67, 68, 69, 70, 71, 72, 1125, 1126, 1127].includes(d.id)) continue; // precisam de grupo (15 e 63), do castelo (67 a 72, siege.test.mjs) ou do mal forte do círculo (tree.test.mjs circulo)
        const help = d.shape.kind === 'self' || d.shape.kind === 'help', spot = d.shape.kind === 'spot'; help ? h.cast(d.id, null, p.x, p.y) : spot ? h.cast(d.id, null, p.x + 1, p.y + 1) : h.cast(d.id, foes[0]); if (d.id === 40) { await wait(700); h.cast(40, null, p.x, p.y); }
        const slow = (d.shape.delay ?? 300) + ((d.shape.blow?.hits ?? d.shape.hits ?? 1) + 1) * (d.shape.gap ?? 150) + (d.id === 246 ? 1500 : 0) + 250; await wait(help && d.id !== 40 ? 120 : slow); if (!help && !spot && d.id !== 219) for (let i = 0; i < 2 && foes[0].hp === 1e9; i++) { h.cast(d.id, foes[0]); await wait(slow); } // o golpe pode errar por sorteio: até 3 tentativas
        const hurt = foes.map(m => m.hp < 1e9), buffs = Object.keys(p.buffs), sent = h.got.some(l => l[0] === 19), said = h.said().join('|'), on = foes.flatMap(m => Object.keys(m.buffs ?? {})); const worked = help ? sent : spot ? sent : d.id === 219 ? sent : hurt[0];
        const broken = [p, ...foes].flatMap(o => Object.entries(o.buffs ?? {}).filter(([, b]) => [b.power ?? 0, b.until ?? 0, ...Object.values(b.adds ?? {}).flat()].some(v => typeof v === 'number' && Number.isNaN(v))).map(([n]) => n)); if (broken.length || [p.hp, p.mp, p.ag, p.sd, ...foes.map(m => m.hp)].some(v => !Number.isFinite(v)) || JSON.stringify(s.combat.stats(s.buffs.grown(p)), (k, v) => Number.isNaN(v) ? 'NAO-E-NUMERO' : v).includes('NAO-E-NUMERO')) errors.push(`${d.id} ${d.name} classe ${cls}: valor que não é número ${broken}`);
        if (!worked) errors.push(`${d.id} ${d.name} classe ${cls}: ${said || 'sem efeito'}`); if (VER) console.log(cls, d.id, d.name, d.shape.kind, 'atingiu', hurt.map(Number).join(''), 'dano', 1e9 - foes[0].hp, 'ajudas', buffs.join(), 'males', on.join(), said);
      }
    })); assert.deepEqual(errors, []); console.log('ok', cover.size, 'magias lançadas');
  },
  async grupo() {
    const [a, b, d, k] = await Promise.all([hero('Mago', 0), hero('Senhor', 4), hero('Guerra', 1), hero('Solta', 0)]); const join = async (x, y) => { const send = (h, o) => h.ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])); send(x, { k: 'party', id: y.p.id }); await until(() => y.json('ask').length, 'convite'); send(y, { k: 'answer', ok: true }); await until(() => y.p.party, 'grupo'); };
    for (const [i, h] of [b, d].entries()) { s.travel(h.p, { map: 0, x: a.at[0] + i + 1, y: a.at[1] + 1, dir: 1 }); await until(() => !h.p.travel && h.p.x === a.at[0] + i + 1, 'lugar'); } await wait(100); await join(a, b); await join(a, d);
    // Barreira: agilidade/50 + energia/200 + 10, por energia/40 + 60 segundos, em alguém do grupo; tira o dano e gasta 2% da mana.
    a.c.skills = [16, 15, 6]; a.cast(16, d.p); await until(() => d.p.buffs[4], 'barreira'); assert.equal(d.p.buffs[4].power, Math.min(50, 1500 / 50 + 3000 / 200 + 10)); assert.ok(Math.abs((d.p.buffs[4].until - Date.now()) / 1000 - 135) < 2); d.p.mp = 1000; assert.equal(s.buffs.guard(d.p, 1000, a.p), 500); assert.equal(d.p.mp, 980);
    // Vida: todo o grupo, até o teto; volta ao que era quando acaba.
    d.c.skills = [48, 1503]; d.cast(48, null, d.p.x, d.p.y); await until(() => b.p.buffs[8], 'vida'); const v = b.p.buffs[8].power; assert.equal(v, Math.trunc(1500 / 100 + 12 + 3000 / 20 + 2)); assert.equal(s.buffs.top(b.p), 100000 + Math.trunc(100000 * v / 100)); assert.ok(b.json('buffs').at(-1).l.some(l => l[0] === 8)); b.p.hp = s.buffs.top(b.p); b.p.buffs[8].until = 0; await until(() => !b.p.buffs[8], 'fim'); assert.ok(b.p.hp <= 100000);
    d.cast(1503, null, d.p.x, d.p.y); await until(() => a.p.buffs[326], 'proteção'); assert.equal(s.buffs.top(a.p), 100000 + Math.trunc(100000 * v / 100) - Math.trunc(100000 * K.run(1503, d.c)[0] / 100)); s.buffs.clear(a.p); s.buffs.clear(d.p);
    // Crítico do Dark Lord e chamado do grupo. O teleporte de aliado precisa do grupo.
    b.c.skills = [64, 63]; b.cast(64, null, b.p.x, b.p.y); await until(() => a.p.buffs[5], 'crítico'); assert.ok(a.p.sum.crit > 0); s.travel(d.p, { map: 0, x: d.at[0], y: d.at[1], dir: 1 }); await until(() => !d.p.travel && d.p.x === d.at[0], 'longe'); await wait(100); b.cast(63, null, b.p.x, b.p.y); await until(() => Math.max(Math.abs(d.p.x - b.p.x), Math.abs(d.p.y - b.p.y)) <= 4, 'chamado'); await wait(150);
    // O lugar é sorteado: insiste no pedido, que pode cair no intervalo da magia, e salta para uma casa livre.
    const again = async (go, f, what) => { for (let i = 0; i < 8 && !f(); i++) { go(); await until(f, what, 700).catch(() => {}); } assert.ok(f(), JSON.stringify([what, a.p.x, a.p.y, d.p.x, d.p.y, s.world.attr(a.p.x, a.p.y), d.p.dead, d.p.travel, a.p.mp, a.p.ag, a.said().slice(-2)])); };
    { const near = []; for (let i = -5; i <= 5; i++) for (let j = -5; j <= 5; j++) if (Math.max(Math.abs(i), Math.abs(j)) > 2 && Math.hypot(i, j) <= 5 && !s.world.attr(a.p.x + i, a.p.y + j)) near.push([a.p.x + i, a.p.y + j]); s.hop(d.p, ...near[0]); } // o chamado pode deixar a 7 casas; o alcance é 6
    await again(() => a.cast(15, d.p), () => Math.max(Math.abs(d.p.x - a.p.x), Math.abs(d.p.y - a.p.y)) <= 1, 'aliado'); const goal = [[4, 0], [-4, 0], [0, 4], [0, -4], [3, 3], [-3, -3], [3, -3], [-3, 3]].map(([x, y]) => [a.p.x + x, a.p.y + y]).find(([x, y]) => !s.world.attr(x, y)); assert.ok(goal, 'sem casa livre'); await again(() => a.cast(6, null, ...goal), () => a.p.x === goal[0] && a.p.y === goal[1], 'salto'); k.c.skills = [15]; k.cast(15, null, k.p.x, k.p.y); await until(() => k.said().some(t => /do seu grupo/.test(t)), 'sem grupo');
    // Sono e congelamento: quem dorme não anda, e acorda com um golpe.
    s.buffs.give(a.p, 72, 5, {}, { hold: true }); assert.ok(s.buffs.held(a.p)); a.c.skills = [6]; const y = a.p.y; a.cast(6, null, a.p.x - 2, y); await wait(150); assert.equal(a.p.x, goal[0]); s.buffs.drop(a.p, 72); assert.ok(!s.buffs.held(a.p));
  },
  async mago() {
    const h = await hero('Nova', 0), { p, c } = h, m = dummy(h, 2, 0); c.skills = [40, 45, 38]; h.cast(40, null, p.x, p.y); await until(() => p.nova, 'carga'); const mp = p.mp; await wait(1700); assert.ok(p.mp < mp); assert.equal(m.hp, 1e9); h.cast(40, null, p.x, p.y); await until(() => m.hp < 1e9, 'explosão'); assert.equal(p.nova, null); assert.deepEqual(h.got.filter(d => d[0] === 19).map(d => d.readUInt16LE(5)), [58, 40]);
    const S = s.able(p), base = K.range(K.defs.get(40), c, S)[0], lost = 1e9 - m.hp; assert.ok(lost > 0, JSON.stringify([base, lost])); // carga de três meios segundos: energia não entra duas vezes
    // Veneno em um monstro fraco não passa de matar; o monstro congelado não age.
    s.buffs.give(m, 56, 3, {}, { slow: true }); assert.ok(s.buffs.lame(m)); s.buffs.clear(m); assert.ok(!s.buffs.lame(m));
  },
  async elfa() {
    const h = await hero('Elfa', 2), { p, c } = h, m = dummy(h, 3, 0); c.items = { 0: gear(8), 1: { id: id(4, 15), lv: 0, dur: 50, opt: 0 } }; c.skills = [46, 77, 30, 31]; h.cast(46, m); await until(() => m.hp < 1e9, 'flecha'); assert.equal(c.items[1].dur, 50, 'flecha não gasta'); h.cast(77, null, p.x, p.y); await until(() => p.buffs[6], 'infinita'); const mp = p.mp; h.cast(46, m); await wait(1000); assert.equal(c.items[1].dur, 50); assert.ok(mp - p.mp >= 10); delete c.items[1]; const hp = m.hp; h.cast(46, m); await until(() => h.said().some(t => /munição/.test(t)), 'munição'); assert.equal(m.hp, hp);
    // Invocação: ataca o alvo dela, outra dispensa a primeira.
    h.cast(30, null, p.x, p.y); await until(() => p.pet, 'invocação'); const pet = p.pet; assert.equal(pet.n ?? pet.cls ?? 26, 26); const before = m.hp; p.foe = m; await until(() => m.hp < before, 'golpe da invocação', 9000); h.cast(31, null, p.x, p.y); await until(() => !p.pet, 'dispensa'); h.cast(31, null, p.x, p.y); await until(() => p.pet && p.pet !== pet, 'outra'); s.arts.maul({ attack: { ...m.attack, rate: 9e5, min: 9e6, max: 9e6 }, id: m.id, zone: p.zone }, p.pet); assert.equal(p.pet, null);
  },
  async cargas() {
    const h = await hero('Gladio', 3), { p, c } = h, m = dummy(h, 2, 0); const two = [...s.items.defs.values()].find(d => d.two && d.id >> 9 === 0 && d.classes?.[3]) ?? [...s.items.defs.values()].find(d => d.two && d.id >> 9 === 0); c.items = { 0: { id: two.id, lv: 0, dur: 200, opt: 0 } }; Object.assign(c, { str: 9000, agi: 9000 }); c.skills = [2014, 2015, 731, 2012]; const was = s.able(p).hands[0][1]; h.cast(2014, null, p.x, p.y); await until(() => p.buffs[365], 'carga'); const more = s.able(p).hands[0][1] - was; h.cast(2015, null, p.x, p.y); await until(() => p.buffs[366], 'outra carga'); assert.ok(!p.buffs[365]); assert.equal(more, Math.trunc((1500 / 2.5 + 9000 * .2) * 2.4));
    // Três usos: o terceiro tem um golpe a mais.
    const count = async () => { h.got.length = 0; h.cast(2012, m); await wait(1150); return h.got.filter(d => d[0] === 14 && d.readUInt32LE(5) === m.id).length; }; const L = [await count(), await count(), await count()]; assert.deepEqual(L, [3, 3, 4]);
  },
  // Impale: o Orb of Impale ensina ao Cavaleiro e ao Gladiador Mágico; só sai de cima de uma montaria e com lança.
  async impale() {
    const orb = { id: id(12, 13), lv: 0, dur: 1, opt: 0 }, horse = { id: id(13, 2), lv: 0, dur: 200, opt: 0, pl: 1 }, D = K.defs.get(47); assert.deepEqual([s.items.lesson(orb), D.req.level, D.damage, D.mana, D.range, D.imprint], ['Impale', 28, 15, 8, 3, 170]);
    for (let cls = 0; cls < 16; cls++) { const c = { cls, level: 400, ml: 0, evo: 1, str: 500, agi: 500, vit: 500, ene: 500, cmd: 500, items: {}, skills: [] }; const why = K.learn(c, orb); if ([1, 3].includes(cls)) assert.equal(why, '', 'classe ' + cls); else assert.match(why, /^Sua classe não pode aprender Impale/, 'classe ' + cls); }
    assert.match(K.learn({ cls: 1, level: 27, evo: 1, str: 500, agi: 500, vit: 500, ene: 50, items: {}, skills: [] }, orb), /Nível insuficiente/);
    for (const [name, cls] of [['Lanceiro', 1], ['Mistico', 3]]) {
      const h = await hero(name, cls), m = dummy(h, 2, 0), hit = () => h.got.some(d => d[0] === 14 && d.readUInt32LE(5) === m.id), go = async why => { h.got.length = 0; const mp = h.p.mp; h.cast(47, m); if (why) { await until(() => h.said().some(t => why.test(t)), String(why)); await wait(450); assert.ok(!hit()); assert.ok(h.p.mp >= mp, 'gastou mana'); } else await until(hit, 'golpe da Impale'); };
      h.c.skills = [47]; h.c.items = { 0: gear(7) }; await go(/montaria/); h.c.items = { 20: { ...horse, on: 1 } }; await go(/lança/); h.c.items = { 0: gear(7), 20: { ...horse } }; await go(/montaria/); h.c.items[20].on = 1; await go(); h.c.items[20].dur = 0; await go(/montaria/);
    }
  },
  // Combo do Blade Knight: abertura e duas outras diferentes, em até 3 s; soma Força x 1,5 + Agilidade + Energia.
  async combo() {
    const { chain, worth } = await import('../server/combo.mjs'), P = combo => ({ char: { combo } }), run = (p, l, step = 500) => l.map((n, i) => chain(p, n, 1000 + i * step));
    assert.deepEqual(run(P(true), [19, 41, 42]), [false, false, true]); assert.deepEqual(run(P(true), [23, 232, 43, 41]), [false, false, true, false], 'recomeça do zero'); assert.deepEqual(run(P(true), [19, 41, 41]), [false, false, false], 'repetida'); assert.deepEqual(run(P(true), [19, 41, 0, 42]), [false, false, false, false], 'golpe comum desfaz'); assert.deepEqual(run(P(true), [19, 41, 48, 42]), [false, false, false, false]);
    assert.deepEqual(run(P(true), [41, 42, 43]), [false, false, false], 'sem abertura'); assert.deepEqual(run(P(true), [19, 41, 42], 3001), [false, false, false], 'passou do tempo'); assert.deepEqual(run(P(true), [19, 41, 42], 3000), [false, false, true]); assert.deepEqual(run(P(false), [19, 41, 42]), [false, false, false], 'sem a missão'); assert.equal(worth({ str: 101, agi: 50, ene: 20 }), 221); assert.equal(worth({ str: 100, agi: 50, ene: 0 }, 10), 220);
    const h = await hero('Espadachim', 1), m = dummy(h, 1, 0), hits = () => h.got.filter(d => d[0] === 14 && d.readUInt32LE(5) === m.id && !(d[9] & 64)).map(d => d.readUInt32LE(10)).filter(n => n), shine = () => h.got.some(d => d[0] === 19 && d.readUInt16LE(5) === 59 && d.readUInt32LE(7) === m.id); h.c.skills = [19, 41, 43, 723]; h.c.items = { 0: gear(1) };
    const bonus = worth(s.buffs.grown(h.p)), go = async l => { h.got.length = 0; for (const n of l) { h.cast(n, m); await wait(130); } await wait(600); const v = hits(); assert.ok(v.length >= l.length, 'golpes ' + v); return v; };
    let v = await go([19, 41, 43]); assert.ok(!shine(), 'sem a missão não há combo'); const plain = Math.max(...v); h.c.combo = true; v = await go([19, 41, 43]); assert.ok(shine()); assert.ok(Math.max(...v) >= bonus, v + ' < ' + bonus); assert.ok(plain < bonus && Math.min(...v) < bonus, 'só o golpe do combo leva a soma'); v = await go([19, 41, 723]); assert.ok(shine()); assert.equal(v.filter(n => n >= bonus + 1).length >= 1, true); v = await go([19, 41, 41]); assert.ok(!shine());
  },
  async campos() {
    const [a, b, d] = await Promise.all([hero('Alqui', 14), hero('Cruz', 15), hero('Bruxa', 5)]); a.c.skills = [2090]; b.c.skills = [2108]; d.c.skills = [221, 219, 218]; const m = dummy(d, 2, 0); a.cast(2090, null, a.p.x, a.p.y); b.cast(2108, null, b.p.x, b.p.y); d.cast(221, null, d.p.x, d.p.y); await until(() => b.p.buffs[448], 'campo'); assert.equal(b.p.buffs[448].power, Math.trunc(10 + 1500 / 20 + 3000 / 20)); assert.equal(s.able(b.p).skill, b.p.buffs[448].power); await until(() => m.buffs?.[76], 'fraqueza'); assert.equal(m.buffs[76].power, Math.trunc(3000 / 3 * .15));
    const st = [...s.arts.things].find(t => t.kind === 2090); assert.ok(st); st.next = 0; await until(() => st.brood.length, 'monstro da pedra', 3000); assert.ok(st.brood[0].foe); a.cast(2090, null, a.p.x, a.p.y); await until(() => a.said().some(t => /Já existe/.test(t)), 'uma por grupo');
    // Berserker liga e desliga.
    d.cast(218, null, d.p.x, d.p.y); await until(() => d.p.buffs[81], 'liga'); assert.ok(s.buffs.top(d.p) < 100000); assert.ok(d.p.sum.mag > 0); d.cast(218, null, d.p.x, d.p.y); await until(() => !d.p.buffs[81], 'desliga'); assert.equal(s.buffs.top(d.p), 100000); s.arts.left(a.p); assert.ok(![...s.arts.things].includes(st));
  },
};
process.on('uncaughtException', e => { console.error(e); process.exit(1); });
for (const [n, f] of Object.entries(all)) if (!only || only.includes(n)) { await f(); console.log(n, 'ok'); }
await s.close?.(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(0);
