// Itens de maestria e lendários: MasteryItemMixInventory.xml (MasteryItemMix), alma do herói antigo (MasterySetIngredientMix) e as fases dos lendários (LegendaryItemMix), de EnchantItemMix.cpp.
// Também sorteia o bônus de maestria (more) e as opções das armas e dos escudos lendários (arms).
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
const id = (g, i) => g * 512 + i, BLESS = id(14, 13), SOUL = id(14, 14), LIFE = id(14, 16), HERO = id(13, 407), CHARM = id(14, 53), LEGEND = [45, 46, 47, 48, 49, 56];
const EXC = 1, LUCK = 2, SET = 4, FRESH = 8, SMALL = 16, BONUS = 32, COPY = 128, LEGENDARY = 256;
const GROUP = { 14: 'Weapons', 15: 'Armors', 18: 'Shields', 27: 'FairyShields', 33: 'LancerShields', 55: 'Shields', 45: 'Weapons', 46: 'Armors', 47: 'Shields', 48: 'FairyShields', 49: 'LancerShields' };
const FROM = { 45: [-1, 3, 4, 0, 1, 2, 3, 4], 47: [2, 3, 4, 0, 1, 7, 2, 3, 4, 7, -1], 48: [2, 3, 4, 0, 1, 7, 2, 3, 4, 7, 7, -1], 49: [2, 3, 7, 0, 1, 7, 2, 3, 7, 7, -1, 7, 4] }; // GetExcToWeaponOptionNumber
export function loadMastery(dataDir, { items, gear, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], +m[2]])), rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag} ([^>]*)>`, 'g'))].map(m => attrs(m[1])), block = (t, tag) => new RegExp(`<${tag}(?: [^>]*)?>([\\s\\S]*?)</${tag}>`).exec(t)?.[1] ?? '';
  const def = i => items.defs.get(i), stack = i => !!def(i)?.stack || def(i)?.ka === 29, chance = n => roll(100) < n;
  const x = read('MasteryItemMixInventory.xml'), head = attrs(/<CombinationResult ([^>]*)>/.exec(x)[1]), mats1 = new Map(rows(x, 'Material').map(a => [a.ID, { id: id(a.Cat, a.Index), min: a.MinLevel, max: a.MaxLevel, opt: a.Option, dur: a.Durability, kind: a.Type }]));
  const lots = new Map([...block(x, 'RandomCombinationResult').matchAll(/<Result ([^>]*)>([\s\S]*?)<\/Result>/g)].map(m => [attrs(m[1]).ID, rows(m[2], 'Item').map(a => ({ id: id(a.Cat, a.Index), rate: a.Rate ?? 1 }))])), by = new Map(), all = new Map();
  // Brincos: as combinações de edição ficam só na lista da caixa do Chaos (MasteryItemMix.xml).
  const x2 = read('MasteryItemMix.xml'), mats2 = new Map(rows(x2, 'Material').map(a => [a.ID, { id: id(a.Cat, a.Index), min: a.MinLevel, max: a.MaxLevel, opt: a.Option, dur: a.Durability, kind: a.Type }])), ears = gear.ears;
  for (const [a, mats] of [...rows(x, 'Mix').map(a => [a, mats1]), ...rows(x2, 'Mix').map(a => [{ ...a, ID: 1e5 + a.ID }, mats2])]) {
    const need = [1, 2, 3, 4, 5, 6].map(i => { const m = mats.get(a['MaterialID' + i]); return m && { ...m, n: stack(m.id) && m.dur > 0 ? m.dur : a['MaterialCnt' + i] }; }), pool = a.RandomID > -1 ? lots.get(a.RandomID) ?? [] : null, r = { key: a.ID, main: need[0], sub: need.slice(1).filter(m => m?.n > 0), out: pool ? pool[0]?.id : id(a.Cat, a.Index), pool, lv: a.Level ?? 0, keep: a.OptKeepType, rate: a.SuccessRate, zen: a.Money, top: a.UpgradeOptMaxCnt ?? 3 };
    if (mats === mats2 && def(r.out)?.ka !== 19) continue;
    if (!r.main || !def(r.main.id) || !def(r.out) || def(r.main.id).ka === 29 || r.sub.some(m => !def(m.id))) continue; all.set(r.key, r); if (!by.has(r.main.id)) by.set(r.main.id, []); by.get(r.main.id).push(r); // os cristais de chifre ficam para as montarias
  }
  // ---- opções próprias
  const bonusOf = f => { const t = block(read(f), 'OptionRate'); return Object.fromEntries(['Armors', 'Shields', 'FairyShields', 'LancerShields', 'Weapons'].map(k => [k, rows(block(t, k), 'Option').map(a => [a.Index, a.Rate])])); }, extra = [bonusOf('Items/Mastery/MasteryItemBonusOption.xml'), bonusOf('Items/Legendary/LegendaryItemBonusOption.xml')];
  function bonus(d) { const g = GROUP[d.ka]; if (!g) return 0; for (const [n, rate] of extra[LEGEND.includes(d.ka) ? 1 : 0][g]) if (roll(1e6) + 1 <= rate) return n; return 0; }
  const wx = read('Items/Legendary/LegendaryWeaponSetOption.xml'), tableOf = d => ({ 45: 'Weapon', 47: 'Shield', 56: 'Shield', 48: 'FairyShield', 49: 'LancerShield' })[d.ka], table = d => tableOf(d) ? rows(block(wx, tableOf(d)), 'Option').filter(a => a.Number !== 255 && a.Number >= 0 && a.Rate > 0).map(a => [a.Number, a.Rate]) : [];
  function arming(d, n = 1 + roll(2)) { const l = table(d), out = []; while (out.length < Math.min(2, n) && l.length) { const i = roll(l.length); if (roll(10000) + 1 > l[i][1]) continue; out.push(l[i][0]); l.splice(i, 1); } return out; } // MakeRandomWeaponOption
  function inherit(it, d) { const map = FROM[d.ka] ?? [], want = new Set([...Array(13).keys()].filter(n => gear.owns(it, n)).map(n => map[n] ?? 7).filter(n => n >= 0 && n !== 7)), l = [...new Set(table(d).map(o => o[0]))].filter(n => want.has(n)), out = []; for (let n = Math.min(2, want.size, l.length); n > 0; n--) out.push(...l.splice(roll(l.length), 1)); return out; } // ConvertExcToWeaponOption
  // ---- receitas
  const kindOk = (m, it) => m.kind === 1 ? !!(it.exc || it.ext) : m.kind === 2 ? !!it.set : m.kind !== 3 || def(it.id).ka === 19, fits = (m, it, main) => it.id === m.id && it.lv >= m.min && (main || it.lv <= m.max) && kindOk(m, it) && !(m.dur > 0 && !(it.dur > 0)) && (m.opt <= 0 || (it.opt ?? 0) >= m.opt);
  const list = it => (by.get(it?.id) ?? []).filter((r, i, l) => fits(r.main, it, true) && (def(it.id).ka !== 19 || it.lv <= r.main.max && !l.some(o => o.out === r.out && o.rate > r.rate && fits(o.main, it, true)))), known = it => by.has(it?.id);
  const why = it => { const r = by.get(it.id)?.[0]?.main; return !r ? 'Este item não serve para esta combinação.' : it.lv < r.min ? `O item precisa estar em +${r.min} ou mais.` : r.opt > 0 && (it.opt ?? 0) < r.opt ? `O item precisa ter a opção +${r.opt * 4}.` : r.kind === 1 ? 'O item precisa ser excelente.' : r.kind === 2 ? 'O item precisa ser de conjunto.' : 'Este item não serve para esta combinação.'; };
  const have = (p, m, at) => Object.entries(p.char.items).filter(([k, it]) => isBag(+k) && +k !== at && fits(m, it)).reduce((n, [, it]) => n + (stack(it.id) ? it.dur : 1), 0);
  function spend(p, m, at) { let n = m.n; const l = p.char.items; for (const k of Object.keys(l).map(Number)) { if (n <= 0) return; const it = l[k]; if (!isBag(k) || k === at || !fits(m, it)) continue; if (!stack(it.id)) { delete l[k]; n--; } else { const took = Math.min(n, it.dur); it.dur -= took; n -= took; if (!it.dur) delete l[k]; } } }
  const charmed = it => it.id >= id(14, 472) && it.id <= id(14, 476);
  function make(r, main) {
    let out = r.out; if (r.pool) { let n = roll(r.pool.reduce((t, o) => t + o.rate, 0)); for (const o of r.pool) { if (n < o.rate) { out = o.id; break; } n -= o.rate; } } const d = def(out), k = r.keep, hero = main.id === HERO || r.sub.some(m => m.id === HERO), it = { id: out, lv: r.lv, skill: 1, luck: 0, opt: 0 };
    if (d.ka === 19) { it.luck = k & LUCK ? main.luck ? 1 : 0 : chance(head.NoAncientHeroSoulLuckRate) ? 1 : 0; const l = ears.upgrade(out, roll, main.ear?.length ?? 0, r.top); if (l.length) it.ear = l; it.dur = items.durability(d, it.lv, it); return it; }
    if (k & COPY) { const { id: _, core, ...rest } = main; return { ...rest, id: out }; }
    if (k & EXC) for (const f of ['exc', 'ext', 'arms']) if (main[f]) it[f] = structuredClone(main[f]);
    const old = main.set || r.sub.some(m => m.kind === 2); if (old) Object.assign(it, k & SET && main.set ? { set: main.set } : gear.ancient(d, roll));
    it.luck = k & LUCK ? main.luck || hero && chance(head.AncientHeroSoulLuckRate) ? 1 : 0 : chance(head.NoAncientHeroSoulLuckRate) ? 1 : 0;
    if (k & FRESH) { delete it.set; Object.assign(it, gear.ancient(d, roll)); if (!LEGEND.includes(d.ka)) { if (k & SMALL) { const a = roll(100), b = roll(3); it.opt = a < [4, 8, 12][b] ? 3 - b : 0; } else it.opt = 4; } }
    if (k & LEGENDARY && d.ka !== 46) { delete it.exc; delete it.ext; const a = inherit(main, d); if (a.length) it.arms = a; }
    if (k & BONUS) { if (main.more) it.more = main.more; } else { const b = bonus(d); if (b) it.more = b; } it.dur = items.durability(d, it.lv, it); return it;
  }
  // ---- fases dos lendários: 12 pedras do tipo do item, quatro fases e então o nível.
  const STONES = { 11: [id(20, 277), id(20, 278)], 12: [id(20, 308), id(20, 309)] }, ini = read('ChaosBox.ini'), rate = k => +new RegExp(`^\\s*${k}\\s*=\\s*(\\d+)`, 'm').exec(ini)[1], CHANCE = [[rate('StageUpMixRate'), rate('StageUpEliteMixRate')], [rate('LevelUpMixRate'), rate('LevelUpEliteMixRate')]];
  function stage(it, elite) { const d = def(it.id), s = STONES[d.type]; if (!LEGEND.includes(d.ka) || !s) return null; const up = (it.opt ?? 0) >= 4; if (up && it.lv >= 15) return null; return { up, rate: CHANCE[+up][+elite] + (it.luck ? 10 : 0), zen: 10000000, sub: [[s[+elite], 12], ...(elite ? [] : [[BLESS, 1], [SOUL, 1], [LIFE, 2]])] }; }
  function grow(it, up, good) { const top = () => items.durability(def(it.id), it.lv, it); if (up) { if (good) { const was = top(); it.lv++; it.opt = 0; it.dur = Math.trunc(top() * it.dur / was); } else it.opt = it.lv <= 0 && it.opt > 0 ? it.opt - 1 : 0; } else it.opt = good ? (it.opt ?? 0) + 1 : Math.max(0, (it.opt ?? 0) - 1); }
  return { all, by, list, known, why, have, spend, make, charmed, bonus, arming, inherit, table, stage, grow, soul: it => def(it.id).ka === 3 && !!it.set, HERO, CHARM, CHANCE };
}
