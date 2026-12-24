// Caixas de prêmio: ItemBagScript.lua diz qual se larga no chão (BAG_DROP) e qual se abre com o botão direito (BAG_INVENTORY). Prêmios: ItemBags/*.xml.
// Abrir: CGReqUseInventoryItemBag, protocol.cpp (dump 140619590).
import fs from 'node:fs'; import path from 'node:path';
import { BAG, bagEnd, refusal } from '../web/rules.js';
const GIFT = 72, THROWN = 71, RICH = 1900000000; // ItemKindB: 72 abre na mão, 71 larga no chão; zen a partir do qual nenhuma abre
export function loadBoxes(dataDir, h) {
  const { items, drops } = h, has = new Set(fs.readdirSync(path.join(dataDir, 'ItemBags')).map(f => f.replace(/\.xml$/, ''))), floor = new Map(), hand = new Map();
  for (const m of fs.readFileSync(path.join(dataDir, 'Scripts/ItemBags/ItemBagScript.lua'), 'utf8').matchAll(/^[ \t]*ItemBag\.Add\((BAG_DROP|BAG_INVENTORY),\s*MakeItemID\((\d+),\s*(\d+)\),\s*(\d+),\s*'([^']+)'\)/gm)) { const [, kind, g, i, lv, file] = m, to = kind === 'BAG_DROP' ? floor : hand, key = `${+g * 512 + +i}+${lv}`; if (has.has(file) && !to.has(key)) to.set(key, file); }
  const at = (l, it) => l.get(`${it.id}+${it.lv}`), room = (c, w, h) => { const b = Object.fromEntries(Object.entries(c.items).map(([k, it]) => [k, items.view(it)])); b[-1] = { w, h }; for (let p = BAG; p < bagEnd(c); p++) if (!refusal(b, -1, p, c)) return true; return false; };
  // Devolve undefined quando o item não é caixa, o motivo da recusa, ou '' quando abriu.
  function open(p, from) {
    const c = p.char, it = c.items[from], d = items.defs.get(it.id); if (d.kb !== GIFT && !(d.kb === THROWN && at(floor, it))) return undefined; const file = d.kb === GIFT && at(hand, it); if (!file) return at(floor, it) ? 'Largue esta caixa no chão para abrir.' : 'Esta caixa ainda não pode ser aberta na versão web.';
    if (p.trade || p.shop || p.dead) return 'Agora não.'; if ((c.zen ?? 0) >= RICH) return 'Você tem zen demais para abrir a caixa.'; if (!room(c, 4, 4)) return 'Deixe um espaço de 4 por 4 livre no inventário.';
    const got = drops.bag(file, c, p.zone.n); if (!got.length) return 'Não saiu nada: tente de novo.'; if (--it.dur <= 0) delete c.items[from]; const names = []; let zen = 0;
    for (const o of got) { if (o.zen) zen += o.zen; else if (o.ruud) names.push(gain(p, o.ruud)); else { names.push(items.defs.get(o.it.id).name); if (items.put(c, o.it) < 0) h.toss(p, o); } } if (zen) { c.zen = Math.min(items.MAX_ZEN, (c.zen ?? 0) + zen); names.push(`${zen.toLocaleString('pt-BR')} de zen`); }
    h.tell(p, `Você ganhou: ${names.join(', ')}.`); return '';
  }
  const gain = (p, n) => { p.char.ruud = (p.char.ruud ?? 0) + n; return `${n.toLocaleString('pt-BR')} de Ruud`; };
  return { open, room, gain, floor: it => at(floor, it), hand, dropped: floor };
}
