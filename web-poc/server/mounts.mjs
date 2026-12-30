// Montarias, Guardiões, ajudantes e espíritos do Dark Lord. Regras de protocol.cpp (CGInventoryEquipment), user.cpp (gObjUseInvenPetCheck, gObjHelperPetDamage,
// gObjInvenPetDamage e a experiência dos bichos), ObjAttack.cpp, ObjCalCharacter.cpp, PathSystem.cpp e DarkSpirit.cpp; números de PetSettings.ini, GuardianItemOption.xml, FormulaData.xml e ItemCalc.lua.
// No item: on 1 = em uso; pl e px, nível e experiência do bicho; din, opções do Dinorant (1 absorve mais, 2 AG, 4 velocidade); fen, cor do Fenrir (0 vermelho, 1 preto, 2 azul, 4 dourado); gua { o: opções, e: conjunto elite }.
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, fitsClass, isBag, lacks, total } from '../web/rules.js';
import { lua } from './lua.mjs';
const id = (g, i) => g * 512 + i, int = Math.trunc;
export const UNIRIA = id(13, 2), DINORANT = id(13, 3), HORSE = id(13, 4), RAVEN = id(13, 5), FENRIR = id(13, 37), DIVINE = id(20, 247), SPIRITS = [id(20, 248), id(20, 249), id(20, 250), id(20, 256)];
export const GUARDIAN = 79, HELPER = 8, MAX_PET = 70, CASTLES = new Set([18, 19, 20, 21, 22, 23, 53, 97]); // MAX_PET_LEVEL; mapas do Chaos Castle
const ANGEL = id(13, 0), SATAN = id(13, 1), DEMON = id(13, 64), SOUL = id(13, 65), RUDOLPH = id(13, 67), PANDA = id(13, 80), UNICORN = id(13, 106), SKELETON = id(13, 123);
const WEAR = { [ANGEL]: [3, true], [SATAN]: [2, true], [RUDOLPH]: [3, true], [DEMON]: [3], [UNICORN]: [3], [SKELETON]: [3], [SOUL]: [2], [PANDA]: [2] }; // centésimos do dano que gastam o ajudante; true: a passiva 312/590 divide
const TOLL = { 263: 4, 269: 4, 262: 4, 265: 100, 260: 2, 261: 2, 264: 2, 270: 2 };                  // vida que o Satan cobra do Rage Fighter por magia; as outras, 3
export const NUMBER = [[471], [483, 484], [75, 76], [83, 84], [93, 94], [51, 52], [53, 54], [55, 56]];      // itens do grupo 12 de cada Guardião
const SPEED = 5, NEAR = 7;                                                                           // o corvo procura a menos de 5 casas e ajuda o dono a menos de 7
export const MODES = ['Parado', 'Ataque livre', 'Ataque com o dono', 'Ataque ao alvo'];

