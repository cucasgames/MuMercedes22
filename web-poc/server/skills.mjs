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
  26: { kind: 'help' }, 27: { kind: 'help' }, 28: { kind: 'help' },
  // Segunda leva. sure: quantos alvos são certos (os outros, metade das vezes). gap: tempo entre golpes. cross: a coluna, fila ou diagonal que passa pelo alvo. base: meia largura junto de quem lança. third: três usos seguidos dão um golpe a mais.
  6: { kind: 'spot' }, 15: { kind: 'help' }, 16: { kind: 'help' }, 38: { kind: 'near', r: 4, delay: 250 }, 39: { kind: 'near', r: 2 }, 40: { kind: 'self', delay: 600, blow: { kind: 'around', delay: 600 } }, 45: { kind: 'one', hits: 2, gap: 200 }, 233: { kind: 'self' }, 724: { kind: 'near', r: 1, max: 5, hits: 3 }, 725: { kind: 'around', r: 6, max: 8, hits: 2 }, 726: { kind: 'near', cross: true, hits: 3 }, 740: { kind: 'self' },
  18: { kind: 'self' }, 42: { kind: 'around', r: 3, delay: 500 }, 43: { kind: 'ahead', wide: 1.5, blade: true }, 44: one, 48: { kind: 'self' }, 49: { kind: 'ahead', wide: 1, r: 4 }, 232: { kind: 'near', square: true, r: 5, max: 8, sure: 4, delay: 500 }, 723: { kind: 'ahead', wide: 1.5, hits: 3, blade: true }, 1500: { kind: 'self' }, 1501: { kind: 'near', r: 2, max: 5, hits: 3 }, 1502: { kind: 'self' }, 1503: { kind: 'self' },
  ...Object.fromEntries([30, 31, 32, 33, 34, 35, 36, 77, 2024, 63, 64, 2097, 2100, 218, 221, 222, 289, 266, 267, 268, 272, 273, 278, 286, 287, 295, 297, 2021, 244, 2032, 2014, 2015, 2016, 2090, 2108].map(n => [n, { kind: 'self' }])),
  46: { kind: 'one', delay: 800, bow: true }, 51: { kind: 'one', bow: true }, 52: { kind: 'ahead', wide: 1, bow: true, est }, 234: { kind: 'help' }, 235: { kind: 'ahead', wide: 6, base: 1, r: 7, bow: true }, 727: { kind: 'near', r: 2.99, max: 5, hits: 4, bow: true }, 2023: { kind: 'around', r: 6, max: 8, hits: 3, bow: true }, 2025: { kind: 'one', hits: 3, bow: true }, 2026: { kind: 'help' }, 2027: { kind: 'help' },
  55: one, 57: { kind: 'one', hits: 2, gap: 100 }, 73: one, 236: { kind: 'ahead', wide: 5, base: 2, r: 4, sure: 8, hits: 2, delay: 550, gap: 550 }, 237: { kind: 'near', square: true, r: 6, max: 12, sure: 8, delay: 400, hits: 2 }, 731: { kind: 'ahead', wide: 3, base: 1, r: 3, more: 366, max: 10, hits: 3, est }, 732: { kind: 'ahead', wide: 3, base: 1, r: 3, more: 365, max: 10, hits: 3, est }, 733: { kind: 'near', r: 1, hits: 3 }, 734: { kind: 'near', r: 1, max: 5, hits: 3 }, 2012: { kind: 'around', more: 365, max: 6, hits: 3 }, 2013: { kind: 'around', more: 367, max: 6, hits: 3 },
  61: { kind: 'near', r: 2.99, delay: 500 }, 65: { kind: 'ahead', map: true, wide: 2, delay: 500 }, 66: { kind: 'ahead', wide: 1, max: 8 }, 74: { kind: 'one', delay: 500 }, 78: { kind: 'ahead', wide: 1.5, max: 5, est }, 238: { kind: 'ahead', wide: 2, r: 7, delay: 200 }, 737: { kind: 'near', r: 2, max: 9, hits: 3 }, 2095: { kind: 'around', r: 6, max: 8, hits: 2 },
  215: { kind: 'one', chain: 200, delay: 200 }, 217: { kind: 'help' }, 219: { kind: 'one', calm: true }, 223: { kind: 'near', square: true, r: 2, delay: 1000 }, 224: { kind: 'near', square: true, r: 2, delay: 1000 }, 225: { kind: 'near', square: true, r: 2, delay: 1000, est }, 230: { kind: 'around', max: 12, sure: 5, r: 7, delay: 250 }, 288: { kind: 'around', r: 3, max: 6, hits: 4 }, 729: { kind: 'near', r: 1, max: 5, hits: 3 }, 730: { kind: 'near', r: 1, max: 5, hits: 3 },
  262: { kind: 'one', hits: 4 }, 263: { kind: 'around', max: 5, hits: 2 }, 264: { kind: 'one', hits: 4 }, 265: { kind: 'one', hits: 2 }, 269: { kind: 'one', delay: 400 }, 270: { kind: 'one', hits: 4 }, 282: { kind: 'near', cross: true, hits: 4 }, 739: { kind: 'near', r: 1, hits: 3 },
  276: { kind: 'one', hits: 2 }, 277: { kind: 'around', max: 8, hits: 3 }, 279: { kind: 'around', r: 5, max: 6, hits: 2, gap: 200 }, 2036: { kind: 'around', r: 7, max: 6, hits: 3 }, 2085: { kind: 'around', max: 6, hits: 3, delay: 200 },
  284: { kind: 'ahead', wide: 1.5, max: 5, est }, 285: { kind: 'near', r: 4, max: 8, hits: 3 }, 2101: { kind: 'near', r: 7, max: 6, hits: 2 }, 2102: { kind: 'around', r: 7, max: 6, hits: 2 }, 293: { kind: 'ahead', wide: 1.5, r: 7, max: 5, hits: 2 }, 294: { kind: 'near', max: 5, hits: 2 },
  2001: { kind: 'near', r: 2, max: 5, est }, 2002: { kind: 'ahead', wide: 1.5, hits: 3 }, 2003: { kind: 'near', hits: 2, delay: 100, gap: 100 }, 2005: { kind: 'ahead', wide: 1.5, hits: 3 }, 242: { kind: 'near', max: 6, hits: 2 }, 243: { kind: 'around', max: 6, hits: 2 }, 246: { kind: 'spot', blow: { kind: 'around', r: 3, max: 4, hits: 2, delay: 0 } }, 247: { kind: 'near', reach: 3, r: 3, max: 4, hits: 2 },
  2007: { kind: 'help' }, 2008: { kind: 'help' }, 2009: { kind: 'help' }, 2010: { kind: 'help' }, 2011: { kind: 'help' }, 2029: { kind: 'ahead', wide: 0, base: 2, r: 7, hits: 3 }, 2030: { kind: 'around', max: 8, hits: 3 }, 2031: { kind: 'self' }, 2092: { kind: 'near', r: 3, max: 6 }, 2093: { kind: 'around', max: 8, hits: 3 }, 2106: { kind: 'around', max: 6, hits: 2 }, 2107: { kind: 'near', r: 7, max: 6, hits: 2 },
};
// Livros e orbes: GetSkillNumberInex, MagicInf.cpp, e o nome do item. No grupo 12, o item 11 ensina uma invocação por nível.
const BOOK = new Map([...Array.from({ length: 16 }, (_, i) => [id(15, i), i + 1]), ...Object.entries({ 7: 41, 8: 26, 9: 27, 10: 28, 11: 30, 12: 42, 13: 47, 14: 48, 16: 55, 17: 52, 18: 51, 19: 43, 21: 61, 22: 63, 23: 64, 24: 65, 35: 78, 44: 232, 45: 235, 46: 234, 47: 236, 48: 238, 87: 2032, 88: 2031, 89: 2028, 90: 2029, 91: 2030, 95: 2036, 98: 2085, 162: 2012, 163: 2013, 164: 2014, 165: 2015, 166: 2016, 167: 2023, 168: 2024, 169: 2025, 170: 2026, 171: 2027, 271: 271, 272: 273, 273: 274, 274: 276, 275: 277, 276: 278, 277: 279, 289: 723, 290: 724, 291: 725, 292: 726, 293: 727, 295: 729, 296: 730, 297: 731, 298: 732, 299: 733, 300: 734, 303: 737, 305: 739, 413: 282, 476: 292, 477: 293, 478: 295, 479: 294, 482: 297, 485: 1500, 486: 1501, 487: 1502, 488: 1503, 491: 2001, 492: 2002, 493: 2003, 494: 2004, 495: 2005, 498: 2006 }).map(([i, n]) => [id(12, +i), n]),
  ...Object.entries({ 16: 38, 17: 39, 18: 40, 19: 215, 20: 214, 21: 230, 22: 217, 23: 218, 24: 219, 26: 221, 27: 222, 28: 233, 29: 237, 30: 262, 31: 263, 32: 264, 33: 265, 34: 266, 35: 267, 36: 268, 37: 283, 38: 284, 39: 285, 40: 286, 41: 287, 42: 223, 43: 224, 44: 225, 45: 288, 46: 289, 47: 241, 48: 242, 49: 243, 50: 244, 51: 245, 52: 246, 53: 247, 54: 2007, 55: 2009, 56: 2010, 57: 2008, 58: 2011, 59: 2021, 63: 2090, 64: 2091, 65: 2092, 66: 2093, 67: 2095, 68: 2097, 69: 2100, 70: 2101, 71: 2102, 72: 2106, 73: 2105, 74: 2107, 77: 2108 }).map(([i, n]) => [id(15, +i), n])]);
