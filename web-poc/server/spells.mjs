// Magias dos monstros. Regras de TMonsterSkillManager.cpp, TMonsterSkillUnit.cpp e TMonsterSkillElement.cpp; números de Monsters/Skills/*.xml, iguais aos de Local/monsterskill.bmd do cliente.
// A ação que o cliente mostra em cada magia vem de web/golpes.json (tools/magias-monstros.cjs).
import fs from 'node:fs';
import path from 'node:path';
const roll = n => Math.floor(Math.random() * n), int = Math.trunc, NONE = -1, VIEW = 15;
const STUN = 0, ICE = 1, LIFE = 2, MANA = 3, AG = 4, ATTACK = 6, WEAR = 7, SUMMON = 8, PUSH = 9, UNDO = 14, WARP = 17, TWICE = 18, POISON = 19, HIT = 20, IMMUNE = 21, TICK = 23, GROW = 24, CORE = 28;
const POISONED = 55, FROZEN = 56, STUNNED = 61, NO_MAGIC = 63, NO_MELEE = 64, WALLS = { 27: 2, 28: 1 }; // Greater Defense e Greater Damage, tirados pelo elemento 14
export const RAKLION = 57, HATCHERY = 58, SELUPAN = 459;
const WIDE = new Set([77, 275, 657, 919]); // o ataque em volta destes pega quem estiver à vista; o dos outros, até 6 casas

