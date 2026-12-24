// Registro de caça: HuntingRecord.cpp e HuntingRecord.xml. Só anota com o MU Helper ligado: um registro por dia e mapa, e o da sessão, que zera a cada partida.
import fs from 'node:fs'; import path from 'node:path';
const DAY = 86400, NEAR_DAY = 86397, KEEP = 200, LABYRINTH = 115, QUEST = 121; // MAX_HUNTING_RECORD_DATA
const blank = () => ({ sec: 0, nor: 0, pen: 0, heal: 0, kill: 0, exp: 0, bonus: 0, base: 0 });
const stamp = t => { const d = new Date(t); return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`; };

// h: send, tell, players, total(c), home(p) → mapa do registro, find(nome) → personagem guardado
export function loadHunting(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'HuntingRecord.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), part = t => new RegExp(`<${t}>([\\s\\S]*?)</${t}>`).exec(xml)?.[1] ?? '';
  const on = /<HuntingRecord[^>]*Enable="1"/.test(xml), maps = new Set([...part('MapIncluded').matchAll(/<Map Index="(\d+)"/g)].map(m => +m[1])), spare = new Set([...part('MonstersExcluded').matchAll(/<Monster Index="(\d+)"/g)].map(m => +m[1]));
  const time = () => h.now?.() ?? Date.now(), place = p => h.home(p), list = c => c.hunts ??= [];
  // O registro de hoje neste mapa. Um novo recomeça o relógio e a sessão.
  function today(p, make = true) {
    const map = place(p), d = stamp(time()), l = list(p.char); let r = l.find(r => r.map === map && r.d === d); if (r || !make || !maps.has(map)) return r ?? null;
    r = { map, d, lv: h.total(p.char), ...blank(), nMax: 0, nMin: 0, pMax: 0, pMin: 0, gotN: 0, gotP: 0 }; l.push(r); if (l.length > KEEP) l.shift(); Object.assign(p.record, { from: time(), before: 0, now: blank() }); return r;
  }
  const busy = p => on && p?.record && p.bot ? p.record : null;
  function start(p) { if (!on || !maps.has(place(p))) return; p.char.huntOpen ??= 1; p.record = { from: time(), before: 0, now: blank() }; const r = today(p, false); if (r) p.record.before = r.sec; else today(p); }
  function stop(p) { p.record = null; }
  // Soma n ao registro do dia e à sessão.
  const add = (p, k, n) => { const s = busy(p), r = s && n > 0 && today(p); if (!r) return null; r[k] += n; p.record.now[k] += n; return r; };
  const span = (r, a, b, n) => { r[a] = Math.max(r[a], n); r[b] = r[b] ? Math.min(r[b], n) : n; };
  // Dano dado, sofrido, cura, abate e experiência. cls: número do monstro.
  function dealt(p, cls, n, elemental) { if (spare.has(cls)) return; const r = add(p, elemental ? 'pen' : 'nor', n); if (r) elemental ? span(r, 'pMax', 'pMin', n) : span(r, 'nMax', 'nMin', n); }
  function taken(p, cls, n, elemental) { const r = busy(p) && n > 0 && !spare.has(cls) && today(p); if (r) r[elemental ? 'gotP' : 'gotN'] += n; }
  const healed = (p, n) => void add(p, 'heal', n), slain = (p, cls) => { if (!spare.has(cls)) add(p, 'kill', 1); };
  function gained(p, exp, base) { add(p, 'exp', exp); add(p, 'base', base); add(p, 'bonus', exp - base); }

  const row = r => { const [y, m, d] = r.d.split('-').map(Number); return { d: [y, m, d], sec: r.sec, lv: r.lv, nor: r.nor, pen: r.pen, heal: r.heal, kill: r.kill, base: r.base, bonus: r.bonus, exp: r.exp }; };
  // Uma vez por segundo: relógio do dia e da sessão, e o que está na tela.
  function pulse(p) {
    const s = busy(p); if (!s) return; const r = today(p); if (!r) return stop(p); const sec = Math.trunc((time() - p.record.from) / 1000); r.lv = h.total(p.char); r.sec = p.record.before + sec; if (r.sec >= NEAR_DAY) r.sec = DAY; p.record.now.sec = sec;
    h.send(p, { k: 'huntmini', ...p.record.now, ...(p.watch?.name === p.name && p.watch.map === place(p) && { cur: row(r) }) });
  }
  // A janela: de si ou de outra pessoa, se ela deixou à vista (61:74 e 61:96).
  function show(p, name, map, first) {
    const own = !name || name.toLowerCase() === p.name.toLowerCase(), c = own ? p.char : h.find(name); if (!c) return h.tell(p, 'Personagem não encontrado.'); if (!own && !c.huntOpen) return h.tell(p, `${c.name} não deixa ver o registro de caça.`);
    const at = maps.has(map) ? map : maps.has(place(p)) ? place(p) : [...maps][0], d = stamp(time()), l = list(c).filter(r => r.map === at), cur = l.find(r => r.d === d); p.watch = { name: c.name, map: at };
    h.send(p, { k: 'hunt', first: !!first, name: c.name, cls: c.cls, level: c.level, ml: c.ml ?? 0, ...(c.evo !== undefined && { evo: c.evo }), mine: own, open: !!(c.huntOpen ?? 1), map: at, maps: [...maps].map(n => [n, h.label?.(n) ?? `Mapa ${n}`]), past: l.filter(r => r !== cur).map(row), cur: cur ? row(cur) : null });
  }
  function ask(p, d) { if (d.op === 'open') return show(p, typeof d.name === 'string' ? d.name : '', undefined, true); if (d.op === 'map') return show(p, p.watch?.name, d.map); if (d.op === 'close') { p.watch = null; return; } if (d.op === 'check') { p.char.huntOpen = d.v ? 1 : 0; h.save(); } }
  return { on, maps, spare, start, stop, dealt, taken, healed, slain, gained, pulse, ask, today, list };
}
