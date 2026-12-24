// Season Pass: SeasonPass.cpp e Events/SeasonPass.xml. Missões do dia, experiência do passe, prêmios por nível, bilhetes e loja de pontos.
// O calendário do servidor acaba em 3/12/2026; daí em diante vale o do cliente (tools/passe.mjs). Os números das temporadas se repetem: cada uma é reconhecida pela data de início.
import fs from 'node:fs'; import path from 'node:path';

const num = v => v !== '' && !isNaN(v) ? +v : v, attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], num(m[2])])), id = (g, i) => g * 512 + i;
const SOURCE = 24, TICKET_EXP = 300, MU = 0, GOLD = 1, PREMIUM = 2, NAMES = ['Passe MU', 'Passe Gold', 'Passe Premium'], MOST = 2147483647; // MUPassInfo.txt, bloco 3 e SeasonPass.cpp: 300 de experiência por bilhete
const LIFE = 411, EXP = 412, TEMPEST = 413, HORN = [414, 415];
export const M = { helper: 0, kill: 1, mana: 2, potion: 3, buff: 4, muun: 5, guard: 6, repair: 7, shop: 8, friend: 9, letter: 10, level: 11, dismantle: 12, soul: 13, varca: 14, boss: 15, chaos: 16, blood: 17, devil: 18, mage: 19, wolfWin: 20, wolf: 21, vacancy: 22, pick: 23, bless: 24 };
export const PASS_TICKET = id(20, 122), PASS_CARD = { [id(20, 123)]: GOLD, [id(20, 124)]: PREMIUM };
// Avanço de missão. Os outros módulos chamam sem conhecer o passe; quem não está no jogo com passe não conta.
export const tally = (p, type, n = 1) => p?.season?.(type, n);