export function loadMounts(dataDir, { items, formula, tree, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), ini = read('PetSettings.ini'), S = k => { const m = new RegExp(`^\\s*${k}\\s*=\\s*([\\d.]+)`, 'm').exec(ini); if (!m) throw new Error('PetSettings.ini: falta ' + k); return +m[1]; };
  const C = lua(read('Scripts/Misc/ItemCalc.lua'), ['DarkSpirit_CalcValues', 'DivineSpirit_CalcValues', 'DarkHorse_CalcAbsorb']), pet = (n, ...v) => formula('PetItem', n, ...v), xml = read('Items/GuardianItemOption.xml'), rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag} ([^>]*)/>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], a[1] === 'Name' ? a[2] : +a[2]])));
  const part = tag => new RegExp(`<${tag}[ >][\\s\\S]*?</${tag}>`).exec(xml)[0], plain = new Map(rows(part('OptionSettings'), 'Guardian').map(o => [o.Number + ':' + o.OptionNumber, o])), elite = new Map(rows(part('EliteOptionSettings'), 'Guardian').map(o => [o.Number + ':' + o.OptionSet, o]));
  const HEAL = +/HPRecoveryOptRate="(\d+)"/.exec(xml)[1], many = Object.fromEntries([.../<OptionRate ([^>]*)\/>/.exec(xml)[1].matchAll(/(\w+)="(\d+)"/g)].map(m => [m[1], +m[2]]));
  if (plain.size !== 40 || elite.size !== 40) throw new Error('GuardianItemOption.xml fora do esperado');
  const def = i => items.defs.get(i), guardOf = i => def(i)?.kb === GUARDIAN ? NUMBER.findIndex(l => l.includes(i - id(12, 0))) + 1 : 0;
  // Espaço que o item ocupa: uma montaria comum, um Guardião e um espírito ao mesmo tempo.
  const slot = i => [UNIRIA, DINORANT, HORSE, FENRIR, DIVINE].includes(i) ? 'ride' : guardOf(i) ? 'guard' : i === RAVEN || SPIRITS.includes(i) ? 'soul' : '';
  const isHorse = i => i === HORSE || i === DIVINE, isPet = i => isHorse(i) || i === RAVEN || SPIRITS.includes(i), divine = i => i === DIVINE || SPIRITS.includes(i), lvl = it => it.pl ?? 1;
  // O que está em uso, com a casa. alive: só o que ainda tem durabilidade.
  function used(c, alive) { const out = {}; for (const k in c.items) { const it = c.items[k]; if (it.on && (!alive || it.dur > 0)) { const s = slot(it.id); if (s) { out[s] = it; out[s + 'At'] = +k; } } } return out; }

  // ---- nível dos bichos. Cavalo e corvo: CPetItemExp; divinos: fórmulas 1 e 8, porque a tabela do servidor sai de código que não dá para ler.
  const topOf = i => divine(i) ? pet(i === DIVINE ? 0 : 7) : MAX_PET, need = (i, L) => L < 2 ? 0 : divine(i) ? int(pet(i === DIVINE ? 1 : 8, L, L, L, L, L)) : 100 * (L + 10) * L ** 3;
  const fits = (it, c) => { const v = items.base(it), g = tree.grown(c), r = v.req; return fitsClass(def(it.id), c) && total(c) >= r.level && (g.str ?? 0) >= r.str && (g.agi ?? 0) >= r.agi && (g.cmd ?? 0) >= r.cmd; };
  // Dá experiência ao bicho. Se o nível novo pede mais do que a pessoa tem, ele volta: user.cpp:27592.
  function grow(it, exp, c) {
    if (!(it.dur > 0) || exp <= 0 || lvl(it) >= topOf(it.id)) return 0; it.px = Math.max(it.px ?? 0, need(it.id, lvl(it))) + int(exp); const was = lvl(it); while (lvl(it) < topOf(it.id) && it.px >= need(it.id, lvl(it) + 1)) it.pl = lvl(it) + 1; if (lvl(it) === was) return 0;
    if (!fits(it, c)) { it.pl = was; it.px = need(it.id, was + 1) - 1; return -1; } return lvl(it) - was;
  }
  // Perde parte da experiência ao ficar sem durabilidade: CItem::DecPetItemExp.
  function shrink(it, pct) { const L = lvl(it), a = need(it.id, L); it.px = Math.max(it.px ?? 0, a) - int((need(it.id, L + 1) - a) * pct / 100); if (L === 1) it.px = Math.max(0, it.px); else if (it.px < a) it.pl = L - 1; }
  // Só o Dark Lord. Devolve os bichos que mudaram de nível: [item, quanto].
  function feed(c, exp) {
    if (c.cls !== 4) return []; const u = used(c, true), h = isHorse(u.ride?.id) ? u.ride : null, r = u.soul, k = S('PetsExpMultiplier') / 100, dh = h && divine(h.id), dr = r && divine(r.id); if (!h && !r) return [];
    const both = S('DarkHorseAndDarkRavenExpPercent'), holy = S('DivineHorseAndDivineSpiritExpPercent'), ph = !h ? 0 : r ? dh ? holy : both : S(dh ? 'DivineHorseExpPercent' : 'DarkHorseExpPercent'), pr = !r ? 0 : h ? dr ? holy : both : S(dr ? 'DivineSpiritExpPercent' : 'DarkRavenExpPercent');
    return [[h, ph], [r, pr]].filter(([it]) => it).map(([it, p]) => [it, grow(it, exp * p * k, c)]).filter(([, n]) => n);
  }

  // ---- opções do Guardião: GetGuardianOptionValue. As 2 e 3 crescem a cada 20 níveis da pessoa.
  function worth(o, form, lv, level) { const v = formula('GuardianItem', form, lv); if (o.n !== 2 && o.n !== 3) return int(v); if (!(o.low > 0) && !(o.high > 0)) return int(v); const n = Math.min(level, o.high > 0 ? o.high : Infinity) - Math.max(0, o.low); return n > 0 ? int(n * v / 20) : 0; }
  function gifts(it, c) {
    const n = guardOf(it.id), out = [], level = c ? total(c) : 0; if (!n) return out; for (const k of it.gua?.o ?? []) { const o = plain.get(n + ':' + k); if (o) out.push({ n: k, v: worth({ n: k, low: o.LowerBound, high: o.UpperBound }, o.FormulaID, it.lv, level), top: o.UpperBound, each: formula('GuardianItem', o.FormulaID, it.lv) }); }
    const e = elite.get(n + ':' + it.gua?.e); if (e) for (const i of [1, 2]) out.push({ n: e['OptionNumber' + i], v: int(formula('GuardianItem', e['FormulaID' + i], it.lv)), elite: true }); return out;
  }
  // Sorteia as opções: MakeGuardianOption. min: quantidade mínima, das misturas; set: também sorteia o conjunto elite.
  function endow(it, { min = 0, set = true } = {}) {
    let r = roll(10000), n = 1; for (const [k, v] of [['One', 1], ['Two', 2], ['Three', 3], ['Four', 4]]) { if (r < many[k]) { n = v; break; } r -= many[k]; } n = Math.max(n, min); const l = [0, 1, 2, 3, 4].filter(k => plain.has(guardOf(it.id) + ':' + k)), o = []; while (o.length < n && l.length) o.push(...l.splice(roll(l.length), 1));
    it.gua = { o: o.sort(), ...(set && { e: roll(5) }) }; return it;
  }

  // ---- o que tudo isso soma aos números da pessoa, com as chaves da árvore de habilidades
  const kept = new WeakMap(), helper = c => { const it = c.items?.[HELPER]; return it && it.dur > 0 && fitsClass(def(it.id), c) && total(c) >= items.base(it).req.level ? it : null; };
  function sum(c) {
    if (!c.items) return null; const u = used(c, true), p = helper(c); if (!u.ride && !u.guard && !u.soul && !p) return null; const g = c.items[1], key = [p?.id, total(c), c.agi, u.ride && [u.ride.id, lvl(u.ride), u.ride.din, u.ride.fen], u.guard && [u.guard.id, u.guard.lv, u.guard.gua?.o, u.guard.gua?.e], g && [g.id, g.lv]].join('|'), old = kept.get(c); if (old?.key === key) return old.t;
    const t = {}, add = (k, v) => { if (v) t[k] = (t[k] ?? 0) + v; }, boost = v => (t.boosts ??= []).push(['phys', { pct: v }], ['mag', { pct: v }], ['hex', { pct: v }]);
    if (p) switch (p.id) {
      case ANGEL: add('life', S('GuardianAngelAddLifeValue')); add('petCut', S('GuardianAngelDamageAbsorbPercent')); break; case SOUL: add('life', S('GuardianSpiritAddLifeValue')); add('petCut', S('GuardianSpiritDamageAbsorbPercent')); break;
      case SATAN: add('satan', S('SatanAddDamagePercent')); break; case DEMON: boost(S('DemonAddDamagePercent')); add('pace', S('DemonAddAttackSpeed')); break; case UNICORN: add('def', S('UnicornAddDefenseValue')); break;
      case SKELETON: boost(S('EliteSkeletonPetAddDamagePercent')); add('pace', S('EliteSkeletonPetAddAttackSpeed')); add('expMore', S('EliteSkeletonPetAddExpPercent')); break; case PANDA: add('def', S('PandaPetAddDefenseValue')); add('expMore', S('PandaPetAddExpPercent')); break;
    }
    const r = u.ride, level = total(c); if (r?.id === DINORANT) { add('dinoUp', S('DinorantDamageIncreasePercent')); add('dinoCut', S('DinorantDamageAbsorbPercent') + (r.din & 1 ? S('DinorantAdditionalDamageAbsorbPercent') : 0)); if (r.din & 2) add('ag', S('DinorantMaxAGIncreaseValue')); if (r.din & 4) add('paceMagic', S('DinorantAttackSpeedIncreaseValue')); /* só a mágica: ObjCalCharacter.cpp:2039 */ }
    if (r?.id === FENRIR) { if (r.fen === 1) add('fenUp', S('BlackFenrirIncDmg')); if (r.fen === 2) add('fenCut', S('BlueFenrirDecDmg')); if (r.fen === 4) { add('fenUp', S('GoldFenrirAttackRise')); add('fenCut', S('GoldFenrirDefRise')); add('life', int(level / 2)); add('mana', int(level / 2)); add('min', int(level / 12)); add('max', int(level / 12)); add('mag', int(level / 25)); } }
    if (r?.id === HORSE) { add('def', int(c.agi / 20 + 5 + lvl(r) * 2) + int(tree.val(c, 510))); add('horseCut', int(C.DarkHorse_CalcAbsorb(lvl(r)))); } // CalcDarkHorseDefenseBonus
    if (r?.id === DIVINE) { const d = g && def(g.id), wall = d?.kb === 15 && [18, 47].includes(d.ka), more = n => wall ? formula('Character', n, g.lv, g.lv, d.drop) : 0; t.steed = [int(more(52) + int(pet(5, lvl(r), lvl(r)))), pet(24)]; t.steedSoul = [int(more(53) + int(pet(6, lvl(r), lvl(r)))), pet(25)]; }
    if (u.guard) { add('def', items.base(u.guard).def); for (const o of gifts(u.guard, c)) if (o.n === 0) add('elementHit', o.v); else if (o.n === 1) add('elementGuard', o.v); else if (o.n === 2) add('def', o.v); else if (o.n === 3) { add('min', o.v); add('max', o.v); add('mag', o.v); add('curse', o.v); } else add('rideHeal', o.v); add('pace', 7); } // os Guardiões dão 7 de velocidade: ObjCalCharacter.cpp
    kept.set(c, { key, t }); return t;
  }

  // ---- montar e descer
  // Motivo para não montar, ou ''. map: número do mapa.
  function refuse(c, it, map) {
    const i = it.id, s = slot(i); if (!(it.dur > 0)) return `${def(i).name} está sem durabilidade.`; const u = used(c); if (u[s]) return 'Desça da montaria que está usando primeiro.'; if (s === 'guard' && u.ride && !isHorse(u.ride.id) || s === 'ride' && u.guard && !isHorse(i)) return 'Não se usa esta montaria junto com um Guardião.';
    if (CASTLES.has(map)) return 'Não se usam montarias no Chaos Castle.'; if (!fitsClass(def(i), c)) return 'Sua classe não usa este item.'; if (!fits(it, c)) return 'Você ainda não cumpre os requisitos deste item.'; return i === UNIRIA && (map === 10 || map === 7) || i === DINORANT && map === 10 ? 'Não é possível montar aqui.' : '';
  }
  // Nos céus de Icarus, quem está sem asa não pode descer do bicho que o sustenta.
  const stay = (c, it, map) => map === 10 && !c.items[7] && [DINORANT, FENRIR, HORSE].includes(it.id) && !(it.dur <= 0 && it.id !== HORSE) ? 'Não é possível descer aqui sem asas.' : '';
  const flies = c => { const u = used(c, true); return [DINORANT, FENRIR, HORSE].includes(u.ride?.id); };

  // ---- desgaste
  const small = new WeakMap(), count = (it, n, top) => { const v = (small.get(it) ?? 0) + n; if (v <= top) { small.set(it, v); return false; } small.set(it, 0); it.dur = Math.max(0, it.dur - 1); return true; }, less = (it, n) => { const a = int(it.dur); it.dur = Math.max(0, +(it.dur - n).toFixed(3)); return int(it.dur) !== a; };
  // Quem apanhou. Devolve null, ou { gone: [itens que sumiram], off: [montarias que pararam], twin: vestiu outro }.
  function hurt(c, dmg, castle = false) {
    if (dmg <= 0 || !c.items) return null; let seen = false; const out = { gone: [], off: [], twin: false }, ease = tree.sum(c)?.wearWing > 0 ? tree.sum(c).wearWing : 1, p = c.items[HELPER], w = p && p.dur > 0 && !p.until && WEAR[p.id]; // ajudante com prazo não perde vida: user.cpp:9702
    if (w) { seen = less(p, dmg / (w[1] ? ease : 1) * w[0] / 100); if (p.dur < 1) { delete c.items[HELPER]; const k = castle && (p.id === ANGEL || p.id === SATAN) && Object.keys(c.items).find(k => isBag(+k) && c.items[k].id === p.id); if (k) { c.items[HELPER] = c.items[k]; delete c.items[k]; out.twin = true; } else out.gone.push(p); seen = true; } }
    const u = used(c, true), r = u.ride, g = u.guard; if (r && (r.id === UNIRIA || r.id === DINORANT)) { seen = less(r, dmg / ease / 100) || seen; if (r.dur < 1) { delete c.items[u.rideAt]; out.gone.push(r); seen = true; } }
    if (r?.id === HORSE && count(r, int(dmg * 2 / 100 + 1), 1500 + int(tree.val(c, 535)))) { seen = true; if (r.dur < 1) { r.dur = 0; shrink(r, 10); out.off.push(r); } }
    if (r?.id === FENRIR && count(r, int(dmg / ease * 2 / 100 + 1), S(({ 1: 'Black', 2: 'Blue', 4: 'Gold' }[r.fen] ?? 'Red') + 'FenrirDurabilityRate'))) { seen = true; if (r.dur < 1) out.off.push(r); }
    if (g && count(g, int(dmg / ease * 2 / 100 + 1), S('GuardianDurabilityRate'))) { seen = true; if (g.dur < 1) out.off.push(g); }
    for (const it of out.off) delete it.on; return seen ? out : null;
  }

  // ---- velocidade de andar: gObjPathPlayerSpeed
  const RUNNERS = new Set([3, 4, 6, 7]), GLOVES = n => n === 7 || n >= 24 && n <= 29 || n === 36 || n >= 128 && n <= 130, RUSH = [208, 307, 322, 323, 374, 375, 403, 404, 418, 419, 434, 435, 444, 445, 459, 460], HEAVY = [56, 184, 186, 209, 210, 240];
  const runs = (c, map, safe, buffs = {}) => RUSH.some(n => buffs[n]) || (!safe || map === 132) && (RUNNERS.has(c.cls) || (c.items?.[GLOVES(map) && !safe ? 5 : 6]?.lv ?? -1) >= 5);
  // ticks: há quantos passos de 40 ms a pessoa corre; ela só embala depois de 40 (0x1406C2550).
  function pace(c, map, safe, buffs = {}, slow = false, ticks = 40) {
    const u = used(c), on = u.ride?.id, wing = c.items?.[7], run = runs(c, map, safe, buffs), fast = top => !run || ticks < 10 ? 15 : ticks < 20 ? 16 : top; let v;
    if (CASTLES.has(map)) v = 15; else if (u.guard) v = fast(17); else if (on === FENRIR) v = fast(u.ride.fen ? 19 : 17); else if (isHorse(on)) v = safe ? fast(17) : 17; else if (on === UNIRIA || on === DINORANT) v = 15; else if (wing && !safe) v = [5, 36, 423, 431].some(i => wing.id === id(12, i)) ? 16 : 15; else v = run && ticks >= 40 ? 15 : 12;
    if (buffs[395]) v += formula('Character', 39, 0); return v * (HEAVY.some(n => buffs[n]) ? .5 : buffs[86] ? .33 : slow ? .5 : 1);
  }
  // Magias que o bicho em uso empresta: gObjInventoryEquipment.
  const lent = c => { const u = used(c, true), l = []; if (u.ride) l.push(...{ [DINORANT]: [49], [HORSE]: [62], [DIVINE]: [62, 2099], [FENRIR]: [76] }[u.ride.id] ?? []); if (SPIRITS.includes(u.soul?.id)) l.push(2098); return l; };
  // O que a Earth-Shake ganha com o cavalo escuro: ObjAttack.cpp:4465.
  const quake = c => { const h = used(c, true).ride; return h?.id === HORSE ? int((c.str ?? 0) / 10) + int((c.cmd ?? 0) / 5) + lvl(h) * 10 : 0; };
  const toll = (cls, skill) => cls === 6 ? TOLL[skill] ?? 3 : 3;

  // ---- corvo: CDarkSpirit::Set
  function spirit(c, it) {
    const L = lvl(it), g = tree.grown(c), cmd = g.cmd ?? 0, lv = total(c), V = n => tree.val(c, n), top = pet(22); let min, max, exc, twice, ignore, speed, rate, crit;
    if (it.id === RAVEN) [min, max, crit, exc, twice, ignore, speed, rate] = C.DarkSpirit_CalcValues(cmd, L); else { [min, max, crit, exc, twice, ignore] = C.DivineSpirit_CalcValues(cmd, g.ene, L, lv, Math.min(top, int(pet(26, L, lv, g.ene, cmd))), Math.min(top, int(pet(27, L, lv, g.ene, cmd)))); speed = Math.min(pet(23), int(pet(20, L, cmd))); rate = pet(21, lv, L); }
    const s = c.items[0], rod = s && s.dur > 0 && def(s.id).kb === 6; let half = 0; if (rod) { half = int(items.power(s) / 2); half -= int(half * items.fade(s.dur, items.durability(def(s.id), s.lv, s))); }
    return { min: int(min), max: int(max), crit: crit + V(530), exc: exc + V(534), double: twice + V(538), ignore: ignore + V(539), speed: int(speed + V(536)), rate: int(rate), half, more: int(V(526)) + (rod ? int(V(529)) : 0) };
  }
  // Um golpe do corvo. kind: 0 comum, 1 crítico, 2 excelente, 3 dobrado; area: golpe que se espalha. O 1 e o 3 não aumentam o dano, só vão direto ao alvo, como no original.
  function peck(c, v, m, kind, area) {
    if (v.rate < m.block ? roll(100) >= 5 : roll(Math.max(1, v.rate)) < m.block) return 0; const armor = roll(100) < v.ignore ? 0 : m.defense; let d = kind === 2 ? v.max + int(v.max * 20 / 100) : v.min + roll(Math.max(0, v.max - v.min) + 1); d += int(d * v.half / 100); d += v.more - armor;
    if (!kind && area) d = int(d / 1.5); if (kind === 2) d = int(d + d * 20 / 100); if (v.rate < m.block) d = int(d * 30 / 100); return Math.max(1, int(c.level / 10), d);
  }
  const tire = (c, it, dmg) => { const n = int(dmg * 2 / 100); if (!count(it, n - int(n * tree.val(c, 535) / 100), 64999)) return false; if (it.dur < 1) { it.dur = 0; shrink(it, 10); } return true; };

  // ---- textos da dica
  const say = { 0: v => `Dano elemental +${v}`, 1: v => `Defesa elemental +${v}`, 2: v => `Defesa +${v}`, 3: v => `Ataque, magia e maldição +${v}`, 4: v => `${HEAL}% de chance de recuperar ${v} de vida` }, ELITE = ['resistência a sangramento', 'resistência a veneno', 'resistência à redução de ataque', 'resistência à redução de velocidade', 'resistência à redução de defesa'];
  function tips(it, c) {
    const s = slot(it.id), l = []; if (!s && !WEAR[it.id]) return l; if (it.on) l.push(['s', 'Em uso']);
    if (isPet(it.id)) { const L = lvl(it); l.push(['a', `Nível ${L} de ${topOf(it.id)}`]); if (L < topOf(it.id)) l.push(['a', `Experiência ${Math.max(0, (it.px ?? 0) - need(it.id, L)).toLocaleString('pt-BR')} / ${(need(it.id, L + 1) - need(it.id, L)).toLocaleString('pt-BR')}`]); }
    if (c && s === 'soul') { const v = spirit(c, it); l.push(['a', `Ataque ${v.min} ~ ${v.max}`], ['a', `Velocidade de ataque ${v.speed}`], ['a', `Taxa de acerto ${v.rate}`]); }
    if (it.id === HORSE) l.push(['a', `Absorve ${int(C.DarkHorse_CalcAbsorb(lvl(it)))}% do dano`], ...(c ? [['a', `Defesa +${int(c.agi / 20 + 5 + lvl(it) * 2)}`]] : [])); if (it.id === DIVINE) l.push(['a', `Defesa +${int(pet(5, lvl(it), lvl(it)))}%`], ['a', `Defesa elemental +${int(pet(6, lvl(it), lvl(it)))}% da defesa`]);
    if (it.id === DINORANT) l.push(['a', `Dano +${S('DinorantDamageIncreasePercent')}%`], ['a', `Absorve ${S('DinorantDamageAbsorbPercent') + (it.din & 1 ? S('DinorantAdditionalDamageAbsorbPercent') : 0)}% do dano`], ...(it.din & 2 ? [['a', `AG máximo +${S('DinorantMaxAGIncreaseValue')}`]] : []), ...(it.din & 4 ? [['a', `Velocidade de ataque +${S('DinorantAttackSpeedIncreaseValue')}`]] : []));
    if (it.id === FENRIR) { if (it.fen === 1 || it.fen === 4) l.push(['a', `Dano +${S(it.fen === 1 ? 'BlackFenrirIncDmg' : 'GoldFenrirAttackRise')}%`]); if (it.fen === 2 || it.fen === 4) l.push(['a', `Absorve ${S(it.fen === 2 ? 'BlueFenrirDecDmg' : 'GoldFenrirDefRise')}% do dano`]); }
    if (s === 'guard') { const g = gifts(it, c); for (const o of g.filter(o => !o.elite)) l.push(['a', (o.n === 2 || o.n === 3) && !c ? `${o.n === 2 ? 'Defesa' : 'Ataque, magia e maldição'} +${o.each.toFixed(1)} a cada 20 níveis` : say[o.n](o.v)]); if (it.gua?.e !== undefined) { l.push(['s', 'Conjunto elite: ' + ELITE[it.gua.e]]); for (const o of g.filter(o => o.elite)) l.push(['a', say[o.n](o.v)]); } }
    const w = { [ANGEL]: [`Vida +${S('GuardianAngelAddLifeValue')}`, `Absorve ${S('GuardianAngelDamageAbsorbPercent')}% do dano`], [SOUL]: [`Vida +${S('GuardianSpiritAddLifeValue')}`, `Absorve ${S('GuardianSpiritDamageAbsorbPercent')}% do dano`], [SATAN]: [`Dano +${S('SatanAddDamagePercent')}%`, 'Cada golpe custa vida'], [DEMON]: [`Dano +${S('DemonAddDamagePercent')}%`, `Velocidade de ataque +${S('DemonAddAttackSpeed')}`], [UNICORN]: [`Defesa +${S('UnicornAddDefenseValue')}`], [SKELETON]: [`Dano +${S('EliteSkeletonPetAddDamagePercent')}%`, `Velocidade de ataque +${S('EliteSkeletonPetAddAttackSpeed')}`, `Experiência +${S('EliteSkeletonPetAddExpPercent')}%`], [PANDA]: [`Defesa +${S('PandaPetAddDefenseValue')}`, `Experiência +${S('PandaPetAddExpPercent')}%`] }[it.id]; if (w) l.push(...w.map(t => ['a', t]));
    return l;
  }
  // Preço: CItem::PetValue e as fórmulas 4 e 11.
  const value = it => !isPet(it.id) ? null : divine(it.id) ? int(pet(it.id === DIVINE ? 4 : 11, lvl(it), lvl(it), lvl(it))) * 255 : lvl(it) * (it.id === HORSE ? 2000000 : 1000000);
  // Requisitos que mudam com o nível do bicho.
  const demand = (it, req) => it.id === HORSE ? { ...req, level: (lvl(it) + 109) * 2 } : it.id === RAVEN ? { ...req, cmd: lvl(it) * 10 + 185 } : req;
  { const old = items.tips; items.tips = (it, c) => { const l = tips(it, c); return l.length ? [...old(it, c), ...l] : old(it, c); }; items.demand = demand; items.petPrice = value; }
  // O que os outros veem: montaria (o Guardião na frente do cavalo), ajudante e espírito; e a cor do Fenrir.
  const look = c => { const u = used(c), m = u.guard ?? u.ride; return [m?.id ?? 0xFFFF, c.items?.[HELPER]?.id ?? 0xFFFF, u.soul?.id ?? 0xFFFF, m?.fen ?? 0]; };
  return { slot, used, sum, refuse, stay, flies, hurt, pace, runs, lent, quake, toll, spirit, peck, tire, feed, grow, shrink, need, topOf, lvl, gifts, endow, guardOf, tips, value, look, isPet, isHorse, divine, HEAL, SPEED, NEAR, NUMBER, plain, elite, setting: S };
}

