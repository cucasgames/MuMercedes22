// Banco de itens: ItemBankMng.cpp e Plugins/ItemBank.xml. Seis bancos por personagem para joias; cada um tem casas, moeda de compra e comissão de saque.
import fs from 'node:fs'; import path from 'node:path'; import { isBag } from '../web/rules.js';
const ZEN = 0, WCOIN = 1, GOBLIN = 2, RUUD = 3, FREE = -1, COINS = ['zen', 'WCoin', 'Goblin Points', 'Ruud'];
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), color = s => (s ?? '255;255;255').split(';').map(Number);

// h: items, tell, send, save, purse, coins(conta) { wcoin, goblin }, busy(p)
export function loadBank(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Plugins/ItemBank.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), on = /<ItemBank[^>]*Enable="1"/.test(xml), { items } = h;
  const banks = [...xml.matchAll(/<Bank (Enable=[^>]*)>([\s\S]*?)<\/Bank>/g)].map(([, a, body]) => { const o = attrs(a), w = attrs(/<Withdraw ([^>]*)\/>/.exec(body)[1]); return { on: o.Enable === '1', type: +o.Type, id: +o.ItemCat * 512 + +o.ItemIndex, lv: +o.ItemLevel, base: +o.BaseMaxItemCount, coin: +o.PurchaseCoinType, price: +o.PurchasePrice, color: color(o.TextColor), fee: +w.CommissionCoinType === FREE ? null : { coin: +w.CommissionCoinType, price: +w.CommissionValue }, ups: [...body.matchAll(/<Upgrade ([^>]*)\/>/g)].map(m => attrs(m[1])).map(u => ({ lv: +u.Level, max: +u.MaxItemCount, coin: +u.CoinType, price: +u.Price, color: color(u.TextColor) })) }; }).filter(b => b.on);
  const kind = t => banks.find(b => b.type === t), room = (b, lv) => lv ? b.ups.find(u => u.lv === lv)?.max ?? 0 : b.base, hold = c => c.bank ??= {}, name = b => `${items.defs.get(b.id).name} (${['Z', 'W', 'G', 'R'][b.fee?.coin ?? b.coin] ?? 'Z'})`;
  const has = (p, coin, n) => coin === FREE || (coin === ZEN ? p.char.zen ?? 0 : coin === RUUD ? p.char.ruud ?? 0 : h.coins(p.account)[coin === WCOIN ? 'wcoin' : 'goblin']) >= n;
  const pay = (p, coin, n) => { if (coin === ZEN) p.char.zen -= n; else if (coin === RUUD) p.char.ruud -= n; else if (coin !== FREE) h.coins(p.account)[coin === WCOIN ? 'wcoin' : 'goblin'] -= n; };
  const pile = b => Math.max(1, items.defs.get(b.id).stack || 1), units = (it, s) => s > 1 ? it.dur : 1, mine = (c, b) => Object.entries(c.items).filter(([k, it]) => isBag(+k) && it.id === b.id && it.lv === b.lv), count = (c, b) => mine(c, b).reduce((n, [, it]) => n + units(it, pile(b)), 0);
  const show = (p, open) => h.send(p, { k: 'bank', open, l: banks.map(b => { const o = hold(p.char)[b.type]; return { t: b.type, it: items.view({ id: b.id, lv: b.lv, skill: 0, luck: 0, opt: 0, dur: 1 }), name: name(b), color: b.color, own: !!o, lv: o?.lv ?? 0, n: o?.n ?? 0, max: o ? room(b, o.lv) : 0, have: count(p.char, b), fee: b.fee && [b.fee.price, COINS[b.fee.coin]], ups: [...o ? [] : [{ lv: 0, max: b.base, price: b.price, coin: b.coin === FREE ? '' : COINS[b.coin], color: b.color }], ...b.ups.filter(u => u.lv > (o?.lv ?? 0)).map(u => ({ lv: u.lv, max: u.max, price: u.price, coin: u.coin === FREE ? '' : COINS[u.coin], color: u.color }))] }; }) });
  const done = (p, t) => { h.save(); h.purse(p); h.tell(p, t); show(p); };
  function buy(p, b, lv) {
    const o = hold(p.char)[b.type], u = lv ? b.ups.find(u => u.lv === lv) : null; if (lv && !u) return h.tell(p, 'Esse nível do banco não existe.'); if (!o && lv) return h.tell(p, 'Abra o banco antes de ampliá-lo.'); if (o && o.lv >= lv) return h.tell(p, 'O banco já tem esse nível ou um maior.');
    const { coin, price } = u ?? b; if (!has(p, coin, price)) return h.tell(p, `Você não tem ${COINS[coin]} suficiente.`); pay(p, coin, price); if (o) o.lv = lv; else hold(p.char)[b.type] = { lv: 0, n: 0 }; done(p, o ? `${name(b)}: agora cabem ${u.max}.` : `${name(b)}: banco aberto com ${b.base} casas.`);
  }
  function store(p, b, n) {
    const o = hold(p.char)[b.type]; if (!o) return h.tell(p, 'Você ainda não tem este banco.'); const add = Math.min(n, room(b, o.lv) - o.n); if (add <= 0 || count(p.char, b) < add) return h.tell(p, 'Não há itens suficientes na mochila, ou o banco está cheio.');
    let left = add; const s = pile(b); for (const [k, it] of mine(p.char, b)) { if (!left) break; const q = units(it, s), took = Math.min(q, left); left -= took; if (took === q) delete p.char.items[k]; else it.dur -= took; } o.n += add; done(p, add < n ? `Só couberam ${add}. O banco está cheio.` : `Guardado: ${add}.`);
  }
  function draw(p, b, n) {
    const o = hold(p.char)[b.type]; if (!o) return h.tell(p, 'Você ainda não tem este banco.'); if (o.n <= 0) return h.tell(p, 'O banco está vazio.'); const out = Math.min(n, o.n), f = b.fee; if (f && !has(p, f.coin, f.price)) return h.tell(p, `A comissão do saque é de ${f.price} ${COINS[f.coin]}, e você não tem.`);
    const s = pile(b), put = []; for (let left = out; left > 0;) { const q = Math.min(s, left), at = items.put(p.char, { id: b.id, lv: b.lv, skill: 0, luck: 0, opt: 0, dur: s > 1 ? q : 1 }); if (at < 0) { for (const k of put) delete p.char.items[k]; return h.tell(p, 'Não há espaço no inventário.'); } put.push(at); left -= q; }
    if (f) pay(p, f.coin, f.price); o.n -= out; done(p, `Retirado: ${out}.${f ? ` Comissão: ${f.price} ${COINS[f.coin]}.` : ''}`);
  }
  // Pedidos da página: op open, buy, in e out; t é o banco e n a quantidade ou o nível.
  function message(p, d) {
    if (d.k !== 'bank') return false; if (!on) { h.tell(p, 'O banco de itens está desligado.'); return true; } if (d.op === 'open') { if (h.busy(p)) h.tell(p, 'Termine o que está aberto primeiro.'); else show(p, true); return true; }
    const b = kind(d.t), n = d.n; if (!b || !Number.isInteger(n) || n < 0 || n > 9999) return true; if (h.busy(p)) { h.tell(p, 'Termine o que está aberto primeiro.'); return true; } if (d.op === 'buy') buy(p, b, n); else if (n > 0 && d.op === 'in') store(p, b, n); else if (n > 0 && d.op === 'out') draw(p, b, n); return true;
  }
  return { on, banks, message, show, room, count };
}