export function loadSeason(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Events/SeasonPass.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), part = t => new RegExp(`<${t}\\b[^>]*>([\\s\\S]*?)</${t}>`).exec(xml)?.[1] ?? '', list = (s, t) => [...s.matchAll(new RegExp(`<${t}\\s([^>]*)>`, 'g'))].map(m => attrs(m[1]));
  const root = attrs(/<SeasonPass\s([^>]*)>/.exec(xml)[1]), at = s => { const [y, mo, d, hh, mm] = String(s).split(/\D+/).map(Number); return new Date(y, mo - 1, d, hh, mm).getTime(); };
  const own = list(part('PassInfo'), 'Pass').map(o => ({ id: o.ID, start: at(o.StartDate), end: at(o.EndDate) })), last = Math.max(0, ...own.map(o => o.end));
  const seasons = [...own, ...JSON.parse(fs.readFileSync(new URL('./season-calendar.json', import.meta.url), 'utf8')).map(o => ({ id: o.id, start: at(o.start), end: at(o.end) })).filter(o => o.start >= last)].sort((a, b) => a.start - b.start);
  const table = list(part('ExpTable'), 'Exp').sort((a, b) => a.Level - b.Level).map(o => o.Amount), TOP = table.length, missions = new Map(list(part('MissionInfo'), 'Mission').map(o => [o.Type, o])), rewards = new Map(list(part('RewardInfo'), 'Reward').map(o => [o.ID, o]));
  const lists = [MU, GOLD, PREMIUM].map(() => []); for (const m of part('RewardList').matchAll(/<Pass\s+Type="(\d+)"[^>]*>([\s\S]*?)<\/Pass>/g)) for (const o of list(m[2], 'Reward')) lists[+m[1]][o.PassLevel - 1] = [1, 2, 3, 4, 5, 6].map(i => o['ID' + i] ?? -1);
  const values = new Map(list(part('BuffOption'), 'Buff').map(o => [o.Number, table.map((_, i) => o['Value' + (i + 1)] ?? 0)])), kinds = new Map([...rewards.values()].filter(r => r.Type === 0).map(r => [r.BuffNumber, r.PassType]));
  const hornTag = attrs(/<MasteryHornCrystalDrop\s([^>]*)>/.exec(xml)?.[1] ?? ''), horns = new Map(); for (const o of list(part('MasteryHornCrystalDrop'), 'Item')) for (const n of String(o.MapNumber).split(';').map(Number)) if (n >= 0) horns.set(n, [...horns.get(n) ?? [], id(o.Cat, o.Index)]);
  const shopTag = attrs(/<SpecialShop\s([^>]*)>/.exec(xml)?.[1] ?? ''), shop = shopTag.Enable === 1 ? list(part('SpecialShop'), 'Item').map(o => ({ n: o.ID, id: id(o.Cat, o.Index), dur: o.Durability, price: o.Price })).filter(o => h.items.defs.has(o.id)) : [], perTicket = shopTag.SpecialPointPerTicket ?? 0;
  const time = () => h.now?.() ?? Date.now(), roll = h.roll ?? (n => Math.floor(Math.random() * n)); let cur = null;
  const current = (now = time()) => root.Enable !== 1 ? null : cur && now >= cur.start && now < cur.end ? cur : cur = seasons.find(s => now >= s.start && now < s.end) ?? null;
  const today = () => { const d = new Date(time()); return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`; };

  // char.pass: s início da temporada, type passe comprado, exp total, got último nível recebido em cada passe, day/gain/m o dia; tickets e points passam de uma temporada para outra.
  function state(c) {
    const s = current(); if (!s) return null; const o = c.pass ??= { tickets: 0, points: 0 }; if (o.s !== s.start) Object.assign(o, { s: s.start, type: MU, exp: 0, got: [0, 0, 0], day: '', gain: 0, m: {} });
    const d = today(); if (o.day !== d) Object.assign(o, { day: d, gain: 0, m: {} }); return o;
  }
  const purse = c => c.pass ??= { tickets: 0, points: 0 }, level = e => { let n = 0; while (n < TOP && e >= table[n]) n++; return n; }, typeOf = p => Math.max(state(p.char)?.type ?? MU, h.vip(p) ? root.VipUserSeasonPass : root.FreeUserSeasonPass); // quem é VIP tem o passe Gold enquanto for VIP
  const make = (i, dur) => { const d = h.items.defs.get(i), it = { id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 0 }; it.dur = dur > 0 ? dur : d.stack ? 1 : h.items.durability(d, 0, it); return it; };

  function count(p, type, n = 1) {
    const o = n > 0 && state(p.char), q = missions.get(type); if (!o || !q) return; const m = o.m[type] ??= [0, 0]; if (m[1] >= q.MaxStep) return; p.passFresh = true;
    m[0] += n; if (m[0] < q.ReqAmount) return; m[1]++; m[0] = 0; o.gain += q.GainExp; grow(p, o, q.GainExp); h.tell(p, `Passe da temporada: missão cumprida, +${q.GainExp} de experiência do passe.`); h.save(); // o que passa do pedido se perde, como no servidor
  }
  function grow(p, o, n) { const was = level(o.exp); o.exp = Math.min(table[TOP - 1], o.exp + n); const lv = level(o.exp); if (lv > was) h.tell(p, `Seu passe da temporada subiu para o nível ${lv}.`); }

  // ---- bônus dos prêmios já recebidos
  const value = (c, n) => { const s = current(), o = c.pass; if (!s || !o || o.s !== s.start) return 0; const lv = o.got[kinds.get(n)] ?? 0; return lv ? values.get(n)?.[lv - 1] ?? 0 : 0; };
  const sums = new Map(), sum = c => { const v = value(c, LIFE); if (!v) return null; if (!sums.has(v)) sums.set(v, { life: v }); return sums.get(v); };
  // Cristais do Chifre da Maestria: chance somada dos dois bônus sobre 100000 e no máximo 100 de cada por dia no servidor todo.
  let hornDay = '', dropped = new Map();
  function slain(p, m) {
    if (!p) return null; count(p, M.kill); if (m.type - 256 === 135) count(p, M.mage); const l = horns.get(p.zone.n), rate = l ? HORN.reduce((t, n) => t + value(p.char, n), 0) : 0; if (!rate || roll(hornTag.Denominator) >= rate) return null;
    const d = today(); if (d !== hornDay) { hornDay = d; dropped = new Map(); } const i = l[roll(l.length)]; if ((dropped.get(i) ?? 0) >= root.MasteryHornMaxDropPerDay) return null; dropped.set(i, (dropped.get(i) ?? 0) + 1); return { it: make(i, 1) };
  }

  // ---- a tela
  const info = { k: 'passinfo', table, ticket: TICKET_EXP, per: perTicket, missions: [...missions.values()].map(q => [q.Type, q.GainExp, q.ReqAmount, q.MaxStep]), lists, rewards: [...rewards.values()].map(r => ({ id: r.ID, type: r.PassType, ...(r.Type === 0 ? { buff: r.BuffNumber, v: values.get(r.BuffNumber) } : { n: Math.max(1, r.ItemDurability), name: h.items.defs.get(id(r.ItemCat, r.ItemIndex))?.name ?? '' }) })), shop: shop.map(o => ({ n: o.n, name: h.items.defs.get(o.id).name + (o.dur > 1 ? ` x${o.dur}` : ''), price: o.price, it: h.items.view(make(o.id, o.dur)) })) };
  function view(p) { const o = state(p.char); p.passFresh = false; if (!o) return h.send(p, { k: 'passview', off: true }); h.send(p, { k: 'passview', end: current().end, exp: o.exp, lv: level(o.exp), type: typeOf(p), got: o.got, gain: o.gain, m: o.m, tickets: o.tickets, points: o.points }); }
  function claim(p, type, lv) {
    const o = state(p.char); if (!o || !lists[type]) return 'Não há temporada aberta.'; if (typeOf(p) < type) return `É preciso ter o ${NAMES[type]}.`; if (!(lv >= 1 && lv <= level(o.exp))) return 'O passe ainda não chegou a este nível.'; if (lv <= o.got[type]) return 'Este prêmio já foi recebido.';
    const its = []; for (let i = o.got[type]; i < lv; i++) for (const n of lists[type][i] ?? []) { const r = rewards.get(n); if (r?.Type === 1) its.push(make(id(r.ItemCat, r.ItemIndex), r.ItemDurability)); }
    if (its.length && !h.prize(p, SOURCE, its)) return 'Não há espaço no baú de Gremory.'; o.got[type] = lv; h.save(); h.fresh(p); h.tell(p, `Prêmios do ${NAMES[type]} até o nível ${lv} recebidos.`); return '';
  }
  function spend(p, n, points) {
    const o = state(p.char); if (!o) return 'Não há temporada aberta.'; if (!Number.isInteger(n) || n < 1) return 'Escolha quantos bilhetes usar.'; if (o.tickets < n) return 'Você não tem bilhetes suficientes.';
    if (points) { if (!(perTicket > 0) || !shop.length) return 'A loja do passe especial está fechada.'; if (o.points + n * perTicket > MOST) return 'Você não consegue juntar tantos pontos.'; o.points += n * perTicket; }
    else { if (level(o.exp) >= TOP) return 'O passe já está no nível máximo.'; grow(p, o, n * TICKET_EXP); } o.tickets -= n; h.save(); return '';
  }
  function buy(p, n) {
    const o = state(p.char), f = shop.find(f => f.n === n); if (!o || !f) return 'Este item não está à venda.'; if (o.points < f.price) return 'Você não tem pontos suficientes.'; if (!h.prize(p, SOURCE, [make(f.id, f.dur)])) return 'Não há espaço no baú de Gremory.'; o.points -= f.price; h.save(); return '';
  }

  return {
    seasons, table, missions, rewards, lists, shop, current, state, count, claim, spend, buy, slain, sum, value, view, level, typeOf, info,
    more: p => value(p.char, EXP) / 1000, tempest: c => value(c, TEMPEST),
    enter(p) { p.season = (type, n) => count(p, type, n); },
    pulse(p) { if (p.bot) count(p, M.helper); if (p.passOpen && p.passFresh) view(p); },
    // Loja do jogo: bilhetes (tipo 5) e passes (tipo 6). Diz por que não, ou ''.
    card(p, i) { const t = PASS_CARD[i]; if (!state(p.char)) return 'Não há temporada aberta.'; const has = typeOf(p); return has >= t ? `Você já tem o ${NAMES[has]}.` : has < t - 1 ? `Para o ${NAMES[t]} é preciso ter antes o ${NAMES[t - 1]}.` : ''; },
    grant(p, i, n) { if (i === PASS_TICKET) { const o = purse(p.char); o.tickets += Math.max(1, n); h.tell(p, `Você recebeu ${Math.max(1, n)} bilhete(s) do passe.`); } else { const no = this.card(p, i); if (no) return no; state(p.char).type = PASS_CARD[i]; h.tell(p, `${NAMES[PASS_CARD[i]]} liberado até o fim da temporada.`); } if (p.passOpen) view(p); return ''; },
    message(p, d) {
      if (!/^pass(open|bye|get|exp|point|buy)$/.test(String(d.k))) return false; const n = v => Number.isInteger(v) ? v : -1; if (d.k === 'passbye') { p.passOpen = false; return true; } if (d.k === 'passopen') { p.passOpen = true; h.send(p, info); view(p); return true; }
      const why = p.trade ? 'Termine a troca primeiro.' : d.k === 'passget' ? claim(p, n(d.t), n(d.lv)) : d.k === 'passbuy' ? buy(p, n(d.n)) : spend(p, n(d.n), d.k === 'passpoint'); if (why) h.tell(p, why); view(p); return true;
    },
  };
}
