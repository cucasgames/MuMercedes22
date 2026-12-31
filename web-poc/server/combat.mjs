// Regras do combate contra monstros, sem magias. As contas vêm dos arquivos do servidor; a ordem delas, de ObjAttack.cpp e ObjCalCharacter.cpp.
import { loadPocket } from './minigames.mjs';
import fs from 'node:fs';
import { hold } from './pace.mjs';
import path from 'node:path';
import { RATES } from './rates.mjs'; import { evoOf, fitsClass, serves, total } from '../web/rules.js';
import { lua } from './lua.mjs';
import { masterTable } from './status.mjs';
const NAMES = ['Wizard', 'Knight', 'ElfWithoutBow', 'Gladiator', 'Lord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const PREFIX = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'];
const MAGIC = n => n.replace('WithoutBow', '') + 'MagicDamageCalc', int = Math.trunc, id = (g, i) => g * 512 + i, BOW = 8, CROSSBOW = 9, GUN = 84;
export const NORMAL = 0, EXCELLENT = 2, CRITICAL = 3, MISS = 16; // tipos de dano do protocolo (0x00FE6481 no main.exe lê o tipo nos quatro bits baixos)
const PAIR = new Set([1, 3, 4, 6, 9, 10]); // classes que batem com as duas mãos
const COMBO = new Set([1, 3, 4, 9]);
const MIGHT = { 1: [9, 'str', 'agi'], 2: [18, 'agi'], 3: [10, 'str', 'agi'], 4: [14, 'str', 'cmd'], 6: [11, 'agi', 'vit'], 7: [13, 'str', 'agi'], 9: [12, 'str', 'agi'], 13: [21, 'str', 'agi'], 15: [17, 'str', 'cmd'] }; // poder de combate: CalcCombatPower

