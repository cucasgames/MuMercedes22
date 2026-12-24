// Loja de Ruud do Priest James: RuudShop.xml e RuudStore.cpp. Cada classe vê a sua lista e a comum (Class -1); o item é sorteado na hora da compra (sorte, opções).
import fs from 'node:fs'; import path from 'node:path';
export const JAMES = 725; const id = (g, i) => g * 512 + i, SOULS = [460, 464].map(i => id(14, i)), attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]]));
export function loadRuud(dataDir, h) {
  const { items, drops } = h, x = fs.readFileSync(path.join(dataDir, 'RuudShop.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), sales = []; let n = 0;
  for (const [, c, body] of x.matchAll(/<Character Class="(-?\d+)"[^>]*>([\s\S]*?)<\/Character>/g)) for (const [, t] of body.matchAll(/<Item ([^>]*)\/>/g)) { const o = attrs(t), i = id(o.Cat, o.Index), key = n++; if (items.defs.has(i)) sales.push({ ...o, key, cls: +c, id: i }); }
  // Os conversores de alma de monstro dependem de um sistema que ainda não existe aqui.
  const ok = o => o.Price > 0 && !(o.id >= SOULS[0] && o.id <= SOULS[1]), make = (o, now = Date.now()) => { const it = drops.forge({ ...o, MinLevel: o.Level, MaxLevel: o.Level, ElementalItem: o.Element }); if (o.Duration > 0) it.until = now + o.Duration * 60000; return it; };
  const list = c => sales.filter(o => o.cls === c.cls || o.cls === -1), face = o => { const v = items.view({ id: o.id, lv: o.Level, skill: 0, luck: 0, opt: 0, dur: 1 }); return { key: o.key, name: items.defs.get(o.id).name, price: o.Price, ok: ok(o), it: v }; };
  function talk(p, npc) { p.james = npc; h.send(p, { k: 'ruud', l: list(p.char).map(face) }); }
  function step(p) { if (p.james && !h.near(p, p.james)) { p.james = null; h.send(p, { k: 'ruudbye' }); } }
  function buy(p, key) {
    if (!p.james || !h.near(p, p.james)) return h.tell(p, 'Fale com o Priest James primeiro.'); if (p.trade || p.dead) return h.tell(p, 'Agora não.'); const o = list(p.char).find(o => o.key === key), c = p.char; if (!o) return h.tell(p, 'Este item não está à venda.');
    if (!ok(o)) return h.tell(p, 'Ainda não funciona na versão web.'); if ((c.ruud ?? 0) < o.Price) return h.tell(p, 'Você não tem Ruud suficiente.'); if (items.put(c, make(o)) < 0) return h.tell(p, 'Não há espaço no inventário.');
    c.ruud -= o.Price; h.save(); h.tell(p, `Você comprou ${items.defs.get(o.id).name} por ${o.Price.toLocaleString('pt-BR')} de Ruud.`); h.purse(p);
  }
  return { talk, step, buy, make, list, sales, ok, close: p => { p.james = null; } };
}
