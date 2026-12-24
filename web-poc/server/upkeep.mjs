// Desgaste e conserto dos itens: gObjWeaponDurDown, gObjArmorRandomDurDown e gObjSecondDurDown (user.cpp), os contadores de CItem (zzzitem.cpp)
// e GetNeedMoneyItemDurRepaire (protocol.cpp:7424). Só gasta quem é jogador.
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc, BOW = 8, CROSSBOW = 9;
export const FULL = 846, FULL_BOW = 1170, FULL_STAFF = 1575, FULL_WORN = 69, FULL_IDLE = 564; // pontos até perder 1 de durabilidade
const PAIR = new Set([1, 3, 4, 9, 10]), MAGE = new Set([0, 3, 5]);  // quem pode gastar duas armas; quem gasta o cajado com magia
const GUARD = [[0, 3], [1, 3], [2, 2], [3, 7], [4, 6], [5, 3], [6, 3]]; // quanto a defesa protege a peça, pela primeira classe que a usa
export const SMITHS = new Set([243, 246, 251, 416, 578, 686, 687]);  // quem conserta: lista do cliente em 0x01497CF8
const NEVER = new Set([...[37, 38, 39, 40, 41, 42, 51, 64, 65, 66, 67, 70, 76, 77, 78, 80, 106, 123, 166].map(i => id(13, i))]);