import { isLegend, loadGear, wingOption } from './gear.mjs';
import { loadCores } from './cores.mjs';
import { loadMounts } from './mounts.mjs';
import { loadMuuns } from './muun.mjs';
import { loadFacts } from './facts.mjs';
import { loadTree } from './tree.mjs';
export function loadCombat(dataDir, items, sqlFile, roll = n => Math.floor(Math.random() * n)) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1'), ini = read('CalcCharacter.ini');
  const constant = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(ini); if (!m) throw new Error('Falta no CalcCharacter.ini: ' + k); return +m[1]; };
  const C = lua(read('Scripts/Character/CalcCharacter.lua'), [...NAMES, 'ElfWithBow'].map(n => n + 'DamageCalc').concat(NAMES.map(n => MAGIC(n)), 'CalcAttackSpeed', 'CalcAttackSuccessRate_PvM', 'CalcDefenseSuccessRate_PvM', 'CalcAttackSuccessRate_PvP', 'CalcDefenseSuccessRate_PvP', 'CalcDefense', 'CalcTwoSameWeaponBonus', 'CalcTwoDifferentWeaponBonus', 'CalcRageFighterTwoWeaponBonus'));
  const W = lua(read('Scripts/Misc/ItemCalc.lua'), ['MakeItemID', 'Wings_CalcAbsorb', 'Wings_CalcIncAttack', 'Wings_DecreaseHP']);
  const cap = PREFIX.map(p => constant(p + 'MaxAttackSpeed')), points = PREFIX.map(p => constant(p + 'LevelUpPoint'));
  // Vida e mana ganhas por nível: DefaultClassType, o primeiro bloco do arquivo.
  const sql = fs.readFileSync(sqlFile, 'utf8'), from = sql.indexOf('INSERT INTO @Classes VALUES'), growth = [...sql.slice(from, sql.indexOf('INSERT INTO dbo', from)).matchAll(/\(([\d., ]+)\)[,;]\s*\/\*/g)].map(m => { const v = m[1].split(',').map(Number); return { life: v[8], mana: v[9], perVit: v[10], perEne: v[11] }; });
  let loaded = {}; const tree = loadTree(dataDir); tree.gift = growth;
  if (growth.length !== 16) throw new Error('DefaultClassType: esperava 16 classes');
  const formulas = /<Exp>([\s\S]*?)<\/Exp>/.exec(read('FormulaData.xml').replace(/<!--[\s\S]*?-->/g, ''))[1], base = [0, 1, 5].map(n => {
    const f = new RegExp(`ID="${n}" Data="([^"]*)"`).exec(formulas)?.[1]; if (!f || /[^\d+\-*/().%d]/.test(f)) throw new Error('Fórmula de experiência não entendida: ' + n); let i = 0; return new Function('a', `return ${f.replace(/%d/g, () => `a[${i++}]`)};`);
  });
  const usual = +/<StaticExp[^>]*\bNormal="([\d.]+)"/.exec(read('ExpSystem.xml').replace(/<!--[\s\S]*?-->/g, ''))[1], rate = () => RATES.xp * usual /* NOSSO: multiplica o StaticExp do ExpSystem.xml */, maxLevel = +/^\s*MaxNormalLevel\s*=\s*(\d+)/m.exec(read('Common.ini'))[1];
  const pk = read('PlayerKillSystem.xml').replace(/<!--[\s\S]*?-->/g, ''), zenLoss = (n, k) => +new RegExp(`<PK Level="${n}"[^>]*ZenDeductionRateOn${k}Kill="(\\d+)"`).exec(pk)[1], losses = [3, 4, 5, 6].map(n => ({ zen: [zenLoss(n, 'Monster'), zenLoss(n, 'Player')], ranges: [...new RegExp(`<PK Level="${n}">([\\s\\S]*?)</PK>`).exec(pk)[1].matchAll(/Start="(\d+)" End="(\w+)" DeductionRate="(\d+)"/g)].map(m => [+m[1], m[2] === 'MAX' ? Infinity : +m[2], +m[3]]) }));

  // Fórmulas numeradas do FormulaData.xml: bloco, número e valores.
  const book = read('FormulaData.xml').replace(/<!--[\s\S]*?-->/g, ''), made = new Map(), formula = (tag, n, ...v) => {
    const k = tag + n; let f = made.get(k); if (!f) { const t = new RegExp(`<${tag}>[\\s\\S]*?ID="${n}"\\s+Data="([^"]*)"[\\s\\S]*?</${tag}>`).exec(book)?.[1]; if (!t || /[^\d+\-*/().%d^\s]/.test(t)) throw new Error('Fórmula não entendida: ' + k); let i = 0; made.set(k, f = new Function('a', `return ${t.replace(/%d/g, () => `(a[${i++}])`).replace(/\^/g, '**')};`)); f.count = i; }
    if (v.length < f.count) throw new Error('Faltam valores para a fórmula ' + k); return f(v);
  }; items.formula = formula; const gear = tree.gear = loadGear(dataDir, items, formula, () => growth), cores = tree.cores = loadCores(dataDir, { items, formula }), mounts = tree.mounts = loadMounts(dataDir, { items, formula, tree, roll }), muuns = tree.muuns = loadMuuns(dataDir, { items, tree }); const pocket = tree.pocket = loadPocket(items); Object.assign(items, { own: i => muuns.own(i) || pocket.is(i), stash: (c, it) => muuns.own(it.id) ? muuns.put(c, it) : pocket.put(c, it) }); { const tips = items.tips; items.coreLines = c => tree.cores.tips(c); items.tips = (it, c) => [...tips(it, c), ...cores.tips(it), ...gear.ears.tips(it, c), ...muuns.tips(it, c)]; }
  const push = (T, kind, lo, hi) => { for (const [to, o] of T.boosts ?? []) if (to === kind) { const up = v => v + (o.pct ? int(v * o.pct / 100) : o.add); if (o.end !== 1) lo = up(lo); if (o.end !== 0) hi = up(hi); } return [lo, hi]; }; // aumentos dos itens, na ordem
  // O que as asas da 4ª e da 5ª classe e duas especiais somam a todo dano.
  const wingPower = (w, cls) => !w ? 0 : w.id === id(12, 268) ? 100 + w.lv * 5 : w.id === id(12, 480) ? 300 : w.kb === 76 ? int(formula('Wing4thDamage', cls, w.lv)) : w.kb === 106 ? int(formula('Wing5thDamage', w.id === id(12, 185) ? 1 : 0, w.lv)) : 0;
  const facts = loadFacts({ items, formula, wings: W, wingPower, might: v => might(items.view(v)), worldly: it => items.spellPower?.(it) }); { const old = items.tips; items.tips = (it, c) => [...facts(it, c), ...old(it, c) ?? []]; }
  // Bônus por classe quando um atributo cresce: StatSpecialize.xml e StatSpecialize.cpp. Devolve { número da opção: [valor, valor máximo] }.
  const spec = read('StatSpecialize.xml').replace(/<!--[\s\S]*?-->/g, ''), topRate = +/MaxStatValue="([\d.]+)"/.exec(spec)[1] / 100, STAT = ['str', 'agi', 'vit', 'ene', 'cmd'], SPECIAL = Array.from({ length: 16 }, () => []);
  for (const m of spec.matchAll(/<Class ID="(\d+)">([\s\S]*?)<\/Class>/g)) for (const o of m[2].matchAll(/<Option ([^>]*)\/>/g)) {
    const a = Object.fromEntries([...o[1].matchAll(/(\w+)="([^"]*)"/g)].map(v => [v[1], v[2]])), index = +a.Index; if (![1, 2, 3, 4, 6, 7, 9, 10].includes(index)) throw new Error('StatSpecialize.xml: opção sem conta na versão web: ' + index);
    SPECIAL[m[1] - 1].push({ index, stat: STAT[a.StatType - 1], steps: [1, 2, 3, 4, 5].map(i => [a['StatLimit_' + i] === 'MAX' ? constant('Max' + ['Strength', 'Agility', 'Vitality', 'Energy', 'Command'][a.StatType - 1]) : +a['StatLimit_' + i], a['StatVal_' + i] / 100]) });
  }
  const portion = ({ steps }, v) => { let from = [0, 0]; for (const s of steps) { if (s[0] > 0 && v < s[0]) return (s[1] - from[1]) / (s[0] - from[0]) * (v - from[0]) + from[1]; from = s; } return topRate; };
  function special(c, name) {
    const raw = [c.str, c.agi, c.vit, c.ene], out = {}, f = Math.fround; for (const o of SPECIAL[c.cls]) {
      const k = f(portion(o, c[o.stat] ?? 0)), x = o.index, dmg = x === 1 ? C[name + 'DamageCalc'](...raw, c.cls === 4 ? c.cmd : 0) : x === 9 || x === 10 ? C[MAGIC(NAMES[c.cls])](c.ene, 0) : null;
      const base = x === 1 ? [dmg[0], dmg[2]] : x === 9 ? dmg.slice(0, 2) : x === 10 ? dmg.slice(-2) : [x === 2 ? C.CalcAttackSuccessRate_PvM(c.cls, ...raw, c.cmd ?? 0, c.level, c.ml ?? 0) : x === 3 ? C.CalcAttackSuccessRate_PvP(c.cls, ...raw, c.cmd ?? 0, c.level, c.ml ?? 0) : x === 4 ? C.CalcDefense(c.cls, c.str, c.agi, 0) : x === 6 ? C.CalcDefenseSuccessRate_PvM(c.cls, ...raw, c.level, c.ml ?? 0) : C.CalcDefenseSuccessRate_PvP(c.cls, ...raw, c.level, c.ml ?? 0)];
      out[x] = base.map(v => int(f(int(v) * k)));
    } return out;
  }
  // Poder de combate de uma arma: CItem::Convert.
  const might = v => { const d = v && items.defs.get(v.id); if (!d?.might) return 0; const high = v.lv >= 11, r = int(high ? formula('CombatPower', 1, d.might, v.lv, v.lv, v.lv, v.lv) : formula('CombatPower', 0, d.might, v.lv, v.lv)), n = v.exc ? (high ? 5 : 4) : !v.set ? (high ? 3 : 2) : v.ka === 45 ? (high ? 16 : 15) : 0; return n ? int(formula('CombatPower', n, r, d.drop, r, v.lv)) : r; };

  const hunted = (v, more) => more ? v + int(v * more / 100) : v; // bônus dos pontos de caça: porcentagem do que já se tem
  // Números do personagem com o que ele veste. Item com requisito não cumprido não conta (m_IsValidItem).
  function stats(c) {
    const T = tree.sum(c) ?? {}, tr = k => int(T[k] ?? 0); c = tree.grown(c);
    const worn = Array.from({ length: 12 }, (_, p) => { const it = c.items?.[p]; if (!it || !(it.dur > 0)) return null; const v = items.view(it), f = Math.fround(items.fade(it.dur, v.max)); if (f) { v.dmg = v.dmg.map(n => n - int(n * f)); v.def -= int(v.def * f); v.block -= int(v.block * f); } return serves(v, c) ? v : null; });
    const group = v => v ? v.id >> 9 : -1, [right, left] = worn, bow = [right, left].some(v => v && (v.kb === BOW || v.kb === CROSSBOW)), raw = [c.str, c.agi, c.vit, c.ene], stance = c.cls === 1 && c.buffs?.[325] || c.cls === 10 && c.buffs?.[380] ? 1 : 0, dark = c.cls === 5 && c.buffs?.[301] || stance ? 1 : 0; // IsSpecialBuff
    const name = c.cls === 2 && bow ? 'ElfWithBow' : NAMES[c.cls]; let [minL, minR, maxL, maxR] = C[name + 'DamageCalc'](...raw, c.cls === 4 ? c.cmd : stance).map(int); const lv = total(c), sword = v => v && v.id >> 9 === 0, big = c.buffs?.[365] && sword(right) && right.two, quick = c.buffs?.[366] && [right, left].some(v => sword(v) && !v.two), wave = c.buffs?.[367] && right && (right.kb === 12 || right.kb === 124); // cargas do Magic Gladiator: CalcChargeBuff
    if (big) { const n = int(formula('Character', 30, lv, c.str)); minL += n; minR += n; maxL += n; maxR += n; }
    const plus = v => isLegend(v) ? 0 : (v.opt ?? 0) * 4, wk = worn[7] ? wingOption(worn[7]) : 0, wo = worn[7] ? plus(worn[7]) : 0, big5 = wingPower(worn[7], c.cls), wing = (wk === 80 ? wo : 0) + big5; minL += wing + tr('min'); minR += wing + tr('min'); maxL += wing + tr('max'); maxR += wing + tr('max');
    const more = special(c, name); if (more[1]) { minL += more[1][0]; minR += more[1][0]; maxL += more[1][1]; maxR += more[1][1]; }
    const arm = v => v && group(v) < 6 && ![10, 11, 75].includes(v.kb) ? v : null, r = arm(right), l = arm(left), half = v => group(v) === 5 ? 2 : 1;
    const hit = v => group(v) === 5 ? 0 : plus(v); if (r) { minR += int(r.dmg[0] / half(r)) + hit(r); maxR += int(r.dmg[1] / half(r)) + hit(r); } if (l) { minL += l.dmg[0] + hit(l); maxL += l.dmg[1] + hit(l); }
    [minR, maxR] = push(T, 'phys', minR, maxR); [minL, maxL] = push(T, 'phys', minL, maxL);
    const H = tree.hands(c, r, group(left) === 6 ? left : l), kb = worn[7]?.kb, wingAtk = kb === 25 ? tr('wingAtk') : kb === 76 ? tr('wing4Atk') : 0, five = kb === 106, core = cores.sum(c)[23] ?? 0; if (five) { const n = tr('wing5Atk') + core; minL += n; minR += n; maxL += n; maxR += n; }
    const melee = v => group(v) >= 0 && group(v) <= 3, both = melee(r) && melee(l) && PAIR.has(c.cls);
    if (both && c.cls === 6) [minL, minR, maxL, maxR] = C.CalcRageFighterTwoWeaponBonus(minL, maxL, minR, maxR).map(int); else if (both && COMBO.has(c.cls)) [minL, minR, maxL, maxR] = C[r.id === l.id ? 'CalcTwoSameWeaponBonus' : 'CalcTwoDifferentWeaponBonus'](minL, maxL, minR, maxR, c.cls).map(int);
    // Poder de combate: soma dano aos golpes de quem luta com as mãos (CalcCombatPower, ObjCalCharacter.cpp:3482).
    const plan = MIGHT[c.cls], pr = might(right), pl = might(left), power = plan ? int(formula('CombatPower', plan[0], ...plan.slice(1).map(k => c[k] ?? 0))) + pr + pl + int((c.buffs?.[436]?.adds.might ?? 0) + (c.buffs?.[424]?.adds.might ?? 0)) : 0, bonus = plan ? int(formula('CombatPower', pr && pl ? 7 : 8) * int((pr && pl ? maxR + maxL : pl ? maxL : maxR) * power / 100) / 100) : 0, blade = tr('flat') + wingAtk + int(H.d[0] + H.d[1]);
    const sharp = v => v && [1, 14, 45].includes(v.ka), attack = right && sharp(right) && sharp(left) ? [minR + minL, maxR + maxL] : !right && sharp(left) ? [minL, maxL] : [minR, maxR]; // o que a ficha mostra: GetCombatPowerDamage
    // A mão que bate: as duas, a direita com arma de luta, cajado ou arco, ou a esquerda.
    const hands = both ? [[minR, maxR], [minL, maxL]] : [l && [BOW, CROSSBOW].includes(l.kb) && !r ? [minL, maxL] : melee(r) || group(r) === 5 || r?.two || [BOW, CROSSBOW].includes(r?.kb) ? [minR, maxR] : [minL, maxL]];
    // Defesa das casas 1 a 7; conjunto do mesmo índice todo em +10 ou mais aumenta de 5% a 30%.
    let defense = int(C.CalcDefense(c.cls, c.str, c.agi, stance)); for (let p = 1; p < 8; p++) if (worn[p]) defense += worn[p].def + (group(worn[p]) >= 7 && group(worn[p]) <= 11 && worn[p].def ? plus(worn[p]) : 0);
    if (wk === 83) defense += wo; defense += tr('def') + tr('defense') + (kb === 25 ? tr('wingDef') : kb === 76 ? tr('wing4Def') : 0) + (T.vitDef > 0 ? int(c.vit / T.vitDef) : 0); if (T.steed) defense += Math.min(T.steed[1], int(defense * T.steed[0] / 100));
    const suit = [2, 3, 4, 5, 6].filter(p => !(c.cls === 3 && p === 2) && !(c.cls === 6 && p === 5)), full = suit.every(p => worn[p] && worn[p].id % 512 === worn[6]?.id % 512), low = full ? Math.min(...suit.map(p => worn[p].lv)) : 0;
    if (low >= 10) defense += int(defense * ([5, 10, 15, 20, 25, 30][Math.min(15, low) - 10] + (T.suit ?? 0)) / 100);
    let block = int(C.CalcDefenseSuccessRate_PvM(c.cls, ...raw, c.level, c.ml ?? 0)) + (group(left) === 6 ? left.block + (isLegend(left) ? 0 : 5 * (left.opt ?? 0)) : 0); if (full) block += int(block * 10 / 100); block += (more[6]?.[0] ?? 0) + tr('block') + int(H.b); for (const p of T.blockPct ?? []) block += int(block * p / 100);
    const pace = [r, l].filter(Boolean).map(v => v.speed), quicken = (pace.length ? int(pace.reduce((a, b) => a + b) / pace.length) : 0) + (worn[5]?.speed ?? 0) + (worn[8]?.speed ?? 0) + (worn[9]?.speed ?? 0) + tr('pace') + (quick ? int(formula('Character', 32, lv, c.agi)) : 0) + int(H.s), swift = C.CalcAttackSpeed(c.cls, c.agi), speed = Math.min(cap[c.cls], int(swift[0]) + quicken), magical = Math.min(cap[c.cls], int(swift[1]) + quicken + tr('paceMagic')); // a física e a mágica
    let guard = int(defense * 10 / 20) + (big ? int(formula('Character', 31, lv, c.str)) : quick ? int(formula('Character', 33, lv, c.agi)) : wave ? int(formula('Character', 35, lv, c.ene)) : 0); if (more[4]) { const h = int(more[4][0] / 2); guard += h + (low >= 10 ? int(h * [5, 10, 15, 20, 25, 30][Math.min(15, low) - 10] / 100) : 0); } guard += int(H.g) + int((tr('guard') + (kb === 106 ? T.wing5Def ?? 0 : 0)) * 10 / 20) + (group(left) === 6 ? int((T.shieldGuard ?? 0) / 2) + int(tr('shieldPct') * left.def / 100) + tr('solidDef') : 0); guard += Math.min(guard, tr('steel') + tr('perfect')); // GetPerfectDefense, com o teto SteelArmorLimitByDefense
    const magic = C[MAGIC(NAMES[c.cls])](c.ene, dark).map(int); if (wave && !big) { const n = int(formula('Character', 34, lv, c.ene)); magic[0] += n; magic[1] += n; } if (more[9]) { magic[0] += more[9][0]; magic[1] += more[9][1]; } if (more[10]) { magic[2] += more[10][0]; magic[3] += more[10][1]; }
    { const x = big5 + (wk === 81 ? wo : 0) + (right && [31, 21, 23, 25, 28, 30].map(n => id(0, n)).includes(right.id) || group(right) === 5 ? plus(right) : 0), y = big5 + (wk === 113 ? wo : 0); magic[0] += x; magic[1] += x; [magic[0], magic[1]] = push(T, 'mag', magic[0], magic[1]); if (c.cls === 5) { magic[2] += y; magic[3] += y; [magic[2], magic[3]] = push(T, 'hex', magic[2], magic[3]); } }
    { const m = tr('mag') + int(H.m) + wingAtk + (five ? tr('wing5Mag') + core : 0), k = tr('magCurse') + tr('curse') + int(H.c) + wingAtk; magic[0] += m + tr('magMin') + tr('magCurse'); magic[1] += m + tr('magMax') + tr('magCurse'); if (c.cls === 5) { magic[2] += k + tr('magCurseMin') + tr('hexMin') + (five ? tr('wing5Hex') + core : 0); magic[3] += k + tr('magCurseMax') + tr('hexMax') + (five ? tr('wing5Hex') + core : 0); magic[0] += tr('magCurseMin'); magic[1] += tr('magCurseMax'); } }
    const soul = loaded.spirit?.(c); if (soul && (soul.max || soul.def || soul.atk || soul.mag || soul.curse)) { for (const h of hands) { h[0] += soul.atk; h[1] += soul.max + soul.atk; } magic[0] += soul.mag; magic[1] += soul.max + soul.mag; magic[2] += soul.curse; magic[3] += soul.max + soul.curse; guard += int(soul.def * 10 / 20); } const elem = loaded.elemental?.(c, { guard, stance: dark, T, wing: worn[7], shield: left });
    // O alcance olha só o tipo da arma, mesmo sem o requisito: CGAttack, protocol.cpp.
    return { elem, up: cores.fix(c), hands, special: more, attack, power, bonus: bonus + blade, versus: int(H.p) + tr('versus'), grip: tr('grip'), minus: Math.min(60, tr('minus')), less: tr('less'), reflect: hunted(Math.min(70, tr('reflect')), T.huReflect), tree: T, double: Math.min(100, hunted((T.double ?? 0) + H.x, T.huDouble)), triple: Math.min(100, hunted(T.triple ?? 0, T.huTriple)), ignore: hunted(T.ignore ?? 0, T.huIgnore), exc: Math.min(70, hunted(T.exc ?? 0, T.huExc)), wingAbsorb: tr('wingAbsorb'), shield: group(left) === 6 ? left.block : 0, armedBlock: !!worn[0], pvp: [int(C.CalcAttackSuccessRate_PvP(c.cls, ...raw, c.cmd ?? 0, c.level, c.ml ?? 0)) + (more[3]?.[0] ?? 0) + tr('pvpRate'), int(C.CalcDefenseSuccessRate_PvP(c.cls, ...raw, c.level, c.ml ?? 0)) + (more[7]?.[0] ?? 0) + tr('pvpBlock')], spell: magic, defense: guard + tr('huDef'), rate: int(C.CalcAttackSuccessRate_PvM(c.cls, ...raw, c.cmd, c.level, c.ml ?? 0)) + (more[2]?.[0] ?? 0) + tr('rate'), block, speed, wing: worn[7], luck: Math.min(80, hunted(5 * worn.slice(0, 8).filter(v => v?.luck).length + (T.crit ?? 0), T.huCrit)),
      cls: c.cls, held: hold(c.cls, ...[0, 1].map(p => items.defs.get(c.items?.[p]?.id))), magic: magical, topSpeed: cap[c.cls], reach: [0, 1].some(p => [BOW, CROSSBOW, GUN].includes(items.defs.get(c.items?.[p]?.id)?.kb)) ? 6 : 1 };
  }
  // MissCheck: devolve null se erra; true se acerta apesar de a defesa ser maior, e aí o dano cai para 30%.
  const hits = (attack, block) => attack < block ? (roll(100) >= 5 ? null : true) : roll(Math.max(1, attack)) < block ? null : false;
  const between = (a, b) => a + (b > a ? roll(b - a + 1) : 0);
  const floor = (dmg, level) => Math.max(1, int(level / 10), dmg);

  // Golpe do jogador. m: atributos do monstro. cost: vida gasta pela asa. spell: { range, scale } troca o dano das mãos pelo da magia.
  // MUUN: soma ao ataque (65 % em cada mão, com duas armas), ao poder das magias e ao crítico e ao excelente.
  const beside = (range, u, magic) => { const k = range.length > 1 ? .65 : 1, plus = u.atk + (magic ? u.skill : 0); return range.map(([a, b]) => [a + int(plus * k), b + int((plus + u.max) * k)]); };
  function strike(c, s, m, spell) {
    const u = s.tree.muun?.[m.person ? 'pvp' : 'pve'];
    const weak = hits(s.rate, m.block), cost = s.wing ? int(W.Wings_DecreaseHP(s.wing.id, s.wing.dur, c.cls, 0)) : 0; if (weak === null) return { kind: MISS, dmg: 0, cost: 0 };
    const no = m.resist ?? {}, may = (v, k) => (v = (v ?? 0) - (no[k] ?? 0)) > 0 && roll(100) < v, kind = may(s.exc, 'exc') ? EXCELLENT : may(s.luck, 'crit') ? CRITICAL : NORMAL, armor = may(s.ignore, 'perfect') ? 0 : Math.max(0, m.defense - (s.pierce ?? 0)); let dmg = Math.max(0, (u ? beside(spell?.range ?? s.hands, u, !!spell) : spell?.range ?? s.hands).reduce((t, [a, b]) => t + (kind === EXCELLENT ? b + int(b * 20 / 100) : kind === CRITICAL ? b : between(a, b)), 0) + (kind === EXCELLENT ? (s.tree.excDmg ?? 0) + (u?.exc ?? 0) : kind === CRITICAL ? (s.tree.critDmg ?? 0) + (u?.crit ?? 0) : 0) - armor + (spell?.magic ? 0 : s.bonus) + (m.person ? s.versus : 0) + (s.gap <= 2 ? s.tree.close ?? 0 : s.gap >= 4 ? s.tree.far ?? 0 : 0)); if (s.grip) dmg += int(dmg * s.grip / 100); if (s.tree.fury) dmg += int(dmg * s.tree.fury / 100);
    if (weak) dmg = int(dmg * 30 / 100); dmg = floor(dmg, total(c)); let toll = 0; if (s.tree.satan) { toll = Math.min(mounts.toll(c.cls, spell?.id), s.life ?? Infinity); if (toll === mounts.toll(c.cls, spell?.id)) dmg += int(dmg * s.tree.satan / 100); } if (s.wing) dmg = int(dmg * (100 + W.Wings_CalcIncAttack(s.wing.id, s.wing.lv, s.wing.kb)) / 100);
    if (s.tree.dinoUp) { dmg = int(dmg * (100 + s.tree.dinoUp) / 100); toll++; } dmg = int(dmg * (100 - m.absorb) / 100); if (s.tree.dinoUp && !spell) dmg = int(dmg * 130 / 100); if (s.tree.fenUp) dmg += int(dmg * s.tree.fenUp / 100); if (spell) dmg = Math.max(1, spell.scale(dmg)); if (s.rise) dmg += dmg * s.rise / 100; if (may(s.double, 'double')) dmg *= 2; else if (s.triple && roll(100) < s.triple) dmg *= 3; return { kind, dmg: int(dmg + (s.tree.doubled ?? 0)), cost: cost + toll };
  }
  // Golpe de uma invocação em um monstro.
  function beast(a, m) { const weak = hits(a.rate, m.block); if (weak === null) return { kind: MISS, dmg: 0, cost: 0 }; let dmg = Math.max(0, between(a.min, a.max) - m.defense); if (weak) dmg = int(dmg * 30 / 100); return { kind: NORMAL, dmg: int(floor(dmg, a.level) * (100 - m.absorb) / 100), cost: 0 }; }
  // Golpe do monstro.
  function suffer(m, s) {
    const weak = hits(m.rate, s.block); if (weak === null) return { kind: MISS, dmg: 0 }; const u = s.tree?.muun?.pve; let dmg = Math.max(0, between(m.min, m.max) - s.defense - (u ? u.def + u.cut : 0));
    if (weak) dmg = int(dmg * 30 / 100); dmg = shelter(s, floor(dmg, m.level)); return { kind: NORMAL, dmg: Math.max(0, dmg) };
  }
  // Experiência de um monstro para quem fez a parte `share` do dano.
  // worth é o valor antes do multiplicador do servidor: é dele que sai o zen.
  function worth(level, m, share) { const L = m.expLevel || m.level * 4; let e = int(level <= m.level ? base[0]([level, level, L, level]) : base[1]([L, level, L, level])); if (e <= 0) e = int(base[2]([level, L])); return int(e * share); }
  const reward = (level, m, share) => int(worth(level, m, share) * rate());
  // Nível mestre (MasterSkillSystem.cpp): só com a 3ª classe e o nível comum no máximo. A experiência é de cada nível e volta a zero.
  // Até o mestre 400 o ponto vai para a árvore da 3ª classe; da 4ª classe em diante, para a da 4ª, até o mestre 1200.
  const common = k => +new RegExp('^\\s*' + k + '\\s*=\\s*(\\d+)', 'm').exec(read('Common.ini'))[1], MASTER = { third: common('MaxMasterLevelFor3rdClass'), top: common('MaxMasterLevel'), points: common('MaxMasterLevelFor4thClassPoint'), low: common('MonsterMinLevelFor3rdClassMLExp'), high: common('MonsterMinLevelFor4thClassMLExp') }, masterNext = masterTable(dataDir);
  const isMaster = c => evoOf(c) >= 3 && c.level >= maxLevel, isGrand = c => evoOf(c) >= 4 && c.level >= maxLevel && (c.ml ?? 0) >= MASTER.third;
  const worthy = (c, level) => isMaster(c) ? level >= (isGrand(c) ? MASTER.high : MASTER.low) : c.level < maxLevel; // CheckMLGetExp
  // Soma a experiência e devolve quantos níveis subiu. next(L): total que o nível L pede.
  // NOSSO, escolhido pelo dono em 28/12/2026: o que sobra conta para os próximos níveis. No original (gObjLevelUp) sobe um por vez e o excesso se perde.
  function gain(c, exp, next) {
    let up = 0; const grow = () => { c.life += growth[c.cls].life; c.mana += growth[c.cls].mana; up++; };
    if (isMaster(c)) {
      c.mexp = (c.mexp ?? 0) + exp; for (;;) {
        const top = isGrand(c) ? MASTER.top : MASTER.third, ml = c.ml ?? 0; if (ml >= top) { c.mexp = 0; return up; } if (c.mexp < masterNext(ml)) return up;
        c.mexp -= masterNext(ml); c.ml = ml + 1; if (!isGrand(c)) c.tree3 = (c.tree3 ?? 0) + 1; else if (c.ml <= MASTER.points) c.tree4 = (c.tree4 ?? 0) + 1; grow();
      }
    }
    if (c.level >= maxLevel) return up; c.exp = (c.exp ?? 0) + exp;
    while (c.level < maxLevel && c.exp >= next(c.level)) { c.level++; c.points = (c.points ?? 0) + points[c.cls] + (c.plus ? 1 : 0); grow(); }
    if (c.level >= maxLevel) c.exp = next(maxLevel - 1); return up;
  }
  // Experiência estragada ou abaixo do que o próprio nível pede: volta ao começo do nível.
  function right(c, next) { const low = c.level > 1 && c.level < maxLevel ? next(c.level - 1) : 0; if (c.exp === undefined ? !low : c.exp !== null && c.exp >= low) return false; c.exp = low; return true; }
  // Morrer, a partir do nível 11: parte da experiência do nível, maior para quem é fora da lei, e do zen (só se foi um monstro que matou).
  function lose(c, next, level = 3, player = false) {
    const lost = { exp: 0, zen: 0 }, { ranges, zen } = losses[Math.max(3, Math.min(6, level)) - 3], r = ranges.find(([a, b]) => total(c) >= a && total(c) <= b), k = isMaster(c) ? 'mexp' : 'exp'; if (!r) return lost; const low = k === 'mexp' ? 0 : next(c.level - 1), high = k === 'mexp' ? masterNext(c.ml ?? 0) : next(c.level), had = c[k] ?? 0;
    c[k] = Math.max(low, had - int((high - low) * r[2] / 1000)); lost.exp = Math.max(0, had - c[k]); lost.zen = int(c.zen / 100 * zen[+player]); c.zen -= lost.zen; return lost;
  }
  // Recuperação por segundo, conforme o tempo desde o último golpe dado ou recebido, até o nível 100.
  const heal = (level, idle) => level > 100 || idle < 10000 ? 0 : idle < 15000 ? 1 : idle < 25000 ? 5 : 10;
  // Um ponto em um atributo: gObjLevelUpPointAdd, user.cpp:7497. Devolve o motivo da recusa.
  const limits = ['MaxStrength', 'MaxAgility', 'MaxVitality', 'MaxEnergy', 'MaxCommand'].map(constant);
  // Devolve pontos já gastos: fruta de reinício (CashShopExMinusStatFruit).
  function lower(c, k, v) { c[k] -= v; c.points = (c.points ?? 0) + v; if (k === 'vit') c.life -= growth[c.cls].perVit * v; if (k === 'ene') c.mana -= growth[c.cls].perEne * v; }
  function raise(c, n, many = 1) { // many: vários de uma vez, pela janela de pontos
    const k = STAT[n]; if (!k || (k === 'cmd' && c.cls !== 4)) return 'Atributo inválido.'; if (!((c.points ?? 0) >= many)) return many > 1 ? 'Você não tem tantos pontos para distribuir.' : 'Você não tem pontos para distribuir.'; if (c[k] + many > limits[n]) return many > 1 ? `O máximo deste atributo é ${limits[n].toLocaleString('pt-BR')}.` : 'Este atributo já está no máximo.';
    c[k] += many; c.points -= many; if (k === 'vit') c.life += growth[c.cls].perVit * many; if (k === 'ene') c.mana += growth[c.cls].perEne * many; return '';
  }
  // Opções que diminuem o dano (em % e fixas), o ajudante, a asa e a montaria de quem recebe o golpe.
  const shelter = (s, dmg) => { const t = s.tree ?? {}, cut = v => { if (v && dmg > 1) dmg = int(dmg * (100 - v) / 100); }; dmg = dmg - int(dmg * (s.minus ?? 0) / 100) - (s.less ?? 0); if (dmg <= 0) return 0; cut(t.petCut); if (s.wing) dmg = int(dmg * (100 - W.Wings_CalcAbsorb(s.wing.id, s.wing.lv, s.wing.kb, s.wingAbsorb ?? 0)) / 100); cut(t.dinoCut); if (!(s.life < 1)) cut(t.horseCut); cut(t.fenCut); return dmg; };
  // Escudo e arma que seguram o golpe: ObjAttack.cpp:3575. spell: o golpe foi magia que não é de mãos.
  function ward(s, dmg, spell) { const t = s.tree, lucky = v => v > 0 && v * 100 > roll(10000); if (dmg <= 0 || !t) return dmg; if (s.shield && lucky(t.protect)) { if ((dmg -= 10 * s.shield) <= 0) return 0; } if (s.armedBlock && !spell && lucky(t.stopWeapon) || s.shield && lucky(t.stopShield)) return 0; return dmg; }
  return loaded = { right, cap: maxLevel + MASTER.top, loft: s => s.wing ? W.Wings_CalcIncAttack(s.wing.id, s.wing.lv, s.wing.kb) : 0, tree, gear, mounts, muuns, ward, shelter, limits, MASTER, get rate() { return rate(); }, raise, lower, formula, stats, strike, beast, suffer, reward, worth, gain, lose, heal, maxLevel, isMaster, isGrand, worthy, masterNext, growth, perLevel: points };
}
