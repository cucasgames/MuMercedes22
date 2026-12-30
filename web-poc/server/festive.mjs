// Bolsas de temporada: cerejeiras e bordo (CherryBlossomMix e MapleLeafMix, ChaosBox.cpp), moedas da sorte (CGReqLuckyCoinTrade, protocol.cpp),
// vila do Papai Noel (NpcTalk.cpp, Event.cpp e Common.ini) e anéis do guerreiro (CGItemDropRequest, protocol.cpp).
import fs from 'node:fs'; import path from 'node:path';
const id = (g, i) => g * 512 + i, attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
export const SPIRIT = 450, FOLIAGE = 873 /* ESTIMADO: a mesma troca, que já inclui as folhas de bordo */, SANTA = 465, SNOWMAN = 467, VILLAGE = 62;
const INVITE = id(13, 66), RING = id(13, 20), COIN = id(14, 100), LEAF = id(14, 504), HOME = 22, DOOR = { map: VILLAGE, x: 220, y: 20, dir: 1 }, LEAST = 15;
export function loadFestive(dataDir, { items, drops, live, tell, send, room, ask, travel, spot, buffs, refresh, toss, purse, save, now = () => Date.now() }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'utf8'), common = (t => k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(t); if (!m) throw new Error('Falta em Common.ini: ' + k); return +m[1]; })(read('Common.ini'));
  // O número da bolsa de evento e o arquivo dela: ItemBagScript.lua.
  const bags = new Map([...read('Scripts/ItemBags/ItemBagScript.lua').matchAll(/^[ \t]*ItemBag\.Add\(BAG_EVENT,\s*(\d+),\s*0,\s*'([^']+)'\)/gm)].map(m => [+m[1], m[2]])), file = n => { if (!bags.has(n)) throw new Error('Falta a bolsa de evento ' + n); return bags.get(n); };
  const mixes = [...read('CherryBlossomMix.xml').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Mix ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => ({ item: id(+a.ItemCat, +a.ItemIndex), n: +a.ItemCount, bag: file(+a.EventBagID) })); mixes.push({ item: LEAF, n: 50, bag: file(82) });
  const coins = { item: COIN, n: common('ExchangeCount'), bag: file(22) }, name = i => items.defs.get(i).name, size = it => Math.max(1, it.dur);

  // ---- trocas com o espírito das cerejeiras: sem zen e sem falha. O que se troca fica no inventário de evento. NOSSO: uma lista no lugar da caixa de combinar.
  // As moedas entram na mesma lista porque o Delgado (NPC 478) não aparece em nenhum mapa.
  const swaps = [...mixes, coins], pile = (c, i) => Object.entries(c.pocket ?? {}).filter(([, it]) => it.id === i), have = (c, i) => pile(c, i).reduce((s, [, it]) => s + size(it), 0);
  function page(p, npc) {
    p.desk = { m: npc, own: true, l: swaps.map(m => () => { swap(p, m); page(p, npc); }) };
    send(p, { k: 'castle', head: 'Devias', title: 'Espírito das Cerejeiras', text: 'Traga ramos de cerejeira, folhas de bordo ou moedas da sorte. Cada troca dá um prêmio.', l: swaps.map(m => `${name(m.item)}: ${have(p.char, m.item)} de ${m.n}`) });
  }
  function swap(p, m) {
    const c = p.char; if (have(c, m.item) < m.n) return tell(p, `São ${m.n} ${name(m.item)}. Você tem ${have(c, m.item)}.`); if (!room(c, 4, 4)) return tell(p, 'Deixe um espaço de 4 por 4 livre no inventário.');
    let got = null; for (let i = 0; i < 50 && !got; i++) got = drops.bag(m.bag, c, p.zone.n).find(o => o.it); if (!got) return tell(p, 'Não saiu nada: tente de novo.'); let need = m.n;
    for (const [k, it] of pile(c, m.item)) { const q = Math.min(need, size(it)); need -= q; if (q === size(it)) delete c.pocket[k]; else it.dur -= q; if (!need) break; }
    if (items.put(c, got.it) < 0) toss(p, got); save(); purse(p); tell(p, `Você ganhou: ${name(got.it.id)}.`);
  }

  // ---- vila do Papai Noel
  const value = k => [common(`SantaBuff${k}Value`), common(`SantaBuff${k}Time`)], GIFTS = { 468: [94, 'Damage', ['min', 'max', 'mag', 'curse'], v => `Ataque e magia +${v}`], 469: [95, 'Defense', ['def'], v => `Defesa +${v}`], 472: [92, 'Life', ['life'], v => `Vida máxima +${v}`], 473: [93, 'Mana', ['mana'], v => `Mana máxima +${v}`], 474: [96, 'AttackSpeed', ['pace'], v => `Velocidade de ataque +${v}`], 475: [97, 'AGRecovery', ['agBack'], v => `Recuperação de AG +${v}`] };
  const byBuff = new Map(Object.values(GIFTS).map(([n, k, keys]) => [n, { keys, v: value(k)[0] }])), FIRST = common('SantaClause1stPrizeMaxVisit'), SECOND = common('SantaClause2ndPrizeMaxVisit');
  // O que as renas dão fica na ficha com o prazo e soma como os selos.
  const kept = new Map(); function sum(c) {
    const t = now(), on = Object.keys(c.noel?.buffs ?? {}).filter(n => c.noel.buffs[n] > t); if (!on.length) return null; const key = on.join(); if (!kept.has(key)) { const s = {}; for (const n of on) for (const k of byBuff.get(+n).keys) s[k] = (s[k] ?? 0) + byBuff.get(+n).v; kept.set(key, s); } return kept.get(key);
  }
  function wake(p) { const l = p.char.noel?.buffs ?? {}, t = now(); for (const n in l) if (l[n] > t) { buffs.drop(p, +n); buffs.give(p, +n, (l[n] - t) / 1000); } else delete l[n]; }
  let next = 0; function tick(players, t = now()) { if (t < next) return; next = t + 1000; for (const p of players.values()) { const l = p.char.noel?.buffs; if (!l || !Object.values(l).some(v => v <= t)) continue; for (const n in l) if (l[n] <= t) delete l[n]; save(); refresh(p); } }
  // Cada chegada vale um presente ("You can click only once"). NOSSO: o original não marca a chegada. A conta guarda quantos já recebeu.
  function gift(p) {
    const c = p.char, o = c.noel ??= {}; if (!o.open) return tell(p, 'Papai Noel: cada visita vale um presente. Volte com outro convite!'); delete o.open; const n = p.account.noel ?? 0; p.account.noel = n + 1;
    for (const g of drops.bag(file(n < FIRST ? 16 : n < SECOND ? 17 : 18), c, p.zone.n)) toss(p, g); save(); tell(p, 'Papai Noel: bem-vindo à vila! Seu presente está no chão, perto de você.');
  }
  function talk(p, npc) {
    const n = npc.type - 256; if (n === SPIRIT || n === FOLIAGE) { page(p, npc); return true; } if (n === SANTA) { gift(p); return true; }
    if (n === SNOWMAN) { ask(p, p, 'noel', 'Boneco de Neve', 'Quer voltar para Devias?'); return true; }
    if (n === 470 || n === 471) { refresh(p, n === 470 ? 'hp' : 'mp'); tell(p, n === 470 ? 'Vida recuperada.' : 'Mana recuperada.'); return true; }
    const g = GIFTS[n]; if (!g) return false; const [v, secs] = value(g[1]), o = p.char.noel ??= {}; (o.buffs ??= {})[g[0]] = now() + secs * 1000; save(); wake(p); refresh(p); tell(p, `${g[3](v)} por ${secs / 60} minutos.`); return true;
  }
  const answer = (p, yes) => { if (yes && p.zone.n === VILLAGE && !p.dead) travel(p, spot(HOME)); };
  const day = () => new Date(now()).toLocaleDateString('sv');
  // NOSSO: nenhum arquivo entrega o convite; com o evento ligado, cada personagem de nível 15 ou mais recebe um por dia ao entrar.
  function enter(p) { wake(p); const c = p.char, o = c.noel ?? {}; if (!live('natal') || c.level < LEAST || o.day === day()) return; if (items.put(c, { id: INVITE, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }) < 0) return tell(p, 'Há um convite do Papai Noel para você: libere espaço na mochila e entre de novo.'); (c.noel ??= {}).day = day(); save(); purse(p); tell(p, 'Você ganhou um convite para a vila do Papai Noel. Clique nele com o botão direito.'); }
  // Convite: botão direito. Devolve true quando o item é daqui.
  function use(p, from) {
    const c = p.char, it = c.items[from]; if (it?.id !== INVITE) return false; if (p.trade || p.vault || p.stall || p.shop || p.dead || p.travel || p.zone.event) { tell(p, 'Agora não.'); return true; } if (c.level < LEAST) { tell(p, `Só a partir do nível ${LEAST}.`); return true; }
    if (--it.dur <= 0) delete c.items[from]; (c.noel ??= {}).open = 1; save(); purse(p); travel(p, { ...DOOR }); return true;
  }

  // ---- anéis do guerreiro: largar no chão o 13,20 +1 no nível 40 ou o +2 no 80. undefined: não é um deles; texto: recusa; '': abriu.
  function ring(p, from) {
    const it = p.char.items[from], n = it?.id === RING ? [0, 40, 80][it.lv] : 0; if (!n) return undefined; if (p.char.level < n) return `Este anel se abre a partir do nível ${n}.`;
    delete p.char.items[from]; for (const o of drops.bag(file(18 + it.lv), p.char, p.zone.n)) toss(p, o); return '';
  }
  return { mixes, coins, swaps, have, swap, bags, talk, answer, use, enter, ring, sum, wake, tick, gift };
}