export function loadUpkeep(dataDir, { items, wear = () => ({}), roll = n => Math.floor(Math.random() * n) }) {
  const ini = f => fs.readFileSync(path.join(dataDir, f), 'latin1'), key = (t, k) => { const m = new RegExp(`^\\s*${k}\\s*=\\s*(\\d+)`, 'mi').exec(t); if (!m) throw new Error('Falta a configuração ' + k); return +m[1]; };
  const minLevel = key(ini('Common.ini'), 'SelfItemRepairMinLevel'), divisor = key(ini('PriceSettings.ini'), '\\w*divisor\\w*');
  const small = new WeakMap(), full = it => items.durability(items.defs.get(it.id), it.lv, it), round = v => v >= 1000 ? int(v / 100) * 100 : v > 100 ? int(v / 10) * 10 : v;
  const fixable = it => { const d = items.defs.get(it.id); return !!d.fix && d.type !== 4 && !it.until && !NEVER.has(it.id) && !(it.id === id(13, 20) && it.lv <= 2) && !(it.id === id(12, 26) && it.lv >= 1 && it.lv <= 5); };
  // Preço do conserto. own: feito pela mochila, sem ferreiro, custa 2,1 vezes. null quando não se conserta; 0 quando está inteiro.
  function cost(it, own) {
    if (!it || !fixable(it) || it.id === id(13, 10)) return null; const max = full(it); if (it.dur >= max) return 0; const p = items.price(it); if (!p) return null;
    let base = Math.min(400000000, int(p.buy / divisor)); base = base >= 1000 ? int(base / 100) * 100 : base >= 100 ? int(base / 10) * 10 : base;
    const f = Math.fround, r = f(Math.sqrt(base)), lost = f(1 - f(it.dur / max)); let v = f(Math.sqrt(r) * (r * 3) * lost + 1); if (it.dur <= 0) v = f(v * f(1.4)); if (own) v = f(v * 1.1 + v); return round(int(v));
  }
  // Conserta uma casa, ou tudo que der com place 255. Devolve quantos itens ficaram inteiros, ou o motivo da recusa.
  // O MUUN que barateia o conserto.
  const less = (c, v) => v && v - int((wear(c).fixCut ?? 0) * v / 100);
  function repair(c, place, own) {
    if (own && c.level < minLevel) return `Consertar pela mochila exige nível ${minLevel}.`; const all = place === 255, list = all ? Object.keys(c.items).map(Number).sort((a, b) => a - b) : [place]; let done = 0, short = false;
    for (const p of list) { const it = c.items[p], v = it ? less(c, cost(it, own)) : null; if (!v) continue; if (c.zen - v < 1) { short = true; continue; } c.zen -= v; it.dur = full(it); done++; }
    if (done) return done; if (short) return 'Zen insuficiente.'; if (all) return 'Não há nada para consertar.'; const it = c.items[place]; return !it ? 'Não há item neste lugar.' : cost(it, own) === 0 ? 'Este item já está inteiro.' : 'Este item não pode ser consertado.';
  }
  const price = (c, own) => Object.values(c.items).reduce((t, it) => t + (less(c, cost(it, own)) || 0), 0);
  // Soma ao contador do item; devolve true quando ele perde 1 ponto.
  function rub(it, n, top) { if (it.until) return false; const v = (small.get(it) ?? 0) + Math.max(0, n); if (v <= top) { small.set(it, v); return false; } small.set(it, 0); it.dur = Math.max(0, it.dur - 1); return true; }
  const group = it => it ? it.id >> 9 : -1, plus = it => (it.opt ?? 0) * 4;
  function blade(it, def, top) { // top: quanto o contador aguenta
    const min = items.view(it).dmg[0]; return min && it.dur > 0 ? rub(it, int(def * 2 / (min + int(min / 2) + plus(it))), top) : false; }
  function staff(it, def, add) { const m = int(items.power(it) / 2) + it.lv * 2, div = m + int(m / 3) + plus(it); return div && it.dur > 0 ? rub(it, int(def / div), FULL_STAFF + add) : false; }
  // Arma que acertou o alvo. target: { defense, magic }; spell: o golpe foi magia.
  function weapon(c, target, spell) {
    const add = int(wear(c).wearGear ?? 0);
    const r = c.items[0], l = c.items[1]; if (r?.id === 41) return false; /* a picareta só gasta minerando: user.cpp:10574 */ const kb = r && items.defs.get(r.id).kb; if (spell && MAGE.has(c.cls)) return group(r) === 5 && staff(r, target.magic, add);
    if (PAIR.has(c.cls) && r && l && group(r) < 4 && group(l) < 4) return blade(roll(2) ? r : l, target.defense, FULL + add);
    if (kb === BOW || kb === CROSSBOW) return blade(r, target.defense, FULL_BOW + add); if (r && group(r) < 4) return blade(r, target.defense, FULL + add); return group(r) === 5 && staff(r, target.defense, add);
  }
  // Uma peça sorteada ao apanhar; nas mãos, só escudo.
  function armor(c, min) {
    const p = roll(7), it = c.items[p]; if (!it || items.defs.get(it.id).type === 4 || !(it.dur > 0) || p < 2 && group(it) !== 6) return false; const v = items.view(it), def = v.def; if (!def) return false;
    const k = group(it) === 6 ? 5 : GUARD.find(([cls]) => v.classes[cls])?.[1] ?? 0, div = def * k + plus(it); return div ? rub(it, int(min / div), FULL_WORN + int(wear(c).wearGear ?? 0)) : false;
  }
  // De dez em dez segundos: a asa sempre; anéis e colar só fora da área segura.
  function idle(c, safe) {
    let hit = false; const go = (p, n = 1) => { const it = c.items[p]; if (it?.dur > 0) hit = rub(it, n, FULL_IDLE + int(wear(c)[p === 7 ? 'wearWing' : 'wearRing'] ?? 0)) || hit; }; go(7); if (safe) return hit;
    for (const p of [9, 10, 11]) { const it = c.items[p]; if (!it || it.id === id(13, 10) || it.id >= id(13, 39) && it.id <= id(13, 42)) continue; go(p, p > 9 && ([20, 107].some(i => it.id === id(13, i)) && it.lv === 0 || it.id === id(13, 169) || it.id === id(13, 170)) ? 70 : p > 9 && it.id === id(13, 38) ? 63 : 1); }
    return hit;
  }
  return { less, cost, repair, price, weapon, armor, idle, minLevel, full, isBag };
}
