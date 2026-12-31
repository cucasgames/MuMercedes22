// Magias que fazem mais do que dano: ajudas, males, invocações, campos e saltos. Regras de ObjUseSkill.cpp, ObjAttack.cpp, ConfusionStone.cpp e dos scripts de magia; as contas saem dos arquivos do servidor.
import fs from 'node:fs';
import path from 'node:path';
import { dirOf } from './mobs.mjs';
import { findNear, stepMs } from './world.mjs';
const int = Math.trunc, FOREVER = -1, far = (a, b) => int(Math.hypot(a.x - b.x, a.y - b.y)), SHIELD = 15, SPEAR = 7, PET = { 30: 26, 31: 32, 32: 21, 33: 20, 34: 10, 35: 150, 36: 151, 432: 597 };
const STANCE = [324, 325, 326], CHARGE = [365, 366, 367], ROAM = 15; // m_MoveRange das invocações
export function loadArts(dataDir, h) {
  const { skills, buffs, combat, items, players } = h, read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), F = (n, ...v) => combat.formula('Character', n, ...v), roll = n => Math.floor(Math.random() * n), { give, drop, top } = buffs;
  const crowd = 9, sum = p => buffs.grown(p), tree = combat.tree, V = (p, n) => tree.val(p.char, n), run = (d, p, ...v) => { const r = d.top ? skills.run(d.top, sum(p), ...v) : []; return r.length ? r : skills.run(d.id, sum(p), ...v); }, own4 = d => d.value ? d.value(d.top) : 0, total = p => p.char.level + (p.char.ml ?? 0), arm = (p, i) => { const it = p.char.items?.[i]; return it && it.dur > 0 ? items.defs.get(it.id) : null; };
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
    const n = stones.get(p.zone.n), at = clean(p.zone, p.x, p.y, 2); const rate = Math.min(100, int(F(57, sum(p).vit)) + int(V(p, 906))); const every = STONE.MonsterRegenTime * (d.top ? 500 : 1000);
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
    16: own((p, d, t) => { const o = ally(p, t), [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); give(o, 4, s + int(V(p, 406) ? V(p, 404) : 0), V(p, 406) ? { pool: int(tree.top(o.char).mana * V(p, 406) / 100) } : {}, { power: int(v + V(p, 403)) }); }),
    38: { hit: (p, m) => { if (chance(90)) poison(p, m); } },
    40: { check: p => p.nova ? 'solta' : '', use: (p, d) => { p.nova = { d, x: p.x, y: p.y, at: Date.now(), beat: Date.now() + 500 }; } },
    233: own((p, d) => { if (d.top) { const [a, b, s] = run(d, p, h.able(p).spell[1], V(p, d.top)); return give(p, 82, s, { magMin: int(a), magMax: int(b) }, { power: 1 }); } const [v, s] = run(d, p); give(p, 82, s, { magMin: int(v) }); }),
    740: group(o => give(o, 246, 1800, { atk: 200, mag: 200, skill: 50 })), // EffectValue1 e 2 do BuffEffectManager.xml
    // ---- Dark Knight
    47: { check: p => !h.mounted(p) ? 'A Impale só funciona em cima de uma montaria.' : ![0, 1].some(i => arm(p, i)?.kb === SPEAR) ? 'A Impale precisa de uma lança na mão.' : '' }, // texto da magia no skilltooltiptext.bmd do cliente
    18: { check: p => arm(p, 1)?.kb === SHIELD ? '' : 'É preciso usar um escudo.', use: p => { p.block = Date.now() + 4000; } },
    48: { use: (p, d) => { const l = kin(p), [v, s] = run(d, p, sum(p), l.length > 1 ? Math.min(4, l.length - 1) : 0); for (const o of l) { const u = v + V(p, 356), n = l.length > 1 ? Math.min(4, l.length - 1) : 0; give(o, 8, s, { life: Math.min(3000000, int(buffs.life(o) * u / 100)), ...(V(p, 360) && { pool: int(tree.top(o.char).mana * (n + V(p, 360)) / 100) }), ...(V(p, 363) && { gauge: V(p, 363) }) }, { power: int(u) }); } } },
    232: { hit: (p, m) => chill(m) },
    1500: own(p => give(p, 324, FOREVER, { reach: int(V(p, 802)) }, { over: STANCE })),
    1502: { check: p => arm(p, 1)?.kb === SHIELD ? '' : 'É preciso usar um escudo.', use: p => give(p, 325, FOREVER, { def: int(V(p, 810) / 2) }, { over: [324] }) },
    1503: own((p, d) => { const E = n => d.value ? d.value(n) : 0, [a0, a1, a2] = run(d, p), life = a0 + V(p, 803) + E(1207) + (sum0(p.char).solidLife ?? 0), atk = a1 + V(p, 806) + E(1206) + (sum0(p.char).solidAtk ?? 0), part = a2 + V(p, 804) + E(1208), l = kin(p).filter(o => o !== p); let gain = 0; for (const o of l) { const n = int(buffs.life(o) * life / 100); gain += n; give(o, 326, 180, { atk: int(atk), def: int(E(1209) / 2), life: -n }, { by: p }); } drop(p, 326); give(p, 326, 180, { life: gain + int(E(1205)), convert: part, def: int(E(1204)), block: int(E(1210)) }, { over: [324] }); }),
    // ---- Elfa
    51: { hit: (p, m) => freeze(m, buffs.setting('IceArrowTime')) },
    77: own(p => give(p, 6, FOREVER, { rise: V(p, 441) }, { power: V(p, 441) })),
    234: own((p, d, t) => shield(p, t?.ws ? t : p, run(d, p, sum(t?.ws ? t : p))[0])),
    2024: own(p => give(p, 395, F(39) * 60, { speed: int(F(40)), rate: 2000 })),
    2026: own((p, d, t) => give(t?.ws ? t : p, 396, int(F(37, sum(p).ene)), {}, { power: int(F(36, sum(p).ene)) + (sum0(p.char).elementHelp ?? 0) })),
    2027: own((p, d, t) => give(t?.ws ? t : p, 397, int(F(37, sum(p).ene)), {}, { power: int(F(38, sum(p).ene)) + (sum0(p.char).elementHelp ?? 0) })),
    // ---- Magic Gladiator
    55: { hit: (p, m) => { if (chance(45)) give(m, 58, 10, { down: 10 }); } },
    // ---- Dark Lord
    63: { check: p => !p.party ? 'Você não está em um grupo.' : p.zone.event || p.duel ? 'Não se chama o grupo daqui.' : '', use: p => { for (const o of p.party.list) if (o !== p) { const s = clean(p.zone, p.x, p.y, 4), why = busy(o) ? `${o.name} está ocupado agora.` : s ? h.barred(o, p.zone.n) : 'Não há lugar livre aqui.'; if (why) h.tell(p, why); else h.fetch(o, p, ...s); } } },
    64: { use: (p, d) => { const [w, s] = run(d, p), v = int(w + V(p, 511)); for (const o of kin(p)) give(o, 5, s, { crit: v, exc: v }, { power: v }); } },
    65: { after: p => { for (const o of kin(p)) if (o !== p) { o.hp -= int(o.hp * 20 / 100); o.mp -= int(o.mp * 5 / 100); h.vital(o); } } },
    78: { hit: (p, m, r, d) => { const { rate, more, reach } = SCREAM; if (roll(10000) <= rate && r.dmg >= 10) for (const o of foes(p.zone, m, reach)) if (o !== m) h.wound(p, o, { kind: 32, dmg: int(r.dmg / 10) + more, cost: 0 }, 0); } },
    2097: { use: p => { const v = int((sum(p).cmd ?? 0) / 100) + int(V(p, 912)); for (const o of kin(p)) give(o, 427, int(F(49, 0, 0)), { all: v }, { power: v }); } },
    // Bênçãos do Divine Horse e do espírito divino: três segundos para o grupo. SkillDivineBuff, ObjUseSkill.cpp:8967.
    ...Object.fromEntries([[2098, 50, 428, 913, 'atk'], [2099, 51, 429, 914, 'def']].map(([n, form, buff, up, key]) => [n, { check: p => { const u = tree.mounts.used(p.char, true), id = n === 2098 ? u.ride?.id : u.soul?.id; return id >= 20 * 512 && (n === 2099 || id === 20 * 512 + 247) ? '' : n === 2098 ? 'É preciso estar montado no Divine Horse.' : 'É preciso ter um espírito divino em uso.'; }, use: p => { const c = sum(p), v = int(F(form, c.str, c.agi, c.cmd ?? 0) + V(p, up)); for (const o of kin(p)) give(o, buff, 3, { [key]: v }, { power: v }); } }])),
    2100: own(p => { const c = sum(p); give(p, 436, FOREVER, { atk: int(((c.cmd ?? 0) + c.agi) / 3), might: V(p, 915) }); }),
    // ---- Summoner
    215: { aim: (p, d, t, at, l) => { const hit = [t], next = r => { const o = l.find(m => !hit.includes(m) && far(m, t) <= r); if (o) hit.push(o); }; next(1); next(2); return hit; } },
    217: own((p, d, t) => { const o = ally(p, t), [v, s] = run(d, p, sum(o)); give(o, 71, s, { reflect: int(v) }); }),
    218: own((p, d) => { const c = sum(p), s = h.able(p), b = int(skills.tome(p.char) * s.spell[3] / 100), more = int(F(0, c.ene, b, b, b)); toggle(p, 81, { mag: more + int(V(p, 469)), speed: int(F(1, c.ene)) + int(V(p, 470)), life: V(p, 470) ? 0 : -int(skills.run(218, c, top(p), F(2, c.ene))[0]), def: -int(int(c.agi / 3) * F(3, c.ene)) }); }),
    289: own((p, d) => { const c = sum(p), s = h.able(p), b = int(skills.wand(p.char) * s.spell[1] / 100), more = int(F(4, c.ene, b, b, b)); toggle(p, 301, { curse: more + int(V(p, 770)), def: int(F(5, c.ene)) + int(V(p, 771)), life: V(p, 771) ? 0 : -int(skills.run(289, c, top(p), F(6, c.ene))[0]) }); }),
    219: own((p, d, t) => { const s = h.able(p), [rate, secs] = skills.run(d.id, sum(p), t.ws ? { ...sum(t), Type: 1 } : t, s.spell[3]); if (secs >= 1 && chance(int(rate + V(p, 454)))) give(t, 72, int(secs), {}, { hold: true, by: p }); }),
    221: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const v = Math.max(0, int(F(7, sum(p).ene) + V(p, 459))), m = field(p, d, 821, p.x, p.y, d.keep, () => { for (const o of foes(m.home, m, 3)) give(o, 76, 10, { weak: v }, { power: v }); }); } },
    222: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const v = Math.max(0, int(F(8, sum(p).ene) + V(p, 460))), m = field(p, d, 822, p.x, p.y, d.keep, () => { for (const o of foes(m.home, m, 3)) give(o, 77, 10, { frail: v }, { power: v }); }); } },
    223: { hit: (p, m, r, d) => { const [v, s] = run(d, p, buffs.foe(m), r.dmg); if (v >= 1) burn(75, p, m, int(v), s); } },
    224: { hit: (p, m, r, d) => { const [v, s] = run(d, p, buffs.foe(m), r.dmg); if (v >= 1) burn(74, p, m, int(v), s); } },
    225: { hit: (p, m) => freeze(m, 2) },
    288: { aim: (p, d, t, at, l) => p.buffs[306] ? skills.targets({ ...d, shape: { kind: 'ahead', wide: 1, r: 3, max: 6 } }, p, t ?? at, t, l) : null, after: p => { if (p.buffs[306]) drop(p, 306); else give(p, 306, 10); } },
    // ---- Rage Fighter
    262: { hit: (p, m) => { if (chance(5) && m.ws) chill(m); } }, 264: { hit: (p, m) => { if (chance(5)) give(m, 76, 10, { weak: 5 }); } }, 265: { hit: (p, m) => { if (chance(5)) give(m, 58, 10, { down: 10 }); } },
    739: { hit: (p, m) => give(m, 132, 10, { dodge: m.ws ? 20 : 30 }) },
    266: own((p, d) => { const [v, s] = run(d, p); give(p, 129, s, { ignore: v }); }),
    267: { use: (p, d) => { const [w, s] = run(d, p, sum(p)), v = w + V(p, 573); for (const o of kin(p)) give(o, 130, s, { vit: int(v) }, { power: int(v) }); } },
    268: { use: (p, d) => { const [w, s] = run(d, p, sum(p)), v = w + V(p, 569); for (const o of kin(p)) give(o, 131, s, { block: int(v), def: int(V(p, 572) / 2) }, { power: int(v) }); } },
    // ---- Grow Lancer
    272: own(p => give(p, 216, buffs.setting('CircleShieldTime'))),
    273: { use: (p, d) => { const [w, s] = run(d, p, sum(p)), v = w + int(w) * int(V(p, 693)) / 100; for (const o of kin(p)) give(o, 217, s, { skill: int(v) }, { power: int(v) }); } },
    278: own(p => { const c = sum(p), s = h.able(p); toggle(p, 424, { atk: int(F(46, c.str, c.agi)), def: int(F(47, s.defense, c.str, c.agi)), might: V(p, 895) }); }),
    // ---- Rune Wizard, Slayer e Gun Crusher
    286: own((p, d) => { const [v, cost] = run(d, p); give(p, 293, d.top ? 60 + int(V(p, 765)) : 15, { mag: int(v), mana: cost }); }),
    287: { use: (p, d) => { const [v, cost] = run(d, p, sum(p)); for (const o of kin(p)) give(o, 294, 60 + int(V(p, 768)), { speed: int(v), ag: cost }); } },
    293: { hit: (p, m, r, d) => { const v = int(F(9, ...Array(4).fill(sum(p).ene))); if (r.dmg && v > 0) burn(315, p, m, v, buffs.setting('BatFlockDotDamageTime')); } }, 294: { hits: m => m.buffs?.[315] ? 4 : 2 },
    295: own(p => give(p, 316, 60)),
    297: { use: (p, d) => { const [v, s] = run(d, p, V(p, 788) || V(p, 787)); for (const o of kin(p)) give(o, 317, s, { pierce: int(v) }, { power: int(v) }); give(p, 321, s, { cut: 3 }); } },
    2005: { hits: (m, p) => far(p, m) <= 4 ? 4 : 3 },
    2021: own((p, d) => give(p, 380, FOREVER, { speed: int(run(d, p)[0]) })),
    // ---- Light Wizard e Lemuria
    244: own((p, d) => { const f = V(p, 863) ? 863 : V(p, 862) ? 862 : V(p, 861) ? 861 : 0, [a, b, s] = f ? run(d, p, V(p, 861), int(V(p, 862))) : run(d, p, sum(p)); give(p, 343, s, { barrier: a }, { part: b }); }),
    246: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d, t, at) => { const m = field(p, d, 890, at.x, at.y, 30, () => h.blow(p, d, null, m, { quiet: true, center: m })); } },
    2007: own((p, d, t) => { const o = t?.ws ? t : p; heal(p, o, run(d, p, { ...sum(o), Index: o === p ? 1 : 2 })[0] * (100 + V(p, 858)) / 100 + (sum0(p.char).moreHeal ?? 0)); }),
    2008: own((p, d, t) => { const o = t?.ws && !t.duel ? t : p; shield(p, o, run(d, p, sum(o))[0]); }),
    2009: own((p, d, t) => { const o = t?.ws ? t : p, [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); if (!(o.buffs[2]?.power > int(v))) give(o, 347, s, { def: int(v) }, { power: int(v) }); }),
    2010: own((p, d, t) => { const o = t?.ws ? t : p, [v, s] = run(d, p, { ...sum(o), Index: o === p ? 1 : 2 }); if (!(o.buffs[1]?.power > int(v))) give(o, 346, s, { atk: int(v) }, { power: int(v) }); }),
    2011: own((p, d, t) => { const o = t?.ws ? t : p; drop(o, 348); give(o, 348, d.keep, { all: int(run(d, p, sum(o))[0] + V(p, 857) + own4(d)) + (sum0(p.char).moreBless ?? 0) }); }),
    // ---- Illusion Knight, Alquimista e Crusader
    2031: { check: p => p.pet ? '' : (p.zone.n >= 18 && p.zone.n <= 23) || p.zone.n === 53 || p.zone.n === 97 ? 'Não se invoca neste mapa.' : '', use: (p, d) => { if (p.pet) return take(p.pet); const s = h.able(p).hands[0], [a, b, life] = run(d, p, ...s, top(p)), m = summon(p, d, 918); Object.assign(m, { attack: { ...m.attack, min: int(a) + int(V(p, 884)), max: int(b) + int(V(p, 884)) }, reach: m.reach + int(V(p, 883)), max: int(life), hp: int(life), pace: Math.max(m.pace, h.able(p).wait) }); } },
    2032: own(p => give(p, 405, FOREVER, { atk: int(sum(p).agi / 100) + int(V(p, 886)) + int(V(p, 885)) })),
    2090: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa a pedra na área segura.' : !(stones.get(p.zone.n) >= 0) || !clean(p.zone, p.x, p.y, 2) ? 'A pedra não funciona neste mapa.' : (p.party?.list ?? [p]).some(o => mine(o, 2090).length) ? 'Já existe uma pedra do seu grupo.' : '', use: stone },
    2108: { check: p => ground(p.zone).attr(p.x, p.y) & 1 ? 'Não se usa esta magia na área segura.' : '', use: (p, d) => { const old = mine(p, 2108); if (old.length) return old.forEach(take); const c = sum(p), v = int(F(58, c.str, c.ene) + V(p, 928)), m = field(p, d, 982, p.x, p.y, d.keep, () => { for (const o of p.party?.list ?? [p]) if (o.zone === m.home && !o.dead && far(o, m) <= h.range) give(o, 448, 3, { skill: v }, { power: v }); }); } },
  };
  // ---- as que nascem na árvore da 3ª classe
  const SMALL = [55, 56, 58, 72, 73, 74, 75, 76, 77, 86, 137]; // males que a cura tira, um por vez
  const rush = (p, d, t = d) => { if (far(p, t) <= 1.5) return; const s = clean(p.zone, t.x, t.y, 1); if (s && !h.block?.(p, ...s)) h.hop(p, ...s); }; // quem corre até o alvo: no original a posição vem do cliente (C1:D4)
  Object.assign(T, {
    425: own((p, d, t) => { const o = t?.ws ? t : p, bad = Object.keys(o.buffs).find(n => o.buffs[n].bad || SMALL.includes(+n)); if (bad && roll(100) + 1 <= buffs.setting('CureSuccessRate')) drop(o, +bad); }),
    426: { use: (p, d) => { const v = int((run(d, p)[0] ?? skills.run(429, sum(p))[0]) * /* a simples usa o script da melhorada: MLS_SkillPartyHealing */ (100 + V(p, 429)) / 100 + own4(d)) + (sum0(p.char).partyHeal ?? 0); for (const o of kin(p)) heal(p, o, v); } },
    430: own((p, d, t) => { const o = t?.ws ? t : p; drop(o, 142); give(o, 142, d.keep, { all: int(run(d, p, sum(o))[0] + V(p, 433) + own4(d)) + (sum0(p.char).moreBless ?? 0) }); }),
    461: { hit: (p, m) => { if (roll(100) <= int(sum(p).ene / 200) + 5) give(m, 144, 7, {}, { hold: !m.ws }); } },
    565: own((p, d) => give(p, V(p, 567) ? 167 : 166, d.keep || 60)),
    651: { use: (p, d, t, at) => { const n = Math.max(Math.abs(at.x - p.x), Math.abs(at.y - p.y)); if (!n) return; let to = null; for (let i = 1; i <= 5; i++) { const x = Math.round(p.x + (at.x - p.x) * i / n), y = Math.round(p.y + (at.y - p.y) * i / n); if (p.zone.world.attr(x, y) & 13) break; to = [x, y]; } if (to && !h.block?.(p, ...to)) h.hop(p, ...to); } }, 813: { start: rush }, 631: { start: rush },
    652: own((p, d) => { const [v, s] = run(d, p); give(p, 214, s, { evade: int(v) }); }),
    700: own(p => give(p, V(p, 701) ? 226 : 219, buffs.setting('LancerBurstTime'), { ignore: buffs.setting('LancerBurstValue') / 100 }, { power: V(p, 701) })),
    642: { check: p => p.pet ? '' : (p.zone.n >= 18 && p.zone.n <= 23) || p.zone.n === 53 || p.zone.n === 97 ? 'Não se invoca neste mapa.' : '', use: (p, d) => { if (p.pet) return take(p.pet); const s = h.able(p), life = top(p) * int(total(p) / 20), m = summon(p, d, 707); Object.assign(m, { attack: { ...m.attack, min: int(s.spell[0] * 1.5), max: s.spell[1] * 2 }, max: life, hp: life, until: Date.now() + d.keep * 1000 }); } },
  });
  // Uivo de sangue: cada golpe pode deixar sangrando, de meio em meio segundo.
  const howl = (p, m) => { const str = p.buffs[167]; if (!str && !p.buffs[166]) return; const [v, rate, secs] = skills.run(str ? 567 : 565, sum(p), {}, m.hp), more = str ? int(V(p, 567)) : 0; if (chance(rate + more)) give(m, 137, secs, {}, { by: p, power: v + more, dot: () => (v + more) * 2 }); };

  // ---- círculos da árvore da 4ª classe: MagicCircleProcess, SkillTree4th.cpp. Um por vez, com vinte segundos de intervalo.
  const KNOB = k => buffs.setting(k), RING = [
    { on: 1024, rate: [1046, 1024, 1062], npc: 851, long: 1032, key: 'Poison', chance: [1184, 1178], many: [[1190, 1166], [1190, 1169]], wide: 1172, a: 273, b: 277 },
    { on: 1025, rate: [1047, 1025, 1063], npc: 853, long: 1033, key: 'Freeze', chance: [1188, 1182], many: [[1191, 1167], [1191, 1170]], wide: 1176, a: 274, b: 278 },
    { on: 1026, rate: [1048, 1026, 1064], npc: 852, long: 1034, key: 'Bleeding', chance: [1186, 1180], many: [[1192, 1168], [1192, 1171]], wide: 1174, a: 275, b: 279 }];
  // Mal de um tipo no 1º ou no 2º grau, com os valores do original.
  function ail(p, m, i, second, E, secs) {
    const [weakPoison, poisonMore, bleed, bleedMore] = tree.sum(p.char)?.ail ?? [0, 0, 0, 0], n = second ? RING[i].b : RING[i].a; if (second) drop(m, RING[i].a);
    if (i === 0) { const v = second ? int((E(1036) + KNOB('PoisonDebuffBaseDamage') + E(1058)) * 2 + poisonMore) : int(E(1050) + E(1028) + KNOB('PoisonDebuffBaseDamage') + weakPoison); return give(m, n, secs, {}, { by: p, power: v, dot: () => v }); }
    if (i === 1) return second ? give(m, n, secs, {}, { slow: true, lag: KNOB('FreezeDebuffBaseReduceAttackSpeed') * (100 + int(E(1059) + E(1037))) / 100 }) : give(m, n, secs, { frail: int(E(1051) + E(1029) + KNOB('FreezeDebuffBaseReduceDefense')) }, { slow: true });
    return give(m, n, secs, {}, { by: p, wound: second ? int(int(E(1060) * 2 + E(1038)) + bleedMore) : int(int(E(1052) + E(1030)) + bleed) });
  }
  function circle(p, d, m) {
    if (m.ws || !d.value) return; const E = d.value, i = RING.findIndex(r => E(r.on) > 0); if (i < 0) return; const r = RING[i], rate = Math.min(100, r.rate.reduce((a, n) => a + E(n), 0)); if (!(rate > roll(100)) || p.ring && (Date.now() - p.ring.at < 20000 || things.has(p.ring.m)) || ground(p.zone).attr(p.x, p.y) & 1) return;
    const secs = KNOB(r.key + 'DebuffCircleDuration') + int(E(r.long)), odds = Math.max(0, Math.min(10000, int(KNOB(r.key + 'DebuffApplyBaseSuccessRate') + E(r.chance[0]) + E(r.chance[1])))), wide = int(KNOB(r.key + 'DebuffCircleRange') + E(r.wide)), last = KNOB(r.key + 'DebuffDuration');
    const c = put(p, r.npc, p.x, p.y, { kind: 'ring', until: Date.now() + secs * 1000, pulse: Date.now() + 1000, work: () => { const left = [int(KNOB(r.key + 'DebuffMaxTargetCount') + E(r.many[0][0]) + E(r.many[0][1])), int(KNOB('Upgrade' + r.key + 'DebuffMaxTargetCount') + E(r.many[1][0]) + E(r.many[1][1]))]; for (const t of foes(c.home, c, wide)) { if (t.buffs?.[r.b] || roll(10000) + 1 > odds) continue; const k = t.buffs?.[r.a] ? 1 : 0; if (left[k] <= 0) continue; ail(p, t, i, !!k, E, last); left[k]--; } } }); p.ring = { at: Date.now(), m: c };
  }
  // As três magias que estouram o mal do 2º grau: SkillDebuffExplosion.
  const BLAST = [[1129, 1196, 1199, 1133], [1130, 1197, 1200, 1134], [1131, 1198, 1201, 1135]];
  [1125, 1126, 1127].forEach((id, i) => { T[id] = { check: (p, t) => t && !t.ws && t.buffs?.[RING[i].b] ? '' : 'O alvo precisa estar com o mal forte do círculo.', use: (p, d, t) => { const E = d.value ?? (() => 0), [a, b, wide, spread] = BLAST[i], dmg = int(d.damage + E(a) + E(b)), near = E(wide) >= 1 ? foes(p.zone, t, int(E(wide))).filter(m => m !== t) : []; drop(t, RING[i].b); h.wound(p, t, { kind: 32, dmg, cost: 0 }, 0); let n = int(E(spread)); for (const m of near) { h.wound(p, m, { kind: 32, dmg, cost: 0 }, 0); if (m.dead || n <= 0 || m.buffs?.[RING[i].b]) continue; const second = !!m.buffs?.[RING[i].a]; if (second) drop(m, RING[i].a); if (i === 0) give(m, second ? 277 : 273, 10, {}, { by: p, power: second ? 4000 : 2000, dot: () => second ? 4000 : 2000 }); else if (i === 1) give(m, second ? 278 : 274, 10, second ? {} : { frail: 20 }, { slow: true, ...(second && { lag: 20 }) }); else give(m, second ? 279 : 275, 10, {}, { by: p, wound: 0 }); n--; } } }; });
  // Depois do primeiro golpe de uma magia melhorada: círculo, respingo de 10% em volta do alvo e o golpe a mais.
  function extra(p, m, r, d) {
    if (!r.dmg) return; if (d.value) { circle(p, d, m); if (d.splash > 0 && !m.ws) { const v = int(r.dmg * KNOB('SplashDamage4thTreePercent') / 100); if (v > 0) for (const o of foes(p.zone, m, 2)) if (o !== m) h.wound(p, o, { kind: 32, dmg: v, cost: 0 }, 0); } if (!m.ws && !m.dead && roll(100) < int(d.luck)) h.wound(p, m, { kind: 32, dmg: r.dmg, cost: 0 }, 0); }
  }
  // O sangramento dos círculos repete o dano de cada golpe.
  const bled = m => { for (const [n, k] of [[275, 1], [279, 2]]) if (m.buffs?.[n]) return dmg => int(k * KNOB('BleedingDamageRate') * (dmg + m.buffs[n].wound) / 100); return null; };

  // Cargas do Magic Gladiator: uma por vez; cada uma só vale com a arma dela na mão.
  for (const [id, n] of [[2014, 365], [2015, 366], [2016, 367]]) T[id] = own(p => give(p, n, FOREVER, {}, { over: CHARGE }));
  for (const [id, n] of Object.entries(PET)) T[id] = { check: p => p.pet ? '' : p.zone.n === 10 || p.zone.event?.ev === 0 ? 'Não se invoca neste mapa.' : '', use: (p, d) => p.pet ? take(p.pet) : summon(p, d, n) };
  // Três usos seguidos da mesma magia dão um golpe a mais.
  // A frase rúnica: no terceiro uso seguido, 30% de chance de baixar a defesa de cada alvo.
  const CHANT = new Set([2102, 2103]), phrase = { hit: (p, m) => { const c = p.chant; if (!(c?.n >= 3) || c.met.has(m)) return; c.met.add(m); if (roll(100) < 30) give(m, 446, 60, { down: 30 }); } };
  const THIRD = new Set([731, 732, 2012, 2013, 2049, 2051]), streak = (p, d) => { const c = p.chant; p.chant = CHANT.has(d.id) ? { id: d.id, n: c?.id === d.id && c.n < 3 ? c.n + 1 : 1, met: new Set() } : null; if (!THIRD.has(d.id) || d.shape.charge && !d.shape.charge.some(n => p.buffs[n])) { p.streak = null; return 0; } if (p.streak?.id !== d.id) p.streak = { id: d.id, n: 0 }; p.streak.n++; if (p.streak.n < 3) return 0; p.streak = null; return (d.id === 2012 && p.buffs[365] && V(p, 866)) || (d.id === 2013 && p.buffs[367] && V(p, 870)) || (d.id === 2049 && p.buffs[365] && V(p, 866)) || (d.id === 2051 && p.buffs[367] && V(p, 870)) ? 2 : 1; };
  // ---- magias da 5ª classe que fazem mais do que os golpes
  Object.assign(T, {
    2060: { aim: (p, d, t, at, l) => p.buffs[306] ? skills.targets({ ...d, shape: { ...d.shape, wave: true } }, p, t ?? at, t, l) : null, after: p => give(p, 306, p.buffs[306] ? 1 : 10, {}, { power: 0 }) },
    2102: phrase, 2103: phrase, 2071: { hits: m => m.buffs?.[315] ? 5 : 3 }, 2073: { hits: (m, p) => far(p, m) <= 4 ? 5 : 4 }, 2109: { check: p => arm(p, 0)?.kb === 123 ? '' : 'É preciso usar um martelo de Crusader.' },
  });
  // Golpe extra das cartas Nuke, Bolt e de área, uma vez por uso das magias da 4ª e da 5ª classe: ApplyExtraAbility e GetExtraDamage.
  const REACH = [0, 4, 7], CROWD = [1, 2, 10], KIND = [1, .6, .3], double = +/^MaxDoubleDamageRate\s*=\s*(\d+)/m.exec(read('CalcCharacter.ini'))[1], triple = +/^MaxTripleDamageRate\s*=\s*(\d+)/m.exec(read('CalcCharacter.ini'))[1];
  const sum0 = c => tree.sum(c) ?? {};
  function burstOf(p, d, first, range) {
    if (!d.value || !first) return; const deck = tree.cards, T0 = sum0(p.char), core = tree.cores.sum(p.char), i = [421, 422, 423].findIndex(n => p.buffs[n]), type = i >= 0 ? i : deck.extra(p.char); if (type < 0) return; const v = n => int(deck.value(p.char, n)), [min, max] = range.reduce((t, [a, b]) => [t[0] + a, t[1] + b], [0, 0]); if (min <= 0 || max <= 0) return; h.spark(p, first, 2086 + type);
    for (const m of type ? [first, ...foes(p.zone, first, REACH[type]).filter(o => o !== first)].slice(0, CROWD[type]) : [first]) {
      if (m.dead) continue; let kind = 0, dmg = int((min + roll(Math.max(1, max - min + 1))) * KIND[type]); if (chance(v(49) + v(68 + type) + (T0.finalCrit ?? 0))) kind = 1; if (chance(v(54) + v(71 + type) + (T0.finalExc ?? 0))) kind = 2; if (kind) dmg = kind === 2 ? max + int(max * 20 / 100) : max; if (chance(Math.min(double, v(59) + v(74 + type) + (T0.finalDouble ?? 0)))) dmg *= 2; if (chance(Math.min(triple, v(77 + type)))) dmg *= 3;
      dmg += v(32) + (T0.finalAll ?? 0) + v(29 + type) + (core[19 + type] ?? 0) + (T0.finalHit?.[type] ?? 0) - (m.ws ? int(deck.value(m.char, 3)) + (sum0(m.char).finalGuard ?? 0) + (tree.cores.sum(m.char)[22] ?? 0) : m.attack.extra ?? 0); if (dmg <= 0) continue; h.jolt(p, m, dmg, kind); if (!m.dead && roll(10000) < (T0.finalMore ?? 0)) h.jolt(p, m, dmg, kind);
    }
  }
  const scream = k => buffs.setting(k), SCREAM = { rate: scream('FireScreamExplosionRate'), more: scream('FireScreamExplosionDamage'), reach: scream('FireScreamExplosionAttackDistance') };
  const left = p => { for (const m of [...things]) if (m.owner === p) take(m); };
  return { extra, burstOf, howl, bled, get: n => T[n], tick, maul, burst, left, take, streak, things };
}
