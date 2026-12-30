// Baú e troca. Baú: CGWarehouseMoneyInOut (protocol.cpp:10869), GetWarehouseUsedHowMuch (GameMain.cpp:555) e as recusas de user.cpp:16050.
// Troca: CGTradeRequestSend em diante (protocol.cpp:7787) e gObjTradeOkButton (user.cpp:17695).
import { BAG, clash, isBag, refusal, total } from '../web/rules.js';
import fs from 'node:fs';
import { vipOf } from './cash.mjs';
import { SMITHS } from './upkeep.mjs';
// Abas do baú (MultiWarehouse do servidor original): cada uma guarda os itens dela; o zen, a senha e a expansão são os mesmos para todas. A primeira é items; as outras, more[1] a more[9].
const MOST = 10, SPACES = JSON.parse(fs.readFileSync(new URL('./vip.json', import.meta.url), 'utf8')).bau, TIER = ['', 'Bronze', 'Silver', 'Gold', 'Platinum'];
if (SPACES?.length !== 5 || SPACES.some((n, i) => !Number.isInteger(n) || n < 1 || n > MOST || n < (SPACES[i - 1] ?? 1))) throw new Error('vip.json: bau são 5 números de 1 a 10, sem diminuir');
export const spaces = (a, now) => SPACES[vipOf(a, now)?.type ?? 0];
export const KEEPER = 240, VAULT = 120, TRADE = 32, MAX_VAULT_ZEN = 1000000000, MAX_TRADE_ZEN = 1000000000, REACH = 2, TRADE_LEVEL = 6; // a segunda página do baú (casas 120 a 239) pede a expansão
const COLS = 8, id = (g, i) => g * 512 + i, whole = n => Number.isInteger(n), sealed = it => it.id === id(14, 11) && it.lv === 13 || it.id === id(12, 26) && it.lv >= 1 && it.lv <= 5 || it.id === id(13, 39);

