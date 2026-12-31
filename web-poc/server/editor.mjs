// Edição de personagem pelo painel da administração (NOSSO): números, itens do corpo, da mochila e do baú. Cada mudança vale na hora, com a pessoa jogando ou não.
// Item que precisa de dados próprios para nascer (pentagramas, errtels, brincos, muuns, artefatos, cartas e núcleos de asa) aparece, sai e muda de lugar, mas não é criado aqui.
import { createHash } from 'node:crypto';
import { BAG, COLS, clash, evoOf, isBag, refusal, rowsOf, titleOf, total } from '../web/rules.js';
const int = Math.trunc, whole = (n, a, b) => Number.isInteger(n) && n >= a && n <= b, MOST = 2e9, PAGE = 15, TABS = 10, SHOWN = 60;
const OWN = new Set([12, 20, 22, 23, 24, 25, 26, 28, 29, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43]), BORN = new Set([19, ...OWN]); // KindA sem criação pelo painel
const STATS = [['str', 'Força'], ['agi', 'Agilidade'], ['vit', 'Vitalidade'], ['ene', 'Energia'], ['cmd', 'Comando']];
export function loadEditor(h) {
  const { items } = h, { defs } = items, gear = items.gear ?? h.combat.gear, fail = t => { throw Object.assign(new Error(t), { said: true }); };
  const sign = it => createHash('sha1').update(JSON.stringify(it)).digest('hex').slice(0, 16), strong = c => ({ ...c, str: 65535, agi: 65535, vit: 65535, ene: 65535, cmd: 65535, level: 400, ml: 1400 }), online = c => [...h.players.values()].find(p => p.char === c);
  // Com b.kit, quem se edita é o personagem modelo da classe (starter.mjs): não está numa conta, não joga e não tem baú.
  function find(b) { if (b.kit !== undefined) { const c = h.starter.model(whole(b.kit, 0, 15) ? b.kit : fail('Classe desconhecida.')); return { kit: true, c, a: { name: 'kit inicial', chars: [c], vault: { items: {}, zen: 0 } } }; } const a = typeof b.account === 'string' && h.accounts.of(b.account) || fail('Conta não encontrada.'), c = a.chars.find(c => c.name === b.name) ?? fail('Personagem não encontrado.'); return { a, c, p: online(c), who: [...h.players.values()].find(p => p.account === a) }; }
  function free(e) { if (e.who && h.busy(e.who)) fail(`${e.who.name} está com a loja, o baú, a troca ou outra janela aberta. Peça para fechar ou tente daqui a pouco.`); }
  // ---- onde os itens ficam: 'p' é a pessoa (corpo e mochila); 0 a 9, a aba do baú da conta
  const spot = (w, e) => e.kit && w !== 'p' ? fail('O kit não tem baú.') : w === 'p' || whole(w, 0, TABS - 1) ? w : fail('Lugar desconhecido.'), shelf = (e, w, make) => { if (w === 'p') return e.c.items ??= {}; const v = h.chest(e.a); return w ? (make ? (v.more ??= {})[w] ??= {} : v.more?.[w] ?? {}) : v.items; };
  const height = e => PAGE * (1 + Math.min(1, h.chest(e.a).ext ?? 0)), tidy = e => { const v = h.chest(e.a); for (const n in v.more) if (!Object.keys(v.more[n]).length) delete v.more[n]; if (v.more && !Object.keys(v.more).length) delete v.more; };
  // Por que o item não pode ficar nesta casa ('' se pode). but: a casa de onde ele sai.
  function room(e, w, at, it, but = -1) {
    const map = Object.fromEntries(Object.entries(shelf(e, w)).filter(([k]) => +k !== but)); if (!Number.isInteger(at) || at < 0) return 'Lugar inválido.';
    if (w === 'p') { const seen = Object.fromEntries(Object.entries(map).map(([k, o]) => [k, items.view(o)])); seen[-1] = items.view(it); const why = refusal(seen, -1, at, strong(e.c)); return !why ? '' : { ocupado: 'Este lugar está ocupado.', classe: `${titleOf(e.c)} não usa este item.`, 'lugar errado': 'Este item não vai neste lugar do corpo.', 'duas mãos': 'A arma de duas mãos ocupa as duas.', 'só um': 'Só se usa um deste por vez.' }[why] ?? 'O item não cabe neste lugar.'; }
    const { w: a, h: b } = defs.get(it.id), x = at % COLS, y = int(at / COLS); if (x + a > COLS || y + b > height(e) || int(y / PAGE) !== int((y + b - 1) / PAGE)) return 'O item não cabe neste lugar.'; return Object.entries(map).some(([k, o]) => { const d = defs.get(o.id); return clash(x, y, a, b, k % COLS, int(k / COLS), d.w, d.h); }) ? 'Este lugar está ocupado.' : '';
  }
  const places = (e, w) => w === 'p' ? Array.from({ length: COLS * rowsOf(e.c) }, (_, i) => BAG + i) : Array.from({ length: COLS * height(e) }, (_, i) => i);
  // ---- o que o painel pode criar
  const real = d => d.name && d.w > 0 && d.h > 0 && d.id >> 9 !== 16, makes = d => !!d && real(d) && !BORN.has(d.ka) && !items.own?.(d.id), arms = d => d.id >> 9 < 12 && d.part >= 0, traits = d => { const p = h.vendors.traits(d), box = !p.gear && !p.pile && d.id >> 9 > 11; return { ...p, top: p.gear ? 15 : box ? 15 : p.top, low: 0 }; };
  // Opções excelentes (ou as da asa) e conjuntos antigos que o item aceita. O texto é o mesmo da dica do jogo.
  const wears = d => d.ka === 6 ? 'wing' : 'exc', plate = (d, n) => ({ id: d.id, lv: 0, opt: 0, luck: 0, skill: 0, dur: 1, ...(n < 6 ? { [wears(d)]: 32 >> n } : { ext: [n] }) }), nums = d => traits(d).gear ? [...new Set(gear.excOf(d).map(o => o.n))].sort((a, b) => a - b) : [];
  const choices = d => nums(d).map(n => [n, gear.tips(plate(d, n))[0]?.[1] ?? `Opção ${n + 1}`]), suits = d => [1, 2, 16, 32].flatMap((v, i) => { const s = gear.sets.get(gear.tiers.get(d.id)?.[i]); return s ? [[v, s.name]] : []; });
  function build(o, was = null) {
    const d = defs.get(o?.id); if (!d || !was && !makes(d)) fail('Este item não pode ser criado pelo painel.'); const t = traits(d), it = was ? { ...was } : { id: d.id, lv: 0, skill: 0, luck: 0, opt: 0, dur: 0 };
    if (!whole(o.lv, 0, Math.max(t.top, was?.lv ?? 0))) fail(`${d.name}: nível de 0 a ${t.top}.`); if (!whole(o.opt, 0, 7) || !whole(o.luck, 0, 1) || !whole(o.skill, 0, 1) || !whole(o.dur, 0, 255)) fail(`${d.name}: valores errados.`); it.lv = o.lv; if (t.gear) Object.assign(it, { opt: o.opt, luck: o.luck }); if (t.art) it.skill = o.skill;
    if (t.gear) {
      const all = nums(d), on = Array.isArray(o.exc) ? [...new Set(o.exc)] : [], set = o.set || 0; if (on.some(n => !all.includes(n))) fail(`${d.name}: opção que este item não tem.`); if (set && !suits(d).some(s => s[0] === set)) fail(`${d.name}: não existe neste conjunto.`); if (set && on.length) fail('Escolha opções excelentes ou conjunto antigo, não os dois.');
      const bits = on.filter(n => n < 6).reduce((b, n) => b | 32 >> n, 0), ext = on.filter(n => n >= 6); delete it.exc; delete it.wing; delete it.ext; if (bits) it[wears(d)] = bits; if (ext.length) it.ext = ext; if (set) { if (((was?.set ?? 0) & 51) !== set) it.set = set | 4; } else delete it.set;
    }
    const max = items.durability(d, it.lv, it); it.dur = t.pile ? Math.max(1, Math.min(o.dur || 1, t.pile)) : was && o.dur <= max && o.dur !== was.dur ? o.dur : was && was.lv === it.lv ? Math.min(was.dur, 255) : max; if (!was) h.combat.tree.gear.mark?.(it, d); return items.whole(it);
  }
  function face(it, c) {
    const d = defs.get(it.id), { cost, buy, ...v } = h.vendors.face(it), seen = items.face(it, c); return { ...v, ...traits(d), cls: d.classes[c.cls] ? c.cls : v.cls, name: seen.name, made: makes(d), max: items.durability(d, it.lv, it), exc: nums(d).filter(n => gear.owns(it, n)), choices: choices(d), set: (it.set ?? 0) & 51, sets: suits(d), on: !!it.on, until: it.until, tips: (seen.tips ?? []).map(t => t[1]).slice(0, 40), sig: sign(it) };
  }
  // ---- telas
  const life = c => { const b = h.classes[c.cls], g = h.combat.growth[c.cls], n = total(c) - 1; c.life = b.life + n * g.life + (c.vit - b.vit) * g.perVit; c.mana = b.mana + n * g.mana + (c.ene - b.ene) * g.perEne; };
  function view(b) {
    const e = find(b), { a, c, p, who } = e, w = whole(b.tab, 0, TABS - 1) ? b.tab : 0, v = h.chest(a), rows = m => Object.entries(m).filter(([, it]) => defs.has(it.id)).map(([k, it]) => ({ place: +k, ...face(it, c) }));
    return { ...(e.kit && { kit: c.cls, on: h.starter.conf().on }), account: a.name, name: c.name, cls: c.cls, title: titleOf(c), evo: evoOf(c), online: !!p, busy: !!who && h.busy(who), map: p ? h.where(p.zone.n) : Number.isInteger(c.map) ? h.where(c.map) : '', values: Object.fromEntries(['level', 'ml', 'points', ...STATS.map(s => s[0]), 'zen', 'ruud', 'resets'].map(k => [k, c[k] ?? 0])), limits: limits(c), trees: [3, 4].filter(n => h.used(c, n)), skills: h.skills.known(c).length, rows: rowsOf(c), items: rows(c.items ?? {}), tab: w, tabs: Array.from({ length: TABS }, (_, n) => [n < h.spaces(a) ? 1 : 0, Object.keys(shelf(e, n)).length]), height: height(e), chest: rows(shelf(e, w)), chestZen: v.zen };
  }
  const limits = c => { const { third, top } = h.combat.MASTER, evo = evoOf(c); return { level: [1, h.combat.maxLevel], ml: [0, evo < 3 ? 0 : evo < 4 ? third : top], points: [0, 200000], ...Object.fromEntries(STATS.map(([k], i) => [k, [h.classes[c.cls][k] ?? 0, k === 'cmd' && c.cls !== 4 ? h.classes[c.cls][k] ?? 0 : h.combat.limits[i]]])), zen: [0, items.MAX_ZEN], ruud: [0, MOST], resets: [0, 100] }; };
  const NAMES = { level: 'Nível', ml: 'Nível master', points: 'Pontos livres', zen: 'Zen', ruud: 'Ruud', resets: 'Resets', ...Object.fromEntries(STATS) };
  function done(e, tab) { if (e.kit) { h.starter.keep(e.c); return view({ kit: e.c.cls }); } tidy(e); h.accounts.save(); if (e.p) { h.redress(e.p); h.purse(e.p); h.resets().show(e.p); } return view({ account: e.a.name, name: e.c.name, tab }); }
  function values(b) {
    const e = find(b), { c } = e, lim = limits(c), o = {}; free(e); for (const k in lim) { const v = b.values?.[k]; if (v === (c[k] ?? 0)) { o[k] = v; continue; } if (!whole(v, ...lim[k])) fail(lim[k][0] === lim[k][1] ? `${NAMES[k]}: esta classe não muda isto agora.` : `${NAMES[k]}: de ${lim[k][0].toLocaleString('pt-BR')} a ${lim[k][1].toLocaleString('pt-BR')}.`); o[k] = v; }
    // Cada nível master dá um ponto: até o da 3ª classe, na árvore de mestre; daí em diante, na da 4ª.
    const { third, points } = h.combat.MASTER, part = n => [Math.min(n, third), Math.max(0, Math.min(n, points) - third)], [a3, a4] = part(c.ml ?? 0), [b3, b4] = part(o.ml), t3 = (c.tree3 ?? 0) + b3 - a3, t4 = (c.tree4 ?? 0) + b4 - a4; if (t3 < 0 || t4 < 0) fail('Os pontos deste nível master já foram gastos. Zere a árvore antes de baixar.');
    const said = Object.keys(o).filter(k => o[k] !== (c[k] ?? 0)).map(k => `${NAMES[k]} ${c[k] ?? 0} -> ${o[k]}`); if (!said.length) fail('Nada mudou.');
    if (o.level !== c.level) c.exp = o.level > 1 ? h.next(o.level - 1) : 0; if (o.ml !== (c.ml ?? 0)) { c.mexp = 0; c.tree3 = t3; if (t4 || c.tree4) c.tree4 = t4; } for (const k in o) if (o[k] !== (c[k] ?? 0)) c[k] = o[k]; life(c); return [done(e, b.tab), said.join(', ')];
  }
  const word = it => `${defs.get(it.id).name}${it.lv ? ' +' + it.lv : ''}${defs.get(it.id).stack > 1 ? ' x' + it.dur : ''}`, at = w => w === 'p' ? 'mochila' : `baú ${w + 1}`;
  function held(e, w, place, sig) { const it = shelf(e, w)[place]; if (!it || sign(it) !== sig) fail('Este item mudou de lugar ou já saiu. A tela foi atualizada: confira de novo.'); if (e.p && it.on && w === 'p') fail('A pessoa está usando este item agora. Peça para ela guardar.'); return it; }
  function give(b) { const e = find(b), w = spot(b.where, e), it = build(b.o); free(e); let place = b.place; if (place === undefined || place === null) { place = places(e, w).find(k => !room(e, w, k, it)); if (place === undefined) fail('Não há espaço livre para este item.'); } const why = room(e, w, place, it); if (why) fail(why); shelf(e, w, true)[place] = it; return [done(e, b.tab), `deu ${word(it)} (${at(w)})`]; }
  function change(b) { const e = find(b), w = spot(b.where, e); free(e); const was = held(e, w, b.place, b.sig); if (!makes(defs.get(was.id))) fail('Este tipo de item não pode ser alterado aqui; só movido ou retirado.'); const it = build({ ...b.o, id: was.id }, was); shelf(e, w)[b.place] = it; return [done(e, b.tab), `mudou ${word(was)} para ${word(it)} (${at(w)})`]; }
  function drop(b) { const e = find(b), w = spot(b.where, e); free(e); const it = held(e, w, b.place, b.sig); delete shelf(e, w)[b.place]; return [done(e, b.tab), `tirou ${word(it)} (${at(w)}) ${JSON.stringify(it)}`]; } // o registro guarda o item inteiro
  function move(b) { const e = find(b), w = spot(b.where, e), to = spot(b.dest, e); free(e); const it = held(e, w, b.place, b.sig); if (w === to && b.place === b.to) return [view({ ...b }), '']; const why = room(e, to, b.to, it, w === to ? b.place : -1); if (why) fail(why); delete shelf(e, w)[b.place]; shelf(e, to, true)[b.to] = it; return [done(e, b.tab), `moveu ${word(it)} (${at(w)} para ${at(to)})`]; }
  // Todas as magias que os livros e orbes ensinam à classe, sem conferir nível e atributos. A que é de uma evolução mais alta fica de fora.
  function teach(b) { const e = find(b), { c } = e, had = h.skills.known(c).length; free(e); c.skills ??= []; const s = { ...strong(c), skills: c.skills }; for (const o of h.vendors.books(c.cls)) h.skills.learn(s, { id: o.id, lv: o.lv, skill: 0, luck: 0, opt: 0, dur: 1 }); const n = h.skills.known(c).length - had; if (!n) fail('Já conhece todas as magias desta evolução.'); return [done(e, b.tab), `ensinou ${n} magias`]; }
  function evolve(b) { const e = find(b); if (e.kit) fail('O personagem novo começa na primeira classe.'); if (!e.p) fail('Para evoluir a classe a pessoa precisa estar jogando.'); free(e); const from = titleOf(e.c); if (h.quests.promote(e.p) === false) fail('Já está na última evolução.'); return [done(e, b.tab), `evoluiu de ${from} para ${titleOf(e.c)}`]; }
  function rescue(b) { const e = find(b), to = h.town(); if (e.kit) fail('O personagem novo já nasce no lugar da classe dele.'); if (e.p) { free(e); if (e.p.dead || e.p.travel) fail('Espere a pessoa voltar ou terminar de mudar de mapa.'); h.travel(e.p, to); } else Object.assign(e.c, { map: to.map, x: to.x, y: to.y }); return [done(e, b.tab), 'levou para Lorencia']; }
  // ---- kit inicial: resumo das classes, um item para todas e modelo de volta ao começo
  const kits = () => ({ on: h.starter.conf().on, l: h.classes.map(c => { const m = h.starter.model(c.id); return { id: c.id, name: c.name, n: Object.keys(m.items).length, level: m.level }; }) });
  function share(b) {
    const e = find({ kit: b.kit }), it = held(e, 'p', b.place, b.sig), l = []; let had = 0; for (const { id, name } of h.classes) { if (id === b.kit) continue; const o = find({ kit: id }); if (Object.values(o.c.items).some(x => sign(x) === sign(it))) { had++; continue; } const to = places(o, 'p').find(k => !room(o, 'p', k, it)); if (to === undefined) { l.push(name); continue; } o.c.items[to] = structuredClone(it); h.starter.keep(o.c); }
    return [{ ...view({ kit: b.kit }), full: l, had }, `pôs ${word(it)} no kit das outras classes`];
  }
  function blank(b) { find({ kit: b.kit }); h.starter.clear(b.kit); return [view({ kit: b.kit }), 'voltou o kit ao começo']; }
  // Procura como a do editor de lojas, mas com tudo que pode ser criado, mesmo sem preço. As que a classe usa vêm antes.
  function search(b) {
    const q = String(b.q ?? '').slice(0, 40).toLowerCase(), kind = String(b.kind ?? ''), cls = whole(b.cls, 0, 15) ? b.cls : -1, own = d => cls < 0 || !d.classes.some(x => x) || d.classes[cls] > 0; if (q.length < 2 && !h.vendors.isKind(kind)) return { l: [] };
    return { l: [...defs.values()].filter(d => makes(d) && (!q || items.named(d, q)) && (!h.vendors.isKind(kind) || h.vendors.isKind(kind, d)) && own(d)).sort((a, b) => a.drop - b.drop || a.id - b.id).slice(0, SHOWN).map(d => ({ ...face(items.whole({ id: d.id, lv: 0, skill: 0, luck: 0, opt: 0, dur: d.stack > 1 ? 1 : items.durability(d, 0) }), { cls: Math.max(cls, 0), level: 400 }) })) };
  }
  return { kits, share, blank, view, values, give, change, drop, move, teach, evolve, rescue, search, makes };
}
