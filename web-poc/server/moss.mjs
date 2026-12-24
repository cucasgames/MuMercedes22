// Moss, o apostador (NPC 492): MiracleBoxShop.cpp e MiracleBoxShop.xml. Cada caixa cobra zen ou itens e sorteia um prêmio pelo peso (Rate).
import fs from 'node:fs'; import path from 'node:path';
import { openLang } from '../tools/lang.mjs'; import { isBag } from '../web/rules.js';
export const MOSS = 492; const id = (g, i) => g * 512 + i, WAIT = 500, attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]]));
// Nomes das caixas: mboxshop.txt do cliente, traduzidos.
const NAMES = ['Espadas do Moss', 'Cajados do Moss', 'Arcos e armas', 'Cetros do Moss', 'Bastões do Moss', 'Joia da Bênção', 'Joia da Alma', 'Moeda Milagrosa', 'Joias e acessórios', 'Guardião', 'Milagre do Moss'];
export function loadMoss(dataDir, clientData, { items, drops, tell, send, save, purse, room, near, everyone, chance = n => Math.floor(Math.random() * n) }) {
  const X = fs.readFileSync(path.join(dataDir, 'MiracleBoxShop.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), part = t => new RegExp(`<${t}>([\\s\\S]*?)</${t}>`).exec(X)[1];
  const rates = new Map([...part('RewardSettings').matchAll(/<Section ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => [a.ID, a])), loud = new Set([...part('RewardNotificationItems').matchAll(/<Item ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => id(a.Cat, a.Index)));
  const boxes = [...part('ItemRewardList').matchAll(/<Section ([^>]*)>([\s\S]*?)<\/Section>/g)].map(([, h, b]) => { const a = attrs(h), get = t => [...new RegExp(`<${t}>([\\s\\S]*?)</${t}>`).exec(b)[1].matchAll(/<Item ([^>]*)\/>/g)].map(m => attrs(m[1])); return { n: a.ID, on: a.Active === 1, name: NAMES[a.ID] ?? a.Name, pay: get('Input'), l: get('Reward').filter(r => r.Rate > 0 && items.defs.has(id(r.Cat, r.Index))) }; });
  // Os quatro prêmios à mostra são os quatro primeiros da lista do cliente.
  const shown = new Map(); { let box = null, part = 0; for (const line of openLang(path.dirname(clientData)).read('mboxshop(kor).txt').toString('latin1').split(/\r?\n/)) { const v = line.trim().split(/\s+/); if (/^\d+\s+"/.test(line)) { box = +v[0]; part = 0; shown.set(box, []); } else if (v[0] === 'end') part++; else if (box !== null && part === 1 && v.length >= 3 && shown.get(box).length < 4) shown.get(box).push(id(+v[1], +v[2])); } }
  const zen = b => b.pay[0].ItemCat < 0 ? b.pay[0].Cost : 0, need = b => zen(b) ? [] : b.pay.map(a => ({ id: id(a.ItemCat, a.ItemIndex), n: a.Cost })), size = it => items.defs.get(it.id).stack > 1 ? Math.max(1, it.dur) : 1;
  const bag = c => Object.entries(c.items).filter(([k]) => isBag(+k)), have = (c, i) => bag(c).reduce((s, [, it]) => s + (it.id === i ? size(it) : 0), 0);
  const look = i => items.view({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }), face = b => ({ n: b.n, name: b.name, zen: zen(b), need: need(b).map(o => ({ ...o, it: look(o.id) })), show: (shown.get(b.n) ?? []).filter(i => items.defs.has(i)).map(look) });
  function talk(p, npc) { if (p.trade || p.vault || p.stall || p.dead) return tell(p, 'Agora não.'); p.moss = npc; send(p, { k: 'moss', l: boxes.filter(b => b.on).map(face) }); }
  function step(p) { if (p.moss && !near(p, p.moss)) { p.moss = null; send(p, { k: 'mossbye' }); } }
  function draw(b) { let r = chance(b.l.reduce((s, a) => s + a.Rate, 0)); return b.l.find(a => (r -= a.Rate) < 0); }
  // Habilidade, sorte, adicional e excelente têm chance própria, por milhão. ESTIMADO: o adicional sai de +0 a +16 (0 a 4), como na regra sem Is28Opt.
  function make(b, a) { const k = rates.get(b.n), hit = (v, r) => v && chance(1000000) < r; return drops.forge({ ...a, Skill: hit(a.Skill, k.SkillRate) ? 1 : 0, Luck: hit(a.Luck, k.LuckRate) ? 1 : 0, Option: hit(a.Option, k.OptionRate) ? chance(5) : 0, Exc: a.Exc !== -1 && chance(1000000) < k.ExcRate ? a.Exc : -1 }); }
  function buy(p, n) {
    const c = p.char, b = boxes.find(b => b.n === n && b.on), fail = m => { if (m) tell(p, m); send(p, { k: 'mossgot', ok: false }); }, now = Date.now();
    if (!p.moss || !near(p, p.moss)) return fail('Fale com o Moss primeiro.'); if (!b?.l.length || p.trade || p.vault || p.stall || p.dead) return fail('Agora não.'); if (now - (p.mossAt ?? 0) < WAIT) return fail(); if (!room(c)) return fail('Não há espaço no inventário.');
    if (zen(b) ? c.zen < zen(b) : need(b).some(o => have(c, o.id) < o.n)) return fail(zen(b) ? 'Zen insuficiente.' : 'Faltam itens para abrir esta caixa.');
    c.zen -= zen(b); for (const o of need(b)) { let left = o.n; for (const [k, it] of bag(c)) { if (!left) break; if (it.id !== o.id) continue; const q = size(it), take = Math.min(q, left); left -= take; if (q > take) it.dur -= take; else delete c.items[k]; } }
    const it = make(b, draw(b)); items.put(c, it); p.mossAt = now; save(); purse(p); send(p, { k: 'mossgot', ok: true, it: items.view(it) }); const name = items.defs.get(it.id).name; tell(p, `Você ganhou: ${name}.`); if (loud.has(it.id)) everyone(`${c.name} teve sorte e ganhou ${name} com o Moss!`);
  }
  function message(p, d) { if (d.k === 'moss') { buy(p, d.n); return true; } if (d.k === 'mossbye') { p.moss = null; return true; } return false; }
  return { boxes, shown, talk, step, message, buy, make, draw, face };
}
