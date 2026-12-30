// Regras de lugar dos itens, usadas pelos dois lados: o servidor decide com elas e a página pinta as casas.
// Origem: gObjIsItemPut e gObjInventoryMoveItem (user.cpp) e CItem::IsClass (zzzitem.cpp).
export const BAG = 12, COLS = 8, ROWS = 8, BAG_END = BAG + COLS * ROWS, EXT_ROWS = 4, MAX_EXT = 2, BODY = new Set([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 236, 237, 238]);
// Nível e marcas do item num só byte, como a mensagem 9: 16 é excelente e 32 é de conjunto (ancião).
export const mark = it => it ? (it.lv ?? 0) | (it.exc ? 16 : 0) | (it.set ? 32 : 0) : 0;
// Expansões do inventário (14,162): cada uma soma 4 linhas, até 2 (m_InventoryExpansion). As casas seguem as da mochila, linha a linha.
export const rowsOf = who => ROWS + EXT_ROWS * Math.max(0, Math.min(MAX_EXT, who?.ext ?? 0)), bagEnd = who => BAG + COLS * rowsOf(who), EXT_END = BAG + COLS * (ROWS + EXT_ROWS * MAX_EXT);
export const isBag = p => p >= BAG && p < EXT_END;
// Faixa de linhas de uma casa: 0 a 7 na mochila, 8 a 11 e 12 a 15 nas expansões. Um item não passa de uma para outra (CheckOutOfInventory).
export const band = y => y < ROWS ? [0, ROWS] : (b => [b, b + EXT_ROWS])(ROWS + Math.floor((y - ROWS) / EXT_ROWS) * EXT_ROWS);
const AMMO = new Set([10, 11, 75]), id = (g, i) => g * 512 + i; // ITEM_KIND_B: flecha, virote e aljava
// Marca da classe no ItemList: 0 não usa; de 2 a 5 pede a evolução desse número (GetSubquestInfo e CItem::IsClass).
// Evolução: 1 a 5. MG, Dark Lord, Rage Fighter e Grow Lancer já começam na 2ª.
export const evoOf = c => c.evo ?? ([3, 4, 6, 7].includes(c.cls) ? 2 : 1);
// Nome de cada classe da 1ª à 5ª: textos do cliente. As que começam na 2ª repetem o primeiro.
export const NAMES = [
  ['Dark Wizard', 'Soul Master', 'Grand Master', 'Soul Wizard', 'Darkness Wizard'], ['Dark Knight', 'Blade Knight', 'Blade Master', 'Dragon Knight', 'Ignition Knight'], ['Fairy Elf', 'Muse Elf', 'High Elf', 'Noble Elf', 'Royal Elf'], ['Magic Gladiator', 'Magic Gladiator', 'Dual Master', 'Magic Knight', 'Duple Knight'],
  ['Dark Lord', 'Dark Lord', 'Lord Emperor', 'Empire Lord', 'Force Emperor'], ['Summoner', 'Bloody Summoner', 'Dimension Master', 'Dimension Summoner', 'Endless Summoner'], ['Rage Fighter', 'Rage Fighter', 'Fist Master', 'Fist Blazer', 'Bloody Fighter'], ['Grow Lancer', 'Grow Lancer', 'Mirage Lancer', 'Shining Lancer', 'Arcane Lancer'],
  ['Rune Wizard', 'Rune Spell Master', 'Rune Grand Master', 'Majestic Rune Wizard', 'Infinity Rune Wizard'], ['Slayer', 'Royal Slayer', 'Master Slayer', 'Slaughterer', 'Rogue Slayer'], ['Gun Crusher', 'Gun Breaker', 'Master Gun Breaker', 'Heist Gun Crusher', 'Magnus Gun Crusher'], ['Light Wizard', 'Light Master', 'Shine Wizard', 'Luminous Wizard', 'Glory Wizard'],
  ['Lemuria Mage', 'War Mage', 'Archmage', 'Mystic Mage', 'Battle Mage'], ['Illusion Knight', 'Mirage Knight', 'Illusion Master', 'Mystic Knight', 'Phantom Pain Knight'], ['Alchemist', 'Alchemic Magician', 'Alchemic Master', 'Alchemic Force', 'Alchemic Creator'], ['Crusader', 'Impact Crusader', 'Master Paladin', 'Sacred Paladin', 'Templar Commander'],
];
export const titleOf = c => NAMES[c.cls][evoOf(c) - 1];
// Tipo do jogador na rede e no desenho: a classe nos quatro bits de baixo e a evolução, a partir de zero, acima.
export const typeOf = c => c.cls | evoOf(c) - 1 << 4;
// Nível que vale para requisitos: o comum mais o mestre (NotAddMasterLevelToLevel=0).
export const total = c => c.level + (c.ml ?? 0);
export const fitsClass = (it, who) => { const c = it.classes[who.cls]; return c === 1 || c > 5 || c > 1 && evoOf(who) >= c; };
// Atributo que falta para vestir: { str: 10 } quer dizer que faltam 10 de força. Vazio se nada falta.
export function lacks(it, who) {
  const o = {}; for (const k of ['str', 'agi', 'vit', 'ene', 'cmd', 'level']) { const has = k === 'level' ? total(who) : who[k]; if ((it.req[k] ?? 0) > has) o[k] = it.req[k] - has; }
  const either = (it.ka === 14 && it.kb === 1) || ((it.ka === 18 || it.ka === 47) && it.kb === 15); // força OU energia
  if (either && (!o.str || !o.ene)) { delete o.str; delete o.ene; } return o;
}
// NOSSO, escolhido pelo dono em 28/12/2026: o que está no corpo vale sempre, mesmo sem o nível ou os atributos; os requisitos só contam para vestir (refusal). false volta ao original (m_IsValidItem).
export const WORN_COUNTS = true;
export const serves = (it, c, who = c) => fitsClass(it, c) && (WORN_COUNTS || !Object.keys(lacks(it, who)).length);
// Dois retângulos de casas se tocam?
export const clash = (x, y, w, h, a, b, c, d) => x < a + c && a < x + w && y < b + d && b < y + h;
// bag: casa -> item. Devolve '' se o item da casa from pode ir para to, ou o motivo.
export function refusal(bag, from, to, who) {
  const it = bag[from]; if (!it) return 'vazio'; if (from === to) return 'mesma casa';
  if (isBag(to)) {
    const x = (to - BAG) % COLS, y = Math.floor((to - BAG) / COLS); if (x + it.w > COLS || y + it.h > band(y)[1] || y + it.h > rowsOf(who)) return 'fora da mochila';
    for (const [k, o] of Object.entries(bag)) { const p = +k; if (p === from || !isBag(p)) continue; const a = (p - BAG) % COLS, b = Math.floor((p - BAG) / COLS); if (x < a + o.w && a < x + it.w && y < b + o.h && b < y + it.h) return 'ocupado'; }
    return '';
  }
  if (!BODY.has(to)) return 'casa inexistente'; if (bag[to]) return 'ocupado'; if (!fitsClass(it, who)) return 'classe';
  if (!(it.part === to || (to < 2 && (it.part === 0 || it.part === 1)) || (to === 11 && it.part === 10))) return 'lugar errado';
  const hand = p => p === from ? null : bag[p]; // o próprio item não ocupa a outra mão
  if (it.two && to < 2) for (const p of [0, 1]) if (hand(p) && !AMMO.has(hand(p).kb)) return 'duas mãos';
  if (to === 1 && hand(0)?.two && !AMMO.has(it.kb)) return 'duas mãos';
  if (!(WORN_COUNTS && BODY.has(from)) && Object.keys(lacks(it, who)).length) return 'requisito'; // trocar de mão ou de dedo não é tirar
  const worn = (n, lv) => Object.entries(bag).some(([p, o]) => BODY.has(+p) && +p !== from && o.id === n && (lv === undefined || o.lv === lv));
  if (((it.id === id(13, 20) || it.id === id(13, 107)) && it.lv === 0 && worn(it.id, 0)) || (it.id === id(13, 38) && worn(it.id, 0))) return 'só um';
  if (it.id >= id(13, 39) && it.id <= id(13, 42) && (worn(id(13, 10)) || [39, 40, 41, 42].some(i => worn(id(13, i), 0)))) return 'só um';
  return '';
}
// Troca com o item da mão (NOSSO: o original recusa a casa ocupada). O item de from vai para to e o único que estava ali vai para a casa de onde o primeiro saiu ou, se não couber, para a primeira livre da mochila.
// Devolve { at, back }: onde o outro estava e para onde vai; null se não há troca possível.
export function swap(bag, from, to, who) {
  const it = bag[from]; if (!it || refusal(bag, from, to, who) !== 'ocupado') return null; let hit = [];
  if (isBag(to)) { const cell = p => [(p - BAG) % COLS, Math.floor((p - BAG) / COLS)], [x, y] = cell(to); hit = Object.keys(bag).map(Number).filter(p => p !== from && isBag(p) && clash(x, y, it.w, it.h, ...cell(p), bag[p].w, bag[p].h)); } else if (bag[to]) hit = [to];
  if (hit.length !== 1) return null; const at = hit[0], b = { ...bag }, other = b[at]; delete b[at]; if (refusal(b, from, to, who)) return null; b[to] = it; if (to !== from) delete b[from]; b[-1] = other;
  if (!refusal(b, -1, from, who)) return { at, back: from }; for (let p = BAG; p < bagEnd(who); p++) if (!refusal(b, -1, p, who)) return { at, back: p }; return null;
}
