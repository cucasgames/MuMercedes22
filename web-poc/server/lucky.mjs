// Itens da sorte: bilhete que vira uma peça de armadura da classe, desgaste pelo tempo, Jewel of Extension e a fundição.
// Números: Items/Lucky/LuckyItemInfo_First.xml e _Second.xml e Common.ini. Regras: LuckyItemManager.cpp, LuckyItemGenSetOption (SetItemOption.cpp) e LuckyItemArmorDurabilityDown (zzzitem.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { BAG, bagEnd, isBag, refusal } from '../web/rules.js';
const id = (g, i) => g * 512 + i, attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
export const EXTENSION = id(14, 160), LUCKY = 4, FULL = 255, WORN = [2, 3, 4, 5, 6];
export function loadLucky(dataDir, { items, tiers = new Map(), roll = n => Math.floor(Math.random() * n) }) {
  const tickets = new Map(), melts = new Map(), key = (t, k) => +new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(t)[1], common = fs.readFileSync(path.join(dataDir, 'Common.ini'), 'latin1'), last = key(common, 'LuckyItemDurabilityTime'), revive = key(common, 'AllowRepairLuckyItemDur0') === 1, top = key(common, 'Is28Option') ? 7 : 4;
  for (const f of ['First', 'Second']) {
    const xml = fs.readFileSync(path.join(dataDir, `Items/Lucky/LuckyItemInfo_${f}.xml`), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), part = n => new RegExp(`<${n}>([\\s\\S]*?)</${n}>`).exec(xml)[1], rows = t => [...t.matchAll(/<(?:Item|Option|Range) ([^>]*?)\/?>/g)].map(m => attrs(m[1]));
    const lists = n => new Map([...part(n).matchAll(/<List ID="(\d+)"[^>]*>([\s\S]*?)<\/List>/g)].map(m => [m[1], rows(m[2])])), gear = lists('TicketItemList'), levels = lists('ItemLevelDrawSettings'), opts = lists('ItemOptionDrawSettings'), smelt = lists('SmeltDrawSettings'), sets = new Map([...part('SetItemDrawSettings').matchAll(/<List ([^>]*?)\/?>/g)].map(m => attrs(m[1])).map(a => [a.ID, [+a.TierI, +a.TierII]]));
    for (const a of rows(part('TicketSettings'))) {
      const n = a.ListID, l = gear.get(n).map(o => ({ id: id(+o.Cat, +o.Index), cls: +o.CharClass, skill: +o.Skill, luck: +o.Luck, opt: +o.Option })), rate = l => l.map(o => [+o.Level, +o.SuccessRate]);
      tickets.set(id(+a.Cat, +a.Index), { l, levels: rate(levels.get(n)), opts: rate(opts.get(n)), set: sets.get(n) }); for (const o of l) melts.set(o.id, smelt.get(n).map(r => [+r.MinDurability, +r.MaxDurability, +r.SmeltRate]));
    }
  }
  const BIT = [1, 2, 16, 32]; const draw = l => { let r = roll(1000000); return (l.find(([, w]) => (r -= w) < 0) ?? l[0])[0]; }, is = i => items.defs.get(i)?.type === LUCKY, any = (v, n) => v === -1 ? roll(n) : v;
  // A peça que o bilhete dá para a classe, ou null se a classe não tem uma. O atributo do conjunto é +5 (4) ou +10 (8).
  function forge(ticket, cls) {
    const t = tickets.get(ticket), o = t?.l.find(o => o.cls === cls); if (!o) return null; const r = roll(1000000), kinds = BIT.filter((_, i) => tiers.get(o.id)?.[i]);
    return { id: o.id, lv: draw(t.levels), skill: any(o.skill, 2), luck: any(o.luck, 2), opt: Math.min(top, o.opt === -2 ? draw(t.opts) : any(o.opt, 7)), dur: FULL, ...(kinds.length && { set: kinds[roll(kinds.length)] | (r <= t.set[0] ? 4 : r <= t.set[0] + t.set[1] ? 8 : 0) }) };
  }
  // Há um quadrado livre de 4 por 4 na mochila?
  const roomy = c => { const b = Object.fromEntries(Object.entries(c.items).map(([k, it]) => [k, items.view(it)])); b[-1] = { w: 4, h: 4 }; for (let p = BAG; p < bagEnd(c); p++) if (!refusal(b, -1, p, c)) return true; return false; };
  // Bilhete usado na mochila. undefined: não é bilhete; '': feito; texto: recusa.
  function open(c, from) {
    const it = c.items[from]; if (!tickets.has(it?.id) || !isBag(from)) return undefined; if (!roomy(c)) return 'É preciso um espaço livre de 4 por 4 na mochila.'; const out = forge(it.id, c.cls); if (!out) return 'Sua classe não tem peça para este bilhete.';
    delete c.items[from]; items.put(c, out); return { got: out };
  }
  // Jewel of Extension largada em cima de uma peça: 255 de durabilidade. null: não é o caso.
  function extend(c, from, to) {
    const a = c.items[from], b = c.items[to]; if (a?.id !== EXTENSION || !isBag(from) || !b || from === to) return null; if (!is(b.id)) return 'Esta joia só serve para itens da sorte.'; if (!(b.dur > 0) && !revive) return 'A peça já perdeu toda a durabilidade.'; if (b.dur >= FULL) return 'A peça já está inteira.';
    b.dur = FULL; if (a.dur > 1) a.dur--; else delete c.items[from]; return '';
  }
  // Fundir: a peça some e pode virar uma Jewel of Extension. É uma combinação da caixa comum.
  function melt(list) {
    if (!list.some(it => is(it.id))) return null; const name = 'Fundir item da sorte'; if (list.length !== 1) return { name, why: 'Só uma peça da sorte por vez, sem mais nada.' };
    const [it] = list, rate = melts.get(it.id)?.find(([a, b]) => it.dur >= a && it.dur <= b)?.[2] ?? 0; return rate ? { name, r: { out: () => ({ id: EXTENSION, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }) }, n: 0, rate, zen: 0 } : { name, why: 'Esta peça não pode ser fundida.' };
  }
  // Tempo vestida: 1 ponto a cada LuckyItemDurabilityTime segundos.
  const spent = new WeakMap(); function wear(c, secs) { let hit = false; for (const p of WORN) { const it = c.items[p]; if (!it || !(it.dur > 0) || !is(it.id)) continue; const v = (spent.get(it) ?? 0) + secs; if (v < last) { spent.set(it, v); continue; } spent.set(it, 0); it.dur--; hit = true; } return hit; }
  return { tickets, is, ticket: i => tickets.has(i), forge, open, extend, melt, wear, last };
}
