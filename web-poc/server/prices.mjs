// Preço de compra e de venda: CItem::Value (zzzitem.cpp), com os valores de PriceSettings.ini. ItemPriceSystem.xml está desligado (Enable="0").
// As flechas (KindB 10 e 11) recebem um preço próprio no começo de Value, mas a fórmula geral o substitui em seguida: aqui vale a geral.
// Só entra aqui o que foi portado. Para o resto a função devolve null e o servidor recusa a troca, em vez de inventar um preço.
import fs from 'node:fs';
import path from 'node:path';
const id = (g, i) => g * 512 + i, run = (g, a, b) => Array.from({ length: b - a + 1 }, (_, i) => id(g, a + i));
// Itens com regra própria no trecho das linhas 2075 a 2632 que ainda não foi portada.
const PENDING = new Set([...run(12, 130, 146), id(12, 26), id(12, 30), id(12, 31), ...run(12, 150, 151), ...[3, 11, 14, 15, 18, 20, 29, 31, 32, 33, 34, 35, 36, 37, 49, 50, 51, 52, 53, 64, 65, 76, 77, 78, 80, 122, 123, 145, 146, 147, 163, 164, 165, 166, 169, 170, 210].filter(i => i !== 29).map(i => id(13, i)), ...run(13, 109, 115), ...run(13, 128, 134),
  ...[7, 19, 20, 21, 23, 24, 25, 26, 28, 29, 31, 35, 36, 37, 38, 39, 40, 45, 46, 47, 48, 49, 50, 51, 65, 66, 67, 68, 88, 89].map(i => id(14, i)), ...run(14, 100, 124)]);
const WINGS = new Set([23, 24, 25, 26, 27, 28, 76, 106]), SKILLS = new Set([18, 19, 20, 21, 22, 23, 24, 56, 223, 224, 225, 260, 261, 270]), BONUS = [0, 0, 0, 0, 0, 4, 10, 25, 45, 65, 95, 135, 185, 245, 305, 365];
const TABLE = { [id(13, 7)]: [1500000, 1200000], [id(13, 16)]: [0, 10000, 50000, 100000, 300000, 500000, 800000, 1000000, 1200000], [id(14, 17)]: [0, 10000, 50000, 100000, 300000, 500000, 800000, 1000000], [id(14, 18)]: [0, 15000, 75000, 150000, 450000, 750000, 1200000, 1500000], [id(13, 29)]: [0] }; TABLE[id(13, 17)] = TABLE[id(13, 16)];
const WHOLE = new Set([id(13, 7), id(13, 16), id(13, 17)]); // a durabilidade gasta não baixa a venda
const LEGEND = new Set([45, 46, 47, 48, 49, 56]), bits = n => { let c = 0; for (let v = n & 63; v; v >>= 1) c += v & 1; return c; }; // opções excelentes do item
const round = v => v >= 1000 ? Math.floor(v / 100) * 100 : v >= 100 ? Math.floor(v / 10) * 10 : v;

