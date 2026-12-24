// Illusion Temple (versão Renewal): dois grupos disputam dez pedras com relíquias, em rodadas. Regras de IllusionTempleProcess_Renewal.cpp, IllusionTempleEvent_Renewal.cpp e protocol.cpp; números de Events/IllusionTemple_Renewal.
import { evoOf, total as levelOfChar } from '../web/rules.js';
const int = Math.trunc, rand = n => Math.floor(Math.random() * n), id = (g, i) => g * 512 + i, SEC = 1000, MIN = 60 * SEC;
export const IT = 4, RELIC = id(14, 223);
const CURSED = 658, HOLD = 10 * SEC, NEAR = 3, BREAK = 5 * SEC, MARKET = 79, PROTECT = 34, BIND = 65, NAMES = ['Aliados', 'Ilusão'], PETS = new Set([id(13, 2), id(13, 3), id(13, 37)]);
const SPELLS = { 210: { name: 'Magia de Proteção' }, 211: { name: 'Magia de Restrição', foe: true }, 212: { name: 'Magia de Perseguição' }, 213: { name: 'Queima-Escudo', foe: true } };

export function loadTemple(h, k) {
  const { read, tags, attrs, part } = k, x = read('IllusionTemple_Renewal/IllusionTemple_Renewal.xml'), root = attrs(/<IllusionTempleRenewal [^>]*>/.exec(x)[0]), T = tags(x, 'Time')[0];
  const npcs = tags(read('IllusionTemple_Renewal/IllusionTemple_Renewal_NPC.xml'), 'NPC'), times = tags(part(x, 'Schedule'), 'Start').map(a => a.Hour * 60 + a.Minute).sort((a, b) => a - b), levels = tags(part(x, 'EntryLevel'), 'Temple').map(a => [a.MinLevel, a.MaxLevel === 'MAX' ? Infinity : a.MaxLevel]);
  const rows = new Map(tags(read('../Skills/SkillList.xml'), 'Skill').filter(a => a.Index in SPELLS).map(a => [a.Index, { mana: a.ManaUsage, range: a.Distance, wait: a.Delay }]));
  const conf = { times, levels, open: T.StartIn, max: 10 };

  function room(lv, start, trial) {
    const spots = npcs.filter(a => a.MapNumber === 45 + lv), r = k.room(IT, lv, 45 + lv, start, [...spots.map(a => a.Index)]), z = r.z; let beat = 0, round = 0, heart = null, again = 0; r.trial = trial; r.noLoss = r.noDrop = true; r.teams = [null, null];
    // Pedras: owner é a equipe que registrou; broken, neutralizada nesta rodada; busy, alguém mexendo.
    const stones = spots.filter(a => a.Index !== CURSED).map(a => ({ a, owner: null, broken: false, busy: null, body: null })), jobs = new Map(), wait = new Map();
    const team = p => r.people.get(p.id)?.team ?? -1, all = () => [...r.people.values()].map(e => e.p).filter(p => h.players.has(p.id) && p.zone === z), score = () => [0, 1].map(t => stones.filter(s => s.owner === t).length), kills = t => [...r.people.values()].reduce((a, e) => a + (e.team === t ? e.kills : 0), 0);
    const relicOf = p => Object.keys(p.char.items).find(k => p.char.items[k].id === RELIC), clean = p => { let any = false; for (const k in p.char.items) if (p.char.items[k].id === RELIC) { delete p.char.items[k]; any = true; } if (any) h.purse(p); };
    const board = () => { for (const p of all()) h.send(p, { k: 'temple', team: team(p), score: score(), ms: Math.max(0, r.end - Date.now()), play: r.phase === 'play' || r.phase === 'break', stones: stones.map(s => [s.a.StartX, s.a.StartY, s.owner ?? (s.broken ? 3 : 2)]), heart: heart ? [heart.x, heart.y] : null, who: all().filter(relicOf).map(o => [o.x, o.y, team(o)]), us: all().filter(o => team(o) === team(p)).map(o => [o.x, o.y]) }); };
    const home = t => (t ? 154 : 148) + lv, start0 = p => h.warp(p, h.maps.land(h.maps.gates.get(home(team(p)))));
    const curse = () => { if (heart) return; const a = spots.find(a => a.Index === CURSED); heart = r.add(CURSED, a.StartX, a.StartY, a.Dir, 0, { near: NEAR }); }, uncurse = () => { if (heart) { h.vanish(z, heart); heart = null; } };
    function drop(p) { const at = relicOf(p); if (at === undefined) return; delete p.char.items[at]; if (h.players.has(p.id) && p.ws.readyState === 1) h.purse(p); if (r.phase !== 'play') return; const stuck = z.world.attr(p.x, p.y) & 12, l = h.toss(z, stuck ? 168 : p.x, stuck ? 85 : p.y, { it: { id: RELIC, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }); if (l) l.until = Infinity; r.tell(`${p.name} deixou cair a relíquia!`); }
    const cancel = (p, why) => { const j = jobs.get(p); if (!j) return; jobs.delete(p); if (j.stone) j.stone.busy = null; if (j.heart) j.heart.busy = null; if (why) h.tell(p, why); };
    const own = p => { const it = { id: RELIC, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; if (h.items.put(p.char, it) < 0) { const l = h.toss(z, p.x, p.y, { it }, p.char); if (l) l.until = Infinity; } h.purse(p); r.tell(`${p.name} (${NAMES[team(p)]}) pegou a relíquia!`); };
    // Dez segundos ao lado da pedra: tirar a relíquia da amaldiçoada, neutralizar a do inimigo ou registrar numa livre.
    function work(p, kind, o, body) { const j = { kind, body, until: Date.now() + HOLD, [kind === 'take' ? 'heart' : 'stone']: o }; o.busy = p; jobs.set(p, j); r.tell(`${p.name} (${NAMES[team(p)]}) ${{ take: 'está tirando a relíquia da pedra amaldiçoada', break: 'está neutralizando uma pedra', set: 'está registrando a relíquia' }[kind]}!`); h.tell(p, 'Fique ao lado da pedra por 10 segundos.'); }
    r.talk = (p, n, body) => {
      if (n < CURSED || n > 668) return false; if (r.phase !== 'play') { h.tell(p, 'Espere a rodada começar.'); return true; } if (Math.abs(p.x - body.x) > NEAR || Math.abs(p.y - body.y) > NEAR) { h.tell(p, 'Chegue mais perto da pedra.'); return true; } if (jobs.has(p)) return true; const has = relicOf(p) !== undefined, me = team(p);
      if (n === CURSED) { if (has) h.tell(p, 'Você já está com uma relíquia.'); else if (body.busy) h.tell(p, 'Outra pessoa já está mexendo nesta pedra.'); else work(p, 'take', body, body); return true; }
      const s = stones.find(s => s.body === body); if (!s) return true; if (s.busy) h.tell(p, 'Outra pessoa já está mexendo nesta pedra.'); else if (s.owner === me) h.tell(p, 'Esta pedra já é da sua equipe.'); else if (s.owner !== null) has ? h.tell(p, 'Você já está com uma relíquia.') : work(p, 'break', s, body); else if (s.broken) h.tell(p, 'Esta pedra só volta a funcionar na próxima rodada.'); else if (!has) h.tell(p, 'É preciso estar com a relíquia para ocupar a pedra.'); else work(p, 'set', s, body); return true;
    };
    function done(p, j) {
      jobs.delete(p); const mark = r.people.get(p.id); if (mark) { const c = j.heart ? 'relics' : j.kind === 'break' ? 'broken' : 'held'; mark[c] = (mark[c] ?? 0) + 1; } if (j.heart) { uncurse(); own(p); return board(); } const s = j.stone; s.busy = null; if (j.kind === 'break') { s.owner = null; s.broken = true; k.gain(p, IT, 'StatueNeutralize'); own(p); return board(); }
      s.owner = team(p); clean(p); k.gain(p, IT, 'StatueDestroy'); r.tell(`${p.name} ocupou uma pedra para a equipe ${NAMES[s.owner]}!`); r.send({ k: 'temple', point: score() }); pause(Date.now());
    }
    // Pausa entre rodadas: relíquias somem, todos voltam ao início e as pedras neutralizadas ficam livres.
    function pause(now) { for (const p of [...jobs.keys()]) cancel(p); for (const p of all()) clean(p); h.sweep(z); uncurse(); for (const s of stones) { s.broken = false; s.busy = null; } r.phase = 'break'; again = now + BREAK; for (const p of all()) if (!p.dead) start0(p); board(); }
    // A pedra amaldiçoada volta com chance menor a cada pedra ocupada; sem ela, só resta neutralizar as do inimigo (RegenCursedStoneStatus).
    function resume() { r.phase = 'play'; round++; r.tell(`Rodada ${round} do Illusion Temple!`); again = Date.now() + BREAK; board(); }
    r.fight = (p, t) => r.phase !== 'play' ? 'Espere a rodada começar.' : team(p) === team(t) ? 'É da sua equipe.' : t.buffs?.[PROTECT] ? 'O alvo está sob a Magia de Proteção.' : '';
    r.beat = (p, t) => { const e = r.people.get(p.id); if (!e || r.phase !== 'play') return; e.kills++; k.gain(p, IT, 'PlayerKill'); void t; };
    r.died = p => cancel(p); r.lost = drop; r.left = p => { cancel(p); clean(p); };
    r.canTake = l => l.it?.id === RELIC; r.taken = (p, l) => { if (l.it?.id === RELIC) { r.tell(`${p.name} (${NAMES[team(p)]}) pegou a relíquia!`); board(); } };
    r.out = p => r.phase === 'play' || r.phase === 'break' ? { gate: home(team(p)), stay: true } : { gate: 333 }; r.back = p => { if (r.phase === 'play') h.buffs.give(p, PROTECT, 10); }; r.goal = board;
    // Magias do evento: ITR_UseSkill. Sem alvo escolhido, vale o inimigo mais perto dentro do alcance.
    r.spell = (p, n) => {
      const d = SPELLS[n]; if (!d || r.phase !== 'play' || p.dead) return; const row = rows.get(n), now = Date.now(), key = p.id + ':' + n, left = (wait.get(key) ?? 0) - now; if (left > 0) return h.tell(p, `${d.name}: espere ${Math.ceil(left / 1000)} segundos.`); if (p.mp < row.mana) return h.tell(p, 'Mana insuficiente.');
      let t = null; if (d.foe) { t = all().filter(o => team(o) !== team(p) && !o.dead && Math.hypot(o.x - p.x, o.y - p.y) <= row.range).sort((a, b) => Math.hypot(a.x - p.x, a.y - p.y) - Math.hypot(b.x - p.x, b.y - p.y))[0]; if (!t) return h.tell(p, `${d.name}: ninguém da outra equipe a ${row.range} casas.`); }
      if (n === 212) { const l = all().filter(o => relicOf(o) !== undefined && !o.dead); t = l[rand(l.length)]; if (!t || t === p) return h.tell(p, 'Ninguém mais está com a relíquia.'); const q = z.mobs.free(t.x - 1, t.y - 1, 3, 3) ?? [t.x, t.y]; h.warp(p, { map: z.n, x: q[0], y: q[1], dir: p.dir }); }
      if (n === 210) h.buffs.give(p, PROTECT, 10); if (n === 211) { h.buffs.give(t, BIND, 10); h.stop(t); h.tell(t, 'Você foi preso pela Magia de Restrição!'); } if (n === 213) { t.sd = int(t.sd / 2); h.vital(t); h.tell(t, 'O seu escudo foi queimado!'); }
      p.mp -= row.mana; h.vital(p); wait.set(key, now + row.wait); h.send(p, { k: 'temple', spell: n, wait: row.wait }); h.tell(p, d.name + (t && t !== p ? `: ${t.name}.` : '.'));
    };
    const back = why => { for (const p of all()) k.result(r, p, 'Illusion Temple', ['Fracasso', why]); k.evict(r, 333); return k.close(r); };
    r.join = (p, l) => {
      const slot = r.teams.indexOf(null); if (slot < 0) return 'Illusion Temple: a sala já tem dois grupos.'; r.teams[slot] = p.party ?? p; for (const o of l) { k.put(r, o); r.people.get(o.id).team = slot; o.points = 0; clean(o); h.travel(o, 142 + lv, z); h.tell(o, `Você está na equipe ${NAMES[slot]}.`); } return '';
    };
    r.tick = now => {
      if (r.phase === 'wait') { if (now < start) return; r.phase = 'ready'; r.end = start + T.WaitingArea * MIN; for (const p of all()) k.count(p, IT); r.tell('O Illusion Temple começa em um minuto.'); return r.timer('A disputa começa em', r.end - now); }
      if (r.phase === 'ready') { if (now < r.end) return; const n = [0, 1].map(t => all().filter(p => team(p) === t).length); if (trial ? n[0] + n[1] < 1 : n[0] < 2 || n[1] < 2) return back('Não há gente bastante nas duas equipes.'); r.end = now + T.Duration * MIN; for (const s of stones) s.body = r.add(s.a.Index, s.a.StartX, s.a.StartY, s.a.Dir, 0, { near: NEAR }); curse(); r.phase = 'play'; round = 1; for (const p of all()) if (!p.dead) start0(p); r.clock = null; r.send({ k: 'over' }); r.tell('O Illusion Temple começou! Leve a relíquia até uma pedra livre.'); return board(); }
      if (r.phase === 'end') { if (now >= r.end) { k.evict(r, 333); k.close(r); } return; }
      for (const [p, j] of [...jobs]) if (p.dead || p.zone !== z || !h.players.has(p.id)) cancel(p); else if (Math.abs(p.x - j.body.x) > NEAR || Math.abs(p.y - j.body.y) > NEAR) cancel(p, 'Você se afastou da pedra.'); else if (now >= j.until) done(p, j);
      if (r.phase === 'break') { if (now >= again) resume(); } else if (again && now >= again) { again = 0; const n = score()[0] + score()[1]; if (rand(100) <= 100 - root.StatueSpawnRateReductionPerPoint * n) curse(); else r.tell('A pedra amaldiçoada não apareceu nesta rodada: neutralize uma pedra inimiga.'); }
      if (now - beat >= SEC) { beat = now; board(); } if (!all().length) return k.close(r); if (now >= r.end) finish(now);
    };
    // Mais pedras; no empate, mais mortes; depois, a menor soma de níveis (CalCursetTempleResult).
    function finish(now) {
      for (const p of [...jobs.keys()]) cancel(p); for (const p of all()) clean(p); h.sweep(z); uncurse(); r.phase = 'end'; r.end = now + T.TownSpawn * MIN; const s = score(), n = [kills(0), kills(1)], sum = t => all().filter(p => team(p) === t).reduce((a, p) => a + levelOfChar(p.char), 0), L = [sum(0), sum(1)];
      const win = s[0] !== s[1] ? +(s[1] > s[0]) : n[0] !== n[1] ? +(n[1] > n[0]) : L[0] !== L[1] ? +(L[0] > L[1]) : -1; r.win = win; for (const p of all()) if (!p.dead) start0(p); const rows = [...r.people.values()].map(e => [e.team, e.p.name, [e.p.char.cls, evoOf(e.p.char)], e.kills]);
      for (const e of r.people.values()) if (h.players.has(e.p.id)) h.ladder?.('it', e.p, { plays: 1, wins: +(e.team === win), score: s[e.team] ?? 0, kills: e.kills, relics: e.relics ?? 0, held: e.held ?? 0, broken: e.broken ?? 0 }, lv + 1);
      for (const p of all()) { const mine = team(p) === win, got = mine ? [k.grant(p, { id: id(14, 236 + lv), dur: 1 }), ...k.reward(p, IT, lv, 'IT')] : []; p.points = 0; h.send(p, { k: 'temple', over: true, win: mine, rows, score: s }); k.result(r, p, 'Illusion Temple', [win < 0 ? 'Empate' : mine ? 'Vitória' : 'Derrota', `Pedras: ${s[0]} a ${s[1]}`, ...got.map(n => 'Prêmio: ' + n)]); } h.save(); r.timer('Saída em', T.TownSpawn * MIN);
    }
    r.stones = stones; Object.defineProperty(r, 'heart', { get: () => heart }); r.score = score; r.jobs = jobs; r.team = team; return r;
  }
  const why1 = (p, lv, trial) => k.levelOf(IT, levelOfChar(p.char)) !== lv ? `${p.name} não é da mesma faixa de nível` : k.used(p, IT) ? `${p.name} já entrou hoje` : p.zone.n !== MARKET && !trial ? `${p.name} precisa estar no Mercado de Loren` : p.dead || p.travel || p.zone.event || p.shop || p.trade || p.vault || p.duel ? `${p.name} está ocupado` : h.pk(p) >= 4 ? `${p.name} está fora da lei` : PETS.has(p.char.items[8]?.id) ? `${p.name} precisa guardar a montaria` : '';
  function enter(p, now) {
    const lv = k.levelOf(IT, levelOfChar(p.char)), start = k.next(IT, now), trial = k.forced[IT] === start, l = p.party?.list ?? [p]; if (!trial && l.length < root.MinUserInParty) return `Illusion Temple: só entra um grupo de ${root.MinUserInParty} pessoas.`; if (p.party && p.party.list[0] !== p) return 'Illusion Temple: quem lidera o grupo pede a entrada.';
    for (const o of l) { const w = why1(o, lv, trial); if (w) return `Illusion Temple: ${w}.`; } if (start - now < 5 * SEC) return 'Illusion Temple: a entrada já fechou.'; let r = [...k.rooms].find(r => r.ev === IT && r.lv === lv && r.start === start); if (r && !r.teams.includes(null)) return 'Illusion Temple: a sala já tem dois grupos.'; r ??= room(lv, start, trial); if (!r.clock) r.clock = { title: 'O evento começa em', until: start }; return r.join(p, l);
  }
  return { conf, enter };
}
