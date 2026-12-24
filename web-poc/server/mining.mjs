// Mineração: os buracos da Mina de Pandora, a picareta (0,41), os cinco estágios e o prêmio em Jewel of Bless.
// Fontes: MineSystem.cpp (CheckValidationMineState, MineTwinkle, GiveRewardItem, CheckMoveMapWhileMining) e user.cpp:30916 (conserto com Bless).
// Números: MiningSystem.xml e MonsterList.xml (vida e volta de cada buraco). Tempo do gesto: ação 416 do cliente, 46 quadros a 0,29 por passo (0x01642BCF).
import fs from 'node:fs';
import path from 'node:path';
import { bagEnd, BAG } from '../web/rules.js';

const id = (g, i) => g * 512 + i, PICK = id(0, 41), NEEDED = 40, REACH = 3, RATE = .29 * 25, RINGS = 33;
export const DIG_MS = Math.round(43.5 / RATE * 1000), END_MS = Math.round(46 / RATE * 1000); // quando o cliente mostra o resultado, e o fim do gesto
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2].trim()])), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s([^>]*)>`, 'g'))].map(m => attrs(m[1]));

export function loadMining(dataDir, h) { // h: items, players, tell, all, send, purse, save, later, near, nextId, mapName, march
  const { items } = h, clean = t => t.replace(/<!--[\s\S]*?-->/g, '').replace(/^\s*\/\/.*$/gm, ''), xml = clean(fs.readFileSync(path.join(dataDir, 'MiningSystem.xml'), 'latin1')), roll = h.roll ?? (n => Math.floor(Math.random() * n));
  const part = n => new RegExp(`<${n}[\\s>][\\s\\S]*?</${n}>`).exec(xml)?.[0] ?? '', base = +attrs(/<SuccessInfo\s([^>]*)>/.exec(xml)[1]).ChanceStartValue;
  const kinds = new Map(rows(part('SuccessInfo'), 'Twinkle').map(a => [+a.Type, { cost: +a.DurabilityDec, rates: [1, 2, 3, 4, 5].map(i => +a['Rate' + i]) }]));
  const prizes = n => new Map([...part(n).matchAll(/<Twinkle\s([^>]*)>([\s\S]*?)<\/Twinkle>/g)].map(([, a, body]) => { const t = attrs(a); return [`${t.Type}:${t.Stage}`, { n: +t.JewelCount, l: rows(body, 'Reward').flatMap(r => Array.from({ length: +r.ItemCount }, () => ({ id: id(+r.ItemCat, +r.ItemIndex), dur: +r.ItemDurability }))) }]; }));
  const common = prizes('RewardInfo'), pandora = prizes('PandoraRewardInfo'), odds = new Map(rows(part('PandoraSuccessInfo'), 'Twinkle').map(a => [`${a.Type}:${a.Stage}`, +a.Rate]));
  const loud = new Set(rows(part('MapName'), 'Map').map(a => +a.Number)), mends = new Map(rows(part('RepairValue'), 'Repair').map(a => [id(+a.ItemCat, +a.ItemIndex), +a.Value]));
  const back = new Map(rows(clean(fs.readFileSync(path.join(dataDir, 'Monsters/MonsterList.xml'), 'latin1')), 'Monster').filter(a => kinds.has(+a.Index)).map(a => [+a.Index, +a.RegenTime * 1000]));
  // SetTwinklesInfo põe cada buraco na casa exata; Distance é lido e não usado.
  const holes = rows(part('Spot'), 'Spawn').map(a => ({ id: h.nextId(), t: +a.Index, map: +a.MapNumber, x: +a.StartX, y: +a.StartY, stage: 0, who: null, up: true, until: 0 }));
  const of = map => holes.filter(o => o.map === map), here = o => [...h.players.values()].filter(p => p.zone.n === o.map && !p.travel && !p.zone.event), look = o => ({ id: o.id, t: o.t, x: o.x, y: o.y, s: o.up ? o.stage : -1 });
  const show = o => { for (const p of here(o)) h.send(p, { k: 'hole', ...look(o) }); };
  function wake(o) { if (o.up || Date.now() < o.until) return; Object.assign(o, { up: true, stage: 0, who: null }); show(o); }
  // Depois do prêmio ou da falha o buraco some e volta no tempo do MonsterList.
  function shut(o) { Object.assign(o, { up: false, stage: 0, who: null, until: Date.now() + (back.get(o.t) ?? 10000) }); show(o); h.later(back.get(o.t) ?? 10000, () => wake(o)); }
  const pick = p => { const it = p.char.items[0]; return it?.id === PICK ? it : null; }, mine = p => holes.find(o => o.who === p) ?? null;
  function room(c) { // casas livres da mochila
    let used = 0; const end = bagEnd(c); for (const [k, it] of Object.entries(c.items)) if (+k >= BAG && +k < end) { const d = items.defs.get(it.id); used += d.w * d.h; } return end - BAG - used;
  }
  function pay(p, o) { // GiveRewardItem
    const key = `${o.t}:${o.stage}`, rare = odds.has(key) && roll(base) < odds.get(key), prize = (rare ? pandora : common).get(key); if (!prize) return 0;
    let kept = 0; for (const e of prize.l) { const it = { id: e.id, lv: 0, skill: 0, luck: 0, opt: 0, dur: e.dur }; if (items.put(p.char, it) < 0) { (p.char.dug ??= []).push(it); kept++; } }
    if (kept) h.tell(p, 'Nem tudo coube na mochila. O resto chega quando você entrar no jogo com espaço livre.'); // NOSSO: o servidor original largaria a sobra
    if (rare && loud.has(o.map)) h.all(`${p.name} conseguiu ${items.defs.get(prize.l[0].id).name} (${prize.n}) no mapa ${h.mapName(o.map)}!`); // texto 588
    h.save(); h.purse(p); return prize.n;
  }
  // Encerra com o prêmio do estágio: parar, mudar de mapa, morrer ou sair do jogo.
  function settle(p, why) {
    const o = mine(p); if (!o) return 0; const stage = o.stage, n = stage > 0 ? pay(p, o) : 0; clearTimeout(p.dig?.timer); p.dig = null;
    if (n && stage === 5 && why === 'stop') for (const q of here(o)) if (h.near(q, p)) h.send(q, { k: 'rocket', x: p.x, y: p.y });
    h.send(p, { k: 'dug', r: 3, n }); shut(o); return n;
  }
  function refuse(p, o) {
    if (p.dead || p.travel) return 'Agora não.'; if (!pick(p)) return 'Equipe a Pandora Pick para minerar.';
    if (p.vault || p.shop || p.box || p.quest) return 'Feche a janela aberta antes de minerar.'; if ([10, 11].some(k => items.defs.get(p.char.items[k]?.id)?.kb === RINGS)) return 'Não se minera com um anel de transformação.';
    if (p.trade) return 'Não se minera durante uma troca.'; if (p.stall || p.stand) return 'Não se minera com a loja pessoal aberta.'; if (p.bot) return 'Desligue o MU Helper para minerar.';
    if (room(p.char) < NEEDED) return `É preciso ter ${NEEDED} casas livres na mochila para minerar.`;
    if (o.who && o.who !== p) return 'Outro jogador já está minerando aqui.'; const own = mine(p); if (own && own !== o) return 'Você já está minerando em outro lugar.';
    if (pick(p).dur < kinds.get(o.t).cost) return 'A durabilidade da picareta é pouca. Solte uma Jewel of Bless em cima dela para consertar.'; return '';
  }
  function dig(p, o) { // MineTwinkle
    if (!o || o.map !== p.zone.n || p.zone.event || p.dig) return; wake(o); if (!o.up) return;
    const why = refuse(p, o); if (why) { if (why !== 'Agora não.') h.tell(p, why); return; }
    if (Math.max(Math.abs(o.x - p.x), Math.abs(o.y - p.y)) > 1) { if (o.stage > 0 && o.who === p) { if (Math.max(Math.abs(o.x - p.x), Math.abs(o.y - p.y)) > REACH) return void settle(p); } p.toDig = o; if (!h.march(p, o)) p.toDig = null; return; }
    p.toDig = null; h.halt(p); const tool = pick(p), k = kinds.get(o.t); tool.dur -= k.cost; o.who = p; const good = roll(base) < k.rates[o.stage]; if (good) o.stage++;
    h.save(); h.purse(p); const at = { k: 'dig', id: p.id, x: o.x, y: o.y, r: good ? 1 : 0, ms: DIG_MS }; for (const q of here(o)) if (q === p || q.seen.has(p.id)) h.send(q, at); if (good) h.mission?.(p);
    if (!good) o.stage = 0; const stage = o.stage; // na falha, perde-se tudo: quem sair agora não leva nada
    p.dig = { o, timer: h.later(DIG_MS, () => { if (p.dig?.o !== o || o.who !== p) return; if (!good) { h.send(p, { k: 'dug', r: 2, n: 0 }); p.dig = null; return shut(o); }
      show(o); h.send(p, { k: 'dug', r: stage === 5 ? 1 : 0, n: common.get(`${o.t}:${stage}`).n, hole: o.id }); p.dig = null; if (stage === 5) settle(p, 'stop'); }) }; // no quinto estágio não há o que perguntar
  }
  return {
    holes, kinds, common, pandora, of, dig, settle, pick, room, mine, busy: p => !!p.dig || !!mine(p), digging: p => !!p.dig, PICK,
    arrive(p) { if (!p.zone.event) { const l = of(p.zone.n); l.forEach(wake); if (l.length || p.mined) h.send(p, { k: 'holes', l: l.map(look) }); p.mined = l.length > 0; } else if (p.mined) { p.mined = false; h.send(p, { k: 'holes', l: [] }); } },
    greet(p) { const l = p.char.dug; if (!l?.length) return; while (l.length && items.put(p.char, l[0]) >= 0) l.shift(); if (!l.length) delete p.char.dug; h.save(); h.purse(p); h.tell(p, 'O prêmio que faltava da mineração chegou à mochila.'); },
    land(p) { const o = p.toDig; p.toDig = null; if (o && Math.max(Math.abs(o.x - p.x), Math.abs(o.y - p.y)) <= 1) dig(p, o); }, // chegou ao buraco
    step(p) { const o = mine(p); if (o && Math.max(Math.abs(o.x - p.x), Math.abs(o.y - p.y)) > REACH) settle(p); }, // afastou-se demais: encerra. NOSSO: no original o buraco fica preso até a próxima tentativa
    message(p, d) {
      if (d.k === 'mines') { p.mined = true; this.arrive(p); return true; }
      if (d.k === 'mine') { dig(p, holes.find(o => o.id === d.id)); return true; }
      if (d.k === 'minestop') { if (!p.dig) settle(p, 'stop'); return true; } return false;
    },
    // Jewel of Bless largada na picareta: soma 4 à durabilidade, sem passar da original. null: não é o caso.
    mend(p, from, to) {
      const a = p.char.items[from], b = p.char.items[to]; if (!a || b?.id !== PICK || from === to || !mends.has(a.id)) return null; const v = mends.get(a.id);
      if (b.dur + v > items.durability(items.defs.get(PICK), b.lv, b)) return 'A picareta ainda não precisa de conserto.'; b.dur += v; if ((a.dur || 1) > 1) a.dur--; else delete p.char.items[from]; return '';
    }
  };
}
