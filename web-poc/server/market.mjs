// Loja pessoal e baú de Gremory: GameServer/PersonalStore.cpp, DataServer/PersonalStoreDS.cpp e GremoryCase.xml.
// Cada personagem tem até 20 ofertas de até 5 itens. O que é posto à venda sai da mochila; o que se compra, recebe ou retira vai ao baú de Gremory.
import fs from 'node:fs'; import path from 'node:path'; import { createHash } from 'node:crypto';
import { isBag } from '../web/rules.js';
import { M, tally } from './season.mjs';
export const OFFERS = 20, PER_OFFER = 5, TITLE = 44, CASE_STORE = 150, CASE = 50; // MAX_PSTORE_*: 20, 5 e 45 com o zero final; Gremory: 50 por aba e 150 da loja
const id = (g, i) => g * 512 + i, BLESS = id(14, 13), SOUL = id(14, 14), BOUGHT = 0, PAID = 1, BACK = 2, MAX_JEWELS = 9999, KIND = { store: CASE_STORE, char: CASE };

export function loadMarket(dataDir, { items, players, tell, send, purse, save, mark }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1'), ini = read('Common.ini'), num = k => +new RegExp(`^\\s*${k}\\s*=\\s*([\\d.]+)`, 'm').exec(ini)[1];
  const enabled = /\[PersonalStore\][\s\S]*?^\s*Enable\s*=\s*(\d)/m.exec(ini)[1] === '1', rate = ['Zen', 'Bless', 'Soul'].map(k => num(k + 'TaxRate')), cap = ['Zen', 'Bless', 'Soul'].map(k => num(k + 'MaxTaxValue')), anywhere = num('OnlineNonSafeZoneTrading') === 1;
  const maps = new Set([...read('Map/MapAttribute.xml').matchAll(/<Map [^>]*Number="(\d+)"[^>]*AllowPShopOpen="1"/g)].map(m => +m[1])), clean = read('GremoryCase.xml').replace(/<!--[\s\S]*?-->/g, ''), times = s => new Map([...s.matchAll(/<Use Type="(\d+)" Time="(\d+)"/g)].map(m => [+m[1], +m[2]]));
  const life = times(/<PersonalShop>([\s\S]*?)<\/PersonalShop>/.exec(clean)[1]), prizes = times(/<General>([\s\S]*?)<\/General>/.exec(clean)[1]);
  const tax = (v, k) => v > 0 ? v - Math.min(cap[k], Math.floor(v * rate[k] + .5)) : 0, lit = n => { let c = 0; for (let v = n & 63; v; v >>= 1) c += v & 1; return c; };
  const shop = c => c.stall ??= { title: '', offers: {} }, stackOf = i => Math.max(1, items.defs.get(i).stack || 1), count = (c, i) => { let n = 0; for (const [k, it] of Object.entries(c.items)) if (isBag(+k) && it.id === i) n += stackOf(i) > 1 ? it.dur : 1; return n; };
  function spend(c, i, n) { for (const [k, it] of Object.entries(c.items)) { if (n <= 0) return; if (!isBag(+k) || it.id !== i) continue; const q = stackOf(i) > 1 ? it.dur : 1, took = Math.min(q, n); n -= took; if (took === q) delete c.items[k]; else it.dur -= took; } }

  // ---- baú de Gremory: por personagem, com prazo. kind: store (loja) ou char (prêmios)
  const hold = c => { const now = Date.now(); if (c.case?.l.some(e => e.until <= now)) c.case.l = c.case.l.filter(e => e.until > now); return c.case ??= { next: 1, l: [] }; }, room = (c, kind) => KIND[kind] - hold(c).l.filter(e => e.kind === kind).length;
  const put = (c, kind, why, seconds, goods) => { const b = hold(c); b.l.push({ id: b.next++, kind, why, until: Date.now() + seconds * 1000, ...goods }); };
  const show = p => send(p, { k: 'case', l: hold(p.char).l.map(e => ({ ...e, ...(e.it && { it: items.face(e.it, p.char) }) })) });
  function prize(p, type, its) { if (room(p.char, 'char') < its.length) return false; for (const it of its) put(p.char, 'char', type, prizes.get(type) ?? 3600, { it }); tell(p, 'Um prêmio espera você no baú de Gremory.'); return true; }
  function take(p, n) {
    const b = hold(p.char), i = b.l.findIndex(e => e.id === n), e = b.l[i]; if (!e) return show(p); if (p.trade || p.vault) return tell(p, 'Termine o que está aberto primeiro.');
    if (e.zen) { if (p.char.zen + e.zen > items.MAX_ZEN) return tell(p, 'Você não consegue carregar tanto zen.'); p.char.zen += e.zen; } else if (items.put(p.char, e.it) < 0) return tell(p, 'Não há espaço no inventário.'); b.l.splice(i, 1); save(); purse(p); show(p);
  }

  // ---- ofertas
  const face = o => ({ items: o.items.map(it => items.face(it)), zen: o.zen, bless: o.bless, soul: o.soul, sign: createHash('sha1').update(JSON.stringify(o)).digest('hex').slice(0, 10) }), faces = c => Object.fromEntries(Object.entries(shop(c).offers).map(([k, o]) => [k, face(o)]));
  const own = p => send(p, { k: 'stall', title: shop(p.char).title, offers: faces(p.char), open: !!p.stall }), price = d => { const l = [d.z, d.b, d.s].map(Number); return l.every(Number.isInteger) && l[0] >= 0 && l[0] <= items.MAX_ZEN && l[1] >= 0 && l[1] <= MAX_JEWELS && l[2] >= 0 && l[2] <= MAX_JEWELS && l.some(Boolean) ? { zen: l[0], bless: l[1], soul: l[2] } : null; };
  // O que não pode ser vendido em loja: coluna PersonalStore do ItemList, excelente completo (CanSellInStoreFullExcItem 0) e item com prazo.
  const barred = it => it.until ? 'Item com prazo não pode ser posto à venda.' : it.on ? 'Desça da montaria antes.' : !items.defs.get(it.id).stall ? 'Este item não pode ser posto à venda.' : lit(it.exc ?? 0) >= 6 ? 'Item excelente com todas as opções não pode ser posto à venda.' : it.until ? 'Item com prazo não pode ser posto à venda.' : '';
  function add(p, d) {
    const S = shop(p.char), i = d.i, cost = price(d), l = [...new Set(Array.isArray(d.l) ? d.l : [])]; if (p.stall) return tell(p, 'Feche a loja antes de mudar as ofertas.'); if (!Number.isInteger(i) || i < 0 || i >= OFFERS || S.offers[i]) return own(p); if (!cost) return tell(p, 'Escolha um preço válido.');
    if (!l.length || l.length > PER_OFFER || l.some(k => !Number.isInteger(k) || !isBag(k) || !p.char.items[k])) return tell(p, 'Escolha de 1 a 5 itens da mochila.'); for (const k of l) { const why = barred(p.char.items[k]); if (why) return tell(p, why); }
    S.offers[i] = { items: l.map(k => p.char.items[k]), ...cost }; for (const k of l) delete p.char.items[k]; save(); purse(p); own(p);
  }
  function edit(p, d) { const o = shop(p.char).offers[d.i], cost = price(d); if (p.stall) return tell(p, 'Feche a loja antes de mudar as ofertas.'); if (!o) return own(p); if (!cost) return tell(p, 'Escolha um preço válido.'); Object.assign(o, cost); save(); own(p); }
  function back(p, d) { const S = shop(p.char), o = S.offers[d.i]; if (p.stall) return tell(p, 'Feche a loja antes de mudar as ofertas.'); if (!o) return own(p); if (room(p.char, 'store') < o.items.length) return tell(p, 'O baú de Gremory está cheio.'); for (const it of o.items) put(p.char, 'store', BACK, life.get(BACK), { it }); delete S.offers[d.i]; save(); tell(p, 'A oferta foi para o Baú de Gremory. Abra com a tecla K para pegar o item de volta, em até 7 dias.'); own(p); show(p); }
  function open(p, d) {
    const title = String(d.title ?? '').replace(/[\u0000-\u001f\u007f\ufffd]/g, '').slice(0, TITLE).trim(); if (!enabled) return tell(p, 'As lojas pessoais estão desligadas.'); if (!title) return tell(p, 'Dê um nome à loja.'); if (/[.;~%']/.test(title)) return tell(p, 'O nome da loja não pode ter . ; ~ % ou apóstrofo.'); if (!Object.keys(shop(p.char).offers).length) return tell(p, 'Ponha algum item à venda primeiro.');
    if (p.trade || p.vault || p.duel || p.dead) return tell(p, 'Termine o que está aberto primeiro.'); if (p.zone.event || !maps.has(p.zone.n) || !anywhere && !(p.zone.world.attr(p.x, p.y) & 1)) return tell(p, 'A loja só abre na área segura da cidade.'); shop(p.char).title = title; p.stall = { title }; save(); own(p); mark(p); tell(p, 'Sua loja está aberta. Ela fecha quando você sai do jogo.');
  }
  function shut(p, say = true) { if (!p.stall) return; p.stall = null; if (say) { own(p); mark(p); tell(p, 'Sua loja fechou.'); } }

  // ---- compradores
  const stores = p => [...players.values()].filter(o => o.stall && o !== p), view = (p, name) => { const o = stores(p).find(o => o.name === name); if (!o) { tell(p, 'Essa loja não está aberta.'); return send(p, { k: 'sview', name, offers: null }); } send(p, { k: 'sview', name, title: o.stall.title, offers: faces(o.char) }); };
  const norm = s => String(s).normalize('NFD').replace(/[\u0300-\u036f]/g, '').toLowerCase();
  function search(p, q) { const w = norm(q ?? '').trim(), l = []; for (const o of stores(p)) for (const [i, f] of Object.entries(shop(o.char).offers)) if (!w || f.items.some(it => norm(items.view(it).name).includes(w))) l.push({ name: o.name, i: +i, n: f.items.length, item: items.view(f.items[0]).name, lv: f.items[0].lv, qty: stackOf(f.items[0].id) > 1 ? f.items[0].dur : 1, zen: f.zen, bless: f.bless, soul: f.soul }); send(p, { k: 'swares', q: q ?? '', l: l.slice(0, 200) }); }
  function buy(p, d) {
    const o = stores(p).find(o => o.name === d.name), S = o && shop(o.char), f = S?.offers[d.i]; if (!f) { tell(p, 'Essa oferta não existe mais.'); return view(p, String(d.name)); } if (p.stall) return tell(p, 'Feche a sua loja antes de comprar.'); if (p.trade || p.vault || p.box) return tell(p, 'Termine o que está aberto primeiro.');
    if (face(f).sign !== d.sign) { tell(p, 'A oferta mudou. Confira de novo.'); return view(p, o.name); } if (p.char.zen < f.zen) return tell(p, 'Zen insuficiente.'); if (count(p.char, BLESS) < f.bless) return tell(p, 'Joias da Bênção insuficientes.'); if (count(p.char, SOUL) < f.soul) return tell(p, 'Joias da Alma insuficientes.'); if (room(p.char, 'store') < f.items.length) return tell(p, 'Seu baú de Gremory está cheio.');
    const pay = [tax(f.zen, 0), tax(f.bless, 1), tax(f.soul, 2)], piles = (i, n) => { const s = stackOf(i), l = []; for (; n > 0; n -= s) l.push({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: s > 1 ? Math.min(n, s) : 0 }); return l; }, jewels = [...piles(BLESS, pay[1]), ...piles(SOUL, pay[2])]; if (room(o.char, 'store') < jewels.length + (pay[0] ? 1 : 0)) return tell(p, 'Quem vende não tem espaço para receber.');
    p.char.zen -= f.zen; spend(p.char, BLESS, f.bless); spend(p.char, SOUL, f.soul); delete S.offers[d.i]; for (const it of f.items) put(p.char, 'store', BOUGHT, life.get(BOUGHT), { it }); if (pay[0]) put(o.char, 'store', PAID, life.get(PAID), { zen: pay[0] }); for (const it of jewels) put(o.char, 'store', PAID, life.get(PAID), { it }); save(); purse(p);
    tell(p, 'Compra feita. O item está no seu baú de Gremory.'); tally(p, M.shop, f.items.length); tell(o, `${p.name} comprou da sua loja. O pagamento está no baú de Gremory.`); send(o, { k: 'sold' }); show(p); show(o); if (!Object.keys(S.offers).length) shut(o); else own(o); view(p, o.name);
  }
  return {
    own, open, shut, show, prize, tax, faces, hold, title: p => p.stall?.title ?? '',
    ask(p, d) {
      if (d.k === 'stall') return own(p); if (d.k === 'case') return show(p); if (d.k === 'cget') return take(p, d.i); if (d.k === 'sshut') return shut(p); if (d.k === 'shops') return send(p, { k: 'shops', open: d.open, l: stores(p).map(o => ({ name: o.name, title: o.stall.title })) }); if (d.k === 'swares') return search(p, typeof d.q === 'string' ? d.q.slice(0, 40) : ''); if (d.k === 'sview') return view(p, String(d.name ?? ''));
      if (p.trade) return tell(p, 'Termine a troca primeiro.'); if (d.k === 'sadd') add(p, d); else if (d.k === 'sedit') edit(p, d); else if (d.k === 'sback') back(p, d); else if (d.k === 'sopen') open(p, d); else if (d.k === 'sbuy') buy(p, d);
    },
  };
}
