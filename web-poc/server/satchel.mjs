// Botões da mochila: expansões (14,162 e 14,163), dividir pilha, juntar pilhas e desmontar.
// Fontes: protocol.cpp (uso de 14,162 / 14,163; CGOverlapItemSplitRequest; CGBundleItemInventory e GetBundleItem) e ItemDecomposition.cpp.
// Números: Items/ItemDecomposition.xml.
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
import { isErrtel } from './element.mjs';
import { M, tally } from './season.mjs';

const id = (g, i) => g * 512 + i, INV = id(14, 162), VAULT = id(14, 163), MAX_INV = 2, MAX_VAULT = 1;
// GetBundleItem: uma pilha cheia destes vira um item do pacote. 12,144 guarda o elemento; 12,144 e 12,146 voltam ao nível 0.
const BUNDLE = new Map([[id(14, 29), id(14, 28)], [id(14, 110), id(14, 111)], [id(12, 144), id(12, 145)], [id(12, 146), id(12, 149)], [id(13, 145), id(13, 146)], [id(14, 101), id(14, 102)], [id(14, 290), id(14, 293)], [id(14, 469), id(14, 470)],
  [id(20, 43), id(20, 50)], [id(20, 44), id(20, 51)], [id(20, 45), id(20, 52)], [id(20, 46), id(20, 53)], [id(20, 47), id(20, 54)], [id(20, 48), id(20, 55)], [id(20, 49), id(20, 56)], [id(20, 81), id(20, 82)], [id(20, 87), id(20, 88)], [id(20, 162), id(20, 163)]]);
// CGReqDecomposition: estes nunca se desmontam.
const NEVER = new Set([id(12, 222), id(12, 232), id(12, 242), id(12, 252)]), NEVER_KIND = new Set([2, 4, 5, 6, 11, 12, 13, 16, 17]);
const EXC = 1, SET = 2, ERRTEL = 3, PENT = 4, MOUNT = 5, ARTIFACT = 6, EXPIRED = 7;

