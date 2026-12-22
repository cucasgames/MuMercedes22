// Regras de lugar dos itens, usadas pelos dois lados: o servidor decide com elas e a página pinta as casas.
// Origem: gObjIsItemPut e gObjInventoryMoveItem (user.cpp) e CItem::IsClass (zzzitem.cpp).
export const BAG = 12, COLS = 8, ROWS = 8, BAG_END = BAG + COLS * ROWS, BODY = new Set([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 236, 237, 238]);
// Nível e marcas do item num só byte, como a mensagem 9: 16 é excelente e 32 é de conjunto (ancião).
export const mark = it => it ? (it.lv ?? 0) | (it.exc ? 16 : 0) | (it.set ? 32 : 0) : 0;
export const isBag = p => p >= BAG && p < BAG_END;
const AMMO = new Set([10, 11, 75]), id = (g, i) => g * 512 + i; // ITEM_KIND_B: flecha, virote e aljava
// Marca da classe no ItemList: 0 não usa; de 2 a 5 pede evolução, que ainda não existe aqui.
export const fitsClass = (it, who) => { const c = it.classes[who.cls]; return c === 1 || c > 5; };
// Atributo que falta para vestir: { str: 10 } quer dizer que faltam 10 de força. Vazio se nada falta.
export function lacks(it, who) {
  const o = {}; for (const k of ['str', 'agi', 'vit', 'ene', 'cmd', 'level']) if ((it.req[k] ?? 0) > who[k]) o[k] = it.req[k] - who[k];
  const either = (it.ka === 14 && it.kb === 1) || ((it.ka === 18 || it.ka === 47) && it.kb === 15); // força OU energia
  if (either && (!o.str || !o.ene)) { delete o.str; delete o.ene; } return o;
}
// bag: casa -> item. Devolve '' se o item da casa from pode ir para to, ou o motivo.
export function refusal(bag, from, to, who) {
  const it = bag[from]; if (!it) return 'vazio'; if (from === to) return 'mesma casa';
  if (isBag(to)) {
    const x = (to - BAG) % COLS, y = Math.floor((to - BAG) / COLS); if (x + it.w > COLS || y + it.h > ROWS) return 'fora da mochila';
    for (const [k, o] of Object.entries(bag)) { const p = +k; if (p === from || !isBag(p)) continue; const a = (p - BAG) % COLS, b = Math.floor((p - BAG) / COLS); if (x < a + o.w && a < x + it.w && y < b + o.h && b < y + it.h) return 'ocupado'; }
    return '';
  }
  if (!BODY.has(to)) return 'casa inexistente'; if (bag[to]) return 'ocupado'; if (!fitsClass(it, who)) return 'classe';
  if (!(it.part === to || (to < 2 && (it.part === 0 || it.part === 1)) || (to === 11 && it.part === 10))) return 'lugar errado';
  const hand = p => p === from ? null : bag[p]; // o próprio item não ocupa a outra mão
  if (it.two && to < 2) for (const p of [0, 1]) if (hand(p) && !AMMO.has(hand(p).kb)) return 'duas mãos';
  if (to === 1 && hand(0)?.two && !AMMO.has(it.kb)) return 'duas mãos';
  if (Object.keys(lacks(it, who)).length) return 'requisito';
  const worn = (n, lv) => Object.entries(bag).some(([p, o]) => BODY.has(+p) && +p !== from && o.id === n && (lv === undefined || o.lv === lv));
  if (((it.id === id(13, 20) || it.id === id(13, 107)) && it.lv === 0 && worn(it.id, 0)) || (it.id === id(13, 38) && worn(it.id, 0))) return 'só um';
  if (it.id >= id(13, 39) && it.id <= id(13, 42) && (worn(id(13, 10)) || [39, 40, 41, 42].some(i => worn(id(13, i), 0)))) return 'só um';
  return '';
}
