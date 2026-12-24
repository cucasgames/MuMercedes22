// Crywolf: a defesa da Fortaleza (mapa 34). Regras de Crywolf.cpp, CrywolfAltar.cpp e CrywolfStatue.cpp; números de Events/CryWolf.xml; tropas em tactics.mjs.
import fs from 'node:fs'; import path from 'node:path'; import { loadWorld } from './world.mjs'; import { loadTactics } from './tactics.mjs'; import { isNpc } from './mobs.mjs';
import { M, tally } from './season.mjs';
export const CRYWOLF = 34, STATUE = 204; const SEC = 1000, MIN = 60 * SEC, BLESS = 14 * 512 + 13, ELF = 340, TANKER = 348, BALGASS = 349, HAVEN = 118, LEVEL = 260, TURNS = 2, FREE = 0, HELD = 1, TRYING = 2, SPENT = 3;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]])), int = Math.trunc, FACES = ['Peace', 'Occupied', 'War'], CLS_ELF = 2, RANKS = 'DCBAS';

export function loadCrywolf(dataDir, file, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Events/CryWolf.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = n => [...xml.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0])), { players } = h;
  const START = rows('Start')[0], SPAN = Object.fromEntries(rows('Cycle').map(c => [c.State, (c.Hours * 3600 + c.Minutes * 60 + c.Seconds) * SEC])), GROUP = rows('MonsterGroupSettings')[0], TROOPS = rows('MonsterAIGroup').map(a => a.ID), KILL = rows('MvP_ScoreKillReward')[0], STEPS = Object.values(rows('MvP_RankScoreReward')[0]), EXP = Object.values(rows('MvP_RankExpReward')[0]), GAIN = rows('Benefit')[0], WEEK = new Map(rows('Week').map(w => [w.Number, w.Element]));
  const WORTH = { [BALGASS]: KILL.Balgass, [ELF]: KILL.DarkElf, 344: KILL.Balram, 341: KILL.Soram, 345: KILL.DeathSpirit, [TANKER]: KILL.Tanker };
  const faces = FACES.map(f => loadWorld(dataDir, `34_Crywolf_${f}.att`).att), saved = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file)) : { taken: 0 };
  const C = { state: 0, until: 0, taken: saved.taken, side: saved.taken, began: 0, turned: false, boss: null, called: 0, scores: new Map(), altars: [], shield: null, ran: '' }, beat = { at: 0 };
  const troops = loadTactics(dataDir, { players, spells: h.spells, claw: h.claw, vanish: h.vanish, put, blast: (m, x, y) => mark([[x, y, 6]], 600, 2) });
  const here = () => [...players.values()].filter(p => p.zone.n === CRYWOLF && !p.travel), all = t => { for (const p of players.values()) h.send(p, { k: 'info', text: t }); }, say = t => { for (const p of here()) h.send(p, { k: 'info', text: t }); }, mark = (l, ms, kind) => { for (const p of here()) h.send(p, { k: 'marks', l: l.map(a => [...a, ms, kind]) }); };
  function put(z, n, x, y, dir, dist, more = {}) { const at = z.world.attr(x, y) & 12 ? z.mobs.free(x - 3, y - 3, 7, 7) : [x, y]; if (!at) return null; const m = z.mobs.spawn(n, ...at, dir, dist, { once: true, bare: true, ...more }); if (more.el) m.el = more.el; h.born(z, m); return m; }

  // ---- o mapa: o chão de paz, de ocupação ou de guerra, os moradores e os monstros de sempre
  const rects = k => { // só os bits 1 (seguro) e 4 (parede), que são os que mudam para quem anda; linhas iguais viram um retângulo
    if (rects[k]) return rects[k]; const out = [], a = faces[0], b = faces[k], block = v => v & 12 ? 4 : 0; for (const bit of [1, 4]) for (const on of [0, 1]) { const open = new Map(); for (let y = 0; y < 257; y++) { const row = new Set(); for (let x = 0; y < 256 && x < 256; x++) { const i = 3 + y * 256 + x, f = v => bit === 4 ? block(v) : v & 1, is = i => f(a[i]) !== f(b[i]) && !!f(b[i]) === !!on; if (!is(i)) continue; const x0 = x; while (x < 255 && is(i + x + 1 - x0)) x++; row.add(x0 * 256 + x); } for (const [q, y0] of open) if (!row.has(q)) { out.push([q >> 8, y0, q & 255, y - 1, bit, on]); open.delete(q); } for (const q of row) if (!open.has(q)) open.set(q, y); } } return rects[k] = out;
  };
  const ground = (l, back) => { for (let i = 0; i < l.length; i += 40) for (const p of here()) floor(p, l.slice(i, i + 40), back); }, floor = (p, l, back) => h.send(p, { k: 'areas', l: back ? l.map(r => [...r.slice(0, 5), 1 - r[5]]) : l });
  function dress(z) {
    const was = z.side ?? 0, side = C.side; if (was !== side || !z.dressed) { if (was) ground(rects(was), true); faces[side].copy(z.world.att); if (side) ground(rects(side)); z.side = side; }
    const quiet = C.state >= 2 && C.state < 6; for (const m of [...z.mobs.list]) { const n = m.type - 256; if (m.ai || m.once) continue; if (isNpc(n)) { if (n >= STATUE && n <= 209 || n === 406 || n === 407) continue; const off = side > 0; if (!!m.gone !== off) { m.still = off; if (off) h.gone(z, m); else { m.gone = false; z.ground.show(m); } } } else if (quiet && !m.away) { if (!m.dead) z.mobs.kill(m, Date.now()); if (!m.gone) h.gone(z, m); m.away = true; m.back = Infinity; } else if (!quiet && m.away) { m.away = false; m.back = Date.now(); } } z.dressed = C.state + ':' + side;
  }
  const home = z => { C.altars = [205, 206, 207, 208, 209].map((n, i) => { const b = z.mobs.list.find(m => m.type === 256 + n); return { i, x: b?.x, y: b?.y, state: FREE, who: null, at: 0, last: 0, turns: 0 }; }); C.shield = null; };

  // ---- altares: só elfas de nível 260, na mesma casa, sem montaria; cada um aceita dois contratos
  const held = () => C.altars.filter(a => a.state === HELD), vigil = p => C.altars.find(a => a.who === p);
  function swear(p, i) {
    const a = C.altars[i], now = Date.now(); if (!a || p.dead || p.zone.n !== CRYWOLF) return; if (C.state !== 3 && C.state !== 4) return h.tell(p, `O altar ${i + 1} ainda não aceita contratos.`); if (a.state === SPENT || a.turns >= TURNS) return h.tell(p, `Os contratos do altar ${i + 1} acabaram.`); if (a.state !== FREE) return h.tell(p, `O altar ${i + 1} já tem quem o guarde.`);
    if (p.char.cls !== CLS_ELF || p.char.level < LEVEL) return h.tell(p, `Só elfas de nível ${LEVEL} ou mais podem guardar o altar.`); if (h.riding(p)) return h.tell(p, 'Não dá para fazer o contrato montando.'); if (vigil(p)) return; if (now - a.last < 10 * SEC) return h.tell(p, `O altar ${i + 1} ainda não aceita outro contrato. Tente daqui a pouco.`); if (p.x !== a.x || p.y !== a.y) return h.tell(p, `Fique exatamente em cima do altar ${i + 1} e tente de novo.`);
    Object.assign(a, { state: TRYING, who: p, at: now + 5 * SEC, last: now }); a.turns++; h.stop(p); say(`${p.name} está fazendo o contrato do altar ${i + 1}!`); h.tell(p, 'O contrato vale em 5 segundos. Não saia do lugar até terminar.'); show();
  }
  function release(a, now) { if (players.has(a.who.id)) h.tell(a.who, `O contrato do altar ${a.i + 1} foi desfeito.`); Object.assign(a, { state: a.turns >= TURNS ? SPENT : FREE, who: null, last: now }); show(); }
  function altars(now) {
    for (const a of C.altars) { const p = a.who; if (!p) continue; if (!players.has(p.id) || p.dead || p.travel || p.zone.n !== CRYWOLF || p.x !== a.x || p.y !== a.y) { release(a, now); continue; } if (a.state === TRYING && now >= a.at) { a.state = HELD; say(`${p.name} ligou a Musa ao altar ${a.i + 1}.`); show(); } }
    const l = held(), hp = l.reduce((n, a) => n + a.who.hp, 0), max = l.reduce((n, a) => n + h.buffs.top(a.who), 0); if (!l.length) { if (C.shield) say('A barreira da estátua do lobo desapareceu.'); C.shield = null; return; } if (!C.shield) say('A barreira da estátua do lobo foi erguida.'); else if (C.shield.n !== l.length) say(`Musas na barreira da estátua: ${l.length}. Vida: ${int(hp).toLocaleString('pt-BR')}.`); C.shield = { n: l.length, hp, max };
  }

  // ---- etapas
  const save = () => fs.writeFileSync(file, JSON.stringify({ taken: C.taken })), week = () => { const d = new Date(), n = 1 + int((d - new Date(d.getFullYear(), 0, 1)) / 864e5 / 7), e = WEEK.get(Math.min(52, n)) ?? 0; return e > 0 ? e : 1 + int(Math.random() * 5); };
  const lose = () => { C.taken = 1; }, elves = () => troops.bodies().filter(m => m.type === 256 + ELF), guard = on => { for (const m of troops.bodies()) if (!m.dead) m.shield = on ? Infinity : 0; };
  const view = now => ({ k: 'crywolf', s: C.state, taken: C.taken, ms: Math.max(0, C.until - now), lights: C.altars.map(a => a.state), elves: [elves().filter(m => !m.dead).length, elves().length], ...(C.boss && { boss: C.boss.dead ? 0 : Math.max(1, Math.ceil(C.boss.hp / C.boss.max * 100)) }), ...(C.shield && { wall: [Math.round(C.shield.hp / C.shield.max * 100), C.shield.n] }) }), show = () => { const v = view(Date.now()); for (const p of here()) h.send(p, v); };
  function enter(s, now) {
    C.state = s; C.until = s ? now + SPAN[s] : 0; C.called = now; const z = h.zone(CRYWOLF);
    if (s === 1) all('Balgass se uniu ao exército de Kundun e prepara o ataque à Fortaleza de Crywolf.');
    if (s === 2) { C.side = 2; dress(z); all('O exército de Balgass está pronto para atacar a Fortaleza de Crywolf.'); }
    if (s === 3) { all('O exército de Balgass marcha para a Fortaleza de Crywolf.'); home(z); C.scores.clear(); C.boss = null; C.turned = false; troops.wipe(); const el = week(); for (const g of TROOPS) if (g !== GROUP.BalgassAIGroup) troops.raise(z, g, el, { shield: Infinity }); for (const p of here()) h.send(p, { k: 'crywolf', rules: 1 }); }
    if (s === 4) {
      if (!held().length && !C.altars.some(a => a.state === TRYING)) { all('Sem a proteção das Musas, a estátua do lobo sagrado foi levada.'); lose(); return enter(5, now); }
      all('A batalha pela Fortaleza de Crywolf começou!'); guard(false); for (const e of elves()) for (const p of here()) if (Math.abs(p.x - e.x) <= 3 && Math.abs(p.y - e.y) <= 3 && !p.dead) { const x = p.x + Math.sign(p.x - e.x || 1) * 3, y = p.y + Math.sign(p.y - e.y || 1) * 3; if (z.world.walkable(x, y)) h.shove(p, x, y); } for (const g of TROOPS) troops.order(g, 1); C.began = now;
    }
    if (s === 5) finish(); if (s === 6) { C.side = C.taken; troops.wipe(); C.boss = null; dress(z); podium(); save(); } if (!s) { C.scores.clear(); C.altars = []; C.shield = null; } show();
  }
  function finish() {
    if (C.boss && !C.boss.dead) { all('Balgass continuou vivo até o fim da batalha.'); lose(); } else if (!C.boss) lose(); guard(true); all(C.taken ? 'A defesa falhou! A estátua do lobo sagrado caiu nas mãos de Balgass.' : 'A defesa venceu! A estátua do lobo sagrado foi protegida.');
    for (const a of C.altars) if (a.state === HELD && players.has(a.who.id)) { score(a.who, KILL.Contractor); if (!C.taken) gem(a.who); } const l = here(), top = best(); for (const p of l) { tally(p, M.wolf); if (!C.taken) tally(p, M.wolfWin); const n = C.scores.get(p.id) ?? 0, r = rank(n), exp = C.taken ? int(EXP[r] / 10) : EXP[r]; h.send(p, { k: 'crywolf', end: 1, won: !C.taken, rank: RANKS[r], exp, top }); if (exp > 0) h.exp(p, exp); }
  }
  const score = (p, n) => { C.scores.set(p.id, (C.scores.get(p.id) ?? 0) + n); return C.scores.get(p.id); }, rank = n => { let r = 0; STEPS.forEach((v, i) => { if (n >= v) r = i; }); return r; }, gem = p => h.toss(p.zone, p.x, p.y, { it: { id: BLESS, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, p.char);
  const leaders = () => here().filter(p => C.scores.get(p.id) > 0).sort((a, b) => C.scores.get(b.id) - C.scores.get(a.id)).slice(0, 5), best = () => leaders().map(p => [p.name, p.char.cls, C.scores.get(p.id)]), podium = () => { if (!C.taken) for (const p of leaders()) gem(p); };
  const NEWS = { 1: 'Prepare-se para o ataque do exército de Balgass à Fortaleza de Crywolf.' }, count = (now, a, b) => { const s = Math.ceil((C.until - now) / SEC); return s < 60 ? `${a} em ${s} segundo(s).` : `${b ?? a} em ${int(s / 60)} minuto(s).`; };
  function tick(now) {
    if (now < beat.at) return; beat.at = now + SEC; const z = h.zones.get(CRYWOLF); if (z && z.dressed !== C.state + ':' + C.side) dress(z);
    if (!C.state) { if (h.live?.('crywolf') === false) return; const d = new Date(now), day = d.toDateString(); if (START.DayOfWeek === d.getDay() && d.getHours() === START.Hour && d.getMinutes() === START.Minute && C.ran !== day) { C.ran = day; enter(1, now); } return; }
    if (z) z.used = now; if (C.state <= 3 && now - C.called >= 70 * SEC) { C.called = now; if (C.state === 1) all(NEWS[1]); if (C.state === 2) all(count(now, 'O contrato dos altares do lobo começa')); if (C.state === 3) all(count(now, 'O exército de Balgass ataca')); }
    if (C.state === 4 && C.boss?.dead) return enter(5, now);
    if (C.state === 3 || C.state === 4) altars(now);
    if (C.state === 4) {
      if (!C.altars.some(a => a.state === HELD || a.state === TRYING)) { all('Sem a proteção das Musas, a estátua do lobo sagrado foi levada.'); lose(); return enter(5, now); }
      if (!C.turned && now - C.began >= GROUP.MonsterAIChangeTime * SEC) { C.turned = true; all('O exército de Balgass começou a atacar a estátua do lobo sagrado.'); for (const g of TROOPS) troops.order(g, 2); }
      if (!C.boss && now - C.began >= GROUP.BalgassTurnUpTime * SEC) { troops.raise(h.zone(CRYWOLF), GROUP.BalgassAIGroup, week()); troops.order(GROUP.BalgassAIGroup, 1); C.boss = troops.live.get(GROUP.BalgassAIGroup).find(m => m.type === 256 + BALGASS); all('Balgass está chegando! Protejam a estátua do lobo sagrado.'); }
    }
    if (C.state >= 3 && C.state <= 5) show(); if (now >= C.until) enter(C.state === 6 ? 0 : C.state + 1, now);
  }
  return {
    C, troops, tick, enter: s => enter(s, Date.now()), swear, vigil, rects,
    kinds: n => n === CRYWOLF ? [ELF, 341, 344, 345, TANKER, BALGASS] : [], arrive(p) { if (p.zone.n !== CRYWOLF) return; if (C.side) floor2(p); h.send(p, view(Date.now())); }, home: p => C.state === 4 && p.zone.n === CRYWOLF && !p.zone.event ? HAVEN : 0,
    // Quem venceu a última batalha: os monstros do mundo nascem com 90% da vida.
    ease: n => GAIN.Enable && !C.taken && !(n === CRYWOLF && C.state >= 2 && C.state <= 5) ? GAIN.MonsterHPRate / 100 : 1,
    slain(p, m) { if (!m.ai || C.state !== 4) return; const n = m.type - 256; if (n === BALGASS) { say(`Balgass foi derrotado por ${p.name}!`); all('Balgass foi derrotado com a ajuda dos heróis.'); C.taken = 0; } if (n === ELF) say(`O Dark Elf do grupo ${m.ai.group} foi derrotado por ${p.name}.`); if (WORTH[n]) h.tell(p, `Seus pontos de MVP: ${score(p, WORTH[n]).toLocaleString('pt-BR')}.`); },
    talk(p, m) { const n = m.type - 256; if (n < STATUE || n > 209 || p.zone.n !== CRYWOLF) return false; if (n === STATUE) { h.send(p, { k: 'crywolf', rules: 1 }); return true; } if (C.state !== 3 && C.state !== 4) { h.tell(p, 'O altar só aceita contratos quando o exército de Balgass se aproxima.'); return true; } h.send(p, { k: 'crywolf', altar: n - 205, left: TURNS - (C.altars[n - 205]?.turns ?? 0) }); return true; },
    rehearse(p, what, secs) { if (what === 'comecar') return enter(1, Date.now()); if (what === 'seguinte') return C.state && enter(C.state === 6 ? 0 : C.state + 1, Date.now()); if (what === 'balgass') C.began = Date.now() - GROUP.BalgassTurnUpTime * SEC; },
  };
  function floor2(p) { const l = rects(C.side); for (let i = 0; i < l.length; i += 40) floor(p, l.slice(i, i + 40)); }
}
