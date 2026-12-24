// Ranking (UIRankingPanelV2 da IGC.dll, RankingDB.cpp e Database/07_RankingDB_Schema.sql) e os botões do painel F1: limpar a mochila e distribuir pontos.
// Cada participação soma ao que a pessoa já tem naquele evento e nível. Fica em ranking.json, ao lado das contas.
import fs from 'node:fs';
const TOP = 50, TOP_PLAYERS = 100, DELAY = 2000;
// Colunas somadas e ordem de cada tabela, como nos procedimentos do banco.
const T = { bc: { cols: ['plays', 'score'], by: ['score'], levels: 8 }, ds: { cols: ['score'], by: ['score'], levels: 7 }, cc: { cols: ['pvp', 'pve', 'exp', 'wins'], by: ['wins', 'pvp', 'pve'], levels: 7 }, it: { cols: ['wins', 'score', 'kills', 'relics', 'held', 'broken', 'plays'], by: ['score'], levels: 5 }, arca: { cols: ['kills', 'deaths'], by: ['kills'], guild: 1 }, csk: { cols: ['kills', 'deaths'], by: ['kills'], guild: 1 }, cst: { cols: ['crown', 'press'], by: ['crown', 'press'], guild: 1 } };

// h: send, tell, chars(), level(c), evo(c), guild(p), place(c), items, isBag, save, combat, purse, settle(p), refresh(p), busy(p)
export function loadLadder(file, h) {
  let data = {}, timer = null; try { data = JSON.parse(fs.readFileSync(file, 'utf8')); } catch (e) { if (e.code !== 'ENOENT') throw e; }
  const flush = () => { if (!timer) return; clearTimeout(timer); timer = null; fs.writeFileSync(file + '.tmp', JSON.stringify(data)); fs.renameSync(file + '.tmp', file); }, later = () => { timer ??= setTimeout(flush, DELAY); timer.unref?.(); };
  function add(kind, p, more, lv = 0) { const l = (data[kind] ??= {})[lv] ??= {}, e = l[p.name] ??= {}; e.cls = p.char.cls; e.evo = h.evo(p.char); if (T[kind].guild) e.guild = h.guild(p) ?? ''; for (const k in more) e[k] = (e[k] ?? 0) + more[k]; later(); }
  const rows = (kind, lv) => Object.entries(data[kind]?.[lv] ?? {}).map(([name, e]) => ({ name, ...e })).sort((a, b) => { for (const k of T[kind].by) if ((b[k] ?? 0) !== (a[k] ?? 0)) return (b[k] ?? 0) - (a[k] ?? 0); return 0; }).slice(0, TOP).map(e => [e.name, e.cls, e.evo, ...(T[kind].guild ? [e.guild] : []), ...T[kind].cols.map(k => Math.round(e[k] ?? 0))]);
  const people = cls => h.chars().filter(c => cls < 0 || c.cls === cls).sort((a, b) => h.level(b) - h.level(a)).slice(0, TOP_PLAYERS).map(c => [c.name, c.cls, h.evo(c), h.level(c), h.place(c)]);
  // ClearBagCMD (GMMng.cpp:4327): esvazia as bolsas sem tocar no que está vestido nem no que está em uso. Grátis em Common.ini.
  function clear(p) { if (h.busy(p) || p.dead) return h.tell(p, 'Termine o que está aberto primeiro.'); let n = 0; for (const k of Object.keys(p.char.items)) { const it = p.char.items[k]; if (!h.isBag(+k) || it.on || it.until && it.dur > 0) continue; delete p.char.items[k]; n++; } h.save(); h.refresh(p); h.tell(p, n ? 'Mochila limpa.' : 'Não há nada para limpar na mochila.'); }
  const STAT = ['str', 'agi', 'vit', 'ene', 'cmd'], base = (c, k) => h.classes[c.cls][k] ?? 0;
  // CGReqMassAddStats e CGReqMassDecStats (protocol.cpp:29539 e 29583): vários pontos de uma vez, para mais ou de volta aos livres. De volta é grátis em Common.ini.
  function points(p, s, n, back) {
    if (p.dead || h.busy(p)) return 'Agora não.'; if (!Number.isInteger(s) || s < 0 || s > 4 || !Number.isInteger(n) || n < 1 || n > 65535) return 'Escreva quantos pontos.';
    if (!back) return h.combat.raise(p.char, s, n); const c = p.char, k = STAT[s]; if (k === 'cmd' && c.cls !== 4) return 'Atributo inválido.'; if (c[k] - base(c, k) < n) return 'Não há tantos pontos para tirar deste atributo.'; h.combat.lower(c, k, n); return '';
  }
  const card = p => { const c = p.char; h.send(p, { k: 'stats', points: c.points ?? 0, l: ['str', 'agi', 'vit', 'ene', ...(c.cls === 4 ? ['cmd'] : [])].map((k, i) => [i, c[k], base(c, k)]) }); };
  function message(p, d) {
    if (d.k === 'top') { const kind = String(d.t); if (kind === 'all') { const cls = Number.isInteger(d.lv) ? d.lv : -1; h.send(p, { k: 'top', t: kind, lv: cls, l: people(cls) }); return true; } if (!Object.hasOwn(T, kind)) return true; const lv = T[kind].levels ? Math.min(T[kind].levels, Math.max(1, d.lv | 0)) : 0; h.send(p, { k: 'top', t: kind, lv, l: rows(kind, lv) }); return true; }
    if (d.k === 'clearbag') { clear(p); return true; }
    if (d.k === 'stats') { if (d.n !== undefined) { const why = points(p, d.s, d.n, !!d.back); if (why) h.tell(p, why); else { h.save(); h.settle(p); } } card(p); return true; }
    return false;
  }
  return { add, rows, people, message, flush, data: () => data };
}
