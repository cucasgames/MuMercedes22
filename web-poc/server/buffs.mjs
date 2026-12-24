// Ajudas e males ativos em jogadores e monstros. A chave é o número do BuffEffectManager.xml, o mesmo do ícone do cliente. Regras de BuffEffectSlot.cpp, BuffEffect.cpp e ObjAttack.cpp.
import fs from 'node:fs';
import path from 'node:path';
import { EXCELLENT } from './combat.mjs';
const int = Math.trunc, FOREVER = Infinity;
// O que cada ajuda soma. Quem lê: able (números de combate), top (vida máxima), guard e mirror (golpe recebido), e o relógio dos monstros.
// atk mag magMin magMax curse def rate block speed crit exc life all vit ignore pierce reflect barrier absorb soak (dano recebido, %) convert skill obsidian shock mana ag; down (defesa, %), weak e frail (ataque e defesa, valor), hold (não age), slow (anda devagar).
export function loadBuffs(dataDir, h) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), names = new Map([...read('BuffEffectManager.xml').matchAll(/<Buff Index="(\d+)"[^>]* Type="(\d+)"[^>]* Name="([^"]*)" Description="([^"]*)"/g)].map(m => [+m[1], { bad: m[2] === '1', name: m[3].replace(/&apos;/g, "'"), text: m[4].replace(/&apos;/g, "'") }]));
  const ini = read('Skills/SkillSettings.ini'), calc = read('CalcCharacter.ini'), number = (t, k) => { const m = new RegExp(`^${k}\\s*=\\s*(-?[\\d.]+)`, 'm').exec(t); if (!m) throw new Error('Falta: ' + k); return +m[1]; }, setting = k => number(ini, k);
  const CUT = setting('SoulBarrierManaRate_Level0'), SHIELD = { rate: setting('CircleShieldRate'), ag: setting('CircleShieldDecreaseAG') }, MIRROR = number(calc, 'MaxDamageReflectRate'), CRIT = number(calc, 'MaxCriticalDamageRate'), EXC = number(calc, 'MaxExcellentDamageRate'), SPEED = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'].map(k => number(calc, k + 'MaxAttackSpeed'));
  const roll = n => Math.floor(Math.random() * n); let api = {}; const on = (e, n) => !!e.buffs?.[n];

  const seen = JSON.parse(fs.readFileSync(new URL('../web/magias/ajudas.json', import.meta.url))), drawn = [...new Set([...seen.draw, ...seen.tint.map(t => t[0])])];
  // A lista que a tela mostra. Prazo -1: sem fim.
  const show = p => h.send(p, { k: 'buffs', l: Object.entries(p.buffs).map(([n, b]) => [+n, b.bad ? 1 : 0, b.until === FOREVER ? -1 : Math.max(0, Math.ceil((b.until - Date.now()) / 1000)), names.get(+n)?.name ?? '', names.get(+n)?.text ?? '']) });
  function settle(e) {
    const sum = {}; let hold = 0, slow = 0; for (const b of Object.values(e.buffs)) { for (const k in b.adds) sum[k] = (sum[k] ?? 0) + b.adds[k]; if (b.hold) hold = Math.max(hold, b.until); if (b.slow) slow = Math.max(slow, b.until); } Object.assign(e, { sum, hold, slow });
    const worn = drawn.filter(n => e.buffs[n]), key = worn.join(); if (key !== (e.auras ?? []).join()) { e.auras = worn; h.wear?.(e); } // o que se vê no corpo dele
    if (!e.ws) return; const was = e.more ?? 0; e.more = int((sum.life ?? 0) + ((sum.all ?? 0) + (sum.vit ?? 0)) * h.growth(e).perVit); if (e.more !== was) e.hp = Math.min(e.hp, top(e)); show(e);
  }
  // Põe uma ajuda. Não troca uma mais forte por uma mais fraca (gObjCheckPowerfulEffect). secs negativo: sem prazo.
  function give(e, n, secs, adds = {}, { power = 0, over = [], ...more } = {}) {
    if (e.dead) return false; init(e); if (api.shy?.(e, n, names.get(n)?.bad)) return false; const old = e.buffs[n]; if (old && old.power > power) return false; for (const o of over) delete e.buffs[o];
    e.buffs[n] = { adds, power, bad: names.get(n)?.bad, until: secs < 0 ? FOREVER : Date.now() + secs * 1000, ...more }; settle(e); if (e.hold && e.ws) h.stop(e); return true;
  }
  const drop = (e, ...l) => { let any = false; for (const n of l) if (e.buffs?.[n]) { delete e.buffs[n]; any = true; } if (any) settle(e); return any; }, clear = e => { if (!e.buffs || !Object.keys(e.buffs).length) { e.buffs = {}; return; } e.buffs = {}; settle(e); };
  const init = e => { e.buffs ??= {}; e.sum ??= {}; return e; }, life = p => h.tree.top(p.char).life, top = p => Math.max(1, life(p) + (p.more ?? 0)), held = e => e.hold > Date.now(), lame = e => e.slow > Date.now();
  // Um segundo: prazos e danos contínuos.
  function beat(e, now) {
    let over = false; for (const n in e.buffs) { const b = e.buffs[n]; if (now >= b.until) { delete e.buffs[n]; over = true; } else if (b.dot && now >= (b.next ?? 0)) { b.next = now + 950; h.bleed(e, Math.max(1, int(b.dot(e))), b); if (e.dead || !e.buffs[n]) return over; } } if (over) settle(e); return over;
  }
  // Atributos com as ajudas que somam pontos: Bless e Increase Health.
  const grown = p => { const { all = 0, vit = 0 } = p.sum, c = h.tree.grown(p.char); return all || vit ? { ...c, risen: true, str: c.str + all, agi: c.agi + all, vit: c.vit + all + vit, ene: c.ene + all, cmd: (c.cmd ?? 0) + (c.cls === 4 ? all : 0), buffs: p.buffs } : { ...c, risen: true, buffs: p.buffs }; };
  // Números de combate com tudo o que está ativo.
  function able(p, quick = 0) {
    const s = h.stats({ ...grown(p) }), m = p.sum, a = (m.atk ?? 0) - (m.weak ?? 0); if (a) s.hands = s.hands.map(([x, y]) => [Math.max(0, x + a), Math.max(0, y + a)]);
    s.spell = [s.spell[0] + (m.mag ?? 0) + (m.magMin ?? 0) + a, s.spell[1] + (m.mag ?? 0) + (m.magMax ?? 0) + a, s.spell[2] + (m.curse ?? 0), s.spell[3] + (m.curse ?? 0)].map(v => Math.max(0, int(v))); if (s.spell[1] < s.spell[0]) s.spell[1] = s.spell[0];
    s.defense = Math.max(0, int((s.defense + (m.def ?? 0)) * (100 - (m.down ?? 0)) / 100) - (m.frail ?? 0)); s.rate += m.rate ?? 0; s.block += m.block ?? 0; if (p.buffs[242]) { const v = p.buffs[242].part; s.rate -= int(s.rate * v / 100); s.pvp[0] -= int(s.pvp[0] * v / 100); } if (m.evade) s.block += int(s.block * m.evade / 100); s.luck = Math.min(CRIT, s.luck + (m.crit ?? 0)); s.exc = Math.min(EXC, (s.exc ?? 0) + (m.exc ?? 0));
    if (m.speed || quick) { s.speed = Math.min(SPEED[p.char.cls], s.speed + (m.speed ?? 0) + quick); s.wait = Math.max(200, int(800 - s.speed * 5.33)); } s.ignore = Math.min(100, s.ignore + (m.ignore ?? 0)); s.pierce = m.pierce ?? 0; s.life = p.hp; s.skill = m.skill ?? 0; s.rise = m.rise ?? 0; if (m.soak) s.minus = (s.minus ?? 0) + m.soak; return s;
  }
  // Atributos do monstro com os males que ele tem.
  const foe = m => { const x = m.sum, v = m.buffs?.[242]?.part, a = v ? { ...m.attack, rate: m.attack.rate - int(m.attack.rate * v / 100) } : m.attack; if (!x || !Object.keys(x).length) return a; const w = x.weak ?? 0; return { ...a, defense: Math.max(0, int(a.defense * (100 - (x.down ?? 0)) / 100) - (x.frail ?? 0)), block: int(a.block * (100 - (x.dodge ?? 0)) / 100), armor: a.defense, min: Math.max(0, a.min - w), max: Math.max(0, a.max - w) }; };
  // O que protege quem recebe o golpe: a barreira gasta mana, a proteção de grupo passa uma parte a quem protege. Devolve o dano que sobra.
  function guard(p, dmg, by) {
    if (dmg <= 0) return dmg; const wall = p.buffs[4]; if (wall) { const cost = p.mp * CUT / 1000; if (cost < p.mp) p.mp -= cost; dmg -= int(dmg * wall.power / 100); }
    const kin = p.buffs[326]?.by; if (kin && kin !== p && h.players.get(kin.id) === kin && !kin.dead && kin.party && kin.party === p.party && kin.zone === p.zone && Math.hypot(kin.x - p.x, kin.y - p.y) <= setting('PartySkillRange')) { const part = int(dmg * (kin.sum.convert ?? 0) / 100); if (part > 0) { dmg -= part; h.share(kin, part, by); } } return dmg;
  }
  // O que volta para quem bateu.
  function mirror(p, dmg) { if (dmg <= 0) return 0; const a = Math.min(MIRROR, p.sum.reflect ?? 0); let back = a ? int(dmg * a / 100) : 0; if (p.buffs[343] && roll(100) < Math.min(MIRROR, p.sum.barrier)) back += int(dmg * p.buffs[343].part / 100); return back; }
  // Escudo circular: quem bate perde AG.
  const sap = (p, by) => { if (p.buffs[216] && by.ws && roll(100) < SHIELD.rate + h.tree.val(p.char, 706)) { by.ag = Math.max(0, by.ag - SHIELD.ag - int(h.tree.val(p.char, 703))); return true; } return false; };
  return api = { give, drop, clear, init, beat, able, foe, guard, mirror, sap, life, top, held, lame, grown, on, show, settle, setting, names, roll, EXCELLENT };
}
