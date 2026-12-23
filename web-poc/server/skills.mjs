// Magias: dados do SkillList.xml, multiplicadores dos scripts Lua por classe e regras de ObjUseSkill.cpp, ObjAttack.cpp, MagicInf.cpp e protocol.cpp.
import fs from 'node:fs';
import path from 'node:path';
import { fitsClass, lacks } from '../web/rules.js';
import { lua } from './lua.mjs';
const int = Math.trunc, id = (g, i) => g * 512 + i;
const COLUMN = ['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const FILE = ['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const FIRST = { 0: 17, 4: 60, 8: 240, 11: 240, 12: 240, 14: 240 }; // magias com que a classe nasce: gObjMagicAdd em user.cpp:3438
const WIZARDS = new Set([0, 3, 5]); // dano mágico (GetAttackDamageWizard); as demais usam o dano das mãos
// Quem é atingido. one: só o alvo. around: em volta de quem lança. near: em volta do alvo ou do ponto. ahead: à frente, com meia largura.
// Os raios com r vêm de ObjUseSkill.cpp. Nas marcadas com est, quem escolhe os alvos é o cliente original (CGBeattackRecv, até 5 por pedido) e a área aqui é ESTIMADA.
const one = { kind: 'one' }, est = true;
const SHAPE = {
  1: one, 2: one, 3: one, 4: one, 7: one, 11: one, 17: one, 240: one, 60: { kind: 'ahead', wide: 1, max: 8 }, 214: { kind: 'one', delay: 700 },
  5: { kind: 'near', r: 1, max: 5, est }, 8: { kind: 'ahead', wide: 1, max: 5, est }, 9: { kind: 'around', max: 5, est }, 10: { kind: 'around', max: 5, est }, 12: { kind: 'ahead', wide: 1, max: 5, est }, 13: { kind: 'near', r: 2, max: 5, est }, 14: { kind: 'around', max: 5, est },
  19: one, 20: one, 21: one, 22: one, 23: one, 24: { kind: 'ahead', wide: 1.5, max: 3, est }, 41: { kind: 'around', r: 2, max: 8 }, 56: { kind: 'ahead', wide: 2, max: 8 },
  260: { kind: 'one', hits: 4 }, 261: { kind: 'one', hits: 4 }, 271: one, 274: { kind: 'ahead', wide: 1.5, max: 5, hits: 3, est }, 283: { kind: 'near', r: 1, max: 5 }, 292: { kind: 'ahead', wide: 1, max: 5, est },
  2004: { kind: 'near', r: 2, max: 8, hits: 2 }, 2006: { kind: 'near', r: 2, max: 8, hits: 2 }, 2028: { kind: 'ahead', wide: 1.5, max: 8, hits: 2 }, 2105: { kind: 'near', max: 6 }, 241: { kind: 'ahead', wide: 2, max: 5, hits: 2, est }, 245: { kind: 'near', r: 2, max: 5 }, 2091: { kind: 'ahead', wide: 2, max: 6 },
  26: { kind: 'help' }, 27: { kind: 'help', buff: 'def' }, 28: { kind: 'help', buff: 'atk' },
};
// Livros e orbes: GetSkillNumberInex, MagicInf.cpp. Os do segundo grupo não estão lá e vieram pelo nome do item.
const BOOK = new Map([...Array.from({ length: 16 }, (_, i) => [id(15, i), i + 1]), [id(15, 20), 214], [id(12, 7), 41], [id(12, 8), 26], [id(12, 9), 27], [id(12, 10), 28], [id(12, 271), 271], [id(12, 273), 274], [id(15, 73), 2105],
  [id(15, 37), 283], [id(15, 47), 241], [id(15, 51), 245], [id(15, 54), 26], [id(15, 55), 27], [id(15, 56), 28], [id(15, 64), 2091]]);
const STAT = { 1: 'str', 2: 'agi', 3: 'ene', 4: 'vit', 5: 'cmd' };
const STAFF = 12, STAFF2 = 124, GUN = 84;

export function loadSkills(dataDir, items) {
  const files = new Map(), read = f => { let t = files.get(f); if (t === undefined) files.set(f, t = fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, '')); return t; }, defs = new Map();
  for (const m of read('Skills/SkillList.xml').matchAll(/<Skill ([^>]*)\/>/g)) {
    const a = Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(v => [v[1], /^-?\d+$/.test(v[2]) ? +v[2] : v[2]])), shape = SHAPE[a.Index]; if (!shape) continue;
    defs.set(a.Index, { id: a.Index, name: a.Name.replace(/&apos;/g, "'"), icon: a.IconNumber, type: a.Type, use: a.UseType, mastery: 0, damage: a.Damage, mana: a.ManaUsage, ag: a.BPUsage, range: a.Distance, delay: a.Delay, classes: COLUMN.map(c => a[c]), req: { level: a.ReqLevel, ene: a.ReqEnergy, str: a.ReqStrength, agi: a.ReqDexterity, vit: a.ReqVitality, cmd: a.ReqCommand }, weapon: !!a.ItemSkill, more: [[a.StatType1, a.StatValue1], [a.StatType2, a.StatValue2]].filter(([t, v]) => t > 0 && v > 0).map(([t, v]) => [STAT[t], v]), shape });
  }
  // Fórmulas citadas pelos scripts: blocos Character (8) e CombatPower (13) do FormulaData.xml.
  const xml = read('FormulaData.xml'), formulas = new Map(); for (const [tag, type] of [['Character', 8], ['CombatPower', 13]]) for (const m of new RegExp(`<${tag}>([\\s\\S]*?)</${tag}>`).exec(xml)[1].matchAll(/ID="(\d+)" Data="([^"]*)"/g)) formulas.set(type * 1000 + +m[1], m[2]);
  const made = new Map(), formula = (type, n, ...v) => { const k = type * 1000 + n; let f = made.get(k); if (!f) { const t = formulas.get(k); if (!t || /[^\d+\-*/().%d^\s]/.test(t)) throw new Error('Fórmula de magia não entendida: ' + k); let i = 0; f = new Function('a', `return ${t.replace(/%d/g, () => `(a[${i++}])`).replace(/\^/g, '**')};`); f.count = i; made.set(k, f); } if (v.length < f.count) throw new Error(`Fórmula ${k}: faltam valores`); return f(v); };
  const common = read('Scripts/Skills/Common.lua'), consts = [...common.matchAll(/^([A-Z][A-Z0-9_]*)\s*=\s*(\d+)/gm)].map(m => m[0]).join('\n'), power = new Map();
  const env = { Stats: { Get: (p, n) => [p.str, p.agi, p.vit, p.ene, p.cmd][n] ?? 0 }, Formula: { GetValue: formula }, Buff: { CheckUsed: () => false } };
  // Script de cada magia para cada classe. Falta de script é erro na carga, para não haver magia com conta inventada.
  for (const d of defs.values()) if (d.shape.kind !== 'help' || d.id >= 26) d.classes.forEach((ok, cls) => {
    if (!ok) return; const src = read(`Scripts/Skills/${FILE[cls]}.lua`), name = d.name.replace(/[^A-Za-z0-9]/g, ''), found = [...src.matchAll(new RegExp(`^function (${name}(?:_\\w+)?)\\(`, 'gm'))].map(m => m[1])[0];
    if (found) { const helpers = [...src.matchAll(/^local function (\w+)\(/gm)].map(m => m[1]); power.set(d.id * 100 + cls, lua(consts + '\n' + src.replace(/^local function/gm, 'function'), [found, ...helpers], env)[found]); }
  });

  // Magias da ficha: a de nascença, as da arma vestida e as aprendidas.
  const worn = (c, p) => { const it = c.items?.[p]; if (!it || !(it.dur > 0)) return null; const v = items.view(it); return fitsClass(v, c) && !Object.keys(lacks(v, c)).length ? v : null; };
  const allowed = (d, c) => !!d && fitsClass(d, c);
  function known(c) { const l = [FIRST[c.cls], ...[0, 1].map(p => { const v = worn(c, p), it = c.items?.[p]; return v && it.skill ? items.defs.get(v.id).skill : 0; }), ...(c.skills ?? [])]; return [...new Set(l)].filter(n => allowed(defs.get(n), c)); }
  const list = c => known(c).map(n => { const d = defs.get(n); return { id: n, name: d.name, icon: d.icon, type: d.type, use: d.use, mana: d.mana, ag: d.ag, range: d.range, delay: d.delay, damage: d.damage, kind: d.shape.kind, ok: !short(d, c) }; });
  const NAME = { str: 'Força', agi: 'Agilidade', vit: 'Vitalidade', ene: 'Energia', cmd: 'Comando', level: 'Nível' };
  const short = (d, c) => { for (const k of ['str', 'agi', 'vit']) if ((c[k] ?? 0) < d.req[k]) return `${NAME[k]} insuficiente: a magia pede ${d.req[k]}.`; return ''; };
  // Aprender: CGUseItemRecv e gObjMagicAdd. Cavaleiro tem 10 de energia de desconto; elfa e Dark Lord, 5.
  function learn(c, it) {
    const n = BOOK.get(it.id), d = defs.get(n), book = items.defs.get(it.id); if (n === undefined) return null; if (!d) return 'Esta magia ainda não existe na versão web.';
    if (!fitsClass(book, c) || !allowed(d, c)) return 'Sua classe não pode aprender esta magia.'; const miss = lacks(items.view(it), c), k = Object.keys(miss)[0]; if (k) return `${NAME[k] ?? 'Requisito'} insuficiente para aprender.`;
    if (c.ene < d.req.ene - (c.cls === 1 ? 10 : c.cls === 2 || c.cls === 4 ? 5 : 0)) return `Energia insuficiente: a magia pede ${d.req.ene}.`; if (known(c).includes(n)) return 'Você já conhece esta magia.'; (c.skills ??= []).push(n); return '';
  }
  const scroll = i => BOOK.has(i);
  // Aumento do dano mágico dado pela arma, em %: GetWizardWeaponMagicRate.
  function rate(c) {
    const [r, l] = [worn(c, 0), worn(c, 1)], pow = v => { const m = items.power(v), n = int(m / 2) + v.lv * 2; return n - int(n * items.fade(v.dur, v.max)); }, staff = v => v && (v.kb === STAFF || v.kb === STAFF2);
    if (staff(r) && staff(l)) return r.kb === STAFF && l.kb === STAFF ? int((pow(r) + pow(l)) * 65 / 100) : (r.kb === STAFF ? int(pow(r) * 65 / 100) : pow(r)) + (l.kb === STAFF ? int(pow(l) * 65 / 100) : pow(l));
    let t = 0; if (r && [2, STAFF, 13, 78, 90, 115, STAFF2].includes(r.kb)) t += pow(r); if (l && ([89, 114].includes(l.kb) || [55, 56].includes(l.ka))) t += pow(l); return t;
  }
  const extra = (d, c) => d.more.reduce((a, [k, v]) => { const n = int((c[k] ?? 0) / v); return [a[0] + n, a[1] + int(n * 1.5)]; }, [0, 0]);
  // Dano mínimo e máximo antes do sorteio. spell: dano mágico da ficha.
  function range(d, c, s) {
    const m = [d.damage, d.damage + int(d.damage / 2)], x = extra(d, c); if (WIZARDS.has(c.cls) && d.type === 1) { const k = 100 + rate(c); return [[int((s.spell[0] + m[0] + x[0]) * k / 100), int((s.spell[1] + m[1] + x[1]) * k / 100)]]; }
    return s.hands.map(([a, b], i) => [a + (i ? 0 : m[0]) + x[0], b + (i ? 0 : m[1]) + x[1]]); // com duas armas, o dano da magia vai só na mão direita
  }
  const wizard = (d, c) => WIZARDS.has(c.cls) && d.type === 1;
  // Multiplicador do script. n: número do golpe, nas magias de vários.
  function scale(d, c, m, dmg, n) { const f = power.get(d.id * 100 + c.cls); if (!f || d.id === 214) return dmg; const v = d.classes[7] && c.cls === 7 ? f(me(c), them(m), dmg, 0, n) : f(me(c), them(m), dmg, n); return int(Array.isArray(v) ? v[0] : v); }
  const me = c => ({ ...c, cmd: c.cmd ?? 0, Type: 1, Index: 1, Class: c.cls }), them = m => ({ Type: 2, Index: 2, Class: 0, Level: m?.level ?? 0 });
  // Efeito das magias de ajuda: [valor, segundos]. A mesma pessoa lança e recebe, ou outra.
  function help(d, c, to) { const f = power.get(d.id * 100 + c.cls); if (!f) return null; const v = f(me(c), { ...me(to), Index: c === to ? 1 : 2 }, 0); return Array.isArray(v) ? v.map(int) : [int(v), 0]; }
  const drain = (c, m) => { const f = power.get(21400 + c.cls); return f ? int(f(me(c), them(m), 0)) : 0; };
  // Quem é atingido. from: quem lança; at: alvo ou ponto; foes: monstros vivos. O alvo escolhido vem sempre primeiro.
  function targets(d, from, at, target, foes) {
    const s = d.shape, far = (a, b) => Math.hypot(a.x - b.x, a.y - b.y); if (s.kind === 'one') return target ? [target] : []; let hit;
    if (s.kind === 'around') hit = m => far(m, from) <= (s.r ?? d.range); else if (s.kind === 'near') hit = m => far(m, at) <= (s.r ?? d.range) && far(m, from) <= 13;
    else { let dx = at.x - from.x, dy = at.y - from.y; const l = Math.hypot(dx, dy) || 1; dx /= l; dy /= l; hit = m => { const x = m.x - from.x, y = m.y - from.y, on = x * dx + y * dy; return on >= 0 && on <= d.range + .5 && Math.abs(x * dy - y * dx) <= s.wide; }; }
    const l = foes.filter(m => m !== target && hit(m)).sort((a, b) => far(a, at) - far(b, at)); if (target && (hit(target) || s.kind !== 'around')) l.unshift(target); return l.slice(0, s.max);
  }
  // Recuperação a cada 3 s: gObjManaPotionFill.
  const refill = (c, tops, safe) => ({ mp: int(tops.mana * 3.7 / 100) || 1, ag: (safe ? 5 : 2) + int(tops.ag * (c.cls === 1 || c.cls === 10 ? 5 : 3) / 100) });
  return { defs, list, known, learn, scroll, short, range, rate, wizard, scale, help, drain, targets, refill, books: BOOK, has: (id_, cls) => power.has(id_ * 100 + cls) };
}
