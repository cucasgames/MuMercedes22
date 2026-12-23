// Itens: fichas do ItemList.xml, valores por nível como em CItem::Convert (zzzitem.cpp) e o conjunto de teste da PoC.
import fs from 'node:fs';
import path from 'node:path';
import { openLang } from '../tools/lang.mjs';
import { loadPrices } from './prices.mjs';
import { BAG, BAG_END, fitsClass, isBag, lacks, mark, refusal } from '../web/rules.js';
const CLASSES = ['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const PLACE = { WeaponRight: 0, WeaponLeft: 1, Helm: 2, Armor: 3, Pants: 4, Gloves: 5, Boots: 6, Wings: 7, Helper: 8, Pendant: 9, RingRight: 10, RingLeft: 11 };
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), id = (g, i) => g * 512 + i;
const text = s => s.replace(/&(quot|apos|lt|gt|amp);/g, (_, e) => ({ quot: '"', apos: "'", lt: '<', gt: '>', amp: '&' })[e]);
const ONE = new Set([id(14, 29), id(14, 100), id(12, 144), id(12, 146), id(14, 51), id(14, 63), id(13, 51), id(14, 216), id(14, 244), id(14, 290)]);

export function loadItems(dataDir, clientData) {
  const xml = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), defs = new Map(), n = v => +v || 0;
  for (const s of xml('Items/ItemList.xml').split('<Section ').slice(1)) {
    const g = +attrs(s.slice(0, s.indexOf('>'))).Index;
    for (const m of s.matchAll(/<Item ([^>]*)\/>/g)) {
      const a = attrs(m[1]); defs.set(id(g, +a.Index), {
        id: id(g, +a.Index), name: text(a.Name), part: +a.Slot, w: +a.Width, h: +a.Height, two: a.TwoHand === '1', ka: n(a.KindA), kb: n(a.KindB), stack: n(a.Overlap), classes: CLASSES.map(c => n(a[c])), model: a.ModelFile,
        dmg: [n(a.DamageMin), n(a.DamageMax)], speed: n(a.AttackSpeed), dump: a.Dump === '1', drop: n(a.DropLevel), pow: n(a.MagicPower), might: n(a.CombatPower), value: g === 14 || (g === 12 && +a.KindB === 56) ? n(a.Money) : 0, buyMoney: (g === 12 && +a.KindB !== 56) || g === 15 ? n(a.Money) : 0, type: n(a.Type), skill: n(a.SkillIndex), noSell: a.SellToNPC !== '1', fix: a.Repair === '1', swap: a.Transaction === '1', keep: a.StoreWarehouse === '1', stall: a.PersonalStore === '1', noValue: a.NonValue === '1', def: n(a.Defense), block: n(a.SuccessfulBlocking), dur: n(a.Durability) + (g < 6 ? n(a.MagicDurability) : 0),
        req: { level: n(a.ReqLevel), str: n(a.ReqStrength), agi: n(a.ReqDexterity), vit: n(a.ReqVitality), ene: n(a.ReqEnergy), cmd: n(a.ReqCommand) },
      });
    }
  }
  // Como o cliente põe cada modelo na casa: deslocamento, giro e escala.
  const pose = new Map(openLang(path.dirname(clientData)).read('itemtrsdata.txt').toString('latin1').split('\n').map(l => l.trim().split(/\s+/).map(Number)).filter(v => v.length >= 7).map(v => [v[0], v.slice(1, 7)]));

  // ItemGetDurability. it traz as marcas: conjunto soma 20 e excelente, 15, menos em asas, brincos e itens de anjo.
  const durability = (d, lv, it) => ONE.has(d.id) || [51, 71, 72].includes(d.kb) ? 1 : Math.min(255, d.dur + ([6, 8].includes(d.type) || [6, 19].includes(d.ka) ? 0 : it?.set ? 20 : it?.exc ? 15 : 0) + (lv < 5 ? lv : lv < 10 ? lv * 2 - 4 : lv * 2 + [-3, -1, 2, 6, 11, 17][Math.min(lv, 15) - 10]));
  const quote = loadPrices(dataDir), price = it => { const d = defs.get(it.id); return quote(d, it, durability(d, it.lv, it)); };
  // Quanto o desgaste tira do item: CItem::Convert e CheckDurabilityState.
  const fade = (dur, max) => dur <= 0 ? 1 : dur < Math.fround(max * Math.fround(.2)) ? .5 : dur < Math.fround(max * Math.fround(.3)) ? .3 : dur < max * .5 ? .2 : 0;
  const grown = (v, lv) => v > 0 ? v + lv * 3 + (lv >= 10 ? (lv - 9) * (lv - 8) / 2 : 0) : 0;
  const level = (d, lv) => !d.req.level ? 0 : d.id === id(13, 10) ? (lv <= 2 ? 20 : 50) : d.req.level + lv * ([23, 26, 27, 28].includes(d.kb) || d.ka === 2 || d.ka === 4 || (d.kb === 43 && d.ka !== 25) ? 4 : d.kb === 24 ? 5 : 0);
  // O que a página precisa saber de um item, já com os números do nível dele.
  const view = it => {
    const d = defs.get(it.id), shield = it.id >> 9 === 6, form = it.id === id(13, 19) ? [id(5, 10), id(0, 19), id(4, 18)][it.lv] : undefined; // arma do Arcanjo: o nível diz se é cajado, espada ou besta (0x014DD9B7)
    return { ...it, name: d.name, part: d.part, w: d.w, h: d.h, two: d.two, ka: d.ka, kb: d.kb, stack: d.stack, sell: d.noSell ? null : price(it)?.sell ?? null, classes: d.classes, model: defs.get(form)?.model ?? d.model, form, pose: pose.get(form ?? it.id) ?? null, speed: d.speed, max: durability(d, it.lv, it),
      dmg: d.dmg.map(v => grown(v, it.lv)), block: grown(d.block, it.lv), def: !d.def ? 0 : shield ? d.def + it.lv : grown(d.def, it.lv), req: { ...d.req, level: level(d, it.lv) } };
  };
  // Poder mágico da arma no nível dela (CItem::Convert); no excelente soma um quarto do valor pelo nível do item.
  const power = it => { const d = defs.get(it.id); if (!d.pow) return 0; return grown(d.pow + (it.exc && d.drop ? Math.trunc(d.pow * 25 / d.drop) + 5 : 0), it.lv); };
  // Desenho de cada carta da 5ª classe: última coluna do particlebook.txt do cliente. Igual ao AbilityCardBook.xml do servidor, conferido carta por carta.
  const icons = new Map(openLang(path.dirname(clientData)).read('particlebook.txt').toString('latin1').split('\n').map(l => l.trim().split(/\s+/).map(Number)).filter(v => v.length >= 21).map(v => [[id(v[0], v[1]), v[2] & 255, v[3] & 255].join(), v[20]]));
  const bag = char => Object.fromEntries(Object.entries(char.items).map(([p, it]) => [p, view(it)]));
  const make = a => { const d = defs.get(id(+(a.Cat ?? 0), +a.Index)); if (!d) return null; const lv = n(a.Level); return { id: d.id, lv, skill: n(a.Skill), luck: n(a.Luck), opt: n(a.Option), dur: n(a.Durability) || durability(d, lv) }; };

  // ---- conjunto de TESTE: no corpo, o StarterInventory.xml (desligado no servidor de verdade); na mochila, o que há nas lojas de Lorencia.
  const starter = xml('Plugins/StarterInventory.xml'), stock = new Map([...starter.matchAll(/<Item ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.ID, a]; }));
  const kits = new Map(starter.split('<Character ').slice(1).map(c => { const h = attrs(c.slice(0, c.indexOf('>'))); return [+h.Class, { zen: n(h.Zen), ruud: n(h.Ruud), wear: attrs(/<Equipment ([^>]*)/.exec(c)?.[1] ?? '') }]; }));
  // Lojas de Lorencia: npc -> abas com itens. Cada item vai para a primeira área livre da grade de 8 x 15, na ordem do arquivo (CShop::InsertItem). Aba vazia não aparece.
  const shops = new Map(); for (const m of xml('ShopList.xml').matchAll(/<Shop ([^>]*)\/>/g)) {
    const a = attrs(m[1]); if (+a.MapNumber !== 0 || +a.NPCIndex < 0 || shops.has(+a.NPCIndex)) continue; const tabs = [];
    for (const body of xml('Shops/' + text(a.FileName)).split('<Tab ').slice(1)) {
      const used = new Uint8Array(120), tab = []; for (const i of body.matchAll(/<Item ([^>]*)\/>/g)) {
        const it = make(attrs(i[1])); if (!it) continue; const { w, h } = defs.get(it.id);
        spot: for (let p = 0; p < 120; p++) { const x = p % 8, y = p >> 3; if (x + w > 8 || y + h > 15) continue; for (let k = 0; k < w * h; k++) if (used[p + k % w + Math.floor(k / w) * 8]) continue spot; for (let k = 0; k < w * h; k++) used[p + k % w + Math.floor(k / w) * 8] = 1; tab.push({ place: p, it }); break; }
      } if (tab.length) tabs.push(tab);
    } shops.set(+a.NPCIndex, tabs);
  }
  const shop = npc => shops.get(npc).flat().map(s => s.it), counter = npc => shops.get(npc).map(tab => tab.map(({ place, it }) => ({ ...view(it), place, buy: price(it)?.buy ?? null })));
  const arms = shop(251), potions = shop(253).filter(i => i.id >= id(14, 0) && i.id <= id(14, 8)); // maçã, poções de vida e de mana e antídoto
  function equip(char) {
    const kit = kits.get(char.cls); char.items = {}; char.zen = kit?.zen ?? 0; char.ruud = kit?.ruud ?? 0;
    for (const [k, p] of Object.entries(PLACE)) {
      const a = stock.get(kit?.wear[k]), it = a && make(a); if (!it) continue; const d = defs.get(it.id); if (!fitsClass(d, char)) continue;
      const to = (p < 2 && d.part >= 0 && d.part < 2) || (p === 11 && d.part === 10) ? p : d.part; // o arquivo troca luvas e botas do Crusader de coluna: vale o lugar do item
      if (to >= 0 && !char.items[to]) char.items[to] = it;
    }
    const usable = it => fitsClass(defs.get(it.id), char) && !Object.keys(lacks(view(it), char)).length;
    for (const it of [arms.find(i => i.id >> 9 < 6 && usable(i)), arms.find(i => i.id >> 9 === 6 && usable(i)), ...potions.filter((i, k) => potions.findIndex(o => o.id === i.id) === k)]) if (it) put(char, it);
  }
  // Primeira área livre da mochila, da esquerda para a direita e de cima para baixo.
  function put(char, it) { const b = bag(char); b[-1] = view(it); for (let p = BAG; p < BAG_END; p++) if (!refusal(b, -1, p, char)) { char.items[p] = { ...it }; return p; } return -1; }
  // Devolve '' e muda de lugar, ou o motivo da recusa.
  function move(char, from, to) { const why = refusal(bag(char), from, to, char); if (!why) { char.items[to] = char.items[from]; delete char.items[from]; } return why; }
  const MAX_ZEN = 2000000000, PILE = new Set([...Array.from({ length: 9 }, (_, i) => id(14, i)), ...Array.from({ length: 6 }, (_, i) => id(14, 35 + i)), id(12, 288)]);
  // Compra (CGBuyRequestRecv): poções entram na primeira pilha com espaço. Devolve '' ou o motivo da recusa.
  function buy(char, npc, tab, place) {
    const s = shops.get(npc)?.[tab]?.find(s => s.place === place); if (!s) return 'Este item não está mais à venda.'; const it = s.it, cost = price(it)?.buy; if (cost === undefined || it.id === id(16, 239)) return 'Este item ainda não pode ser comprado na versão web.';
    if (char.zen < cost) return 'Zen insuficiente.';
    const pile = PILE.has(it.id) && it.dur === 1 ? Object.entries(char.items).find(([p, o]) => isBag(+p) && o.id === it.id && o.lv === it.lv && o.dur + 1 <= defs.get(it.id).stack) : null;
    if (pile) pile[1].dur++; else if (put(char, it) < 0) return 'Não há espaço no inventário.'; char.zen -= cost; return '';
  }
  // Venda (CGSellRequestRecv).
  const KEEP = o => o.id === id(14, 11) || (o.id === id(13, 20) && (o.lv === 1 || o.lv === 2)) || (o.id === id(12, 26) && o.lv >= 1 && o.lv <= 5);
  function sell(char, place) {
    const it = char.items[place]; if (!it || !isBag(place)) return 'Só é possível vender o que está na mochila.'; const gain = view(it).sell; if (gain === null || KEEP(it)) return 'Este item não pode ser vendido aqui.';
    if (char.zen + gain > MAX_ZEN) return 'Você não consegue carregar mais zen.'; delete char.items[place]; char.zen += gain; return '';
  }
  // O que os outros veem: mãos, armadura e asa (casas 0 a 7), com o nível, que decide o brilho. 0xFFFF é vazio.
  const look = char => Array.from({ length: 8 }, (_, p) => [char.items[p]?.id ?? 0xFFFF, mark(char.items[p])]);
  // Comando de teste da PoC: põe o mesmo nível e marca em tudo que está vestido.
  const polish = (char, lv, kind) => { for (let p = 0; p < 8; p++) { const it = char.items[p]; if (it) { it.lv = p === 7 && kind ? it.lv : lv; delete it.exc; delete it.set; if (kind === 'exc') it.exc = 1; if (kind === 'set') it.set = 1; it.dur = durability(defs.get(it.id), it.lv, it); } } };
  return { defs, icons, durability, fade, MAX_ZEN, view, power, bag, equip, put, move, look, polish, shops, counter, price, buy, sell };
}
