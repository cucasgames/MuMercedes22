// Lojas dos NPCs montadas no painel da administração (NOSSO). O ponto de partida é sempre a loja do servidor (ShopList.xml e Shops/*.xml), que não é alterada;
// só as lojas mexidas ficam em ajustes.json: shops = { npc: [aba, ...] }, e cada item é [casa, id, nível, opção, sorte, magia, quantidade ou durabilidade, preço próprio]; sem preço próprio, vale o do jogo.
import fs from 'node:fs'; import path from 'node:path'; import { DINORANT, FENRIR, HORSE, NUMBER, RAVEN, UNIRIA } from './mounts.mjs';
export const COLS = 8, ROWS = 15, TABS = 5;
const id = (g, i) => g * 512 + i, MAX_COST = 2000000000, QUEST_KIND = 55;
// Montarias, Guardiões, espírito e ajudantes que as lojas originais não têm. Os divinos ficam de fora: nascem no treinador, com opções próprias.
const BEASTS = new Set([UNIRIA, DINORANT, HORSE, RAVEN, FENRIR, ...[0, 1, 64, 65, 67, 80, 106, 123].map(i => id(13, i)), ...NUMBER.flat().map(i => id(12, i))]), SKILLED = new Set([DINORANT, FENRIR]); // estes dois nascem com a magia (chaos.mjs)
// Entradas de evento e materiais das misturas que o servidor web usa: item -> menor e maior nível. Nas entradas o nível é o do evento.
const GATES = new Map([...[16, 17, 18].map(i => [id(13, i), [1, 8]]), ...[17, 18, 19].map(i => [id(14, i), [1, 7]]), [id(14, 28), [1, 7]], [id(14, 29), [1, 7]], [id(13, 14), [0, 1]], [id(13, 31), [0, 1]], ...[29, 32, 33, 34, 35, 36, 46, 47, 48, 52, 53, 121, 125, 126].map(i => [id(13, i), [0, 0]]), ...[53, 96, 102, 110, 111].map(i => [id(14, i), [0, 0]])]);
const whole = (n, a, b) => Number.isInteger(n) && n >= a && n <= b, KIND = { armas: g => g < 6, escudos: g => g === 6, armaduras: g => g > 6 && g < 12, asas: (g, d) => d.part === 7, joias: (g, d) => d.part === 9 || d.part === 10, magias: (g, d, items) => !!items.teaches?.(d.id), montarias: (g, d) => BEASTS.has(d.id), missao: (g, d, items, tasks) => tasks.has(d.id), entradas: (g, d) => GATES.has(d.id), consumo: (g, d, items) => (g === 14 || d.id === id(12, 15)) && !GATES.has(d.id) && !items.teaches?.(d.id) };
export function loadVendors(dataDir, site, items, starter, quests) {
  const { defs, shops } = items, first = new Map(shops), known = new Set(), where = new Map();
  for (const tabs of first.values()) for (const { it } of tabs.flat()) known.add(it.id + ':' + it.lv).add(it.id);
  for (const [t] of fs.readFileSync(path.join(dataDir, 'ShopList.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Shop [^>]*>/g)) { const a = k => +new RegExp(`\\b${k}="([^"]*)"`).exec(t)?.[1], n = a('NPCIndex'); if (!first.has(n) || a('BattleCore') === 1) continue; if (!where.has(n)) where.set(n, new Set()); where.get(n).add(a('MapNumber')); }
  // Itens das missões de classe: item -> nível -> { missões, classes }.
  const tasks = new Map(); for (const q of quests.list) for (const j of q.jobs) if (j.type === 1 && defs.get(j.id)?.kb === QUEST_KIND) { if (!tasks.has(j.id)) tasks.set(j.id, new Map()); const m = tasks.get(j.id), t = m.get(j.lv) ?? { names: new Set(), who: j.classes.map(() => 0) }; t.names.add(q.name); t.who = t.who.map((c, i) => c || j.classes[i]); m.set(j.lv, t); }
  const extra = d => BEASTS.has(d.id) || GATES.has(d.id) || tasks.has(d.id), low = d => GATES.get(d.id)?.[0] ?? 0, high = d => GATES.get(d.id)?.[1] ?? (tasks.has(d.id) ? Math.max(...tasks.get(d.id).keys()) : 0), max = (d, lv) => GATES.has(d.id) && !d.dur || [16, 17, 18].some(i => d.id === id(13, i)) ? 1 : Math.max(1, items.durability(d, lv));
  const real = d => !items.teaches?.(d.id) || !!items.lesson({ id: d.id, lv: 0 }); // livro cuja magia não existe no jogo fica de fora
  const ORB = 12 * 512 + 11; // cada nível do Orb of Summoning, de 0 a 6, ensina uma invocação
  const ammo = d => d.kb === 10 || d.kb === 11, gear = d => d.id >> 9 < 13 && d.part >= 0 && !ammo(d) && !extra(d), plain = d => ({ gear: gear(d), art: d.skill > 0 && d.id >> 9 < 12, top: gear(d) ? 15 : ammo(d) ? 3 : d.id === ORB ? 6 : high(d), low: low(d), pile: d.stack > 1 ? d.stack : 0 });
  // Um item como o painel desenha. O preço é o que o jogo cobra; null: ainda sem preço na versão web.
  const face = (it, cost = 0) => { const d = defs.get(it.id), v = items.view(it), p = plain(d), t = tasks.get(d.id)?.get(it.lv), who = t?.who ?? d.classes, lvs = [...known].filter(k => String(k).startsWith(it.id + ':')).map(k => +k.split(':')[1]); return { id: it.id, lv: it.lv, opt: it.opt, luck: it.luck, skill: it.skill, dur: it.dur, name: d.name, lesson: v.lesson, use: t && [...t.names].join(', '), code: `${d.id >> 9},${d.id & 511}`, w: d.w, h: d.h, model: v.model, pose: v.pose, cls: Math.max(0, who.findIndex(c => c > 0)), who, ...p, top: Math.max(p.top, ...lvs), held: !d.keep && !d.dump, cost, buy: cost || (items.price(it)?.buy ?? null) }; };
  const fresh = (d, more = {}) => ({ id: d.id, lv: 0, opt: 0, luck: 0, skill: SKILLED.has(d.id) ? 1 : 0, dur: d.stack > 1 ? 1 : max(d, more.lv ?? 0), ...more });
  const forms = d => tasks.has(d.id) ? [...tasks.get(d.id).keys()].sort((a, b) => a - b).map(lv => fresh(d, { lv })) : [fresh(d, { lv: low(d) })];
  const sellable = d => starter.offered(d) || known.has(d.id) || extra(d), worth = it => { const b = items.price(it)?.buy; return b > 0; };
  // Um item do pedido, conferido; texto é a recusa. draft: ainda na tela do painel, pode estar sem preço. was: a loja original deste NPC pode ter itens que o painel não oferece.
  function item([, i, lv, opt, luck, skill, dur, cost = 0], npc, draft) {
    const d = defs.get(i); if (!d || !sellable(d)) return 'Este item não pode ser vendido em loja.'; const p = plain(d);
    if (!whole(lv, 0, 15) || (lv > p.top || lv < p.low || tasks.has(i) && !tasks.get(i).has(lv)) && !known.has(i + ':' + lv)) return `${d.name}: este nível não existe em loja.`; if (!whole(opt, 0, 7) || !whole(luck, 0, 1) || !whole(skill, 0, 1) || !whole(dur, 0, 255)) return `${d.name}: valores errados.`; if (!whole(cost, 0, MAX_COST)) return `${d.name}: preço de 0 a 2 bilhões.`;
    const same = first.get(npc)?.flat().find(o => o.it.id === i && o.it.lv === lv && o.it.dur === dur)?.it, it = { id: i, lv, skill: SKILLED.has(i) ? 1 : p.art || same?.skill ? skill : 0, luck: p.gear || same?.luck ? luck : 0, opt: p.gear || same?.opt ? opt : 0, dur: same ? dur : p.pile ? Math.max(1, Math.min(dur, p.pile)) : max(d, lv) };
    const back = items.view(it).sell ?? 0; if (!draft && cost && cost < back) return `${d.name}: o preço não pode ser menor que ${back.toLocaleString('pt-BR')} zen, que é o que o NPC paga por ele. Senão daria para comprar e revender com lucro.`;
    return draft || cost || same || worth(it) ? it : `${d.name}: este item não tem preço no jogo. Defina o preço dele.`;
  }
  function check(npc, tabs) {
    if (!first.has(npc)) return 'NPC desconhecido.'; if (!Array.isArray(tabs) || tabs.length > TABS) return `Até ${TABS} abas.`; const out = [];
    for (const tab of tabs) {
      if (!Array.isArray(tab) || tab.length > COLS * ROWS) return 'Aba inválida.'; const used = new Set(), l = [];
      for (const o of tab) { if (!Array.isArray(o)) return 'Item inválido.'; const it = item(o, npc); if (typeof it === 'string') return it; const { w, h, name } = defs.get(it.id), x = o[0] % COLS, y = Math.floor(o[0] / COLS); if (!whole(o[0], 0, COLS * ROWS - 1) || x + w > COLS || y + h > ROWS) return `${name}: não cabe neste lugar.`; for (let k = 0; k < w * h; k++) { const c = o[0] + k % w + Math.floor(k / w) * COLS; if (used.has(c)) return `${name}: está por cima de outro item.`; used.add(c); } l.push({ place: o[0], it, ...(o[7] && { cost: o[7] }) }); }
      out.push(l);
    }
    return out;
  }
  const pack = tabs => tabs.map(l => l.map(({ place, it, cost }) => [place, it.id, it.lv, it.opt, it.luck, it.skill, it.dur, ...(cost ? [cost] : [])])), put = (npc, tabs) => shops.set(npc, tabs.filter(l => l.length)); // aba vazia não aparece no jogo
  const saved = () => site.set.shops ?? {}; for (const [n, l] of Object.entries(saved())) { const t = check(+n, l); if (typeof t === 'string') console.error(`Loja do NPC ${n} no ajustes.json: ${t} Vale a original.`); else put(+n, t); }
  return {
    traits: plain, isKind: (k, d) => Object.hasOwn(KIND, k) && (!d || KIND[k](d.id >> 9, d, items, tasks)),
    ids: () => [...first.keys()], maps: n => [...where.get(n) ?? []], changed: n => Object.hasOwn(saved(), n), count: n => shops.get(n)?.flat().length ?? 0,
    tabs: n => shops.get(n).map(l => l.map(({ place, it, cost }) => ({ place, ...face(it, cost) }))), check, face,
    set(npc, tabs) { put(npc, tabs); site.save({ shops: { ...saved(), [npc]: pack(tabs) } }); }, reset(npc) { const { [npc]: _, ...rest } = saved(); shops.set(npc, first.get(npc)); site.save({ shops: rest }); },
    look(o, npc) { const it = item(o, npc, true); return typeof it === 'string' ? it : face(it, o[7]); },
    // Item de missão: a recusa de quem não a aceitou, a mesma de pegar do chão.
    refuse(c, npc, tab, place) { const it = shops.get(npc)?.[tab]?.find(s => s.place === place)?.it; return it && tasks.has(it.id) && !quests.wants(c, it) ? 'Só compra este item quem aceitou a missão dele e ainda não o tem.' : ''; },
    // Procura por nome, classe e tipo; do mais simples para o mais forte.
    find(q, cls, kind) { q = q.toLowerCase(); if (q.length < 2 && !Object.hasOwn(KIND, kind)) return []; return [...defs.values()].filter(d => sellable(d) && (d.keep || d.dump || extra(d)) && real(d) && (items.named(d, q) || [...tasks.get(d.id)?.values() ?? []].some(t => [...t.names].some(n => n.toLowerCase().includes(q)))) && (!Object.hasOwn(KIND, kind) || KIND[kind](d.id >> 9, d, items, tasks)) && (cls < 0 || !d.classes.some(c => c) || d.classes[cls] > 0) && (extra(d) || d.id >> 9 === 14 || worth(fresh(d)))).sort((a, b) => a.drop - b.drop || (a.id & 511) - (b.id & 511) || a.id - b.id).slice(0, 60).flatMap(forms).map(it => face(it)).filter(o => cls < 0 || !o.use || o.who[cls] > 0); },
    // Todos os itens que ensinam magia à classe.
    books(cls) { return [...defs.values()].filter(d => items.teaches?.(d.id) && real(d) && sellable(d) && (d.keep || d.dump) && d.classes[cls] > 0).sort((a, b) => a.drop - b.drop || a.id - b.id).flatMap(d => Array.from({ length: d.id === ORB ? 7 : 1 }, (_, lv) => fresh(d, { lv }))).filter(worth).map(it => face(it)); },
    // As peças do mesmo conjunto que a classe veste.
    kit(i, cls) { return [7, 8, 9, 10, 11].map(g => defs.get(g * 512 + (i & 511))).filter(d => d && i >> 9 > 6 && i >> 9 < 12 && sellable(d) && (cls < 0 || d.classes[cls] > 0) && worth(fresh(d))).map(d => face(fresh(d))); },
  };
}