const CURSE = new Set([219, 221, 222, 223, 224, 225, 288]), SCRIPT = { 2007: 'BeginnerHealing' }; // maldição em vez de magia: GetAttackDamageSummoner. O 2007 se chama "Beginner Bless" no SkillList.xml, mas o servidor usa o script da cura
const STAT = { 1: 'str', 2: 'agi', 3: 'ene', 4: 'vit', 5: 'cmd' };
const STAFF = 12, STAFF2 = 124, GUN = 84;

export function loadSkills(dataDir, items) {
  const files = new Map(), read = f => { let t = files.get(f); if (t === undefined) files.set(f, t = fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, '')); return t; }, defs = new Map();
  for (const m of read('Skills/SkillList.xml').matchAll(/<Skill ([^>]*)\/>/g)) {
    const a = Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(v => [v[1], /^-?\d+$/.test(v[2]) ? +v[2] : v[2]])), shape = SHAPE[a.Index]; if (!shape) continue;
    defs.set(a.Index, { id: a.Index, name: a.Name.replace(/&apos;/g, "'"), icon: a.IconNumber, type: a.Type, use: a.UseType, mastery: 0, keep: a.Duration, damage: a.Damage, mana: a.ManaUsage, ag: a.BPUsage, range: a.Distance, delay: a.Delay, classes: COLUMN.map(c => a[c]), req: { level: a.ReqLevel, ene: a.ReqEnergy, str: a.ReqStrength, agi: a.ReqDexterity, vit: a.ReqVitality, cmd: a.ReqCommand }, weapon: !!a.ItemSkill, more: [[a.StatType1, a.StatValue1], [a.StatType2, a.StatValue2]].filter(([t, v]) => t > 0 && v > 0).map(([t, v]) => [STAT[t], v]), shape });
  }
  // Fórmulas citadas pelos scripts: blocos Character (8) e CombatPower (13) do FormulaData.xml.
  const xml = read('FormulaData.xml'), formulas = new Map(); for (const [tag, type] of [['Character', 8], ['CombatPower', 13]]) for (const m of new RegExp(`<${tag}>([\\s\\S]*?)</${tag}>`).exec(xml)[1].matchAll(/ID="(\d+)" Data="([^"]*)"/g)) formulas.set(type * 1000 + +m[1], m[2]);
  const made = new Map(), formula = (type, n, ...v) => { const k = type * 1000 + n; let f = made.get(k); if (!f) { const t = formulas.get(k); if (!t || /[^\d+\-*/().%d^\s]/.test(t)) throw new Error('Fórmula de magia não entendida: ' + k); let i = 0; f = new Function('a', `return ${t.replace(/%d/g, () => `(a[${i++}])`).replace(/\^/g, '**')};`); f.count = i; made.set(k, f); } if (v.length < f.count) throw new Error(`Fórmula ${k}: faltam valores`); return f(v); };
  const common = read('Scripts/Skills/Common.lua'), consts = [...common.matchAll(/^([A-Z][A-Z0-9_]*)\s*=\s*(\d+)/gm)].map(m => m[0]).join('\n'), power = new Map();
  const env = { Stats: { Get: (p, n) => [p.str, p.agi, p.vit, p.ene, p.cmd][n] ?? 0 }, Formula: { GetValue: formula }, Buff: { CheckUsed: (p, n) => p.buffs?.[n] ? true : false } };
  // Script de cada magia para cada classe. Falta de script é erro na carga, para não haver magia com conta inventada.
  for (const d of defs.values()) d.classes.forEach((ok, cls) => {
    if (!ok) return; const src = read(`Scripts/Skills/${FILE[cls]}.lua`), name = SCRIPT[d.id] ?? d.name.replace(/[^A-Za-z0-9]/g, ''), found = [...src.matchAll(new RegExp(`^function (${name}(?:_\\w+)?)\\(`, 'gm'))].map(m => m[1])[0];
    if (found) { const helpers = [...src.matchAll(/^local function (\w+)\(/gm)].map(m => m[1]); power.set(d.id * 100 + cls, lua(consts + '\n' + src.replace(/^local function/gm, 'function'), [found, ...helpers], env)[found]); }
  });

  // Magias da ficha: a de nascença, as da arma vestida e as aprendidas.
  const worn = (c, p) => { const it = c.items?.[p]; if (!it || !(it.dur > 0)) return null; const v = items.view(it); return fitsClass(v, c) && !Object.keys(lacks(v, c)).length ? v : null; };
  const allowed = (d, c) => !!d && fitsClass(d, c);
  const INFINITE = +/^\s*InfinityArrowUseLevel\s*=\s*(\d+)/m.exec(fs.readFileSync(path.join(dataDir, 'Skills/SkillSettings.ini'), 'latin1'))[1]; // a elfa ganha a 77 sozinha: user.cpp:7181
  function known(c) { const l = [FIRST[c.cls], c.cls === 2 && c.level >= INFINITE && (c.evo ?? 1) >= 2 ? 77 : 0, ...[0, 1].map(p => { const v = worn(c, p), it = c.items?.[p]; return v && it.skill ? items.defs.get(v.id).skill : 0; }), ...(c.skills ?? [])]; return [...new Set(l)].filter(n => allowed(defs.get(n), c)); }
  const list = c => known(c).map(n => { const d = defs.get(n); return { id: n, name: d.name, icon: d.icon, type: d.type, use: d.use, mana: d.mana, ag: d.ag, range: d.range, delay: d.delay, damage: d.damage, kind: d.shape.kind === 'self' ? 'help' : d.shape.kind, ok: !short(d, c) }; });
  const NAME = { str: 'Força', agi: 'Agilidade', vit: 'Vitalidade', ene: 'Energia', cmd: 'Comando', level: 'Nível' };
  const short = (d, c) => { for (const k of ['str', 'agi', 'vit']) if ((c[k] ?? 0) < d.req[k]) return `${NAME[k]} insuficiente: a magia pede ${d.req[k]}.`; return ''; };
  // Aprender: CGUseItemRecv e gObjMagicAdd. Cavaleiro tem 10 de energia de desconto; elfa e Dark Lord, 5.
  function learn(c, it) {
    const n = BOOK.get(it.id) + (it.id === id(12, 11) ? Math.min(6, it.lv) : 0) || undefined, d = defs.get(n), book = items.defs.get(it.id); if (n === undefined) return null; if (!d) return 'Esta magia ainda não existe na versão web.';
    if (!fitsClass(book, c) || !allowed(d, c)) return 'Sua classe não pode aprender esta magia.'; const miss = lacks(items.view(it), c), k = Object.keys(miss)[0]; if (k) return `${NAME[k] ?? 'Requisito'} insuficiente para aprender.`;
    if (c.ene < d.req.ene - (c.cls === 1 ? 10 : c.cls === 2 || c.cls === 4 ? 5 : 0)) return `Energia insuficiente: a magia pede ${d.req.ene}.`; if ((c.cmd ?? 0) < d.req.cmd) return `Comando insuficiente: a magia pede ${d.req.cmd}.`; if (known(c).includes(n)) return 'Você já conhece esta magia.'; (c.skills ??= []).push(n); return '';
  }
  const scroll = i => BOOK.has(i);
  // Aumento do dano mágico dado pela arma, em %: GetWizardWeaponMagicRate.
  function rate(c) {
    const [r, l] = [worn(c, 0), worn(c, 1)], pow = v => { const m = items.power(v), n = int(m / 2) + v.lv * 2; return n - int(n * items.fade(v.dur, v.max)); }, staff = v => v && (v.kb === STAFF || v.kb === STAFF2);
    if (staff(r) && staff(l)) return r.kb === STAFF && l.kb === STAFF ? int((pow(r) + pow(l)) * 65 / 100) : (r.kb === STAFF ? int(pow(r) * 65 / 100) : pow(r)) + (l.kb === STAFF ? int(pow(l) * 65 / 100) : pow(l));
    let t = 0; if (r && [2, STAFF, 13, 78, 90, 115, STAFF2].includes(r.kb)) t += pow(r); if (l && ([89, 114].includes(l.kb) || [55, 56].includes(l.ka))) t += pow(l); return t;
  }
  const pow = v => { const n = int(items.power(v) / 2) + v.lv * 2; return n - int(n * items.fade(v.dur, v.max)); }, tome = c => { const v = worn(c, 1); return v && v.id >> 9 === 5 ? pow(v) : 0; }, wand = c => { const v = worn(c, 0); return v?.kb === 13 ? pow(v) : 0; }; // % do livro (maldição) e do bastão (magia) da Summoner
  const extra = (d, c) => d.more.reduce((a, [k, v]) => { const n = int((c[k] ?? 0) / v); return [a[0] + n, a[1] + int(n * 1.5)]; }, [0, 0]);
  // Dano mínimo e máximo antes do sorteio. spell: dano mágico da ficha.
  function range(d, c, s) {
    const m = [d.damage, d.damage + int(d.damage / 2)], x = extra(d, c).map(v => v + (s.skill ?? 0)); if (c.cls === 5 && CURSE.has(d.id)) { const k = 100 + tome(c); return [[int((s.spell[2] + m[0] + x[0]) * k / 100), int((s.spell[3] + m[1] + x[1]) * k / 100)]]; } if (wizard(d, c)) { const k = 100 + rate(c); return [[int((s.spell[0] + m[0] + x[0]) * k / 100), int((s.spell[1] + m[1] + x[1]) * k / 100)]]; }
    return s.hands.map(([a, b], i) => [a + (i ? 0 : m[0]) + x[0], b + (i ? 0 : m[1]) + x[1]]); // com duas armas, o dano da magia vai só na mão direita
  }
  const wizard = (d, c) => WIZARDS.has(c.cls) && (d.type === 1 || c.cls === 0 && d.type !== 0);
  // Multiplicador do script. n: número do golpe, nas magias de vários.
  function scale(d, c, m, dmg, n) { const f = power.get(d.id * 100 + c.cls); if (!f || d.id === 214) return dmg; const u = me(c), v = d.classes[7] && c.cls === 7 ? f(u, them(m), dmg, 0, n) : f(u, them(m), dmg, n); return DOTS.has(d.id) ? dmg : int(Array.isArray(v) ? v[0] : v); }
  const DOTS = new Set([223, 224]); // o script destas só dá o dano por segundo
  // Resultado cru do script de uma magia, sempre em lista.
  const run = (n, c, ...v) => { const f = power.get(n * 100 + c.cls); if (!f) return []; const r = f(me(c), ...v.map(o => o && typeof o === 'object' ? o.char || 'cls' in o ? { ...me(o.char ?? o), ...o } : them(o) : o)); return Array.isArray(r) ? r : [r]; };
  const me = c => ({ ...c, cmd: c.cmd ?? 0, Type: 1, Index: 1, Class: c.cls, Level: c.level, userData: { MasterLevel: c.ml ?? 0 } }), them = m => ({ Type: 2, Index: 2, Class: 0, Level: m?.level ?? 0, ...(m?.char && { Type: 1, Class: m.char.cls, Level: m.char.level }) });
  // Efeito das magias de ajuda: [valor, segundos]. A mesma pessoa lança e recebe, ou outra.
  function help(d, c, to) { const f = power.get(d.id * 100 + c.cls); if (!f) return null; const v = f(me(c), { ...me(to), Index: c === to ? 1 : 2 }, 0); return Array.isArray(v) ? v.map(int) : [int(v), 0]; }
  const drain = (c, m) => { const f = power.get(21400 + c.cls); return f ? int(f(me(c), them(m), 0)) : 0; };
  const spark = fs.readFileSync(path.join(dataDir, 'Skills/SkillElect.hit'));
  // Quem é atingido. from: quem lança; at: alvo ou ponto; foes: monstros vivos. O alvo escolhido vem sempre primeiro.
  function targets(d, from, at, target, foes) {
    const s = d.shape.blow ?? d.shape, far = (a, b) => Math.hypot(a.x - b.x, a.y - b.y); if (s.kind === 'one') return target ? [target] : []; let hit; const r = (s.r ?? d.range) + (s.more && from.buffs?.[s.more] ? s.more === 367 ? 1 : 3 : 0) + (s.blade && from.buffs?.[324] ? 1 : 0);
    if (s.cross && target) { const dx = Math.sign(target.x - from.x), dy = Math.sign(target.y - from.y); hit = m => { const x = m.x - target.x, y = m.y - target.y; return far(m, from) <= 13 && (!dx ? x === 0 : !dy ? y === 0 : Math.abs(x) === 1 && x * dx === y * dy); }; } // GetSkillDirection e CheckSkillRange
    else if (s.map) { const a = Math.floor((int(Math.atan2(from.y - at.y, from.x - at.x) * 180 / Math.PI + 90) + 360) % 360 / 10); hit = m => { const x = m.x - from.x + 10, y = m.y - from.y + 10; return x >= 0 && y >= 0 && x < 21 && y < 21 && !!spark[a * 441 + y * 21 + x]; }; } // mapa de casas atingidas por direção: SkillElect.hit
    else if (s.kind === 'around') hit = m => int(far(m, from)) <= r; else if (s.kind === 'near') hit = m => (s.square ? Math.max(Math.abs(m.x - at.x), Math.abs(m.y - at.y)) : s.r === undefined || Number.isInteger(s.r) ? int(far(m, at)) : far(m, at)) <= r && far(m, from) <= 13;
    else { let dx = at.x - from.x, dy = at.y - from.y; const l = Math.hypot(dx, dy) || 1; dx /= l; dy /= l; hit = m => { const x = m.x - from.x, y = m.y - from.y, on = x * dx + y * dy; return on >= 0 && on <= r + .5 && Math.abs(x * dy - y * dx) <= (s.base === undefined ? s.wide : s.base + (s.wide - s.base) * on / r) + .01; }; }
    const l = foes.filter(m => m !== target && hit(m)).sort((a, b) => far(a, at) - far(b, at)); if (target && (hit(target) || s.kind !== 'around')) l.unshift(target); return l.slice(0, s.max).filter((m, i) => !(i >= s.sure) || Math.random() < .5);
  }
  // Recuperação a cada 3 s: gObjManaPotionFill.
  const refill = (c, tops, safe) => ({ mp: int(tops.mana * 3.7 / 100) || 1, ag: (safe ? 5 : 2) + int(tops.ag * (c.cls === 1 || c.cls === 10 ? 5 : 3) / 100) });
  return { defs, list, known, learn, scroll, short, range, rate, wizard, scale, help, run, tome, wand, drain, targets, refill, books: BOOK, has: (id_, cls) => power.has(id_ * 100 + cls) };
}