export function loadSpells(dataDir, clientMoves, h) { // h: players, buffs, claw, show, slay, vital, shove, later, wear, warp, stop
  const dir = path.join(dataDir, 'Monsters/Skills'), read = f => fs.readFileSync(path.join(dir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s+([^>]*?)/?>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], a[2]])));
  const elements = new Map(rows(read('Monster_Skill_Element.xml'), 'Element').map(a => [+a.Number, { type: +a.Type, rate: +a.SuccessRate, secs: +a.ContinuanceTime, k: +a.IncAndDecType, v: +a.IncAndDecValue, n: +a.NullifiedMagic }]));
  const units = new Map(rows(read('Monster_Skill_Unit.xml'), 'Unit').map(a => [+a.Number, { n: +a.Number, self: +a.TargetType === 5, scope: +a.ScopeType, angle: +a.ScopeAngle, reach: +a.ScopeValue, parts: [0, 1, 2, 3, 4].map(i => elements.get(+a['ElementSlot' + i])).filter(Boolean) }]));
  const book = new Map(rows(read('Monster_Skill.xml'), 'Skill').map(a => [+a.MonsterIndex, Array.from({ length: 10 }, (_, i) => [+(a['Type' + i] ?? -1), units.get(+(a['Unit' + i] ?? -1))]).filter(e => e[0] >= 0 && e[1])]));
  const zones = new Map(rows(fs.readFileSync(path.join(dataDir, 'Monsters/MonsterList.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), 'Monster').map(a => [+a.Index, +a.AttackType || 0])), spark = fs.readFileSync(path.join(dataDir, 'Skills/SkillElect.hit'));
  const far = (a, b) => int(Math.hypot(a.x - b.x, a.y - b.y)), turn = (a, b) => (int(Math.atan2(a.y - b.y, a.x - b.x) * 180 / Math.PI + 90) + 360) % 360;
  const seen = m => [...h.players.values()].filter(p => p.zone === m.zone && !p.dead && !p.travel && far(m, p) <= VIEW), alive = (m, p) => !m.dead && !p.dead && p.zone === m.zone && (!p.ws || h.players.has(p.id));
  const amount = (e, of) => e.k < 0 ? 0 : ({ 1: 1, 2: -1, 101: 1, 102: 1, 11: 1, 12: -1, 111: 1, 112: -1 }[e.k] ?? 0) * (e.k % 100 < 10 ? int(of * e.v / 100) : e.v);
  const { buffs } = h, wears = (p, item) => p.ws && [9, 10, 11].some(i => p.char.items[i]?.id === item);
  const push = (m, p, n) => { for (let i = 0; i < n; i++) { const dx = Math.sign(p.x - m.x) || (i ? 0 : 1), dy = Math.sign(p.y - m.y), x = p.x + dx, y = p.y + dy; if (p.zone.world.attr(x, y) & 13) break; h.shove(p, x, y); } };
  const hit = (m, p, e, wait) => { if (e.k !== NONE && e.v !== NONE && e.type !== GROW) { if (!wears(p, e.k * 512 + e.v)) h.slay(p, m); return; } wait > 0 ? h.later(wait, () => alive(m, p) && h.claw(m, p, true)) : h.claw(m, p, true); };
  function apply(m, p, e) {
    if (e.type === STUN && p.ws ? roll(100) > e.rate - (h.steady?.(p) ?? 0) : roll(100) > e.rate) return; const later = f => e.n > 0 ? h.later(e.n, () => alive(m, p) && f()) : f();
    switch (e.type) {
      case STUN: if (e.secs > 0) { buffs.give(p, STUNNED, 3, {}, { hold: true, by: m }); h.stop(p); } break;
      case ICE: buffs.give(p, FROZEN, e.secs > 0 ? e.secs : 10, {}, { slow: true, by: m }); break;
      case LIFE: { const top = p.ws ? buffs.top(p) : p.max; p.hp = Math.min(top, p.hp + amount(e, p.hp)); if (p.hp <= 0) h.slay(p, m); else if (p.ws) h.vital(p); break; }
      case MANA: if (p.ws) { p.mp = Math.max(0, p.mp + amount(e, p.mp)); h.vital(p); } break;
      case AG: if (p.ws) { p.ag = Math.max(0, p.ag + amount(e, p.ag)); h.vital(p); } break;
      case ATTACK: case 26: if (!p.ws) { p.fury = e.secs === NONE ? Infinity : Date.now() + e.secs * 1000; p.rage = amount(e, p.attack.defense); } break;
      case WEAR: if (p.ws) h.wear(p, 2 + roll(6), d => Math.max(0, d + amount(e, d))); break;
      case PUSH: later(() => push(m, p, e.v < 1 ? 3 : e.v)); break;
      case UNDO: if (WALLS[e.n]) buffs.drop(p, WALLS[e.n]); break;
      case WARP: warp(m); break;
      case TWICE: for (const ms of [400, 1000]) h.later(ms, () => alive(m, p) && h.claw(m, p, true)); break;
      case POISON: later(() => buffs.give(p, POISONED, e.v > 0 ? e.v : 10, {}, { by: m, dot: x => Math.max(1, x.hp * 3 / 100) })); break;
      case TICK: later(() => buffs.give(p, FROZEN, e.v > 0 ? e.v : 10, {}, { slow: true, by: m, dot: x => Math.max(1, x.hp * 3 / 100) })); break;
      case HIT: case GROW: case CORE: case 29: case 34: case 35: hit(m, p, e, e.n); break;
      case IMMUNE: { if (p.ws) break; const secs = e.secs === NONE ? -1 : e.secs; p.shield = secs < 0 ? Infinity : Date.now() + secs * 1000; buffs.give(p, NO_MAGIC, secs, {}); buffs.give(p, NO_MELEE, secs, {}); break; }
      case SUMMON: h.summon?.(m, p, e.v < 0 ? 10 : e.v); break;
    }
  }
  function warp(m) { if (m.hold > Date.now()) return; const d = 3 + roll(4), x = m.x + (roll(2) ? d : -d), y = m.y + (roll(2) ? d : -d); if (x < 0 || y < 0 || x > 255 || y > 255 || m.zone.world.attr(x, y) & 15) return; h.warp(m, x, y); m.prey = null; }
  // Lança a magia de número n. Em Raklion e no ninho há um golpe comum além dos elementos.
  function cast(m, p, n) {
    const u = units.get(n), z = m.zone.n; if (!u) return; if (u.self) p = m; if (n === 46) { p = m.zone.mobs.list.filter(o => o.foe && !o.dead && o !== m && far(m, o) <= 6).sort((a, b) => a.hp / a.max - b.hp / b.max)[0]; if (!p) return; } h.show(m, p, clientMoves[m.type - 256]?.[n], n); const extra = () => p === m ? 0 : z === RAKLION || z === HATCHERY && (m.type - 256 !== SELUPAN || [34, 35, 36, 37, 40].includes(n)) ? h.claw(m, p, true) : 0;
    if (u.scope === NONE) { extra(); for (const e of u.parts) if (alive(m, p)) apply(m, p, e); return; }
    const a = int(turn(m, p) / 10), open = Math.tan(u.angle * .5 * Math.PI / 180) * u.reach, face = Math.atan2(p.y - m.y, p.x - m.x);
    for (const o of seen(m)) {
      if (u.scope === 0 && far(m, o) >= u.reach) continue; if (u.scope === 1) { const x = o.x - m.x + 10, y = o.y - m.y + 10; if (x < 0 || y < 0 || x > 20 || y > 20 || !spark[a * 441 + y * 21 + x]) continue; }
      if (u.scope === 4) { const dx = o.x - m.x, dy = o.y - m.y, f = dx * Math.cos(face) + dy * Math.sin(face), s = Math.abs(dy * Math.cos(face) - dx * Math.sin(face)); if (f < 0 || f > u.reach || s > open * f / u.reach + 1) continue; }
      extra(); if (m.type - 256 >= 504 && m.type - 256 <= 521) h.claw(m, p, true); for (const e of u.parts) if (alive(m, o)) apply(m, o, e);
    }
  }
  // Uma das magias do tipo pedido, ao acaso.
  function use(m, p, type = 0) { const l = (book.get(m.type - 256) ?? []).filter(e => e[0] === type); if (!l.length) return false; cast(m, p, l[roll(l.length)][1].n); return true; }
  // O golpe de um monstro com magias: três em quatro são magia. Os de AttackType a partir de 100 têm um em cinco que pega todos em volta. Devolve false para o golpe comum.
  function strike(m, p) {
    if (m.act) return m.act(p) !== false;
    const n = m.type - 256; if (book.has(n)) return n !== 504 && roll(4) === 0 ? false : use(m, p); const t = zones.get(n) ?? 0; if (t < 100 && t !== 50 || t >= 100 && roll(5)) return false;
    const l = seen(m).filter(o => WIDE.has(n) || far(m, o) <= 6); for (const [i, o] of l.entries()) h.claw(m, o, i > 0); return l.length > 0;
  }
  return { cast, use, strike, units, book, elements, warp };
}
