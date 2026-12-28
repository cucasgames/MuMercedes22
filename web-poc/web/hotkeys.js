// Atalhos de item da barra principal: Q, W, E e R. Regras lidas do main.exe: grupos em 0x009BC8B7 e contagem em 0x009BBE1E.
// No cliente original o registro é com Ctrl + tecla sobre o item; no navegador Ctrl+W fecha a aba, então aqui basta a tecla.
import { call, get, lift, path, set as put } from './avm1.js';
import { isBag } from './rules.js';

const CODES = [81, 87, 69, 82], START = [3, 4, 5, 6], id = (g, i) => g * 512 + i; // grupo de cada posição enquanto nada foi registrado
const GROUPS = new Map(Object.entries({ 3: [[0, 3]], 4: [[4, 6]], 5: [[8, 8]], 6: [[35, 37]], 7: [[38, 40]], 2: [[7, 7], [10, 10], [20, 20]], 1: [[9, 9], [46, 50], [70, 71], [78, 79]] }).flatMap(([g, l]) => l.flatMap(([a, b]) => Array.from({ length: b - a + 1 }, (_, i) => [id(14, a + i), +g]))));
export const groupOf = i => GROUPS.get(i) ?? 0;
// O que se usa com o botão direito na mochila. São os itens que o servidor atende em drink(): magias (ka 10), bichos (46, 79), estatuetas (47), convites (53), bilhetes (54), pergaminhos e expansões (55), caixas (71, 72), cerejeiras (74) e os avulsos.
const KINDS = new Set([46, 47, 53, 54, 55, 71, 72, 74, 79]), ALONE = new Set([id(13, 54), id(13, 55), id(13, 56), id(13, 57), id(13, 58), id(13, 69), id(13, 70), id(14, 133), id(14, 244), ...[7628, 7629, 7630, 7631, 7632]]);
export const usable = it => !!groupOf(it.id) || it.ka === 10 || KINDS.has(it.kb) || ALONE.has(it.id);

export function hotkeys({ cli, S, bag, page, use, system }) {
  let keys = [], cells = null; const drawn = [];
  const send = (...b) => cli.withBytes(new Uint8Array(b), (p, n) => cli.m._poc_send(p, n));
  // O que a posição mostra agora: a casa do item e a soma das quantidades. Poções do mesmo grupo se revezam, a maior primeiro.
  function find(slot) {
    const key = keys[slot], g = key ? groupOf(key[0]) : START[slot], list = Object.entries(bag.bag).filter(([p, it]) => isBag(+p) && groupOf(it.id) === g && (g > 2 || (it.id === key[0] && (g === 1 || it.lv === key[1])))); if (!list.length) return null;
    const best = list.reduce((a, b) => b[1].id > a[1].id ? b : a); return { place: +best[0], it: best[1], count: list.reduce((n, [, it]) => n + Math.max(1, it.dur), 0), group: g };
  }
  function update() {
    if (!page()) return; cells ??= ['_itemSlotQ', '_itemSlotW', '_itemSlotE', '_itemSlotR'].map(n => [...S.live].find(c => c.o === path(n + '._icon', page())));
    const infos = CODES.map((_, slot) => { const f = find(slot); return f ? { slot, selectGroup: f.group, itemCount: f.count, itemType: f.it.id, itemLevel: f.it.lv, InventoryIndex: f.place, renderX: 0, renderY: 0, renderW: 20, renderH: 20 } : { slot, selectGroup: 0 }; });
    infos.forEach((o, slot) => {
      const f = o.selectGroup && find(slot), key = f ? f.it.id + ':' + f.it.lv : ''; if (drawn[slot]?.key === key) return; drawn[slot]?.e?.node.drop(); drawn[slot] = { key, e: f && cells[slot] ? bag.make(cells[slot], 'item', 1, { ...f.it, stack: 0 }, [0, 0, 20, 20]) : null };
    });
    call(get(page(), 'setItemHotKeyAll'), page(), lift(infos)); for (const n of 'QWER') { const own = path(`_itemSlot${n}._icon.mcDrawImg`, page()); if (own) put(own, '_visible', false); } // a tela pinta uma textura que o main.exe forneceria; o item em 3D fica no lugar
  }
  function set(slot, it) {
    if (!groupOf(it.id)) return false; keys[slot] = [it.id, it.lv]; send(13, slot, it.id & 255, it.id >> 8, it.lv); update(); return true;
  }
  const fire = slot => { const f = find(slot); if (f) use(f.place); };
  return {
    update, find, get keys() { return keys; }, show(list) { keys = [...(list ?? [])]; update(); }, hide() { keys = []; for (const d of drawn) d?.e?.node.drop(); drawn.length = 0; },
    // Tecla: sobre um item da mochila registra; fora dela usa.
    press(code) { const slot = CODES.indexOf(code); if (slot < 0) return false; const p = bag.pointed; if (p !== null) { if (!set(slot, bag.bag[p])) system('Este item não pode ir para os atalhos.'); } else fire(slot); return true; },
    external(key, cmd, slot) {
      if (key !== 'main') return false; if (cmd === 'registItemHotKey') { if (bag.held) { set(slot, bag.held.it); bag.release(); } return true; } if (cmd === 'useItemHotKey') { fire(slot); return true; }
      return cmd === 'onItemTooltip' || cmd === 'offItemTooltip';
    },
  };
}