// As quatro ordens do corvo ficam na lista de habilidades de quem está com o espírito em uso: números 150 a 153 do main.exe (0x00A00A70), textos 1219 a 1226 e desenhos 120 a 123 da folha.
const ORDER = 150, ORDERS = [['Ação básica', 'Acompanha o personagem.'], ['Ataque automático ao acaso', 'Ataca qualquer monstro em volta do personagem.'], ['Atacar com o dono', 'Ataca o monstro junto com o personagem.'], ['Atacar o alvo', 'Ataca o monstro que o personagem escolher.']];
export const isOrder = n => n >= ORDER && n < ORDER + ORDERS.length, orderOf = n => n - ORDER;
export const orders = ORDERS.map(([name, about], i) => ({ id: ORDER + i, name, about, icon: 120 + i, type: 0, use: 0, mana: 0, ag: 0, range: 0, delay: 0, damage: 0, kind: 'order', ok: true }));
// O corvo em ação. h: { players, buffs, foes(p), rival(p, t), stats(t), hit(p, t, dano, tipo), show(p, t, tipo), frayed }.
export function loadRavens(mounts, h) {
  const roll = n => Math.floor(Math.random() * n), far = (a, b) => Math.hypot(a.x - b.x, a.y - b.y), later = [];
  const strike = (p, it, m, kind, area) => later.push({ at: Date.now() + (area ? 300 : 600), p, it, m, kind, area });
  // Espalha: acerta o alvo e quem está a menos de quatro casas dele, o primeiro sempre e os outros uma vez em três.
  function spread(p, it, m) { h.show(p, m, 1); strike(p, it, m, 0, true); let n = 0; for (const o of h.foes(p)) if (o !== m && far(o, m) < 4 && (n++ === 0 || roll(3) === 0)) strike(p, it, o, 0, true); }
  const direct = (p, it, m, kind) => { h.show(p, m, 0); strike(p, it, m, kind, false); };
  function act(p, it, now) {
    const v = mounts.spirit(p.char, it), mode = p.raven?.mode ?? 1; p.raven ??= { mode, next: 0, prey: null }; if (now < p.raven.next) return; p.raven.next = now + Math.max(200, 1500 - v.speed * 10); if (!mode) return;
    const ok = (t, r) => t && !t.dead && !t.gone && !t.shut && t.zone === p.zone && (!t.ws || h.rival(p, t)) && far(p, t) < r; if (mode === 1) { const l = h.foes(p).filter(m => ok(m, mounts.SPEED)); if (!l.length) return; const m = l[roll(l.length)]; let kind = 0; if (roll(100) < v.crit) kind = 1; if (roll(100) < v.exc) kind = 2; if (roll(100) < v.double) kind = 3; return kind ? direct(p, it, m, kind) : spread(p, it, m); }
    const m = mode === 2 ? now - p.fought < 10000 ? p.foe : null : p.raven.prey; if (!ok(m, mounts.NEAR)) { if (mode === 3 && (!m || m.dead)) { p.raven = { ...p.raven, mode: 0, prey: null }; h.tell(p); } return; }
    const r = roll(100); let kind = 0; if (r < v.crit) kind = 1; if (r < v.exc) kind = 2; if (r < v.double) kind = 3; if (mode === 3 || roll(100) < 60) direct(p, it, m, kind); else spread(p, it, m);
  }
  function tick(now) {
    for (let i = later.length - 1; i >= 0; i--) if (later[i].at <= now) { const { p, it, m, kind, area } = later.splice(i, 1)[0]; if (!h.players.has(p.id) || p.dead || m.dead || m.gone || m.zone !== p.zone || !(it.dur > 0) || !it.on) continue; const dmg = mounts.peck(p.char, mounts.spirit(p.char, it), h.stats(m), kind, area); h.hit(p, m, dmg, kind); if (dmg && mounts.tire(p.char, it, dmg)) h.frayed(p); }
    for (const p of h.players.values()) if (p.char.cls === 4 && !p.dead && !p.travel) { const it = mounts.used(p.char, true).soul; if (!it) { if (p.raven) p.raven = null; continue; } if (!(p.zone.world.attr(p.x, p.y) & 1) && !CASTLES.has(p.zone.n)) act(p, it, now); }
  }
  // Troca o modo. Devolve o motivo da recusa ou ''.
  function order(p, mode, t) { if (!mounts.used(p.char, true).soul) return 'Você não está com um espírito em uso.'; if (![0, 1, 2, 3].includes(mode)) return 'Modo inválido.'; if (mode === 3 && !t) return 'Escolha um alvo primeiro.'; p.raven = { next: 0, ...p.raven, mode, prey: mode === 3 ? t : null }; return ''; }
  return { tick, order };
}
