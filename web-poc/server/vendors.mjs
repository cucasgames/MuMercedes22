// Lojas dos NPCs montadas no painel da administração (NOSSO). O ponto de partida é sempre a loja do servidor (ShopList.xml e Shops/*.xml), que não é alterada;
// só as lojas mexidas ficam em ajustes.json: shops = { npc: [aba, ...] }, e cada item é [casa, id, nível, opção, sorte, magia, quantidade ou durabilidade].
import fs from 'node:fs'; import path from 'node:path';
export const COLS = 8, ROWS = 15, TABS = 5;
const whole = (n, a, b) => Number.isInteger(n) && n >= a && n <= b, KIND = { armas: g => g < 6, escudos: g => g === 6, armaduras: g => g > 6 && g < 12, asas: (g, d) => d.part === 7, joias: (g, d) => d.part === 9 || d.part === 10, magias: (g, d, items) => !!items.teaches?.(d.id) };
export function loadVendors(dataDir, site, items, starter) {
  const { defs, shops } = items, first = new Map(shops), known = new Set(), where = new Map();
  for (const tabs of first.values()) for (const { it } of tabs.flat()) known.add(it.id + ':' + it.lv).add(it.id);
  for (const [t] of fs.readFileSync(path.join(dataDir, 'ShopList.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Shop [^>]*>/g)) { const a = k => +new RegExp(`\\b${k}="([^"]*)"`).exec(t)?.[1], n = a('NPCIndex'); if (!first.has(n) || a('BattleCore') === 1) continue; if (!where.has(n)) where.set(n, new Set()); where.get(n).add(a('MapNumber')); }
  const real = d => !items.teaches?.(d.id) || !!items.lesson({ id: d.id, lv: 0 }); // o Orb of Impale ensina a magia 47, que não existe no SkillList.xml: ninguém aprende
  const ORB = 12 * 512 + 11; // cada nível do Orb of Summoning, de 0 a 6, ensina uma invocação
  const ammo = d => d.kb === 10 || d.kb === 11, gear = d => d.id >> 9 < 13 && d.part >= 0 && !ammo(d), plain = d => ({ gear: gear(d), art: d.skill > 0 && d.id >> 9 < 12, top: gear(d) ? 15 : ammo(d) ? 3 : d.id === ORB ? 6 : 0, pile: d.stack > 1 ? d.stack : 0 });
  // Um item como o painel desenha. O preço é o que o jogo cobra; null: ainda sem preço na versão web.
  const face = it => { const d = defs.get(it.id), v = items.view(it), p = plain(d), lvs = [...known].filter(k => String(k).startsWith(it.id + ':')).map(k => +k.split(':')[1]); return { id: it.id, lv: it.lv, opt: it.opt, luck: it.luck, skill: it.skill, dur: it.dur, name: d.name, lesson: v.lesson, code: `${d.id >> 9},${d.id & 511}`, w: d.w, h: d.h, model: v.model, pose: v.pose, cls: Math.max(0, d.classes.findIndex(c => c > 0)), who: d.classes, ...p, top: Math.max(p.top, ...lvs), held: !d.keep && !d.dump, buy: items.price(it)?.buy ?? null }; };
  const fresh = (d, more = {}) => ({ id: d.id, lv: 0, opt: 0, luck: 0, skill: 0, dur: d.stack > 1 ? 1 : items.durability(d, more.lv ?? 0), ...more });
  const sellable = d => starter.offered(d) || known.has(d.id), worth = it => { const b = items.price(it)?.buy; return b > 0; };
  // Um item do pedido, conferido; texto é a recusa. was: a loja original deste NPC pode ter itens que o painel não oferece.
  function item([, i, lv, opt, luck, skill, dur], npc) {
    const d = defs.get(i); if (!d || !sellable(d)) return 'Este item não pode ser vendido em loja.'; const p = plain(d);
    if (!whole(lv, 0, 15) || lv > p.top && !known.has(i + ':' + lv)) return `${d.name}: este nível não existe em loja.`; if (!whole(opt, 0, 7) || !whole(luck, 0, 1) || !whole(skill, 0, 1) || !whole(dur, 0, 255)) return `${d.name}: valores errados.`;
    const same = first.get(npc)?.flat().find(o => o.it.id === i && o.it.lv === lv && o.it.dur === dur)?.it, it = { id: i, lv, skill: p.art || same?.skill ? skill : 0, luck: p.gear || same?.luck ? luck : 0, opt: p.gear || same?.opt ? opt : 0, dur: same ? dur : p.pile ? Math.max(1, Math.min(dur, p.pile)) : items.durability(d, lv) };
    return same || worth(it) ? it : `${d.name}: este item ainda não tem preço de loja.`;
  }
  function check(npc, tabs) {
    if (!first.has(npc)) return 'NPC desconhecido.'; if (!Array.isArray(tabs) || tabs.length > TABS) return `Até ${TABS} abas.`; const out = [];
    for (const tab of tabs) {
      if (!Array.isArray(tab) || tab.length > COLS * ROWS) return 'Aba inválida.'; const used = new Set(), l = [];
      for (const o of tab) { if (!Array.isArray(o)) return 'Item inválido.'; const it = item(o, npc); if (typeof it === 'string') return it; const { w, h, name } = defs.get(it.id), x = o[0] % COLS, y = Math.floor(o[0] / COLS); if (!whole(o[0], 0, COLS * ROWS - 1) || x + w > COLS || y + h > ROWS) return `${name}: não cabe neste lugar.`; for (let k = 0; k < w * h; k++) { const c = o[0] + k % w + Math.floor(k / w) * COLS; if (used.has(c)) return `${name}: está por cima de outro item.`; used.add(c); } l.push({ place: o[0], it }); }
      out.push(l);
    }
    return out;
  }
  const pack = tabs => tabs.map(l => l.map(({ place, it }) => [place, it.id, it.lv, it.opt, it.luck, it.skill, it.dur])), put = (npc, tabs) => shops.set(npc, tabs.filter(l => l.length)); // aba vazia não aparece no jogo
  const saved = () => site.set.shops ?? {}; for (const [n, l] of Object.entries(saved())) { const t = check(+n, l); if (typeof t === 'string') console.error(`Loja do NPC ${n} no ajustes.json: ${t} Vale a original.`); else put(+n, t); }
  return {
    ids: () => [...first.keys()], maps: n => [...where.get(n) ?? []], changed: n => Object.hasOwn(saved(), n), count: n => shops.get(n)?.flat().length ?? 0,
    tabs: n => shops.get(n).map(l => l.map(({ place, it }) => ({ place, ...face(it) }))), check, face,
    set(npc, tabs) { put(npc, tabs); site.save({ shops: { ...saved(), [npc]: pack(tabs) } }); }, reset(npc) { const { [npc]: _, ...rest } = saved(); shops.set(npc, first.get(npc)); site.save({ shops: rest }); },
    look(o, npc) { const it = item(o, npc); return typeof it === 'string' ? it : face(it); },
    // Procura por nome, classe e tipo; do mais simples para o mais forte.
    find(q, cls, kind) { q = q.toLowerCase(); if (q.length < 2 && !Object.hasOwn(KIND, kind)) return []; return [...defs.values()].filter(d => sellable(d) && (d.keep || d.dump) && real(d) && items.named(d, q) && (!Object.hasOwn(KIND, kind) || KIND[kind](d.id >> 9, d, items)) && (cls < 0 || !d.classes.some(c => c) || d.classes[cls] > 0) && worth(fresh(d))).sort((a, b) => a.drop - b.drop || (a.id & 511) - (b.id & 511) || a.id - b.id).slice(0, 60).map(d => face(fresh(d))); },
    // Todos os itens que ensinam magia à classe.
    books(cls) { return [...defs.values()].filter(d => items.teaches?.(d.id) && real(d) && sellable(d) && (d.keep || d.dump) && d.classes[cls] > 0).sort((a, b) => a.drop - b.drop || a.id - b.id).flatMap(d => Array.from({ length: d.id === ORB ? 7 : 1 }, (_, lv) => fresh(d, { lv }))).filter(worth).map(face); },
    // As peças do mesmo conjunto que a classe veste.
    kit(i, cls) { return [7, 8, 9, 10, 11].map(g => defs.get(g * 512 + (i & 511))).filter(d => d && i >> 9 > 6 && i >> 9 < 12 && sellable(d) && (cls < 0 || d.classes[cls] > 0) && worth(fresh(d))).map(d => face(fresh(d))); },
  };
}
