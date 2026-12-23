// Magias que fazem mais do que dano: ajudas, males, invocações, campos e saltos. Regras de ObjUseSkill.cpp, ObjAttack.cpp, ConfusionStone.cpp e dos scripts de magia; as contas saem dos arquivos do servidor.
import fs from 'node:fs';
import path from 'node:path';
import { dirOf } from './mobs.mjs';
import { findNear, stepMs } from './world.mjs';
const int = Math.trunc, FOREVER = -1, far = (a, b) => int(Math.hypot(a.x - b.x, a.y - b.y)), SHIELD = 15, PET = { 30: 26, 31: 32, 32: 21, 33: 20, 34: 10, 35: 150, 36: 151 };
const STANCE = [324, 325, 326], CHARGE = [365, 366, 367], ROAM = 15; // m_MoveRange das invocações
export function loadArts(dataDir, h) {
  const { skills, buffs, combat, items, players } = h, read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), F = (n, ...v) => combat.formula('Character', n, ...v), roll = n => Math.floor(Math.random() * n), { give, drop, top } = buffs;
  const crowd = 9, sum = p => buffs.grown(p), run = (d, p, ...v) => skills.run(d.id, sum(p), ...v), total = p => p.char.level + (p.char.ml ?? 0), arm = (p, i) => { const it = p.char.items?.[i]; return it && it.dur > 0 ? items.defs.get(it.id) : null; };
  // Quem recebe as magias de grupo: os companheiros a até nove casas (PartySkillRange), ou só quem lança.
  const kin = p => p.party ? p.party.list.filter(o => o.zone === p.zone && !o.dead && !o.travel && far(p, o) <= crowd) : [p], ally = (p, t) => t?.ws && (t === p || p.party && t.party === p.party) ? t : p, ground = z => z.world, wall = (z, x, y) => ground(z).attr(x, y) & 4;
  const toggle = (p, n, adds) => p.buffs[n] ? drop(p, n) : give(p, n, FOREVER, adds);
  const clean = (z, x, y, r) => { for (let i = 0; i < 50; i++) { const a = x + roll(r * 2 + 1) - r, b = y + roll(r * 2 + 1) - r; if (a >= 0 && b >= 0 && a < 256 && b < 256 && !(ground(z).attr(a, b) & 13) && (a !== x || b !== y)) return [a, b]; } return null; };
  const heal = (p, t, n) => { t.hp = Math.min(top(t), t.hp + int(n)); if (t !== p) h.vital(t); }, shield = (p, t, n) => { t.sd = Math.min(h.tops(t).sd, t.sd + int(n)); if (t !== p) h.vital(t); };
  // ---- males. A resistência do alvo não entra na conta da versão web.
  const poison = (p, m) => give(m, 55, 10, {}, { by: p, dot: e => Math.max(1, e.hp * 3 / 100) }), chill = (m, secs = 10) => give(m, 86, secs, {}, { slow: true }), freeze = (m, secs) => give(m, 56, secs, {}, { slow: true });
  const burn = (n, p, m, dot, secs) => give(m, n, secs, {}, { by: p, power: dot, dot: () => dot }), chance = n => roll(100) < n;

  // ---- corpos postos pelas magias: vivem no mapa, mas não são monstros
  const things = new Set();
  const put = (p, n, x, y, more = {}) => { const m = p.zone.mobs.spawn(n, x, y, 1, 0, { foe: false, still: true, back: Infinity }); Object.assign(buffs.init(m), { owner: p, home: p.zone, ...more }); h.born(p.zone, m); things.add(m); return m; };
  const take = m => { if (!things.delete(m)) return; for (const l of m.brood ?? []) if (!l.dead) h.gone(l.zone, l); if (m.owner.pet === m) m.owner.pet = null; if (!m.dead) h.gone(m.home, m); };
  const mine = (p, kind) => [...things].filter(m => m.owner === p && m.kind === kind);
  // Campos: 221 e 222 da Summoner, 246 da Lemuria, 2108 do Crusader e a pedra do Alquimista.
  function field(p, d, n, x, y, secs, work) { mine(p, d.id).forEach(take); return put(p, n, x, y, { kind: d.id, until: Date.now() + secs * 1000, pulse: Date.now() + 1000, work }); }
  const foes = (z, at, r) => z.mobs.list.filter(m => m.foe && !m.dead && !m.gone && !m.shut && far(m, at) <= r);
  const stones = new Map([...read('Skills/ConfusionStone.xml').matchAll(/<Map Number="(\d+)"\s*MonsterIndex="(-?\d+)"/g)].map(m => [+m[1], +m[2]])), STONE = Object.fromEntries([...read('Skills/ConfusionStone.xml').match(/<ConfusionStone [^>]*>/)[0].matchAll(/(\w+)="(\d+)"/g)].map(m => [m[1], +m[2]]));
  function stone(p, d) {
    const n = stones.get(p.zone.n), at = clean(p.zone, p.x, p.y, 2); const rate = Math.min(100, int(F(57, sum(p).vit))); const every = STONE.MonsterRegenTime * 1000;
    const m = field(p, d, 962, ...at, STONE.DisappearTime, now => { let l = m.brood[0]; if (l?.dead) { if (!l.noted) { l.noted = true; m.next = now + every; } if (now < m.next) return; m.brood = []; l = null; } if (l || now < m.next) return; const s = clean(m.home, m.x, m.y, 2); if (!s) return; l = m.home.mobs.spawn(n, ...s, roll(8), 5, { back: Infinity }); l.attack = { ...l.attack, expLevel: int((l.attack.expLevel || l.level * 4) * rate / 100) }; h.born(m.home, buffs.init(l)); m.brood = [l]; });
    m.brood = []; m.next = Date.now() + every * 2 - 2000; give(p, 443, STONE.DisappearTime);
  }
  // Invocações: uma por pessoa; lançar de novo dispensa. Seguem quem as chamou e batem no alvo dele ou em quem estiver perto.
  function summon(p, d, n, more = {}) {
    const at = [p.x - 1, p.y + 1], spot = wall(p.zone, ...at) ? [p.x, p.y] : at, m = put(p, n, ...spot, { kind: 'pet', way: [], next: Date.now() + 600, ...more }); if (more.max) m.hp = more.max; p.pet = m; return m;
  }
  function pet(m, now) {
    const p = m.owner; if (m.path === undefined || now < m.next || m.hold > now) return; const { world, mobs } = m.home, sees = m.sees ?? 7, ok = t => t && t.foe && !t.dead && !t.gone && !t.shut && t.zone === m.home && far(t, p) <= ROAM; if (!ok(m.prey)) m.prey = ok(p.foe) ? p.foe : foes(m.home, m, sees).filter(ok).sort((a, b) => far(a, m) - far(b, m))[0] ?? null;
    const step = (t, r) => { if (!m.way.length || m.goal !== t.y * 256 + t.x) { m.goal = t.y * 256 + t.x; m.way = findNear(world, m.x, m.y, t.x, t.y, r) ?? []; } const s = m.way.shift(); if (!s) { m.next = now + 500; return; } const ms = stepMs(s[0] - m.x, s[1] - m.y, m.speed ?? 10); h.walk(m, ...s, ms); m.next = now + ms; };
    if (far(m, p) > ROAM) { const s = clean(m.home, p.x, p.y, 2) ?? [p.x, p.y]; h.hop(m, ...s); m.prey = null; m.way = []; m.next = now + 500; return; }
    const t = m.prey; if (!t) { if (far(m, p) > 3) step(p, 2); else m.next = now + 500; return; }
    if (far(m, t) > m.reach || !mobs.clear(m, t)) return step(t, m.reach); m.dir = dirOf(Math.sign(t.x - m.x), Math.sign(t.y - m.y)); m.next = now + Math.max(400, m.pace); h.wound(p, t, combat.beast(m.attack, buffs.foe(t)), 0, m);
  }
  // Um golpe de monstro na invocação.
  function maul(m, t) { const r = combat.suffer(buffs.foe(m), { block: t.attack.block, defense: t.attack.defense }); t.hp = Math.max(0, t.hp - r.dmg); h.hit(m, t, r, t.hp); if (!t.hp) { h.tell(t.owner, 'Sua invocação foi derrotada.'); h.fallen(t, m); t.dead = true; take(t); h.gone(t.home, t); } }
  // Dez vezes por segundo.
  function tick(now) {
    for (const m of [...things]) { const p = m.owner; if (players.get(p.id) !== p || p.dead || p.zone !== m.home || p.travel || m.until <= now) { take(m); continue; } if (m.kind === 'pet') pet(m, now); else if (now >= m.pulse) { m.pulse = now + 1000; m.work(now); } }
    for (const p of players.values()) if (p.nova && (now >= p.nova.at + 6000 || p.nova.x !== p.x || p.nova.y !== p.y || p.dead)) burst(p); else if (p.nova && now >= p.nova.beat) { p.nova.beat += 500; const cost = int(p.nova.d.mana * 20 / 100); if (p.mp < cost) burst(p); else { p.mp -= cost; h.vital(p); } }
  }
  // Nova: segura até seis segundos; o dano cresce a cada meio segundo.
  const NOVA = [0, 20, 50, 99, 160, 225, 325, 425, 550, 700, 880, 1090, 1320], novaDamage = (p, n) => int(sum(p).str / 2) + NOVA[n];
  function burst(p) { const n = p.nova; if (!n) return; p.nova = null; if (p.dead) return; const count = Math.min(12, int((Date.now() - n.at) / 500)); h.blow(p, n.d, null, p, { extra: novaDamage(p, count) }); }

  const busy = o => o.dead || o.travel || o.zone.event || o.duel || o.trade || o.shop || o.mixing;
  const own = f => ({ use: f }), group = f => ({ use: (p, d) => { const l = kin(p); for (const o of l) f(o, p, d); } });
  const T = {
    // ---- Dark Wizard
    6: { check: (p, t, at) => buffs.held(p) ? 'Você não pode se mover agora.' : ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa o teletransporte de dentro da área segura.' : Math.abs(at.x - p.x) > 8 || Math.abs(at.y - p.y) > 8 || ground(p.zone).attr(at.x, at.y) ? 'Não é possível ir para este lugar.' : '', use: (p, d, t, at) => h.hop(p, at.x, at.y) },
    15: { check: (p, t) => !t?.ws || t === p || !p.party || t.party !== p.party ? 'Escolha alguém do seu grupo.' : !clean(p.zone, p.x, p.y, 1) ? 'Não há lugar livre ao seu lado.' : '', use: (p, d, t) => h.hop(t, ...clean(p.zone, p.x, p.y, 1) ?? [p.x, p.y]) },
    16: own((p, d, t) => { const o = ally(p, t), [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); give(o, 4, s, {}, { power: int(v) }); }),
    38: { hit: (p, m) => { if (chance(90)) poison(p, m); } },
    40: { check: p => p.nova ? 'solta' : '', use: (p, d) => { p.nova = { d, x: p.x, y: p.y, at: Date.now(), beat: Date.now() + 500 }; } },
    233: own((p, d) => { const [v, s] = run(d, p); give(p, 82, s, { magMin: int(v) }); }),
    740: group(o => give(o, 246, 1800, { atk: 200, mag: 200, skill: 50 })), // EffectValue1 e 2 do BuffEffectManager.xml
    // ---- Dark Knight
    18: { check: p => arm(p, 1)?.kb === SHIELD ? '' : 'É preciso usar um escudo.', use: p => { p.block = Date.now() + 4000; } },
    48: { use: (p, d) => { const l = kin(p), [v, s] = run(d, p, sum(p), l.length > 1 ? Math.min(4, l.length - 1) : 0); for (const o of l) give(o, 8, s, { life: Math.min(3000000, int(o.char.life * v / 100)) }, { power: int(v) }); } },
    232: { hit: (p, m) => chill(m) },
    1500: own(p => give(p, 324, FOREVER, { reach: 1 }, { over: STANCE })),
    1502: { check: p => arm(p, 1)?.kb === SHIELD ? '' : 'É preciso usar um escudo.', use: p => give(p, 325, FOREVER, {}, { over: [324] }) },
    1503: own((p, d) => { const [life, atk, part] = run(d, p), l = kin(p).filter(o => o !== p); let gain = 0; for (const o of l) { const n = int(o.char.life * life / 100); gain += n; give(o, 326, 180, { atk: int(atk), life: -n }, { by: p }); } drop(p, 326); give(p, 326, 180, { life: gain, convert: part }, { over: [324] }); }),
    // ---- Elfa
    51: { hit: (p, m) => freeze(m, buffs.setting('IceArrowTime')) },
    77: own(p => give(p, 6, FOREVER)),
    234: own((p, d, t) => shield(p, t?.ws ? t : p, run(d, p, sum(t?.ws ? t : p))[0])),
    2024: own(p => give(p, 395, F(39) * 60, { speed: int(F(40)), rate: 2000 })),
    2026: own((p, d, t) => give(t?.ws ? t : p, 396, int(F(37, sum(p).ene)), {}, { power: int(F(36, sum(p).ene)) })),
    2027: own((p, d, t) => give(t?.ws ? t : p, 397, int(F(37, sum(p).ene)), {}, { power: int(F(38, sum(p).ene)) })),
    // ---- Magic Gladiator
    55: { hit: (p, m) => { if (chance(45)) give(m, 58, 10, { down: 10 }); } },
    // ---- Dark Lord
    63: { check: p => !p.party ? 'Você não está em um grupo.' : p.zone.event || p.duel ? 'Não se chama o grupo daqui.' : '', use: p => { for (const o of p.party.list) if (o !== p) { const s = clean(p.zone, p.x, p.y, 4), why = busy(o) ? `${o.name} está ocupado agora.` : s ? h.barred(o, p.zone.n) : 'Não há lugar livre aqui.'; if (why) h.tell(p, why); else h.fetch(o, p, ...s); } } },
    64: { use: (p, d) => { const [v, s] = run(d, p); for (const o of kin(p)) give(o, 5, s, { crit: v, exc: v }, { power: v }); } },
    65: { after: p => { for (const o of kin(p)) if (o !== p) { o.hp -= int(o.hp * 20 / 100); o.mp -= int(o.mp * 5 / 100); h.vital(o); } } },
    78: { hit: (p, m, r, d) => { const { rate, more, reach } = SCREAM; if (roll(10000) <= rate && r.dmg >= 10) for (const o of foes(p.zone, m, reach)) if (o !== m) h.wound(p, o, { kind: 32, dmg: int(r.dmg / 10) + more, cost: 0 }, 0); } },
    2097: { use: p => { const v = int((sum(p).cmd ?? 0) / 100); for (const o of kin(p)) give(o, 427, int(F(49, 0, 0)), { all: v }, { power: v }); } },
    2100: own(p => { const c = sum(p); give(p, 436, FOREVER, { atk: int(((c.cmd ?? 0) + c.agi) / 3) }); }),
    // ---- Summoner
    215: { aim: (p, d, t, at, l) => { const hit = [t], next = r => { const o = l.find(m => !hit.includes(m) && far(m, t) <= r); if (o) hit.push(o); }; next(1); next(2); return hit; } },
    217: own((p, d, t) => { const o = ally(p, t), [v, s] = run(d, p, sum(o)); give(o, 71, s, { reflect: int(v) }); }),
    218: own((p, d) => { const c = sum(p), s = h.able(p), b = int(skills.tome(p.char) * s.spell[3] / 100), more = int(F(0, c.ene, b, b, b)); toggle(p, 81, { mag: more, speed: int(F(1, c.ene)), life: -int(run(d, p, top(p), F(2, c.ene))[0]), def: -int(int(c.agi / 3) * F(3, c.ene)) }); }),
    289: own((p, d) => { const c = sum(p), s = h.able(p), b = int(skills.wand(p.char) * s.spell[1] / 100), more = int(F(4, c.ene, b, b, b)); toggle(p, 301, { curse: more, def: int(F(5, c.ene)), life: -int(run(d, p, top(p), F(6, c.ene))[0]) }); }),
    219: own((p, d, t) => { const s = h.able(p), [rate, secs] = skills.run(d.id, sum(p), t.ws ? { ...sum(t), Type: 1 } : t, s.spell[3]); if (secs >= 1 && chance(int(rate))) give(t, 72, int(secs), {}, { hold: true, by: p }); }),
    221: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const v = Math.max(0, int(F(7, sum(p).ene))), m = field(p, d, 821, p.x, p.y, d.keep, () => { for (const o of foes(m.home, m, 3)) give(o, 76, 10, { weak: v }, { power: v }); }); } },
    222: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const v = Math.max(0, int(F(8, sum(p).ene))), m = field(p, d, 822, p.x, p.y, d.keep, () => { for (const o of foes(m.home, m, 3)) give(o, 77, 10, { frail: v }, { power: v }); }); } },
    223: { hit: (p, m, r, d) => { const [v, s] = run(d, p, buffs.foe(m), r.dmg); if (v >= 1) burn(75, p, m, int(v), s); } },
    224: { hit: (p, m, r, d) => { const [v, s] = run(d, p, buffs.foe(m), r.dmg); if (v >= 1) burn(74, p, m, int(v), s); } },
    225: { hit: (p, m) => freeze(m, 2) },
    288: { aim: (p, d, t, at, l) => p.buffs[306] ? skills.targets({ ...d, shape: { kind: 'ahead', wide: 1, r: 3, max: 6 } }, p, t ?? at, t, l) : null, after: p => { if (p.buffs[306]) drop(p, 306); else give(p, 306, 10); } },
    // ---- Rage Fighter
    262: { hit: (p, m) => { if (chance(5) && m.ws) chill(m); } }, 264: { hit: (p, m) => { if (chance(5)) give(m, 76, 10, { weak: 5 }); } }, 265: { hit: (p, m) => { if (chance(5)) give(m, 58, 10, { down: 10 }); } },
    739: { hit: (p, m) => give(m, 132, 10, { dodge: m.ws ? 20 : 30 }) },
    266: own((p, d) => { const [v, s] = run(d, p); give(p, 129, s, { ignore: v }); }),
    267: { use: (p, d) => { const [v, s] = run(d, p, sum(p)); for (const o of kin(p)) give(o, 130, s, { vit: int(v) }, { power: int(v) }); } },
    268: { use: (p, d) => { const [v, s] = run(d, p, sum(p)); for (const o of kin(p)) give(o, 131, s, { block: int(v) }, { power: int(v) }); } },
    // ---- Grow Lancer
    272: own(p => give(p, 216, buffs.setting('CircleShieldTime'))),
    273: { use: (p, d) => { const [v, s] = run(d, p, sum(p)); for (const o of kin(p)) give(o, 217, s, { skill: int(v) }, { power: int(v) }); } },
    278: own(p => { const c = sum(p), s = h.able(p); toggle(p, 424, { atk: int(F(46, c.str, c.agi)), def: int(F(47, s.defense, c.str, c.agi)) }); }),
    // ---- Rune Wizard, Slayer e Gun Crusher
    286: own((p, d) => { const [v, cost] = run(d, p); give(p, 293, 15, { mag: int(v), mana: cost }); }),
    287: { use: (p, d) => { const [v, cost] = run(d, p, sum(p)); for (const o of kin(p)) give(o, 294, 60, { speed: int(v), ag: cost }); } },
    293: { hit: (p, m, r, d) => { const v = int(F(9, ...Array(4).fill(sum(p).ene))); if (r.dmg && v > 0) burn(315, p, m, v, buffs.setting('BatFlockDotDamageTime')); } }, 294: { hits: m => m.buffs?.[315] ? 4 : 2 },
    295: own(p => give(p, 316, 60)),
    297: { use: (p, d) => { const [v, s] = run(d, p); for (const o of kin(p)) give(o, 317, s, { pierce: int(v) }, { power: int(v) }); give(p, 321, s, { cut: 3 }); } },
    2005: { hits: (m, p) => far(p, m) <= 4 ? 4 : 3 },
    2021: own((p, d) => give(p, 380, FOREVER, { speed: int(run(d, p)[0]) })),
    // ---- Light Wizard e Lemuria
    244: own((p, d) => { const [a, b, s] = run(d, p, sum(p)); give(p, 343, s, { barrier: a }, { part: b }); }),
    246: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d, t, at) => { const m = field(p, d, 890, at.x, at.y, 30, () => h.blow(p, d, null, m, { quiet: true, center: m })); } },
    2007: own((p, d, t) => { const o = t?.ws ? t : p; heal(p, o, run(d, p, { ...sum(o), Index: o === p ? 1 : 2 })[0]); }),
    2008: own((p, d, t) => { const o = t?.ws && !t.duel ? t : p; shield(p, o, run(d, p, sum(o))[0]); }),
    2009: own((p, d, t) => { const o = t?.ws ? t : p, [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); if (!(o.buffs[2]?.power > int(v))) give(o, 347, s, { def: int(v) }, { power: int(v) }); }),
    2010: own((p, d, t) => { const o = t?.ws ? t : p, [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); if (!(o.buffs[1]?.power > int(v))) give(o, 346, s, { atk: int(v) }, { power: int(v) }); }),
    2011: own((p, d, t) => { const o = t?.ws ? t : p; drop(o, 348); give(o, 348, d.keep, { all: int(run(d, p, sum(o))[0]) }); }),
    // ---- Illusion Knight, Alquimista e Crusader
    2031: { check: p => p.pet ? '' : (p.zone.n >= 18 && p.zone.n <= 23) || p.zone.n === 53 || p.zone.n === 97 ? 'Não se invoca neste mapa.' : '', use: (p, d) => { if (p.pet) return take(p.pet); const s = h.able(p).hands[0], [a, b, life] = run(d, p, ...s, top(p)), m = summon(p, d, 918); Object.assign(m, { attack: { ...m.attack, min: int(a), max: int(b) }, max: int(life), hp: int(life), pace: Math.max(m.pace, h.able(p).wait) }); } },
    2032: own(p => give(p, 405, FOREVER, { atk: int(sum(p).agi / 100) })),
    2090: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa a pedra na área segura.' : !(stones.get(p.zone.n) >= 0) || !clean(p.zone, p.x, p.y, 2) ? 'A pedra não funciona neste mapa.' : (p.party?.list ?? [p]).some(o => mine(o, 2090).length) ? 'Já existe uma pedra do seu grupo.' : '', use: stone },
    2108: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const old = mine(p, 2108); if (old.length) return old.forEach(take); const c = sum(p), v = int(F(58, c.str, c.ene)), m = field(p, d, 982, p.x, p.y, d.keep, () => { for (const o of p.party?.list ?? [p]) if (o.zone === m.home && !o.dead && far(o, m) <= h.range) give(o, 448, 3, { skill: v }, { power: v }); }); } },
  };
  // Cargas do Magic Gladiator: uma por vez; cada uma só vale com a arma dela na mão.
  for (const [id, n] of [[2014, 365], [2015, 366], [2016, 367]]) T[id] = own(p => give(p, n, FOREVER, {}, { over: CHARGE }));
  for (const [id, n] of Object.entries(PET)) T[id] = { check: p => p.pet ? '' : p.zone.n === 10 || p.zone.event?.ev === 0 ? 'Não se invoca neste mapa.' : '', use: (p, d) => p.pet ? take(p.pet) : summon(p, d, n) };
  // Três usos seguidos da mesma magia dão um golpe a mais.
  const THIRD = new Set([731, 732, 2012, 2013]), streak = (p, d) => { if (!THIRD.has(d.id)) { p.streak = null; return 0; } if (p.streak?.id !== d.id) p.streak = { id: d.id, n: 0 }; p.streak.n++; if (p.streak.n < 3) return 0; p.streak = null; return 1; };
  const scream = k => buffs.setting(k), SCREAM = { rate: scream('FireScreamExplosionRate'), more: scream('FireScreamExplosionDamage'), reach: scream('FireScreamExplosionAttackDistance') };
  const left = p => { for (const m of [...things]) if (m.owner === p) take(m); };
  return { get: n => T[n], tick, maul, burst, left, take, streak, things };
}
