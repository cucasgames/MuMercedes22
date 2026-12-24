// Doppelganger: até quatro grupos, cada um defendendo o seu caminho por dez minutos; depois os grupos lutam entre si. Regras de DoppelGanger.cpp, DoppelGangerEventInfo.cpp e DoppelGangerPosInfo.cpp; números de Events/DoppelGanger.
import { total as levelOfChar } from '../web/rules.js';
const int = Math.trunc, rand = n => Math.floor(Math.random() * n), id = (g, i) => g * 512 + i, SEC = 1000, MIN = 60 * SEC;
export const DG = 3, LUGARD = 540;
const HERD = [533, 534, 535, 536, 537, 538, 539, 841, 842, 843, 844, 881, 882, 883, 961, 981]; // g_DoppelGangerHerdClass
const FIRST = { 533: 'DG', 534: 'ELF', 535: 'DK', 536: 'DW', 537: 'MG', 538: 'DL', 539: 'SU', 841: 'RF', 842: 'GL', 843: 'RW', 844: 'SLA', 881: 'GC', 882: 'LW', 883: 'LM', 961: 'AC', 981: 'CR' };
const FURY = 529, KILLER = 530, ICE = 531, LARVA = 532, CHEST = 541, PRIZE = 542, AROUND = [[-2, -2], [0, -2], [2, -2], [2, 0], [2, 2], [0, 2], [-2, 2], [-2, 0]]; // g_DoppelGangerBoxOffset
const TOTAL = 600 * SEC, FIGHT = 180 * SEC, STAY = 60 * SEC, CUT = 30 * SEC, LAST = 22, PASS = 3, LIFE_JEWEL = id(14, 16);

