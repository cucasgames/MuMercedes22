// Itens: fichas do ItemList.xml, valores por nível como em CItem::Convert (zzzitem.cpp) e o conjunto de teste da PoC.
import fs from 'node:fs';
import path from 'node:path';
import { openLang } from '../tools/lang.mjs';
import { BAG, BAG_END, fitsClass, lacks, refusal } from '../web/rules.js';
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
        dmg: [n(a.DamageMin), n(a.DamageMax)], speed: n(a.AttackSpeed), def: n(a.Defense), block: n(a.SuccessfulBlocking), dur: n(a.Durability) + (g < 6 ? n(a.MagicDurability) : 0),
        req: { level: n(a.ReqLevel), str: n(a.ReqStrength), agi: n(a.ReqDexterity), vit: n(a.ReqVitality), ene: n(a.ReqEnergy), cmd: n(a.ReqCommand) },
      });
    }
  }
  // Como o cliente põe cada modelo na casa: deslocamento, giro e escala.
  const pose = new Map(openLang(path.dirname(clientData)).read('itemtrsdata.txt').toString('latin1').split('\n').map(l => l.trim().split(/\s+/).map(Number)).filter(v => v.length >= 7).map(v => [v[0], v.slice(1, 7)]));

  // ItemGetDurability, sem os itens excelentes e de conjunto.
  const durability = (d, lv) => ONE.has(d.id) || [51, 71, 72].includes(d.kb) ? 1 : Math.min(255, d.dur + (lv < 5 ? lv : lv < 10 ? lv * 2 - 4 : lv * 2 + [-3, -1, 2, 6, 11, 17][Math.min(lv, 15) - 10]));
  const grown = (v, lv) => v > 0 ? v + lv * 3 + (lv >= 10 ? (lv - 9) * (lv - 8) / 2 : 0) : 0;
  const level = (d, lv) => !d.req.level ? 0 : d.id === id(13, 10) ? (lv <= 2 ? 20 : 50) : d.req.level + lv * ([23, 26, 27, 28].includes(d.kb) || d.ka === 2 || d.ka === 4 || (d.kb === 43 && d.ka !== 25) ? 4 : d.kb === 24 ? 5 : 0);
  // O que a página precisa saber de um item, já com os números do nível dele.
  const view = it => {
    const d = defs.get(it.id), shield = it.id >> 9 === 6;
    return { ...it, name: d.name, part: d.part, w: d.w, h: d.h, two: d.two, ka: d.ka, kb: d.kb, stack: d.stack, classes: d.classes, model: d.model, pose: pose.get(it.id) ?? null, speed: d.speed, max: durability(d, it.lv),
      dmg: d.dmg.map(v => grown(v, it.lv)), block: grown(d.block, it.lv), def: !d.def ? 0 : shield ? d.def + it.lv : grown(d.def, it.lv), req: { ...d.req, level: level(d, it.lv) } };
  };
  const bag = char => Object.fromEntries(Object.entries(char.items).map(([p, it]) => [p, view(it)]));
  const make = a => { const d = defs.get(id(+(a.Cat ?? 0), +a.Index)); if (!d) return null; const lv = n(a.Level); return { id: d.id, lv, skill: n(a.Skill), luck: n(a.Luck), opt: n(a.Option), dur: n(a.Durability) || durability(d, lv) }; };

  // ---- conjunto de TESTE: no corpo, o StarterInventory.xml (desligado no servidor de verdade); na mochila, o que há nas lojas de Lorencia.
  const starter = xml('Plugins/StarterInventory.xml'), stock = new Map([...starter.matchAll(/<Item ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.ID, a]; }));
  const kits = new Map(starter.split('<Character ').slice(1).map(c => { const h = attrs(c.slice(0, c.indexOf('>'))); return [+h.Class, { zen: n(h.Zen), ruud: n(h.Ruud), wear: attrs(/<Equipment ([^>]*)/.exec(c)?.[1] ?? '') }]; }));
  const shop = npc => { const s = [...xml('ShopList.xml').matchAll(/<Shop ([^>]*)\/>/g)].map(m => attrs(m[1])).find(a => +a.NPCIndex === npc && +a.MapNumber === 0); return [...xml('Shops/' + text(s.FileName)).matchAll(/<Item ([^>]*)\/>/g)].map(m => make(attrs(m[1]))).filter(Boolean); };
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
  // O que os outros veem: mãos, armadura e asa (casas 0 a 7), com o nível, que decide o brilho. 0xFFFF é vazio.
  const look = char => Array.from({ length: 8 }, (_, p) => [char.items[p]?.id ?? 0xFFFF, char.items[p]?.lv ?? 0]);
  return { defs, view, bag, equip, put, move, look };
}
