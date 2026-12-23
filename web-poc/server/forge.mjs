// Harmonia (Elpis, Osbourne e Jerridon), encaixes (Seed Master e Seed Researcher) e mistura dos itens de nível 380.
// Regras: HarmonyOptionRenewal.cpp, SocketItemMix.cpp e ItemSystemFor380.cpp. Números: Harmony/, Sockets/ e Item380Option.xml.
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
import { seedOf, SOCKET, sphereLevel } from './gear.mjs';
const int = Math.trunc, id = (g, i) => g * 512 + i;
export const HARMONY_NPCS = new Set([368, 369, 370]), SEED_NPCS = new Set([452, 453]);
const CHAOS = id(12, 15), GEM = id(14, 41), HARMONY = id(14, 42), LOWER = id(14, 43), HIGHER = id(14, 44), GUARD = id(14, 31), CREATION = id(14, 22), CHARM = id(14, 53), SPHERE = id(12, 70);
const DAR = 100000, TIRAR = 200000, PURIFICAR = 50000, REFINAR = 150000; // HARMONY_RENEWAL_*_MONEY

export function loadForge(dataDir, { items, gear, tell, send, purse, show, save, near, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Items', f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), block = (t, tag) => new RegExp(`<${tag}>([\\s\\S]*?)</${tag}>`).exec(t)?.[1] ?? '';
  const rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag} ([^>]*?)/?>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)\s*=\s*"([^"]*)"/g)].map(a => [a[1], a[2] !== '' && !isNaN(a[2]) ? +a[2] : a[2]])));
  const sys = read('Sockets/SocketSystem.xml'), cost = rows(sys, 'Cost')[0], pull = rows(sys, 'SuccessRate')[0].RemoveSeedSphere, up = read('Sockets/SocketItem_Upgrade.xml'), part = t => rows(block(up, 'Combination' + t), 'Combination');
  const lifts = new Map(part('Materials').map(a => [id(a.ItemCat, a.ItemIndex), a])), wants = part('Requirements'), makes = new Map(part('Result').map(a => [a.ID, a])), falls = new Map(part('Fail').map(a => [a.ID, a]));
  const grows = new Map(rows(read('Sockets/SeedSphere_Upgrade.xml'), 'Upgrade').map(a => [id(a.MainItemCat, a.MainItemIndex), a])), melt = new Map();
  for (const [, g, t] of read('Harmony/HarmonyItem_Smelt.xml').matchAll(/<Section ID="(\d+)"[^>]*>([\s\S]*?)<\/Section>/g)) for (const a of rows(t, 'Item')) melt.set(id(+g, a.Index), a.ReqLevel);

  const def = i => items.defs.get(i), qty = it => def(it.id).stack ? Math.max(1, it.dur) : 1, lucky = it => def(it.id).type === 4;
  const pocket = p => Object.entries(p.char.items).filter(([k]) => isBag(+k)).map(([k, it]) => [+k, it]), have = (p, i, not = []) => pocket(p).reduce((t, [k, it]) => t + (it.id === i && !not.includes(k) ? qty(it) : 0), 0);
  function spend(p, i, n, not = []) { for (const [k, it] of pocket(p)) { if (n <= 0) return; if (it.id !== i || not.includes(k)) continue; const q = qty(it), took = Math.min(q, n); n -= took; if (took === q) delete p.char.items[k]; else it.dur = q - took; } }
  const fresh = (i, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more }), fine = it => !!(it.exc || it.ext);
  // Esferas: 12,100 a 12,129 vão do nível 1 ao 5; de 12,311 em diante, do 6 ao 20. O resto por 6 é o elemento e o nível do item é a posição da semente.
  const ofKind = k => [...gear.seeds.values()].filter(s => s.kind === k), stage = i => i >= id(12, 100) && i <= id(12, 129) ? int((i - id(12, 100)) / 6) + 1 : i >= id(12, 311) && i <= id(12, 400) ? int((i - id(12, 311)) / 6) + 6 : 0, element = i => (i - id(12, stage(i) < 6 ? 100 : 311)) % 6 + 1;
  const sphereOf = it => { const lv = stage(it.id), s = lv && ofKind(element(it.id)).find(s => s.lv === it.lv); return s ? (lv - 1) * 50 + s.id : -1; };
  const orb = n => { const s = gear.seeds.get(seedOf(n)), lv = sphereLevel(n); return s ? fresh((lv < 6 ? id(12, 100) + (lv - 1) * 6 : id(12, 311) + (lv - 6) * 6) + s.kind - 1, { lv: s.lv }) : null; }, seedAt = it => it.id >= id(12, 60) && it.id <= id(12, 65) ? ofKind(it.id - id(12, 59)).find(s => s.lv === it.lv) : null;
  const suits = (it, n) => { const g = it.id >> 9, k = gear.seeds.get(seedOf(n)).kind; return g <= 5 ? [1, 3, 5].includes(k) : (g >= 6 && g <= 11 || g === 20) && [2, 4, 6].includes(k); };
  const kindOf = it => gear.harmonyType(def(it.id)), lasts = it => kindOf(it) >= 0 && it.lv >= 9 && (fine(it) || !!it.set || !!it.sock); // IsRenewalItem

  // Sorteio de 1 a 3 opções, sem repetir; o valor cai numa de quatro faixas com a mesma chance.
  function brew(it) {
    const pool = [...gear.harmony[kindOf(it)]], out = { o: [], v: [] }; for (let n = 1 + roll(3); n > 0; n--) {
      const sum = pool.reduce((t, a) => t + a.RandomWeight, 0); if (sum <= 0) break; let r = roll(sum); const i = pool.findIndex(a => (r -= a.RandomWeight) < 0), a = pool[i], wide = (x, y) => x + roll(Math.max(1, y - x + 1));
      out.o.push(a.Index); out.v.push([() => 1 + roll(Math.max(1, a.RangeVal1)), () => wide(a.RangeVal1, a.RangeVal2), () => wide(a.RangeVal2, a.RangeVal3), () => a.MaxVal][roll(4)]()); pool.splice(i, 1);
    } return out;
  }
  const words = (it, h) => gear.tips({ id: it.id, lv: it.lv, dur: 1, harm: h }).filter(t => t[0] === 'y').map(([, t], i) => [t, gear.harmony[kindOf(it)].find(a => a.Index === h.o[i])?.MaxVal ?? '']);
  // Cada mistura: quantos itens principais, o que confere e o que consome. make devolve o que nasce; null é falha.
  const socketed = it => def(it.id).type === SOCKET && !!it.sock, bare = it => it.sock.filter(n => n < 0).length, one = it => ({ ...it, dur: 1 });
  const MIX = {
    dar: { most: 1, main: it => lucky(it) ? 'Itens da sorte não recebem harmonia.' : lasts(it) ? '' : 'O item precisa estar em +9 ou mais e ser excelente, de conjunto ou com encaixe.', need: () => [[HARMONY, 1]], zen: () => DAR, rate: () => 100 },
    tirar: { most: 1, main: it => it.harm ? '' : 'Este item não tem opção de harmonia.', need: () => [[HIGHER, 1]], zen: l => TIRAR * l[0].harm.o.length, rate: () => 100, show: l => { const { harm, ...it } = l[0]; return [it]; } },
    refinar: { most: 4, main: it => it.id >> 9 > 11 || kindOf(it) < 0 || it.harm || it.lv < 4 || melt.has(it.id) && it.lv < melt.get(it.id) ? 'Só armas e armaduras +4 ou mais, sem harmonia.' : '', need: () => [], zen: l => REFINAR * l.length, rate: l => l.every(fine) ? 50 : l.some(fine) ? 0 : 20, show: l => [...(l.some(it => !fine(it)) ? [fresh(LOWER)] : []), ...(l.some(fine) ? [fresh(HIGHER)] : [])] },
    purificar: { most: 4, main: it => it.id === GEM ? '' : 'Ponha a pedra preciosa bruta de harmonia.', need: () => [], zen: l => PURIFICAR * l.reduce((t, it) => t + qty(it), 0), rate: () => 80, show: () => [fresh(HARMONY)] },
    melhorar: { most: 1, main: it => { const a = lifts.get(it.id); return !a || !makes.has(a.ID) ? 'Este item não tem melhoria de encaixe.' : it.lv < a.ItemMinLevel || it.lv > a.ItemMaxLevel ? `O item precisa estar entre +${a.ItemMinLevel} e +${a.ItemMaxLevel}.` : (it.sock?.length ?? 0) < a.MinSocketCount ? `O item precisa ter ${a.MinSocketCount} encaixes ou mais.` : !a.AllowNonEmptySocket && it.sock?.some(n => n >= 0) ? 'Tire as esferas dos encaixes primeiro.' : ''; },
      need: l => { const n = lifts.get(l[0].id).ID; return wants.filter(a => n >= a.StartID && n <= a.EndID).map(a => [id(a.ItemCat, a.ItemIndex), a.ItemCount]); }, zen: l => lifts.get(l[0].id).ReqMoney, rate: l => makes.get(lifts.get(l[0].id).ID).SuccessRate / 100, show: l => { const a = makes.get(lifts.get(l[0].id).ID); return [fresh(id(a.ItemCat, a.ItemIndex), { lv: a.ItemLevel })]; } },
    semente: { most: 2, least: 2, main: (it, i) => i === 0 ? (it.set && it.lv >= 4 && !lucky(it) ? '' : 'Primeiro, um item de conjunto +4 ou mais.') : fine(it) && it.lv >= 4 ? '' : 'Depois, um item excelente +4 ou mais.', need: () => [[HARMONY, 1], [CHAOS, 1], [CREATION, 1]], zen: () => cost.ExtractSeedMoney, rate: () => 100, show: () => [fresh(id(12, 60))] },
    esfera: { most: 1, main: it => seedAt(it) ? '' : 'Ponha uma semente.', need: () => [[SPHERE, 1], [CHAOS, 1], [CREATION, 1]], zen: () => cost.SeedSphereComposite, rate: () => 100, show: l => [orb(seedAt(l[0]).id)] },
    por: { most: 2, least: 2, slot: true, main: (it, i, l) => i === 0 ? (socketed(it) ? bare(it) ? '' : 'Todos os encaixes estão ocupados.' : 'Primeiro, um item com encaixe.') : sphereOf(it) < 0 ? 'Depois, a esfera.' : !suits(l[0], sphereOf(it)) ? 'Armas usam fogo, gelo ou raio; armaduras usam água, vento ou terra.' : l[0].sock.some(n => n >= 0 && seedOf(n) === seedOf(sphereOf(it))) ? 'Este item já tem uma esfera igual.' : '', need: () => [[CHAOS, 1], [CREATION, 1]], zen: () => cost.SetSeedSphere, rate: () => 100, show: (l, s) => { const it = structuredClone(l[0]); it.sock[s] = sphereOf(l[1]); return [it]; } },
    tirarEsfera: { most: 1, slot: true, full: true, main: it => socketed(it) && it.sock.some(n => n >= 0) ? '' : 'Ponha um item com esfera encaixada.', need: () => [[GUARD, 1], [HARMONY, 5], [CHAOS, 5]], zen: () => cost.RemoveSeedSphere, rate: () => pull, show: (l, s) => [orb(l[0].sock[s])] },
    subir: { most: 2, least: 2, main: (it, i, l) => { const a = grows.get(l[0].id); return i === 0 ? (a ? '' : 'Ponha uma esfera que ainda possa subir de nível.') : it.id >= id(a.SubItemCat, a.SubItemIndexStart) && it.id <= id(a.SubItemCat, a.SubItemIndexEnd) ? '' : 'A segunda esfera precisa ter o mesmo nível.'; }, need: l => { const a = grows.get(l[0].id); return [[id(a.MaterialItemCat, a.MaterialItemIndex), a.MaterialItemCount]]; }, zen: l => grows.get(l[0].id).ReqMoney, rate: l => grows.get(l[0].id).SuccessRate / 100, show: l => { const a = grows.get(l[0].id); return [fresh(id(a.ResultItemCat, a.ResultItemIndex), { lv: l[0].lv })]; } },
    apagar: { most: 1, main: it => socketed(it) && bare(it) > 3 ? '' : 'O item precisa ter mais de três encaixes vazios.', need: () => [[CHAOS, 1], [CREATION, 1]], zen: () => cost.SetSeedSphere, rate: () => 100, show: l => [{ ...l[0], sock: [-1, -1, -1] }] },
  };
  const SIDE = { dar: 0, tirar: 0, refinar: 0, purificar: 0 };

  function quote(p, name, at, slot) {
    const m = Object.hasOwn(MIX, name) ? MIX[name] : null; if (!m) return { why: 'Mistura desconhecida.' }; at = [...new Set(at)].filter(isBag).slice(0, m.most); const l = at.map(k => p.char.items[k]); if (!l.length || l.some(it => !it)) return { why: 'Coloque o item principal.' };
    for (const [i, it] of l.entries()) { const why = m.main(it, i, l); if (why) return { why, at: at.slice(0, i) }; } if (l.length < (m.least ?? 1)) return { at, wait: true };
    if (m.slot) { const open = l[0].sock.map((n, i) => (n >= 0) === !!m.full ? i : -1).filter(i => i >= 0); if (!open.includes(slot)) slot = open[0]; }
    const sub = m.need(l).map(([i, need]) => ({ id: i, need, have: have(p, i, at), name: def(i).name })), zen = m.zen(l); return { m, at, l, slot, sub, zen, rate: m.rate(l), result: m.show?.(l, slot).filter(Boolean) ?? [], short: sub.some(r => r.have < r.need) };
  }
  const place = (p, it) => { const k = items.put(p.char, it); if (k < 0) throw new Error('sem lugar para o resultado'); return k; }, room = (p, at, list) => { const c = { ...p.char, items: { ...p.char.items } }; for (const k of at) delete c.items[k]; return list.every(it => items.put(c, it) >= 0); };
  const done = (p, name, good, text, at = []) => { save(); purse(p); if (at.some(k => k < 12)) show(p); send(p, { k: 'forged', mix: name, good, text, at }); };
  function pay(p, q) { p.char.zen -= q.zen; for (const r of q.sub) spend(p, r.id, r.need, q.at); }
  function run(p, name, at, slot) {
    const q = quote(p, name, at, slot); if (q.why) return tell(p, q.why); if (q.wait) return tell(p, 'Falta um item.'); if (q.short) return tell(p, 'Faltam materiais.'); if (p.char.zen < q.zen) return tell(p, 'Zen insuficiente.');
    const { l, m } = q, it = l[0], items_ = p.char.items, gone = () => { for (const k of q.at) delete items_[k]; }, luck = roll(10000) < q.rate * 100;
    // O resultado precisa caber antes de cobrar. A pedra some do lugar dela, por isso o teste é o mais apertado.
    const born = ['dar', 'tirar', 'por', 'apagar'].includes(name) ? [] : name === 'semente' ? [fresh(id(12, 60))] : name === 'refinar' ? l.map(() => fresh(LOWER)) : q.result; if (!room(p, name === 'tirarEsfera' ? [] : q.at, born)) return tell(p, 'Não há espaço no inventário para o resultado.');
    if (name === 'dar') { pay(p, q); p.brew = { at: q.at[0], it, harm: brew(it) }; save(); purse(p); return send(p, { k: 'brew', at: q.at[0], now: it.harm ? words(it, it.harm) : [], next: words(it, p.brew.harm) }); }
    if (name === 'tirar') { pay(p, q); delete it.harm; return done(p, name, true, 'As opções de harmonia foram retiradas.', q.at); }
    if (name === 'purificar') { const n = l.reduce((t, i) => t + qty(i), 0); let good = 0; for (let i = 0; i < n; i++) if (roll(10000) < 8000) good++; p.char.zen -= q.zen; gone(); pile(p, HARMONY, good); return done(p, name, good > 0, `Purificação: ${good} de ${n}.`); }
    if (name === 'refinar') { let low = 0, high = 0; for (const i of l) if (fine(i)) high += roll(10000) < 5000 ? 1 : 0; else low += roll(10000) < 2000 ? 1 : 0; p.char.zen -= q.zen; gone(); pile(p, LOWER, low); pile(p, HIGHER, high); return done(p, name, low + high > 0, low + high ? `Pedras de refino: ${[low && `${low} menor`, high && `${high} maior`].filter(Boolean).join(' e ')}.` : 'Nenhuma pedra de refino saiu.'); }
    if (name === 'melhorar') {
      const a = lifts.get(it.id), r = makes.get(a.ID), f = falls.get(a.ID); pay(p, q); if (!luck) { if (!f?.FailType || id(f.ItemCat, f.ItemIndex) !== it.id) gone(); return done(p, name, false, 'A melhoria falhou.', q.at); } const out = { ...it, id: q.result[0].id, lv: r.ItemLevel, opt: 0, skill: r.Skill === 1 ? 1 : a.ReqSkill === -1 ? +(roll(10000) < r.SkillRate) : it.skill, luck: r.Luck === 1 ? 1 : r.Luck === -1 ? +(roll(10000) < r.LuckRate) : it.luck };
      delete out.harm; delete out.up; if (r.SlotCreateType === 1) { let x = roll(10000); const n = [1, 2, 3, 4, 5].findIndex(i => (x -= r['SlotRate' + i]) < 0) + 1; delete out.sb; out.sock = Array(n).fill(-1); } else if (r.SlotCreateType) { delete out.sock; delete out.sb; } if (r.SlotCreateType) for (const k of ['exc', 'ext', 'set']) delete out[k]; gone(); out.dur = items.durability(def(out.id), out.lv, out); return done(p, name, true, `Agora é ${def(out.id).name}.`, [place(p, out)]);
    }
    if (name === 'semente') { const list = [...gear.seeds.values()].filter(s => s.pool > 0); let r = roll(list.reduce((t, s) => t + s.pool, 0)); const s = list.find(s => (r -= s.pool) < 0); pay(p, q); gone(); const out = fresh(id(12, 59) + s.kind, { lv: s.lv }); return done(p, name, true, `Saiu ${def(out.id).name}: ${gear.stone(s.id)}.`, [place(p, out)]); }
    if (name === 'por') { it.sock[q.slot] = sphereOf(l[1]); delete items_[q.at[1]]; pay(p, { ...q, at: [] }); gear.link(it, roll); return done(p, name, true, `Esfera encaixada: ${gear.stone(it.sock[q.slot])}.`, [q.at[0]]); }
    if (name === 'apagar') { pay(p, q); it.sock = [-1, -1, -1]; delete it.sb; return done(p, name, true, 'O item ficou com três encaixes vazios.', q.at); }
    if (name === 'tirarEsfera') { pay(p, q); if (!luck) return done(p, name, false, 'A esfera não saiu.', q.at); it.sock[q.slot] = -1; gear.link(it, roll); place(p, q.result[0]); return done(p, name, true, 'A esfera voltou para a mochila.', q.at); }
    pay(p, q); gone(); if (!luck) return done(p, name, false, 'Falhou: as esferas foram perdidas.'); return done(p, name, true, `Saiu ${def(q.result[0].id).name}.`, [place(p, q.result[0])]);
  }
  function pile(p, i, n) { const top = Math.max(1, def(i).stack); for (; n > 0; n -= top) place(p, fresh(i, { dur: Math.min(top, n) })); }
  // Aceitar as opções sorteadas: só o mesmo item, no mesmo lugar. O reforço volta a zero.
  function accept(p, at) { const b = p.brew; p.brew = null; if (!b || b.at !== at || p.char.items[at] !== b.it) return tell(p, 'As opções sorteadas não valem mais.'); b.it.harm = b.harm; done(p, 'dar', true, 'As novas opções de harmonia foram gravadas.', [at]); }
  // Pedra de refino largada no item com três opções de harmonia, todas acima da metade do máximo. null: não é o caso.
  function rub(p, from, to) {
    const a = p.char.items[from], b = p.char.items[to]; if (!isBag(from) || !a || !b || from === to || a.id !== LOWER && a.id !== HIGHER || a.id === b.id) return null; const h = b.harm, all = h && gear.harmony[kindOf(b)], high = h && h.o.length === 3 && h.o.every((o, i) => { const m = all.find(x => x.Index === o)?.MaxVal; return m > 0 && int(100 * h.v[i] / m) > 50; });
    if (!high) return 'A pedra de refino só serve em item com três opções de harmonia, todas acima da metade do máximo.'; const lv = (h.b ?? 0) + 1; if (lv > 5) return 'A harmonia deste item já está no máximo.'; const t = gear.harmonyBonus.find(x => (x.Level ?? x.Index) === lv), rate = a.id === LOWER ? t?.LowerStoneRate ?? 10 : t?.HigherStoneRate ?? 50; if (qty(a) > 1) a.dur--; else delete p.char.items[from]; if (roll(100) < rate) h.b = lv; else delete h.b; return '';
  }
  // Mistura do nível 380 na caixa comum do Goblin: um item, uma harmonia, uma pedra do guardião e até dez talismãs.
  function match380(list) {
    const main = list.filter(it => gear.guard.has(it.id)); if (!main.length) return null; const name = 'Opção dos itens de nível 380', it = main[0], n = i => list.filter(x => x.id === i).reduce((t, x) => t + qty(x), 0), M = gear.mix380, others = list.some(x => x !== it && ![HARMONY, GUARD, CHARM].includes(x.id));
    if (main.length > 1 || others || n(HARMONY) !== 1 || n(GUARD) !== 1) return { name, why: `Precisa de 1 item, 1 ${def(HARMONY).name} e 1 ${def(GUARD).name}.` }; if (it.up) return { name, why: 'Este item já tem a opção.' }; if (it.lv < 4 || !it.opt) return { name, why: 'O item precisa estar em +4 ou mais e ter opção +4 ou mais.' }; if (n(CHARM) > 10) return { name, why: 'No máximo 10 talismãs da sorte.' };
    return { name, it, rate: Math.min(100, M['Grade' + (it.lv < 7 ? 1 : it.lv < 10 ? 2 : it.lv <= 13 ? 3 : 4)] + n(CHARM)), zen: M.ReqMoney };
  }
  const LIST = { harmonia: ['dar', 'tirar', 'refinar', 'purificar'], encaixe: ['melhorar', 'semente', 'esfera', 'por', 'tirarEsfera', 'subir', 'apagar'] };
  return {
    MIX, quote, rub, brew, match380, sphereOf, orb, lasts, LIST,
    talk(p, n) { p.anvil = n; p.brew = null; send(p, { k: 'anvil', side: HARMONY_NPCS.has(n.type - 256) ? 0 : 1, pick: { 368: 'purificar', 369: 'refinar', 370: 'tirar' }[n.type - 256] ?? null }); },
    ask(p, d) {
      if (!p.anvil || !near(p, p.anvil)) { p.anvil = p.brew = null; send(p, { k: 'anvilbye' }); return tell(p, 'Fale com o NPC primeiro.'); } const name = String(d.mix ?? ''), at = Array.isArray(d.at) ? d.at.slice(0, 4).filter(Number.isInteger) : [], slot = Number.isInteger(d.slot) ? d.slot : -1;
      if (Object.hasOwn(SIDE, name) !== HARMONY_NPCS.has(p.anvil.type - 256)) return tell(p, 'Este NPC não faz essa mistura.'); if (name === 'dar' && d.keep === true) return accept(p, at[0]); if (d.go === true) return run(p, name, at, slot);
      const { m, l, result, sub, ...q } = quote(p, name, at, slot); send(p, { k: 'forge', mix: name, ...q, ...(sub && { sub: sub.map(r => ({ ...r, view: items.view(fresh(r.id)) })) }), ...(result && { result: result.map(it => items.face(one(it), p.char)) }), ...(l && name === 'dar' && { now: l[0].harm ? words(l[0], l[0].harm) : [] }), ...(l && m?.slot && { holes: l[0].sock.map(n => n < 0 ? 'vazio' : gear.stone(n)), full: !!m.full }) });
    },
  };
}