export function loadDouble(h, k) { // h: o servidor; k: o que server/events.mjs oferece a uma sala
  const { read, tags, attrs, part } = k, x = read('DoppelGanger/DoppelGanger_EventInfo.xml'), y = read('DoppelGanger/DoppelGanger_PositionInfo.xml'), root = attrs(/<DoppelGanger [^>]*>/.exec(x)[0]), first = tags(x, 'MonsterAttacksFirst')[0];
  const times = tags(part(x, 'Schedule'), 'Time').map(a => a.StartHour * 60 + a.StartMin).sort((a, b) => a - b), levels = tags(part(x, 'EntryLevel'), 'Room').map(a => [a.MinLevel, a.MaxLevel === 'MAX' ? Infinity : a.MaxLevel]);
  const info = [...x.matchAll(/<Room Number="(\d+)" RewardExp="(\d+)">([\s\S]*?)<\/Room>/g)].map(m => { const i = part(m[3], 'InterimChest'); return { exp: +m[2], up: tags(m[3], 'Monster')[0], odds: attrs(/<InterimChest [^>]*>/.exec(i)[0]).SuccessRate, mid: tags(i, 'Chest'), end: tags(part(m[3], 'FinalChest'), 'Chest') }; });
  const lanes = [...part(y, 'PositionInfo').matchAll(/<Party Number="\d+">([\s\S]*?)<\/Party>/g)].map(m => tags(m[1], 'Pos').map(a => [a.StartX, a.StartY, a.EndX, a.EndY])), zones = tags(part(y, 'WaitingZones'), 'Party').map(a => [a.StartX, a.StartY, a.EndX, a.EndY]);
  const middle = ([a, b, c, d]) => [int((a + c) / 2), int((b + d) / 2)], place = (lane, m) => Math.max(0, lanes[lane].findIndex(([a, b, c, d]) => m.x > a && m.x <= c && m.y > b && m.y <= d)); // GetPosIndex: fora de tudo conta como 0
  const pick = l => { let n = rand(l.reduce((a, c) => a + c.Rate, 0)); return l.find(c => (n -= c.Rate) < 0) ?? l[0]; }, barred = new Map();
  const conf = { times, levels, open: 3, max: 20 };

  function room(lv, start, trial) {
    const R = info[lv], r = k.room(DG, lv, 82 + lv, start, [FURY, KILLER, ICE, LARVA, CHEST, PRIZE, ...HERD]), z = r.z, need = trial ? 1 : root.MinParty; let beat = 0, winner = null, notice = 0; r.teams = []; r.area(zones, 4, true); r.noLoss = true; r.trial = trial;
    const each = (t, f) => { for (const p of t.list) if (h.players.has(p.id) && p.zone === z) f(p); }, say = (t, s) => each(t, p => h.send(p, { k: 'info', text: s })), teamOf = p => r.teams.find(t => t.list.has(p)), here = t => [...t.list].filter(p => h.players.has(p.id) && p.zone === z && !p.dead);
    const goals = t => each(t, p => h.send(p, { k: 'double', ms: Math.max(0, r.end - Date.now()), n: t.goal, of: PASS, pos: t.at, ice: t.ice ? t.icePos : null, us: here(t).map(o => [o.id === p.id ? 1 : 0, place(t.i, o)]) }));
    const free = (cx, cy, r) => z.mobs.free(cx - r, cy - r, 2 * r + 1, 2 * r + 1);
    // Um monstro do bando, com os multiplicadores da sala (e o dobro se os Ice Walkers não foram vencidos).
    function add(t, herd, n, attackFirst, hp, spot) {
      const [cx, cy] = middle(lanes[t.i][herd.pos]), q = spot ?? free(cx, cy, 4); if (!q) return null; const m = r.add(n, ...q, -1, 0, { once: true }), u = R.up, f = t.failed && n !== LARVA ? 2 : 1, a = m.attack;
      m.level = int(a.level * u.LevelMultiplier); m.max = int(m.max * u.HPMultiplier * f); m.hp = hp ?? m.max; m.attack = { ...a, level: m.level, min: int(a.min * u.DamageMultiplier * f), max: int(a.max * u.DamageMultiplier * f), defense: int(a.defense * u.DefenseMultiplier * f), magic: int(a.magic * u.DefenseMultiplier * f) };
      Object.assign(m, { team: t, herd, tame: !attackFirst }); if (n === 533) m.act = p => burst(m, p); herd.list.push(m); return m;
    }
    // O monstro 533 se explode ao alcançar alguém: SelfExplosion fere uma pessoa a até duas casas, meio segundo depois.
    function burst(m, p) { if (m.shut) return true; m.shut = m.still = true; const q = [p, ...r.living().map(e => e.p)].find(o => !o.dead && Math.abs(o.x - m.x) <= 2 && Math.abs(o.y - m.y) <= 2); h.later(500, () => { if (!k.rooms.has(r)) return; if (q && !q.dead && q.zone === z) h.claw(m, q); h.vanish(z, m); }); return true; }
    const wild = c => first[FIRST[c]] === 1 || 1 + rand(10000) <= first.AttackFirstRate;
    // A cada três segundos, um bando novo: ProcMonsterHerd.
    function herd(t, now) {
      const past = now - r.first, g = { pos: 0, list: [] }; t.next = now + 3 * SEC; t.herds.push(g); for (let i = 0; i < 3; i++) { const c = HERD[rand(HERD.length)]; add(t, g, c === 538 ? 539 : c, wild(c)); }
      if (t.killer === 3) { add(t, g, KILLER, false, t.killerHp); t.killer = 2; } if (t.fury === 3) { add(t, g, FURY, false, t.furyHp); t.fury = 2; }
      if (t.stage < 2 && past >= (t.stage ? 240 : 60) * SEC) { t.stage++; t.killer = 2; add(t, g, KILLER, false); say(t, 'Um Slaughterer entrou no caminho! Não deixe que ele passe.'); }
      else if (t.stage === 2 && past >= 360 * SEC) { t.stage++; const w = { pos: 3 + rand(15), list: [], fixed: true }; t.herds.push(w); t.ice = w.list; t.icePos = w.pos; t.iceEnd = now + 60 * SEC; for (let i = 0; i < 4; i++) add(t, w, ICE, true); say(t, 'Os Ice Walkers apareceram! Vença-os em um minuto, ou os outros monstros ficarão mais fortes.'); goals(t); }
      else if (t.stage === 3 && past >= 420 * SEC) { t.stage++; t.fury = 2; add(t, g, FURY, false); say(t, 'O Furious Slaughterer chegou!'); }
    }
    // AngerKillerAttack: 529 e 530, quando não perseguem ninguém, batem em quem está a duas casas e empurram.
    function rage(m, now) { if (m.angry > now) return; const l = r.living().map(e => e.p).filter(p => Math.abs(p.x - m.x) <= 2 && Math.abs(p.y - m.y) <= 2); if (!l.length) return; m.angry = now + m.pace; for (const p of l) { h.claw(m, p); if (p.dead) continue; const dx = Math.sign(p.x - m.x), dy = Math.sign(p.y - m.y) || (dx ? 0 : 1); let q = null; for (let i = 1; i <= 3 && z.world.walkable(p.x + dx * i, p.y + dy * i); i++) q = [p.x + dx * i, p.y + dy * i]; if (q) h.shove(p, ...q); } }
    function passed(t, m, now) {
      const n = m.type - 256; if (n === KILLER) { t.killerHp = m.hp; t.killer = 3; } if (n === FURY) { t.furyHp = m.hp; t.fury = 3; } h.vanish(z, m); t.goal++; goals(t); if (t.goal < PASS) return say(t, `Um monstro atravessou o portal: ${t.goal} de ${PASS}.`);
      t.lost = now + 5 * SEC; halt(t); each(t, p => k.result(r, p, 'Doppelganger', ['Defesa fracassada', 'Três monstros chegaram ao portal.']));
    }
    const halt = t => { for (const g of t.herds) for (const m of g.list) h.vanish(z, m); t.herds = []; for (const m of t.larvas) h.vanish(z, m); t.larvas = []; boxes(t); t.ice = null; }, boxes = t => { for (const m of t.boxes) h.vanish(z, m); t.boxes = []; };
    function lead(t, now) { // cada monstro solto segue para o trecho à frente do bando
      let best = 0; for (const g of t.herds) { g.list = g.list.filter(m => !m.dead); for (const m of [...g.list]) { if (m.shut) continue; const at = place(t.i, m); if (!g.fixed) { best = Math.max(best, at); if (at === LAST) { passed(t, m, now); if (t.lost) return; continue; } if (at > g.pos) g.pos = at; } const n = m.type - 256; if (!m.prey && (n === KILLER || n === FURY)) rage(m, now); if (m.prey || m.path.length || g.fixed) continue; const [cx, cy] = middle(lanes[t.i][Math.min(LAST, g.pos + 1)]), q = free(cx, cy, 4); if (q) z.mobs.stroll(m, ...q); } }
      t.herds = t.herds.filter(g => g.list.length); t.at = best;
      if (t.ice && now >= t.iceEnd) { for (const m of t.ice) if (!m.dead) h.vanish(z, m); t.ice = null; t.failed = true; say(t, 'Os Ice Walkers escaparam: os monstros ficaram duas vezes mais fortes.'); } else if (t.ice?.every(m => m.dead)) { t.ice = null; say(t, 'Os Ice Walkers foram vencidos!'); }
      if (t.boxes.length && now >= t.boxEnd) boxes(t);
    }
    const drop = t => { halt(t); r.teams.splice(r.teams.indexOf(t), 1); };
    const eject = (t, gate) => { for (const p of [...t.list]) if (h.players.has(p.id) && p.zone === z && !p.dead) h.travel(p, gate); if (r.teams.includes(t)) drop(t); };
    // Aos cinco segundos da contagem, o grupo inteiro vai para a sua ponta do caminho.
    function move(t) {
      const g = t.party, l = g?.list ?? [t.leader], w = k.ticket(t.leader.char, DG), why = !w ? 'o ingresso não está mais na mochila' : !h.players.has(t.leader.id) || !r.trial && l.length < root.MinUserInParty ? 'o grupo mudou' : l.some(p => why1(p, lv)) ? 'alguém do grupo não pode entrar' : '';
      if (why) { for (const p of l) if (h.players.has(p.id)) h.tell(p, `Doppelganger: entrada cancelada, ${why}.`); return drop(t); }
      t.entered = true; t.used = { id: w.it.id, it: { ...w.it, dur: 1 } }; k.spend(t.leader, w); h.purse(t.leader); for (const p of l) { p.points = 0; k.put(r, p); t.list.add(p); h.travel(p, 345 + 4 * lv + t.i, z); } h.save();
    }
    r.join = p => { const i = [0, 1, 2, 3].find(i => !r.teams.some(t => t.i === i)); if (i === undefined) return 'Doppelganger: a sala está cheia.'; const t = { i, party: p.party ?? null, leader: p, count: 5, tick: Date.now(), list: new Set(), herds: [], larvas: [], boxes: [], goal: 0, kills: 0, stage: 0, at: 0, killer: 0, fury: 0, ice: null, failed: false }; r.teams.push(t); for (const o of p.party?.list ?? [p]) h.tell(o, 'Doppelganger: o grupo entra em 5 segundos.'); return ''; };
    r.fight = (p, t) => r.phase !== 'battle' ? 'Espere a batalha entre os grupos.' : teamOf(p) === teamOf(t) ? 'É do seu grupo.' : '';
    r.beat = (p, t) => { if (r.phase === 'battle') { const q = teamOf(p); if (q) q.kills++; k.gain(p, DG, 'PlayerKill'); void t; } };
    r.goal = () => r.teams.forEach(goals); r.out = 503;
    r.left = p => { const t = r.teams.find(t => t.list.delete(p)); if (!t) return; if (r.phase === 'play' && !t.lost && h.players.has(p.id)) k.result(r, p, 'Doppelganger', ['Defesa fracassada', 'Você saiu do caminho.']); if (!t.list.size) drop(t); };
    r.tick = now => {
      if (r.phase === 'wait') {
        for (const t of [...r.teams]) if (!t.entered && now - t.tick >= SEC) { t.tick = now; if (--t.count > 0) for (const o of t.party?.list ?? [t.leader]) h.tell(o, `Doppelganger: o grupo entra em ${t.count}...`); else move(t); }
        const inside = r.teams.filter(t => t.entered).length; if (!r.teams.length) return k.close(r); if (!notice && !r.trial && now >= r.start - CUT) { notice = 1; if (inside < need) { barred.set(lv, start); for (const t of r.teams) { if (t.entered && h.players.has(t.leader.id) && h.items.put(t.leader.char, t.used.it) >= 0) h.purse(t.leader); say(t, `Doppelganger: são precisos ao menos ${need} grupos. O ingresso foi devolvido.`); } k.evict(r, 503); return k.close(r); } r.tell('Doppelganger: começa em 30 segundos.'); }
        if (now < r.start) return; if (!inside) return k.close(r); r.phase = 'play'; r.first = now; r.end = now + TOTAL; r.area(zones, 4, false); for (const t of r.teams) { t.next = now + 3 * SEC; each(t, p => k.count(p, DG)); goals(t); } r.tell('Defenda o portal! Três monstros que passarem encerram a defesa.'); r.clock = null; return r.send({ k: 'over' });
      }
      if (now >= beat && now - beat < SEC) return; beat = now; for (const t of [...r.teams]) if (!t.list.size) drop(t); if (!r.teams.length && r.phase !== 'loot') { k.evict(r, 503); return k.close(r); }
      if (r.phase === 'play') {
        for (const t of [...r.teams]) { if (t.lost) { if (now >= t.lost) eject(t, 503); continue; } if (now >= t.next) herd(t, now); lead(t, now); goals(t); } if (now < r.end) return;
        r.phase = 'battle'; r.end = now + FIGHT; for (const t of r.teams) { halt(t); each(t, p => { if (!p.dead) h.warp(p, h.maps.land(h.maps.gates.get(381 + 4 * lv + t.i))); }); } r.send({ k: 'double' }); r.tell('Os caminhos foram defendidos! Agora vença os outros grupos.'); return r.timer('Batalha entre grupos', FIGHT);
      }
      if (r.phase === 'battle') { if (now < r.end && r.teams.length > 1) return; return finish(now); }
      if (now >= r.end || !r.people.size) { k.evict(r, 503); return k.close(r); }
    };
    // Vence quem tem mais gente; no empate, mais mortes; depois, a maior soma de níveis (GetWinner).
    function finish(now) {
      const sum = t => [...t.list].reduce((a, p) => a + levelOfChar(p.char), 0), l = r.teams.filter(t => t.list.size).sort((a, b) => b.list.size - a.list.size || b.kills - a.kills || sum(b) - sum(a)); winner = l[0] ?? null; for (const t of l.slice(1)) { each(t, p => k.result(r, p, 'Doppelganger', ['Derrota', 'Outro grupo venceu a batalha.'])); eject(t, 503); } r.phase = 'loot'; r.end = now + STAY; if (!winner) return;
      each(winner, p => { h.exp(p, R.exp); h.contribute?.(p, 50 + int(levelOfChar(p.char) / 10)); /* BaseContributionReward e ContributionRewardLevelCalcValue */ const got = [k.grant(p, { id: LIFE_JEWEL, dur: 1 }), ...k.reward(p, DG, lv, 'DG')]; k.result(r, p, 'Doppelganger', ['Vitória', `Experiência: ${R.exp.toLocaleString('pt-BR')}`, ...got.map(n => 'Prêmio: ' + n)]); });
      r.box = r.add(PRIZE, 128, 128, 1, 0, { near: 3 }); r.tell('O baú da vitória está no centro. Você sai em 60 segundos.'); r.timer('Saída em', STAY);
    }
    r.slain = (p, m) => {
      const n = m.type - 256, t = m.team, mine = teamOf(p); if (mine) mine.kills++; k.gain(p, DG, n === ICE ? 'IceWalkerKill' : 'MonsterKill'); if (!t || n !== KILLER && n !== FURY) return; if (n === KILLER) t.killer = 4; else t.fury = 4;
      boxes(t); const spots = [[m.x, m.y]]; for (const [dx, dy] of AROUND) if (spots.length < 3 && !(z.world.attr(m.x + dx, m.y + dy) & 13)) spots.push([m.x + dx, m.y + dy]); t.boxes = spots.map(([x, y]) => r.add(CHEST, x, y, 1, 0, { near: 3, team: t })); t.boxEnd = Date.now() + STAY; say(t, 'Três baús apareceram: só um pode ser aberto.');
    };
    r.talk = (p, n, m) => {
      const mine = teamOf(p); if (n === PRIZE) { if (mine && mine === winner && m === r.box && !m.dead) { h.vanish(z, m); open(p, R.end, 'Final'); } return true; } if (n !== CHEST) return false; const t = m.team; if (t !== mine || m.dead) return true; const { x, y } = m; boxes(t);
      if (1 + rand(10000) <= R.odds) open(p, R.mid, 'Interim'); else { h.tell(p, 'O baú estava cheio de larvas!'); for (let i = 0; i < 5; i++) { const w = add(t, { pos: 0, list: [] }, LARVA, true, undefined, free(x, y, 4) ?? [x, y]); if (w) t.larvas.push(w); } } return true;
    };
    function open(p, list, kind) { const c = pick(list), got = []; for (let i = 0; i < c.BagUseCount; i++) got.push(...k.prize(p, `Event_DoppelGanger_${kind}Chest_${c.Number}`)); h.tell(p, got.length ? 'No baú: ' + got.join(', ') + '.' : 'O baú estava vazio.'); }
    return r;
  }
  // Por que uma pessoa do grupo não pode ir.
  const why1 = (p, lv) => k.levelOf(DG, levelOfChar(p.char)) !== lv ? `${p.name} não é da mesma faixa de nível` : k.used(p, DG) ? `${p.name} já entrou as vezes de hoje` : p.dead || p.travel || p.zone.event || p.shop || p.trade || p.vault || p.duel ? `${p.name} está ocupado` : h.pk(p) >= 5 ? `${p.name} está fora da lei` : '';
  function enter(p, now) {
    const lv = k.levelOf(DG, levelOfChar(p.char)), start = k.next(DG, now), trial = k.forced[DG] === start, l = p.party?.list ?? [p]; if (!trial && l.length < root.MinUserInParty) return `Doppelganger: só entra um grupo de ${root.MinUserInParty} pessoas.`; if (p.party && p.party.list[0] !== p) return 'Doppelganger: quem lidera o grupo pede a entrada.';
    for (const o of l) { const w = why1(o, lv); if (w) return `Doppelganger: ${w}.`; } if (barred.get(lv) === start) return 'Doppelganger: esta rodada foi cancelada. Volte no próximo horário.'; if (start - now < SEC * 6) return 'Doppelganger: a entrada já fechou.';
    let r = [...k.rooms].find(r => r.ev === DG && r.lv === lv && r.start === start); if (r?.teams.some(t => t.party ? t.party === p.party : t.leader === p)) return 'Doppelganger: o seu grupo já está inscrito.'; r ??= room(lv, start, trial); if (!r.clock) r.clock = { title: 'O evento começa em', until: start }; return r.join(p);
  }
  return { conf, enter, info, lanes };
}
