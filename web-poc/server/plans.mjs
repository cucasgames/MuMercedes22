// Planos de VIP: bônus de cada nível. Começam com os do vip.json; mexidos no painel da administração (ajustes.json: vip), valem na hora, também para quem já é VIP. Preço, dias e venda: cash.mjs.
import fs from 'node:fs';
export const TIERS = ['', 'Bronze', 'Silver', 'Gold', 'Platinum'], TABS = 10; const V = JSON.parse(fs.readFileSync(new URL('./vip.json', import.meta.url), 'utf8')), whole = (n, a, b) => Number.isInteger(n) && n >= a && n <= b;
// Devolve o texto do erro, ou os planos limpos. sale: também preço, dias e venda.
export function checkPlans(b, sale = true) {
  if (!whole(b?.free, 1, TABS)) return `Abas do baú sem VIP: de 1 a ${TABS}.`; if (!Array.isArray(b.l) || b.l.length !== 4) return 'São quatro planos.'; const l = []; let last = b.free;
  for (const [i, o] of b.l.entries()) {
    const n = `${TIERS[i + 1]}: `; if (!whole(o?.xp, 0, 1000) || !whole(o.drop, 0, 1000)) return n + 'XP e itens vão de 0 a 1000%.'; if (!whole(o.bau, 1, TABS)) return n + `abas do baú de 1 a ${TABS}.`; if (o.bau < last) return n + 'o baú não pode ter menos abas que o do plano anterior.'; last = o.bau; if (!(typeof o.peso === 'number' && o.peso >= .1 && o.peso <= 100)) return n + 'valor do dia na troca de 0,1 a 100.';
    if (sale && !whole(o.price, 1, 1e7)) return n + 'preço de 1 a 10 milhões de WCoin.'; if (sale && !whole(o.days, 1, 365)) return n + 'prazo de 1 a 365 dias.'; l.push({ xp: o.xp, drop: o.drop, bau: o.bau, peso: o.peso, ...(sale && { price: o.price, days: o.days, on: o.on === true }) });
  } return { free: b.free, l };
}
export const FIRST = checkPlans({ free: V.bau?.[0], l: [0, 1, 2, 3].map(i => ({ xp: V.xp?.[i], drop: V.drop?.[i], bau: V.bau?.[i + 1], peso: V.peso?.[i] })) }, false); if (typeof FIRST === 'string') throw new Error('vip.json: ' + FIRST);
export const PLANS = structuredClone(FIRST), setPlans = o => Object.assign(PLANS, structuredClone(o ?? FIRST));