export function loadPrices(dataDir) {
  const ini = Object.fromEntries([...fs.readFileSync(path.join(dataDir, 'PriceSettings.ini'), 'latin1').matchAll(/^\s*(\w+)\s*=\s*(-?[\d.]+)/gm)].map(m => [m[1], +m[2]])), need = k => { if (!Number.isFinite(ini[k])) throw new Error('PriceSettings.ini sem ' + k); return ini[k]; };
  const cut = need(Object.keys(ini).find(k => /divisor/i.test(k)) ?? 'SellPriceDivisor'), mult = [0, 1, 2, 3, 4, 5, 6, 7].map(n => n ? need('ValueMultiplier_' + n) : 0), named = r => need(Object.keys(ini).find(k => r.test(k)) ?? String(r));
  const JEWEL = { [id(14, 13)]: named(/bless/i), [id(14, 14)]: named(/soul/i), [id(12, 15)]: named(/chaos/i), [id(14, 16)]: named(/jeweloflife/i), [id(14, 22)]: named(/creation/i) }, rune = [named(/rune.*buy/i), named(/rune.*sell/i)];
  // d: ficha; it: { id, lv, skill, luck, opt, dur }; max: durabilidade cheia.
  return (d, it, max) => {
    const g = it.id >> 9, i = it.id & 511, L = it.lv; if (it.set || g > 16) return null; const exc = d.ka === 6 ? bits(it.wing & 15) + (it.exc && !it.wing ? bits(it.exc) : 0) : bits(it.exc) + (it.ext?.length ?? 0); if (exc && (d.ka === 6 && !WINGS.has(d.kb) || LEGEND.has(d.ka) || g > 13)) return null;
    if (d.buyMoney) { const pile = g === 12 && (i === 99 || i === 401 || (i >= 404 && i <= 406)) ? it.dur : 1, s = Math.floor(d.buyMoney / cut); return { buy: round(d.buyMoney) * pile, sell: (s === 0 ? 1 : round(s)) * pile }; }
    if (d.type === 5 || d.ka === 32) return { buy: 0, sell: 0 }; if (d.type === 6 || PENDING.has(it.id)) return null;
    if (it.id === id(12, 288)) return { buy: it.dur * rune[0], sell: it.dur * rune[1] };
    if (it.ert) { const l = it.ert.filter(Boolean), a = 5 * l.reduce((t, r) => t + r[1], 0) + d.drop; const v = 2 * l.length * (Math.floor(a * a / 8) * (a + 40) + 100); return { buy: round(v), sell: round(Math.floor(v / cut)) || 1 }; } // errtel: soma dos níveis dos postos
    let gold = 0, l2 = d.drop + L * 3 + (exc && !WINGS.has(d.kb) ? 25 : 0);
    if (JEWEL[it.id]) gold = JEWEL[it.id] * it.dur;
    else if (TABLE[it.id]) gold = TABLE[it.id][L] ?? (it.id === id(13, 7) ? null : 0);
    else if (it.id === id(14, 9) && L === 1) gold = 1000;
    else if (d.value > 0) {
      gold = d.value;
      if (g === 14 && i <= 8) { gold = Math.floor(d.value * d.value * 10 / 12); if (i === 3 || i === 6) gold *= 2; if (L > 0) gold *= 2 ** Math.floor(Math.sqrt(L)); gold *= it.dur; return { buy: gold, sell: Math.floor(Math.floor(gold / cut) / 10) * 10 }; }
    } else if (d.ka === 24 || d.ka === 23 || (d.kb >= 92 && d.kb <= 99) || d.kb === 107 || d.kb === 60 || d.kb === 62 || g === 16) return null;
    else if (d.kb === 43) { if (!it.pent) return null; const v = L * 10 * L * (L + 50) * d.req.level + 100000; gold = it.id === id(12, 215) ? 3 : Math.floor(it.pent.filter(p => p !== -1).length * .8 * v); }
    else if (((g === 12 || g === 13 || g === 15) && !(d.ka === 6 && WINGS.has(d.kb))) || d.ka === 10) { gold = l2 ** 3 + 100; if (g === 13 && it.opt) gold += gold * it.opt; }
    else if (g === 14) return null;
    else {
      l2 += BONUS[L]; gold = WINGS.has(d.kb) ? 40000000 + 11 * l2 * l2 * (l2 + 40) : Math.floor(l2 * l2 * (l2 + 40) / 8) + 100; if (g <= 6 && !d.two) gold = Math.floor(gold * 80 / 100);
      if (it.skill && SKILLS.has(d.skill)) gold += Math.floor(gold * 1.5); if (it.luck) gold += Math.floor(gold * .25); if (it.opt >= 1 && it.opt <= 7) gold += Math.floor(Math.fround(Math.fround(gold) * mult[it.opt]) / 10);
      for (let n = 0; n < exc; n++) gold += WINGS.has(d.kb) ? Math.floor(gold * .25) : gold; // cada opção excelente dobra o valor; nas asas soma um quarto
    }
    if (gold === null) return null; gold = Math.min(gold, 3000000000); let buy = gold, sell = gold; if (d.noValue) buy = sell = 0;
    sell = Math.floor(sell / cut); if (max && !WHOLE.has(it.id)) { const worn = Math.fround(1 - it.dur / max); if (worn > 0) sell -= Math.floor(sell * .6 * worn); }
    return { buy: round(buy), sell: sell === 0 ? 1 : round(sell) };
  };
}