export function loadStorage({ items, players, tell, send, purse, save, dress, ask, near, sure, guildOf }) {
  const size = it => { const { w, h } = items.defs.get(it.id); return { w, h }; };
  // Uma casa serve quando o item inteiro cabe e não encosta em outro.
  const free = (map, at, it, rows, except = -1) => { const { w, h } = size(it), x = at % COLS, y = Math.floor(at / COLS); if (at < 0 || x + w > COLS || y + h > rows) return false; return !Object.entries(map).some(([k, o]) => +k !== except && clash(x, y, w, h, +k % COLS, Math.floor(k / COLS), size(o).w, size(o).h)); };
  // Casa ocupada por um só item: troca com ele (NOSSO). Devolve onde o outro ficou, ou -1 se nada mudou.
  function swap(map, at, to, rows) {
    const it = map[at], { w, h } = size(it); if (at === to || to < 0 || to % COLS + w > COLS || Math.floor(to / COLS) + h > rows) return -1; const hit = Object.keys(map).filter(k => +k !== at && clash(to % COLS, Math.floor(to / COLS), w, h, +k % COLS, Math.floor(k / COLS), size(map[k]).w, size(map[k]).h)); if (hit.length !== 1) return -1;
    const other = map[hit[0]], rest = { ...map }; delete rest[at]; delete rest[hit[0]]; rest[to] = it; const back = [at, ...Array(rows * COLS).keys()].find(p => !crosses(p, other) && free(rest, p, other, rows)); if (back === undefined) return -1; delete map[at]; delete map[hit[0]]; map[to] = it; map[back] = other; return back;
  }
  const view = map => Object.fromEntries(Object.entries(map).map(([k, it]) => [k, items.face(it)]));

  // ---- baú: um por conta
  const chest = p => p.account.vault ??= { items: {}, zen: 0 };
  // Com a expansão (14,163), uma segunda página de 120 casas; um item não fica entre as duas.
  const PAGE_ROWS = VAULT / COLS, room = v => VAULT * (1 + Math.min(1, v.ext ?? 0)), crosses = (at, it) => { const y = Math.floor(at / COLS); return Math.floor(y / PAGE_ROWS) !== Math.floor((y + size(it).h - 1) / PAGE_ROWS); };
  function fee(p) { const L = p.char.level, v = Math.max(1, Math.trunc(L * L * .1 * .4) + (chest(p).pin ? L * 2 : 0)); return v >= 1000 ? Math.trunc(v / 100) * 100 : v >= 100 ? Math.trunc(v / 10) * 10 : v; }
  const shelf = (v, n) => n ? v.more?.[n] ?? {} : v.items, real = (v, n) => n ? (v.more ??= {})[n] ??= {} : v.items, tidy = v => { for (const n in v.more) if (!Object.keys(v.more[n]).length) delete v.more[n]; if (v.more && !Object.keys(v.more).length) delete v.more; };
  const refresh = p => { const v = chest(p); send(p, { k: 'vault', tab: p.tab ?? 0, tabs: Array.from({ length: MOST }, (_, n) => [n < spaces(p.account) ? 1 : 0, Object.keys(shelf(v, n)).length]), items: view(shelf(v, p.tab ?? 0)), ext: v.ext ?? 0, zen: v.zen, fee: fee(p), pin: !!v.pin, shut: !!v.pin && !p.unlocked, hand: p.hand }); delete p.hand; };
  function open(p, n) { p.vault = n; p.tab = 0; p.unlocked = false; refresh(p); }
  function shut(p, say = true) { if (!p.vault) return; p.vault = null; p.unlocked = false; save(); if (say) send(p, { k: 'vaultbye' }); }
  const shorts = p => `São precisos ${fee(p).toLocaleString('pt-BR')} de zen para tirar algo do baú.`;
  // A taxa sai de quem retira; se faltar, do próprio baú.
  function pay(p, purseZen = p.char.zen, vaultZen = chest(p).zen) { const f = fee(p); if (purseZen - f > 0) return [purseZen - f, vaultZen]; if (vaultZen - f > 0) return [purseZen, vaultZen - f]; return null; }
  const barred = it => it.on || !items.defs.get(it.id).keep && !(it.id === id(14, 21) && it.lv === 3) || sealed(it) || it.id === id(13, 42) || it.id === id(14, 163) || it.id === id(13, 70) && it.dur === 1 || (it.id === id(13, 20) || it.id === id(13, 107)) && it.lv <= 1;
  function vault(p, d) {
    if (d.k === 'vbye') return shut(p, false); if (!p.vault || !near(p, p.vault)) return shut(p); const v = chest(p), c = p.char, done = why => { tidy(v); if (why) tell(p, why); else save(); refresh(p); purse(p); };
    const here = p.tab ?? 0, from = whole(d.tab) && d.tab >= 0 && d.tab < MOST ? d.tab : here, extra = 'Esta aba passou do seu limite: dela só se tira.'; // sem o VIP, o que ficou nas abas a mais não se perde
    if (d.k === 'vtab') { const n = d.n; if (!whole(n) || n < 0 || n >= MOST) return; if (n >= spaces(p.account) && !Object.keys(shelf(v, n)).length) { tell(p, `A aba ${n + 1} é para VIP ${TIER[SPACES.findIndex(k => k > n)] ?? ''} ou maior.`.replace('Platinum ou maior', 'Platinum')); return refresh(p); } p.tab = n; return refresh(p); }
    if (d.k === 'vin') { const it = c.items[d.from]; if (!it || !isBag(d.from) && d.from > 11) return done('Não há item neste lugar.'); if (barred(it)) return done('Este item não pode ser guardado no baú.'); if (!whole(d.at) || d.at >= room(v) || crosses(d.at, it) || !free(shelf(v, here), d.at, it, room(v) / COLS)) return done('Não há espaço neste lugar.'); if (here >= spaces(p.account)) return done(extra); real(v, here)[d.at] = it; delete c.items[d.from]; if (d.from < 12) dress(p, d.from); return done(); }
    if (d.k === 'vmove') { const it = shelf(v, from)[d.at]; if (it && from === here && here < spaces(p.account) && whole(d.to) && d.to < room(v) && !crosses(d.to, it)) { const back = swap(real(v, here), d.at, d.to, room(v) / COLS); if (back >= 0) { p.hand = back; done(); return; } } if (!it || !whole(d.to) || d.to >= room(v) || crosses(d.to, it) || !free(shelf(v, here), d.to, it, room(v) / COLS, from === here ? d.at : -1)) return done('Não há espaço neste lugar.'); if (here >= spaces(p.account)) return done(extra); delete shelf(v, from)[d.at]; real(v, here)[d.to] = it; return done(); }
    if (d.k === 'vout') {
      const it = shelf(v, from)[d.at], paid = pay(p); if (!it) return done('Não há item neste lugar.'); if (v.pin && !p.unlocked) return done('O baú está travado: digite a senha dele.'); if (!paid) return done(shorts(p));
      if (d.to === undefined) { if (items.put(c, it) < 0) return done('Não há espaço no inventário.'); } else { const b = Object.fromEntries(Object.entries(c.items).map(([k, o]) => [k, size(o)])); b[-1] = size(it); if (!isBag(d.to) || refusal(b, -1, d.to, c)) return done('Não há espaço neste lugar.'); c.items[d.to] = it; }
      delete shelf(v, from)[d.at]; [c.zen, v.zen] = paid; return done();
    }
    if (d.k === 'vzen') {
      const n = d.n; if (!whole(n) || n <= 0 || n > MAX_VAULT_ZEN) return done('Valor de zen inválido.');
      if (!d.out) { if (v.zen + n > MAX_VAULT_ZEN) return done('O baú guarda no máximo 1.000.000.000 de zen.'); if (n > c.zen) return done('Zen insuficiente.'); c.zen -= n; v.zen += n; return done(); }
      if (v.pin && !p.unlocked) return done('O baú está travado: digite a senha dele.'); if (n > v.zen) return done('O baú não tem tanto zen.'); if (c.zen + n > items.MAX_ZEN) return done('Você não consegue carregar mais zen.'); const paid = pay(p, c.zen + n, v.zen - n); if (!paid) return done(shorts(p)); [c.zen, v.zen] = paid; return done();
    }
    if (d.k === 'vopen') { p.tries = (p.tries ?? 0) + 1; if (p.tries > 5) return done('Muitas tentativas. Saia e entre de novo.'); if (String(d.pin) !== v.pin) return done('Senha do baú incorreta.'); p.tries = 0; p.unlocked = true; tell(p, 'Baú destravado.'); return done(); }
    if (d.k === 'vpin') { // cria ou tira a senha do baú: pede também a da conta
      const pin = String(d.pin ?? ''), lock = d.on === true; if (lock && (v.pin || !/^\d{4}$/.test(pin))) return done(v.pin ? 'O baú já tem senha.' : 'A senha do baú tem 4 números.'); if (!lock && !v.pin) return done('O baú não tem senha.');
      return void sure(p, String(d.pass ?? '')).then(ok => { if (!ok || !p.vault) return; if (lock) { v.pin = pin; p.unlocked = true; tell(p, 'O baú agora tem senha.'); } else { delete v.pin; tell(p, 'O baú ficou sem senha.'); } done(); }).catch(console.error);
    }
  }

  // ---- troca: os itens ficam na mochila de quem oferece até os dois confirmarem
  const busy = p => p.trade || p.vault || p.shop || p.box || p.quest || p.stall || p.duel || p.dead || p.travel;
  function refuse(p, t) {
    if (total(p.char) < TRADE_LEVEL) return `Só se troca a partir do nível ${TRADE_LEVEL}.`; if (p.zone.event) return 'Não se fazem trocas neste mapa.'; if (busy(p)) return 'Feche o que está aberto antes de trocar.'; if (!t) return 'Ninguém por perto com esse nome.';
    if (t.refusing) return `${t.name} não aceita pedidos.`; if (busy(t) || t.asked) return `${t.name} está ocupado agora.`; return '';
  }
  function invite(p, t) { const why = refuse(p, t); if (why) return tell(p, why); tell(p, `Pedido de troca enviado a ${t.name}.`); ask(p, t, 'trade', 'Troca', `${p.name} quer trocar com você.`); }
  function begin(p, t, ok) { // p pediu e t respondeu
    if (!ok) return tell(p, `${t.name} recusou a troca.`); const why = refuse(p, t); if (why) { tell(p, why); return tell(t, 'A troca não pode começar agora.'); }
    if (!near(p, t, REACH)) { tell(p, 'Cheguem mais perto para trocar.'); return tell(t, 'Cheguem mais perto para trocar.'); } p.trade = { with: t, items: {}, zen: 0, ok: false }; t.trade = { with: p, items: {}, zen: 0, ok: false }; for (const o of [p, t]) report(o);
  }
  function report(p) { const { trade } = p, o = trade.with, side = q => ({ items: Object.fromEntries(Object.entries(q.trade.items).map(([at, from]) => [at, { ...items.face(q.char.items[from], q.char), from: q === p ? from : undefined }])), zen: q.trade.zen, ok: q.trade.ok }); send(p, { k: 'trade', me: side(p), you: { ...side(o), name: o.name, guild: guildOf(o) ?? '', level: total(o.char) } }); }
  function cancel(p, why = 'A troca foi cancelada.') { const t = p.trade?.with; if (!t) return; p.trade = t.trade = null; for (const o of [p, t]) if (players.has(o.id)) { send(o, { k: 'tradebye' }); tell(o, why); } }
  // Mexeu na oferta: as duas confirmações caem.
  const change = p => { const t = p.trade.with; p.trade.ok = t.trade.ok = false; report(p); report(t); };
  const offered = (p, from) => !!p.trade && Object.values(p.trade.items).includes(from);
  const lit = n => { let c = 0; for (let v = n & 63; v; v >>= 1) c += v & 1; return c; }, laid = p => Object.fromEntries(Object.entries(p.trade.items).map(([at, from]) => [at, p.char.items[from]]));
  function trade(p, d) {
    if (!p.trade) return; const T = p.trade, t = T.with; if (d.k === 'tbye') return cancel(p);
    if (d.k === 'tin') {
      const it = p.char.items[d.from]; if (!it || !isBag(d.from)) return tell(p, 'Só se oferece o que está na mochila.'); if (offered(p, d.from)) return; if (it.on) return tell(p, 'Desça da montaria antes.'); if (it.until) return tell(p, 'Item com prazo não pode ser trocado.'); if (!items.defs.get(it.id).swap && !(it.id === id(14, 21) && it.lv === 3) || sealed(it) || it.id === id(13, 38)) return tell(p, 'Este item não pode ser trocado.');
      const map = laid(p), at = whole(d.at) ? d.at : Array.from({ length: TRADE }, (_, i) => i).find(i => free(map, i, it, TRADE / COLS)); if (at === undefined || at >= TRADE || !free(map, at, it, TRADE / COLS)) return tell(p, 'Não há espaço na troca.'); T.items[at] = d.from; return change(p);
    }
    if (d.k === 'tout') { if (T.items[d.at] === undefined) return; delete T.items[d.at]; return change(p); }
    if (d.k === 'tzen') { if (!whole(d.n) || d.n < 0 || d.n > MAX_TRADE_ZEN) return tell(p, 'Valor de zen inválido.'); if (d.n > p.char.zen) return tell(p, 'Zen insuficiente.'); T.zen = d.n; return change(p); }
    if (d.k === 'tok') { T.ok = d.ok === true; if (T.ok && t.trade.ok) return close(p, t); report(p); report(t); }
  }
  // Os dois confirmaram: confere tudo antes de mudar qualquer coisa.
  function close(a, b) {
    const give = p => Object.values(p.trade.items).map(from => p.char.items[from]), A = give(a), B = give(b); if ([...A, ...B].some(it => !it) || a.trade.zen > a.char.zen || b.trade.zen > b.char.zen) return cancel(a);
    if ([...A, ...B].some(it => it.exc && lit(it.exc) >= 6)) return cancel(a, 'Item excelente com todas as opções não pode ser trocado.'); if (a.char.zen - a.trade.zen + b.trade.zen > items.MAX_ZEN || b.char.zen - b.trade.zen + a.trade.zen > items.MAX_ZEN) return cancel(a, 'Uma das partes não consegue carregar tanto zen.');
    const after = (p, get) => { const gone = new Set(Object.values(p.trade.items)), c = { ...p.char, items: Object.fromEntries(Object.entries(p.char.items).filter(([k]) => !gone.has(+k))) }; return get.every(it => items.put(c, it) >= 0) ? c.items : null; }, na = after(a, B), nb = after(b, A);
    if (!na || !nb) return cancel(a, 'A troca foi cancelada: falta espaço na mochila.'); a.char.items = na; b.char.items = nb; const [x, y] = [a.trade.zen, b.trade.zen]; a.char.zen += y - x; b.char.zen += x - y; a.trade = b.trade = null; save(); for (const o of [a, b]) { send(o, { k: 'tradebye', good: true }); tell(o, 'Troca concluída.'); purse(o); }
  }
  // Quem se afasta perde a troca e o baú.
  function step(p) { if (p.vault && !near(p, p.vault)) shut(p); if (p.trade && !near(p, p.trade.with, REACH)) cancel(p, 'A troca foi cancelada: vocês se afastaram.'); }
  const leave = p => { cancel(p); shut(p, false); };
  return { open, shut, vault, fee, chest, invite, begin, trade, cancel, offered, step, leave, smith: n => SMITHS.has(n) };
}
