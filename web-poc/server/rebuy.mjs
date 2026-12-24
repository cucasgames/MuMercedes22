// Recompra no NPC: CCancelItemSale (Shop.cpp) e [CancelItemSale] do Common.ini. O que se vende de valor fica 24 horas à disposição, pelo preço da venda mais 110%.
import fs from 'node:fs'; import path from 'node:path';
const SLOTS = 5, MOST = 2000000000, id = (g, i) => g * 512 + i, CONVERT = [id(14, 460), id(14, 464)], PACKS = [[id(12, 30), id(12, 31)], [id(12, 136), id(12, 143)]]; // MAX_RESTORE_ITEM

// h: items, pentagram(id), muun(id), tell, send, save, purse
export function loadRebuy(dataDir, h) {
  const ini = fs.readFileSync(path.join(dataDir, 'Common.ini'), 'latin1'), part = /^\[CancelItemSale\]([\s\S]*?)(?=^\[)/m.exec(ini + '\n[')?.[1] ?? '', num = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(part); if (!m) throw new Error('Common.ini: falta ' + k); return +m[1]; };
  const on = num('IsCancelItemSale') === 1, rate = num('PriceMultipler'), life = num('ItemExpiryTime') * 1000, { items } = h, time = () => h.now?.() ?? Date.now();
  const list = c => { const l = c.sold ??= []; return l.some(o => o && o.until <= time()) ? c.sold = l.filter(o => o.until > time()) : l; };
  const fit = it => !it.until && !h.muun(it.id) && !(it.id >= CONVERT[0] && it.id <= CONVERT[1]) && (it.lv >= 7 || !!it.exc || !!it.set || h.pentagram(it.id) && it.lv >= 2 || !!items.defs.get(it.id).costly);
  // Quantos vêm no item: pilha pela durabilidade, pacote de joias pelo nível.
  const amount = it => items.defs.get(it.id).stack > 0 ? it.dur : PACKS.some(([a, b]) => it.id >= a && it.id <= b) ? [10, 20, 30][it.lv] ?? -1 : 1;
  // Antes de a venda apagar o item. Com a lista aberta não se vende (texto 4515).
  function sold(c, it, price) { if (!on || !fit(it)) return; const l = list(c); if (l.length >= SLOTS) l.splice(l.indexOf(l.reduce((a, b) => b.until <= a.until ? b : a)), 1); const n = c.soldNext = (c.soldNext ?? 0) + 1; l.push({ n, it: structuredClone(it), price: Math.min(MOST, price + Math.trunc(price * rate / 100)), until: time() + life }); }
  const show = (p, open) => h.send(p, { k: 'rebuy', open, l: list(p.char).map(o => ({ n: o.n, it: items.view(o.it), q: amount(o.it), price: o.price, secs: Math.max(0, Math.trunc((o.until - time()) / 1000)) })) });
  function message(p, d) {
    if (d.k !== 'rebuy') return false; if (!on) { h.tell(p, 'A recompra está desligada.'); return true; } if (d.op === 'close') { p.rebuying = false; return true; } if (!p.shop) { h.tell(p, 'Fale com o vendedor primeiro.'); return true; }
    if (d.op === 'open') { p.rebuying = true; show(p, true); return true; } if (d.op !== 'buy') return true; const l = p.char.sold ?? [], o = l.find(o => o.n === d.n); if (!o || o.until <= time()) { h.tell(p, 'O prazo para recomprar este item acabou.'); show(p); return true; } // texto 4514
    if ((p.char.zen ?? 0) < o.price) h.tell(p, 'Zen insuficiente.'); else if (items.put(p.char, o.it) < 0) h.tell(p, 'Não há espaço no inventário.'); else { p.char.zen -= o.price; l.splice(l.indexOf(o), 1); h.save(); h.purse(p); h.tell(p, 'A venda foi cancelada e o item voltou para você.'); } show(p); return true;
  }
  return { on, rate, life, sold, message, list, fit, amount };
}
