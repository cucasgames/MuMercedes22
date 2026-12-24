// Misturas do treinador de bichos (NPC 226): reviver cavalo e corvo, criar, subir, trocar o conjunto e evoluir o Guardião, evoluir para os bichos divinos.
// Regras: PetTrainerMix.cpp. Números: Data/GuardianItemMix.xml, que é igual ao GuardianMix.txt do cliente.
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
import { M, tally } from './season.mjs';
const id = (g, i) => g * 512 + i, BLESS = id(14, 13), FENRIR = id(13, 37);
export const TRAINER = 226, LIST = ['reviver', 'criar', 'nivel', 'conjunto', 'evoluir', 'divino'];

export function loadTrainer(dataDir, { items, mounts, tell, send, purse, show, save, near, roll = n => Math.floor(Math.random() * n) }) {
  const xml = fs.readFileSync(path.join(dataDir, 'GuardianItemMix.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), part = tag => { const m = new RegExp(`<${tag}>([\\s\\S]*?)</${tag}>`).exec(xml); if (!m) throw new Error('GuardianItemMix.xml sem ' + tag); return [...m[1].matchAll(/<\w+\s([^>]*?)\/>/g)].map(v => Object.fromEntries([...v[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], +a[2]]))); };
  const setting = mounts.setting, need = (a, cat, idx, n) => [1, 2, 3, 4, 5].filter(k => a[cat + k] >= 0).map(k => [id(a[cat + k], a[idx + k]), a[n + k]]);
  const recipe = a => ({ main: id(a.MainItemCat, a.MainItemIndex), lv: a.MainItemLevel, sub: need(a, 'SubItemCat', 'SubItemIndex', 'SubItemDur'), zen: a.ReqMoney, rate: a.SuccessRate, out: a.ResultItemCat < 0 ? 0 : id(a.ResultItemCat, a.ResultItemIndex), key: a.ID });
  const pets = part('PetItemCreation').map(recipe), births = part('GuardianItemCreation').map(recipe), rises = new Map(part('GuardianItemLevelUp').map(a => [a.ReqLevel, { sub: need(a, 'ItemCat', 'ItemIndex', 'ItemCount'), zen: a.ReqMoney, rate: a.SuccessRate, fail: a.FailType }])), swaps = new Map(part('GuardianItemOptChange').map(a => [a.ReqGuardianNum, { sub: [[id(a.SubItemCat, a.SubItemIndex), 1]], sets: a.MaxOptCount }]));
  const ups = part('GuardianItemUpgrade').map(recipe), rare = part('GuardianItemUpgradeSpecial').map(a => ({ n: a.ReqGuardianNum, id: id(a.ItemCat, a.ItemIndex), odds: a.Probability })), divine = part('PetItemUpgrade').map(recipe), gods = part('PetItemUpgradeSpecial').map(a => ({ key: a.MixID, id: id(a.ItemCat, a.ItemIndex), odds: a.Probability }));
  const def = i => items.defs.get(i), guard = it => mounts.guardOf(it.id), fresh = (i, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more }), full = it => { it.dur = Math.max(1, items.durability(def(it.id), it.lv, it)); return it; };
  for (const r of [...pets, ...births, ...ups, ...divine]) for (const i of [r.main, r.out, ...r.sub.map(s => s[0])]) if (i && !def(i)) throw new Error('Mistura do treinador com item desconhecido: ' + i);
  // Cada mistura: acha a receita do item principal. Texto = o motivo da recusa.
  const MIX = {
    reviver: { name: 'Reviver bicho', find: it => pets.find(r => r.main === it.id && r.lv === it.lv) ?? 'Ponha um espírito do cavalo ou do corvo.', lose: 'Na falha tudo é perdido.' },
    criar: { name: 'Criar Guardião', find: it => births.find(r => r.main === it.id && r.lv === it.lv) ?? `Ponha ${def(births[0].main).name}.` },
    nivel: { name: 'Subir o Guardião', find: it => !guard(it) ? 'Ponha um Guardião.' : rises.get(it.lv) ?? 'Este Guardião já está no nível máximo.', lose: 'Na falha o nível pode cair.' },
    conjunto: { name: 'Trocar o conjunto', find: it => (guard(it) && swaps.get(guard(it))) || (guard(it) ? 'Este Guardião não tem conjunto para trocar.' : 'Ponha um Guardião.') },
    evoluir: { name: 'Evoluir o Guardião', find: it => !guard(it) ? 'Ponha um Guardião.' : ups.find(r => r.main === it.id && r.lv === it.lv) ?? (ups.some(r => r.main === it.id) ? 'O Guardião precisa estar entre +11 e +15.' : 'Este Guardião já é o último.'), lose: 'Na falha o Guardião volta a +0.' },
    divino: { name: 'Bicho divino', find: it => { const r = divine.find(r => r.main === it.id); return !r ? 'Ponha um cavalo negro ou um corvo negro.' : mounts.lvl(it) < r.lv ? `O bicho precisa estar no nível ${r.lv}.` : r; }, lose: 'Na falha o bicho e os materiais são perdidos.' },
  };
  const qty = it => def(it.id).stack ? Math.max(1, it.dur) : 1, pocket = (p, not) => Object.entries(p.char.items).map(([k, it]) => [+k, it]).filter(([k]) => isBag(k) && k !== not), have = (p, i, not) => pocket(p, not).reduce((t, [, it]) => t + (it.id === i ? qty(it) : 0), 0);
  function spend(p, i, n, not) { for (const [k, it] of pocket(p, not)) { if (n <= 0) return; if (it.id !== i) continue; const q = qty(it), took = Math.min(q, n); n -= took; if (took === q) delete p.char.items[k]; else it.dur = q - took; } }
  function quote(p, name, at) {
    const m = Object.hasOwn(MIX, name) ? MIX[name] : null; if (!m) return { why: 'Mistura desconhecida.' }; const it = isBag(at) ? p.char.items[at] : null; if (!it) return { why: 'Coloque o item principal.' }; if (it.on) return { why: 'Guarde o bicho antes de misturar.' };
    const r = m.find(it); if (typeof r === 'string') return { why: r }; const sub = r.sub.map(([i, n]) => ({ id: i, need: n, have: have(p, i, at) }));
    const out = name === 'nivel' ? { ...it, lv: it.lv + 1 } : name === 'conjunto' ? it : fresh(r.out || gods.find(g => g.key === r.key).id); return { m, r, it, at, sub, zen: r.zen ?? 0, rate: (r.rate ?? 1000000) / 10000, out, short: sub.some(s => s.have < s.need) };
  }
  // Sorte e opção dos bichos: um em cinco; e um sorteio entre +3 (4 %), +2 (10 %) e +1 (20 %).
  const gifts = () => { const luck = roll(5) === 0 ? 1 : 0, r = roll(100), k = roll(3); return { luck, opt: k === 0 ? (r < 4 ? 3 : 0) : k === 1 ? (r < 10 ? 2 : 0) : r < 20 ? 1 : 0 }; };
  function run(p, name, at) {
    const q = quote(p, name, at); if (q.why) return tell(p, q.why); if (q.short) return tell(p, 'Faltam materiais.'); if (p.char.zen < q.zen) return tell(p, 'Zen insuficiente.');
    const { it, r } = q, bag = p.char.items, luck = roll(1000000) < (r.rate ?? 1000000), pay = () => { p.char.zen -= q.zen; for (const s of q.sub) spend(p, s.id, s.need, at); }, done = (good, text, k = -1) => { save(); purse(p); send(p, { k: 'tamed', mix: name, good, text, at: k }); };
    if (name === 'conjunto') { pay(); it.gua = { ...it.gua, e: roll(r.sets) }; return done(true, 'O conjunto do Guardião foi trocado.', at); }
    if (name === 'nivel') { pay(); if (luck) it.lv++; else if (r.fail === 1) it.lv = Math.max(0, it.lv - 1); else if (r.fail === 2) it.lv = 0; it.dur = Math.min(it.dur, items.durability(def(it.id), it.lv, it)); return done(luck, luck ? `O Guardião subiu para +${it.lv}.` : r.fail ? `Falhou: o Guardião desceu para +${it.lv}.` : 'Falhou: o Guardião manteve o nível.', at); }
    let i = r.out; if (name === 'evoluir') i = rare.find(v => v.n === mounts.guardOf(r.out) && roll(1000000) + 1 <= v.odds)?.id ?? i; if (name === 'divino' && !i) { let n = roll(1000000); const l = gods.filter(g => g.key === r.key); i = (l.find(g => (n -= g.odds) < 0) ?? l.at(-1)).id; }
    const v = fresh(i); if (name === 'criar') mounts.endow(v); else if (name === 'evoluir') mounts.endow(v, { min: (it.gua?.o?.length ?? 0) >= 3 ? 2 : 0 }); else { Object.assign(v, gifts(), { pl: 1, px: 0 }); v.skill = name === 'reviver' || roll(100) < Math.trunc(r.rate / 50000) + 6 ? 1 : 0; } full(v);
    const spare = { ...p.char, items: { ...bag } }; if (items.put(spare, v) < 0) return tell(p, 'Não há espaço no inventário para o resultado.'); pay();
    if (!luck) { if (name === 'evoluir') { it.lv = 0; it.dur = Math.min(it.dur, items.durability(def(it.id), 0, it)); return done(false, 'Falhou: o Guardião voltou a +0.', at); } delete bag[at]; return done(false, 'A mistura falhou: tudo foi perdido.'); }
    delete bag[at]; const k = items.put(p.char, v); if (k < 0) throw new Error('sem lugar para o resultado'); return done(true, `Saiu ${def(i).name}.`, k);
  }
  return {
    MIX, quote, run, rare, gods,
    talk(p, n) { p.tamer = n; send(p, { k: 'tamer', list: LIST.map(k => [k, MIX[k].name, MIX[k].lose ?? '']) }); },
    ask(p, d) {
      if (!p.tamer || !near(p, p.tamer)) { p.tamer = null; send(p, { k: 'tamerbye' }); return tell(p, 'Fale com o treinador primeiro.'); } const name = String(d.mix ?? ''), at = Number.isInteger(d.at) ? d.at : -1; if (d.go === true) return run(p, name, at);
      const q = quote(p, name, at); if (q.why) return send(p, { k: 'tame', mix: name, why: q.why }); send(p, { k: 'tame', mix: name, at, zen: q.zen, rate: q.rate, short: q.short, sub: q.sub.map(s => ({ ...s, view: items.view(fresh(s.id)) })), out: items.face(q.out, p.char) });
    },
    // Joia sobre a montaria na mochila. Guardião: 1 Bless enche a durabilidade (CGReqGuardianRepair). Nulo: não é caso daqui; '' deu certo; texto é a recusa.
    mend(p, from, to) {
      const j = p.char.items[from], it = p.char.items[to]; if (j?.id !== BLESS || !it) return null;
      if (it.id === FENRIR) { // IsExceptionJewelOfBlessInchant: 60 % de chance de recuperar de 50 a 199
        const top = items.durability(def(it.id), it.lv, it); if (it.dur >= top) return 'Este Fenrir não precisa de conserto.'; const good = roll(10000) < setting(['Red', 'Black', 'Blue', '', 'Gold'][it.fen ?? 0] + 'FenrirRepairRate'); if (good) it.dur = Math.min(top, it.dur + roll(setting('FenrirsRandomRepairValue')) + setting('FenrirsStaticRepairValue'));
        if (qty(j) > 1) j.dur--; else delete p.char.items[from]; save(); purse(p); tell(p, good ? `O Fenrir foi consertado: ${it.dur} de ${top}.` : 'O conserto falhou: a joia foi gasta.'); return '';
      } if (!guard(it)) return null; const top = items.durability(def(it.id), it.lv, it); if (it.dur >= top) return 'Este Guardião não precisa de conserto.';
      it.dur = top; if (qty(j) > 1) j.dur--; else delete p.char.items[from]; save(); purse(p); if (it.on) show(p); tell(p, 'O Guardião foi consertado.'); tally(p, M.guard); return '';
    },
  };
}
