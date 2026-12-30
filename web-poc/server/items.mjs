// Itens: fichas do ItemList.xml, valores por nível como em CItem::Convert (zzzitem.cpp) e o conjunto de teste da PoC.
import fs from 'node:fs';
import path from 'node:path';
import { openLang } from '../tools/lang.mjs';
import { loadPrices } from './prices.mjs';
import { BAG, bagEnd, fitsClass, isBag, lacks, mark, refusal, swap } from '../web/rules.js';
const CLASSES = ['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const PLACE = { WeaponRight: 0, WeaponLeft: 1, Helm: 2, Armor: 3, Pants: 4, Gloves: 5, Boots: 6, Wings: 7, Helper: 8, Pendant: 9, RingRight: 10, RingLeft: 11 };
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), id = (g, i) => g * 512 + i;
const text = s => s.replace(/&(quot|apos|lt|gt|amp);/g, (_, e) => ({ quot: '"', apos: "'", lt: '<', gt: '>', amp: '&' })[e]);
const ONE = new Set([id(14, 29), id(14, 100), id(12, 144), id(12, 146), id(14, 51), id(14, 63), id(13, 51), id(14, 216), id(14, 244), id(14, 290)]);

const POTION = 51, PILE_MAX = 255; // NOSSO: a pilha de poções vai a 255, a pedido do dono; no ItemList.xml é 50
const CHAOS = { [id(2, 6)]: 15, [id(5, 7)]: 25, [id(4, 6)]: 30 }, WING3 = n => n >= id(12, 36) && n <= id(12, 40) || [id(12, 43), id(12, 50), id(12, 268)].includes(n), WING2 = n => n >= id(12, 3) && n <= id(12, 6) || n === id(13, 30) || n === id(13, 4), LEGEND_SHIELD = [47, 48, 49, 56];
const PART = JSON.parse(fs.readFileSync(new URL('./precos.json', import.meta.url), 'utf8')).magias; if (!Number.isInteger(PART) || PART < 1 || PART > 100) throw new Error('precos.json: magias vai de 1 a 100');
export function loadItems(dataDir, clientData) {
  const xml = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), defs = new Map(), n = v => +v || 0;
  for (const s of xml('Items/ItemList.xml').split('<Section ').slice(1)) {
    const g = +attrs(s.slice(0, s.indexOf('>'))).Index;
    for (const m of s.matchAll(/<Item ([^>]*)\/>/g)) {
      const a = attrs(m[1]); defs.set(id(g, +a.Index), {
        id: id(g, +a.Index), name: text(a.Name), part: +a.Slot, w: +a.Width, h: +a.Height, two: a.TwoHand === '1', ka: n(a.KindA), kb: n(a.KindB), stack: +a.KindB === POTION && n(a.Overlap) === 50 ? PILE_MAX : n(a.Overlap), classes: CLASSES.map(c => n(a[c])), model: a.ModelFile?.replace(/\.+$/, ""), /* "HelmMale162.bmd.": o ponto sobrando só o Windows ignora */
        dmg: [n(a.DamageMin), n(a.DamageMax)], speed: n(a.AttackSpeed), dump: a.Dump === '1', costly: a.ExpensiveItem === '1', drop: n(a.DropLevel), pow: n(a.MagicPower), might: n(a.CombatPower), value: g === 14 || (g === 12 && +a.KindB === 56) ? n(a.Money) : 0, buyMoney: (g === 12 && +a.KindB !== 56) || g === 15 ? n(a.Money) : 0, type: n(a.Type), gives: n(a.SetAttrib), rate: n(a.AttackRate), mdef: n(a.MagicDefense), grade: n(a.LegendaryGrade), edmg: n(a.ElementalDamage), edef: n(a.ElementalDefense), mastery: n(a.MasteryPentagram), skill: n(a.SkillIndex), noSell: a.SellToNPC !== '1', fix: a.Repair === '1', swap: a.Transaction === '1', keep: a.StoreWarehouse === '1', stall: a.PersonalStore === '1', noValue: a.NonValue === '1', def: n(a.Defense), block: n(a.SuccessfulBlocking), dur: n(a.Durability) + (g < 6 ? n(a.MagicDurability) : 0),
        req: { level: n(a.ReqLevel), str: n(a.ReqStrength), agi: n(a.ReqDexterity), vit: n(a.ReqVitality), ene: n(a.ReqEnergy), cmd: n(a.ReqCommand) },
      });
    }
  }
  // Como o cliente põe cada modelo na casa: deslocamento, giro e escala.
  const pose = new Map(openLang(path.dirname(clientData)).read('itemtrsdata.txt').toString('latin1').split('\n').map(l => l.trim().split(/\s+/).map(Number)).filter(v => v.length >= 7).map(v => [v[0], v.slice(1, 7)]));

  // ItemGetDurability. it traz as marcas: conjunto soma 20 e excelente, 15, menos em asas, brincos e itens de anjo.
  const durability = (d, lv, it) => ONE.has(d.id) || [51, 71, 72].includes(d.kb) ? 1 : Math.min(255, d.dur + ([6, 8].includes(d.type) || [6, 19].includes(d.ka) ? 0 : it?.set ? 20 : it?.exc ? 15 : 0) + (lv < 5 ? lv : lv < 10 ? lv * 2 - 4 : lv * 2 + [-3, -1, 2, 6, 11, 17][Math.min(lv, 15) - 10]));
  const tidy = v => v >= 1000 ? Math.floor(v / 100) * 100 : v >= 100 ? Math.floor(v / 10) * 10 : v, quote = loadPrices(dataDir), price = it => { const d = defs.get(it.id), v = api.petPrice?.(it); if (v) return { buy: tidy(v), sell: tidy(v) }; const q = quote(d, it, durability(d, it.lv, it)); return q && api.teaches?.(it.id) ? { buy: tidy(Math.floor(q.buy * PART / 100)), sell: tidy(Math.floor(q.sell * PART / 100)) } : q; }; // NOSSO: magias mais baratas (precos.json), na compra e na venda
  // Quanto o desgaste tira do item: CItem::Convert e CheckDurabilityState.
  const fade = (dur, max) => dur <= 0 ? 1 : dur < Math.fround(max * Math.fround(.2)) ? .5 : dur < Math.fround(max * Math.fround(.3)) ? .3 : dur < max * .5 ? .2 : 0;
  const level = (d, lv) => !d.req.level ? 0 : d.id === id(13, 10) ? (lv <= 2 ? 20 : 50) : d.req.level + lv * ([23, 26, 27, 28].includes(d.kb) || d.ka === 2 || d.ka === 4 || (d.kb === 43 && !d.mastery) ? 4 : d.kb === 24 ? 5 : 0);
  const api = { formula: null }, tri = lv => lv >= 10 ? (lv - 9) * (lv - 8) / 2 : 0, int = Math.trunc, more = (n, lv) => int(api.formula('ExcellentOption', n, lv, lv, lv, lv)) + (lv >= 10 ? int(api.formula('ExcellentOption', n + 1, lv, lv, lv, lv)) : 0);
  // Números de um item com o nível, a excelência, o conjunto e a harmonia: CItem::Convert. formula vem do combate.
  const marks = (it, d) => { const plain = [24, 25, 26, 27, 28, 76, 106].includes(d.kb) || d.id === id(13, 37) || [6, 8].includes(d.type) || [6, 19].includes(d.ka); return { exc: !plain && !!(it.exc || it.ext), set: !!it.set }; };
  function base(it) {
    const d = defs.get(it.id), lv = it.lv, L = d.drop, g = it.id >> 9, { exc, set } = marks(it, d), IL = L + 30, step = lv * 3 + tri(lv), arm = d.ka === 45, wall = LEGEND_SHIELD.includes(d.ka);
    const rise = (v, from, over, plus, up) => v <= 0 ? 0 : v + (set ? (L ? int(from * 25 / L) : 0) + 5 + int(IL / over) + plus : exc ? CHAOS[it.id] ?? (L ? int(from * 25 / L) + 5 : 0) : 0) + (up === undefined ? step : more(up, lv)), magic = (arm || d.ka === 56) && d.kb !== 6 ? 61 : undefined;
    const dmg = [rise(d.dmg[0], d.dmg[0], 40, 5, arm ? 59 : undefined), rise(d.dmg[1], d.dmg[0], 40, 5, arm ? 59 : undefined)], book = g === 5 && d.kb === 14, pow = rise(d.pow, d.pow, 60, 2, magic); let block = !d.block ? 0 : d.block + (set ? (L ? int(d.block * 25 / L) : 0) + 5 + int(IL / 40) + 5 : exc && L ? int(d.block * 25 / L) + 5 : 0) + (wall ? more(67, lv) : step), def = d.def;
    if (def > 0) {
      if (g === 6) { if (!wall) def += lv; if (set) def += int(def * 20 / IL) + 2; if (wall) def += more(65, lv); }
      else {
        if (d.ka === 46) { if (set) def = int(api.formula('ExcellentOption', 72, d.def, d.grade)); else if (it.exc || it.ext) def = int(api.formula('ExcellentOption', 71, d.def)); } else if (set) { def += (L ? int(def * 12 / L) : 0) + int(L / 5) + 4; def += int(def * 3 / IL) + int(IL / 30) + 2; } else if (exc && L) def += int(def * 12 / L) + int(L / 5) + 4;
        if (WING3(it.id)) def += lv * 4 + (lv >= 10 ? lv - 9 : 0); else if (d.ka === 46) def += set ? more(63, lv) : it.exc || it.ext ? more(69, lv) : 0; else def += lv * (WING2(it.id) ? 2 : 3) + tri(lv);
      }
    }
    // As asas somam o nível outra vez no servidor; nas da 4ª e da 5ª classe a defesa sai de outra fórmula.
    const w = it.id - id(12, 0), t9 = lv >= 10 ? lv - 9 : 0; if ([0, 1, 2, 41, 262, 263, 264, 265].includes(w)) def += step; else if (w >= 3 && w <= 6 || [42, 49, 269].includes(w)) def += lv * 2 + tri(lv) + t9; else if (it.id === id(13, 30)) def += lv * 2 + 15 + tri(lv) + t9; else if (w >= 36 && w <= 40 || [43, 50, 270].includes(w)) def += lv * 4 + tri(lv);
    if (d.kb === 76 || d.kb === 106) { const n = d.kb === 76 ? 0 : 2; def = int(api.formula('Wing4th5thDefense', n, lv)) + (lv >= 10 ? int(api.formula('Wing4th5thDefense', n + 1, lv)) : 0); }
    const ease = it.harm ? (it.harm.b ?? 0) * 10 : 0, req = { ...d.req, level: level(d, lv) + (d.req.level && (d.ka === 2 || d.ka === 4) && (it.exc || it.ext || set) && it.id !== id(13, 10) ? 20 : 0) }; if (req.str) req.str = Math.max(0, req.str + ([1, 3, 14, 15, 18].includes(d.ka) && d.type !== 4 ? 5 * (it.opt ?? 0) : 0) - ease); if (req.agi) req.agi = Math.max(0, req.agi - ease);
    return { dmg, block, def, pow: book ? 0 : pow, curse: book ? pow : 0, rate: d.rate + (d.rate && arm ? more(57, lv) : 0), req: api.demand?.(it, req) ?? req };
  }
  // O que a página precisa saber de um item, já com os números do nível dele.
  const view = it => {
    const d = defs.get(it.id), b = base(it), form = it.id === id(13, 19) ? [id(5, 10), id(0, 19), id(4, 18)][it.lv] : undefined; // arma do Arcanjo: o nível diz se é cajado, espada ou besta (0x014DD9B7)
    const lesson = api.lesson?.(it); return { ...it, name: d.name, ...(lesson && { lesson }), part: d.part, w: d.w, h: d.h, two: d.two, ka: d.ka, kb: d.kb, stack: d.stack, sell: d.noSell ? null : price(it)?.sell ?? null, classes: d.classes, model: defs.get(form)?.model ?? d.model, form, pose: pose.get(form ?? it.id) ?? null, speed: d.speed, no: (d.noSell ? 1 : 0) | (d.swap ? 0 : 2) | (d.keep ? 0 : 4) | (d.dump ? 0 : 8) || undefined, max: durability(d, it.lv, it),
      dmg: b.dmg, block: b.block, def: b.def, pow: b.pow || b.curse, req: b.req, ...(it.pent && { pent: it.pent.map(e => typeof e === 'object' && e ? { ...e, view: face(e) } : e) }), ...(it.core && { core: { ...it.core, lines: api.coreLines?.(it.core) ?? [], view: view({ skill: 0, luck: 0, opt: 0, dur: 1, ...it.core }) } }) };
  };
  const power = it => { const b = base(it); return b.pow || b.curse; };
  // Desenho de cada carta da 5ª classe: última coluna do particlebook.txt do cliente. Igual ao AbilityCardBook.xml do servidor, conferido carta por carta.
  const icons = new Map(openLang(path.dirname(clientData)).read('particlebook.txt').toString('latin1').split('\n').map(l => l.trim().split(/\s+/).map(Number)).filter(v => v.length >= 21).map(v => [[id(v[0], v[1]), v[2] & 255, v[3] & 255].join(), v[20]]));
  // Com a dica pronta para a página. who: quem olha, para os valores que dependem do nível e do conjunto vestido.
  const face = (it, who) => { const v = view(it), t = api.tips?.(it, who), s = api.title?.(it); if (t?.length) v.tips = t; if (s) v.name = `${s} ${v.name}`; return v; };
  const seen = char => Object.fromEntries(Object.entries(char.items).map(([p, it]) => [p, view(it)])); // sem as dicas, para conferir lugar e requisitos
  const bag = char => Object.fromEntries(Object.entries(char.items).map(([p, it]) => [p, face(it, char)]));
  const make = a => { const d = defs.get(id(+(a.Cat ?? 0), +a.Index)); if (!d) return null; const lv = n(a.Level); return whole({ id: d.id, lv, skill: n(a.Skill), luck: n(a.Luck), opt: n(a.Option), dur: n(a.Durability) || durability(d, lv) }); };

  // ---- conjunto de TESTE: no corpo, o StarterInventory.xml (desligado no servidor de verdade); na mochila, o que há nas lojas de Lorencia.
  const starter = xml('Plugins/StarterInventory.xml'), stock = new Map([...starter.matchAll(/<Item ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.ID, a]; }));
  for (const a of stock.values()) { const d = defs.get(id(+a.Cat, +a.Index)); if (d && d.part >= 2 && d.part <= 6) d.noSell = false; } // NOSSO, pedido do dono: as armaduras do kit antigo se vendem ao NPC, pelo preço normal. O original marca SellToNPC=0; baú, troca e chão seguem presos.
  const kits = new Map(starter.split('<Character ').slice(1).map(c => { const h = attrs(c.slice(0, c.indexOf('>'))); return [+h.Class, { zen: n(h.Zen), ruud: n(h.Ruud), wear: attrs(/<Equipment ([^>]*)/.exec(c)?.[1] ?? '') }]; }));
  // Lojas de todos os mapas (o mesmo NPC tem sempre a mesma loja; as do Battle Core ficam de fora): npc -> abas com itens. Cada item vai para a primeira área livre da grade de 8 x 15, na ordem do arquivo (CShop::InsertItem). Aba vazia não aparece.
  const shops = new Map(); for (const m of xml('ShopList.xml').matchAll(/<Shop ([^>]*)\/>/g)) {
    const a = attrs(m[1]); if (+a.BattleCore === 1 || +a.NPCIndex < 0 || shops.has(+a.NPCIndex)) continue; const tabs = [];
    for (const body of xml('Shops/' + text(a.FileName)).split('<Tab ').slice(1)) {
      const used = new Uint8Array(120), tab = []; for (const i of body.matchAll(/<Item ([^>]*)\/>/g)) {
        const it = make(attrs(i[1])); if (!it) continue; const { w, h } = defs.get(it.id);
        spot: for (let p = 0; p < 120; p++) { const x = p % 8, y = p >> 3; if (x + w > 8 || y + h > 15) continue; for (let k = 0; k < w * h; k++) if (used[p + k % w + Math.floor(k / w) * 8]) continue spot; for (let k = 0; k < w * h; k++) used[p + k % w + Math.floor(k / w) * 8] = 1; tab.push({ place: p, it }); break; }
      } if (tab.length) tabs.push(tab);
    } shops.set(+a.NPCIndex, tabs);
  }
  const shop = npc => shops.get(npc).flat().map(s => s.it), counter = npc => shops.get(npc).map(tab => tab.map(({ place, it, cost }) => ({ ...view(it), place, buy: cost ?? price(it)?.buy ?? null }))); // cost: preço próprio, do painel
  const arms = shop(251), potions = shop(253).filter(i => i.id >= id(14, 0) && i.id <= id(14, 8)); // maçã, poções de vida e de mana e antídoto
  function equip(char) { // só no modo de teste, neste computador; no jogo publicado vale o starter.mjs
    const kit = kits.get(char.cls); char.items = {}; char.zen = kit?.zen ?? 0; char.ruud = kit?.ruud ?? 0;
    for (const [k, p] of Object.entries(PLACE)) {
      const a = stock.get(kit?.wear[k]), it = a && make(a); if (!it) continue; const d = defs.get(it.id); if (!fitsClass(d, char)) continue;
      const to = (p < 2 && d.part >= 0 && d.part < 2) || (p === 11 && d.part === 10) ? p : d.part; // o arquivo troca luvas e botas do Crusader de coluna: vale o lugar do item
      if (to >= 0 && !char.items[to]) char.items[to] = it;
    }
    const usable = it => fitsClass(defs.get(it.id), char) && !Object.keys(lacks(view(it), char)).length;
    const bare = arms.map(i => ({ ...i, opt: 0 })); // sem a opção, que pede 5 de força por ponto
    for (const it of [bare.find(i => i.id >> 9 < 6 && usable(i)), bare.find(i => i.id >> 9 === 6 && usable(i)), ...potions.filter((i, k) => potions.findIndex(o => o.id === i.id) === k)]) if (it) put(char, it);
  }
  // Primeira área livre da mochila, da esquerda para a direita e de cima para baixo.
  // O que empilha vale ao menos 1: a queda gravava joias com quantidade 0, que sumiam ao juntar. heal acerta as que já estão em mochilas e baús.
  function whole(it) { if (defs.get(it.id)?.stack > 0 && !(it.dur >= 1)) it.dur = 1; return it; }
  function heal(o) { let n = 0; if (!o || typeof o !== 'object') return n; if (Number.isInteger(o.id) && 'lv' in o && 'dur' in o) { const was = o.dur; whole(o); return +(o.dur !== was); } for (const k in o) n += heal(o[k]); return n; }
  function put(char, it) { if (api.own?.(it.id)) return api.stash(char, it); const b = seen(char); b[-1] = view(it); for (let p = BAG; p < bagEnd(char); p++) if (!refusal(b, -1, p, char)) { char.items[p] = whole({ ...it }); return p; } return -1; }
  // Devolve '' e muda de lugar, ou o motivo da recusa.
  function move(char, from, to) { const why = refusal(seen(char), from, to, char); if (!why) { char.items[to] = char.items[from]; delete char.items[from]; } return why; }
  // Casa ocupada: troca com o item que está lá. Devolve a casa em que o outro ficou, ou -1 se nada mudou.
  function trade(char, from, to) { const t = swap(seen(char), from, to, char); if (!t) return -1; const a = char.items[from], b = char.items[t.at]; delete char.items[from]; delete char.items[t.at]; char.items[to] = a; char.items[t.back] = b; return t.back; }
  const MAX_ZEN = 2000000000, PILE = new Set([...Array.from({ length: 9 }, (_, i) => id(14, i)), ...Array.from({ length: 6 }, (_, i) => id(14, 35 + i)), id(12, 288)]);
  // Compra (CGBuyRequestRecv): poções entram na primeira pilha com espaço. Devolve '' ou o motivo da recusa.
  function buy(char, npc, tab, place, levy = () => 0, collect = () => {}) {
    const s = shops.get(npc)?.[tab]?.find(s => s.place === place); if (!s) return 'Este item não está mais à venda.'; const it = s.it, cost = s.cost ?? price(it)?.buy; if (cost === undefined) return 'Este item ainda não pode ser comprado na versão web.';
    const tax = levy(cost); if (char.zen < cost + tax) return 'Zen insuficiente.';
    const pile = PILE.has(it.id) && it.dur === 1 ? Object.entries(char.items).find(([p, o]) => isBag(+p) && o.id === it.id && o.lv === it.lv && o.dur + 1 <= defs.get(it.id).stack) : null;
    if (pile) pile[1].dur++; else if (put(char, api.breed?.(it) ?? it) < 0) return 'Não há espaço no inventário.'; char.zen -= cost + tax; collect(tax); return '';
  }
  // Venda (CGSellRequestRecv).
  const KEEP = o => o.id === id(14, 11) || (o.id === id(13, 20) && (o.lv === 1 || o.lv === 2)) || (o.id === id(12, 26) && o.lv >= 1 && o.lv <= 5);
  function sell(char, place) {
    const it = char.items[place]; if (!it || !isBag(place)) return 'Só é possível vender o que está na mochila.'; if (it.on) return 'Desça da montaria antes.'; const gain = view(it).sell; if (gain === null || KEEP(it) || it.until) return 'Este item não pode ser vendido aqui.';
    if (char.zen + gain > MAX_ZEN) return 'Você não consegue carregar mais zen.'; delete char.items[place]; char.zen += gain; return '';
  }
  // O que os outros veem: mãos, armadura e asa (casas 0 a 7), com o nível, que decide o brilho. 0xFFFF é vazio.
  const look = char => Array.from({ length: 8 }, (_, p) => [char.items[p]?.id ?? 0xFFFF, mark(char.items[p])]);
  // Comando de teste da PoC: põe o mesmo nível e marca em tudo que está vestido.
  const polish = (char, lv, kind) => { for (let p = 0; p < 8; p++) { const it = char.items[p]; if (it) { it.lv = p === 7 && kind ? it.lv : lv; delete it.exc; delete it.set; delete it.ext; if (kind === 'exc') it.exc = 1; if (kind === 'set') it.set = 5; it.dur = durability(defs.get(it.id), it.lv, it); } } };
  return Object.assign(api, { defs, icons, base, make, face, durability, fade, MAX_ZEN, view, power, bag, equip, put, whole, heal, move, trade, look, polish, shops, counter, price, buy, sell });
}