const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2].trim()]));
export function loadSatchel(dataDir, { items, tell, purse, save, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1');
  const def = i => items.defs.get(i), fresh = (i, lv, dur, el) => ({ id: i, lv, skill: 0, luck: 0, opt: 0, dur, ...(el !== undefined && el !== null && { el }) });
  // ItemDecomposition.xml: tipos ligados (os comentados ficam de fora) e o que cada um dá.
  const rates = new Map(), rewards = new Map(), xml = read('Items/ItemDecomposition.xml').replace(/<!--[\s\S]*?-->/g, '');
  for (const [, t] of xml.matchAll(/<Decomposition ([^>]*)\/>/g)) { const a = attrs(t); rates.set(+a.Type, { rate: [+a.Normal_Rate, +a.Rare_Rate, +a.Epic_Rate], manual: +a.ReqMoneyManual, auto: +a.ReqMoneyAuto }); }
  for (const [, t] of xml.matchAll(/<Item ([^>]*)\/>/g)) { const a = attrs(t); rewards.set(+a.DecompositionType, [1, 2, 3].map(n => ({ item: +a['Cat' + n] < 0 || +a['Index' + n] < 0 ? -1 : id(+a['Cat' + n], +a['Index' + n]), n: +a['Count' + n] }))); }

  const busy = p => p.trade || p.vault || p.dead;
  const period = it => it.until !== undefined, expired = it => it.until !== undefined && it.until <= Date.now();
  const done = (p, msg) => { if (msg) tell(p, msg); save(); purse(p); return true; };

  // Expansões: 14,162 soma 4 linhas à mochila (até 2); 14,163 abre a segunda página do baú (uma). No máximo, o item fica.
  function use(p, from) {
    const it = p.char.items[from]; if (!it || (it.id !== INV && it.id !== VAULT)) return false; const inv = it.id === INV, v = p.account.vault ??= { items: {}, zen: 0 };
    if (inv ? (p.char.ext ?? 0) >= MAX_INV : (v.ext ?? 0) >= MAX_VAULT) { tell(p, inv ? 'O inventário já tem todas as expansões.' : 'O baú já está expandido.'); return true; }
    delete p.char.items[from]; if (inv) p.char.ext = (p.char.ext ?? 0) + 1; else v.ext = 1;
    return done(p, inv ? `Inventário expandido (${p.char.ext} de ${MAX_INV}). Abra com o botão Expandir do inventário.` : 'Baú expandido. Abra a segunda página com o botão Ampliar do baú.');
  }

  // Dividir: tira n da pilha para uma pilha nova, na primeira área livre. A pilha precisa ficar com ao menos 1.
  function split(p, at, n) {
    const c = p.char, it = c.items[at], d = it && def(it.id); if (busy(p)) return done(p, 'Feche as outras janelas antes.'); if (!isBag(at) || !it) return done(p, 'Não há item neste lugar.');
    if (!Number.isInteger(n) || n < 1) return done(p); if (period(it)) return done(p, 'Itens com prazo não se dividem.'); if (!d.dur && !d.stack) return done(p, 'Este item não se divide.'); if (!d.stack) return done(p);
    if (it.dur <= n) return done(p, 'A pilha precisa ter mais itens do que a quantidade dividida.');
    const part = { ...it, dur: n }; if (items.put(c, part) < 0) return done(p, 'Não há espaço no inventário.'); it.dur -= n; return done(p);
  }

  // Juntar: cada pilha recebe as outras iguais (item, nível e elemento) que não estão cheias. Passando do limite, vira pacote quando há um.
  function bundle(p) {
    const c = p.char; if (busy(p)) return done(p, 'Feche as outras janelas antes.'); let joined = 0; const before = structuredClone(c.items);
    for (const k of Object.keys(c.items).map(Number).filter(isBag).sort((a, b) => a - b)) {
      const it = c.items[k]; if (!it || period(it)) continue; const max = def(it.id).stack; if (!(max > 0) || it.dur >= max) continue;
      const same = Object.entries(c.items).filter(([q, o]) => +q !== k && isBag(+q) && !period(o) && o.id === it.id && o.lv === it.lv && (o.el ?? null) === (it.el ?? null) && o.dur < max); if (!same.length) continue;
      let total = Math.max(1, it.dur || 0); for (const [q, o] of same) { total += Math.max(1, o.dur || 0); delete c.items[q]; } delete c.items[k]; joined++;
      for (; total > 0; total -= max) { const pack = total > max && BUNDLE.get(it.id), o = pack ? fresh(pack, it.id === id(12, 144) || it.id === id(12, 146) ? 0 : it.lv, 1, it.id === id(12, 144) ? it.el : undefined) : { ...it, dur: Math.min(total, max) }; if (items.put(c, o) < 0) { c.items = before; return done(p, 'Não há espaço para juntar. Nada mudou.'); } }
    }
    return done(p, joined ? '' : 'Não há pilhas para juntar.');
  }

  // Desmontar (GetDecompositionType e Decompose): o tipo diz a chance de cada prêmio; o clique é a desmontagem manual (ReqMoneyManual).
  const kind = it => { const d = def(it.id); return it.exc ? EXC : it.set ? SET : isErrtel(d) ? ERRTEL : d.ka === 25 && d.kb === 43 ? PENT : d.kb === 79 ? MOUNT : d.ka === 28 ? ARTIFACT : expired(it) ? EXPIRED : 0; };
  // O que não se desmonta: o ponteiro do mouse muda em cima dele (0x014B1634).
  const whole = it => { const t = kind(it); return !!(period(it) && !expired(it)) || NEVER.has(it.id) || NEVER_KIND.has(def(it.id).ka) || !t || !rates.get(t) || !rewards.get(t); };
  function apart(p, at) {
    const c = p.char, it = c.items[at]; if (busy(p)) return done(p, 'Feche as outras janelas antes.'); if (!isBag(at) || !it) return done(p, 'Não há item neste lugar.'); const no = 'Este item não pode ser desmontado.'; if (whole(it)) return done(p, no);
    const t = kind(it), r = rates.get(t), prize = rewards.get(t); if (c.zen < r.manual) return done(p, `São precisos ${r.manual.toLocaleString('pt-BR')} de zen para desmontar.`);
    const n = roll(10000) + 1; let sum = 0, k = 0; for (; k < 3; k++) { if (r.rate[k] > 0) sum += r.rate[k]; if (n <= sum) break; } const got = prize[k]; if (k > 2 || !got || got.item === -1) return done(p, no);
    delete c.items[at]; const placed = []; for (let i = 0; i < got.n; i++) { const q = items.put(c, fresh(got.item, 0, 1)); if (q < 0) break; placed.push(q); } if (placed.length < got.n) { for (const q of placed) delete c.items[q]; c.items[at] = it; return done(p, 'Não há espaço no inventário para o que sai da desmontagem.'); }
    c.zen -= r.manual; tally(p, M.dismantle); return done(p, `Desmontado: ${got.n} × ${def(got.item).name}.`);
  }

  function message(p, d) {
    if (d.k === 'split') return split(p, d.at, d.n); if (d.k === 'bundle') return bundle(p); if (d.k === 'apart') return apart(p, d.at); return false;
  }
  return { use, split, bundle, apart, whole, message, kind, rates, rewards, BUNDLE };
}
