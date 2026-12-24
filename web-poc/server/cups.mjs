// Os torneios do mês (Tormented Square e Chaos Castle: Survival) e a NPC Mait, que abre o menu dos dois.
// Aqui ficam o dia de cada fase, os próximos horários e as classificações guardadas.
// NOSSO: as procedures do banco (IGC_DevilSquareFinal_* e IGC_ChaosCastleFinal_*) vieram vazias no servidor; as listas ficam em dados/torneios.json, com os limites do código-fonte.
import fs from 'node:fs'; import path from 'node:path';
import { loadTourney } from './tourney.mjs'; import { loadSurvival } from './survival.mjs';
export const MAIT = 643, STAGES = ['', 'eliminatória', 'semifinal', 'final']; // 643: unpacked_main.exe 0x01498D11 abre a tela EventInfo no estado 5
const RINGS = new Set([10, 39, 40, 41, 68, 76, 77, 78, 122, 163, 164, 165, 166, 169, 170, 268].map(i => 13 * 512 + i)); // CheckChangeRing

// stages: [[dias da eliminatória], [dias da semifinal], [dia da final]]; times: [{ m: minutos do dia, stages: [1, 2, 3] }]; first: dia em que as listas recomeçam.
export function calendar(stages, times, first) {
  const c = { stages, times, first, stage: null, forced: 0 };
  const midnight = t => { const d = new Date(t); d.setHours(0, 0, 0, 0); return d; };
  c.today = (now = Date.now()) => c.stage ?? 1 + stages.findIndex(l => l.includes(new Date(now).getDate())); // 0: sem torneio hoje. stage: só no ensaio do GM
  c.next = (now = Date.now()) => {
    if (c.forced > now) return c.forced; const d = midnight(now);
    for (let n = 0; n < 62; n++) { const s = 1 + stages.findIndex(l => l.includes(d.getDate())); if (s) for (const t of times) if (t.stages.includes(s)) { const v = new Date(d); v.setMinutes(t.m); if (+v > now) return +v; } d.setDate(d.getDate() + 1); }
    return 0;
  };
  // O mês do torneio em curso: antes do dia em que as listas recomeçam ainda vale o do mês passado.
  c.month = (now = Date.now()) => { const d = new Date(now); if (d.getDate() < first) d.setDate(0); return `${d.getFullYear()}-${String(d.getMonth() + 1).padStart(2, '0')}`; };
  c.hours = s => times.filter(t => t.stages.includes(s)).map(t => `${String(Math.trunc(t.m / 60)).padStart(2, '0')}:${String(t.m % 60).padStart(2, '0')}`);
  return c;
}

export function loadCups(h, k) {
  const file = h.cups, data = file && fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {};
  const save = () => { if (!file) return; fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(data, null, 1)); fs.renameSync(file + '.novo', file); };
  // As listas de um torneio no mês em curso; um mês novo começa vazio.
  const list = (name, cal, blank) => { const m = cal.month(); if (data[name]?.month !== m) { data[name] = { month: m, ...blank() }; save(); } return data[name]; };
  // Os prêmios saem da mochila e vão ao baú de Gremory (GDReqSaveRewardInfoOfUnityBattleField, texto 720).
  function stash(p, kinds, why) {
    const got = new Map(); for (const [pos, it] of Object.entries(p.char.items)) if (+pos >= 12 && kinds.includes(it.id)) { delete p.char.items[pos]; got.set(it.id, (got.get(it.id) ?? 0) + 1); }
    for (const [n, c] of got) { for (let i = 0; i < c; i++) h.gremory(p, why, [{ id: n, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }]); h.tell(p, `[BattleCore] ${c} × ${h.items.defs.get(n)?.name ?? ''} foi para o baú de Gremory.`); }
    if (got.size) { h.purse(p); h.save(); }
  }
  const ringed = p => [10, 11].some(i => RINGS.has(p.char.items[i]?.id)), busy = p => !!(p.shop || p.trade || p.vault || p.mixing);
  const kit = { ...k, calendar, list, save, stash, ringed, busy }, dsf = loadTourney(h, kit), ccf = loadSurvival(h, kit);

  function talk(p, n) { if (n.type - 256 !== MAIT) return false; h.send(p, { k: 'mait' }); return true; }
  function message(p, d) {
    if (d.k !== 'cup') return dsf.message(p, d) || ccf.message(p, d);
    if (d.of === 'dsf') dsf.open(p); else if (d.of === 'ccf') ccf.open(p); return true;
  }
  return { dsf, ccf, talk, message, tick(now) { dsf.tick(now); ccf.tick(now); }, gone(p) { dsf.gone(p); } };
}
