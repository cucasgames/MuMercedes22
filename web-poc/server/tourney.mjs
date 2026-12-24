// Torneio do Tormented Square (DSF): duplas no mapa 102, quinze rodadas de dois minutos, eliminatória, semifinal e final no mesmo mês.
// Regras de DevilSquareFinal.cpp e protocol.cpp (GameServer, dump 14039CE80..1403A2700); números de Events/Tormented Square/*.xml e BattleCore.xml.
import fs from 'node:fs'; import path from 'node:path'; import { total } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc, rand = n => Math.floor(Math.random() * n), SEC = 1000, MIN = 60 * SEC;
export const DSF = 9, MAP = 102, GATE = 474;
const OUT = 333, MARKET = 79, TEAMS = 10, PAIR = 2, GC = 9, LAST = 15, DROPS = 4, DROP_RATE = 40; // MAX_DSF_PARTY; GC_REWARD_TORMENTED_SQUARE_LEAGUE; última rodada; itens por rodada de chefe e a chance (SearchDSFNDropMonsterItem)
const NONE = 0, READY = 1, PLAY = 2, END = 3, BREAK = 4, CLEAR = 5, PASS = { 1: 4, 2: 2, 3: 1 }, ROOM = { 1: 40, 2: 10, 3: 1 }; // quantas duplas passam por batalha e quantas cabem na lista seguinte
const NEXT = { 1: 'semi', 2: 'final', 3: 'winner' };
// Respostas DB:01 e DB:02. Os textos do cliente estão no tratador 0x010334xx (4448, 4268, 4271, 4117, 4045, 4272, 4274, 3363, 4066, 4067, 4277, 4449, 4044).
const ERR = { 3: 'Só quem lidera o grupo pode pedir a entrada.', 4: 'O torneio é em dupla: forme um grupo de duas pessoas.', 5: '%s não tem o nível para o torneio.', 7: 'Tire o anel de transformação antes de entrar.', 8: 'Agora não é hora de entrar no torneio.', 9: 'Hoje não é dia do torneio.', 10: 'As duas pessoas precisam estar no Mercado de Loren.', 11: 'Alguém da dupla está em outra atividade. Fechem as janelas e peçam a entrada de novo.', 12: 'Quem está fora da lei não pode entrar.', 14: 'Não há mais vagas para duplas nesta batalha.', 15: 'Não se entra no torneio durante um duelo.', 16: 'Não se entra no torneio durante uma guerra de guildas.', 18: 'Sua dupla não se classificou para esta fase.', 19: 'Sua dupla não se classificou para esta fase.', 21: 'A dupla precisa ser a mesma que se classificou.', 22: 'Alguém da dupla já está na semifinal. Veja o calendário.', 23: 'Alguém da dupla já está na final. Veja o calendário.', 24: '%s cancelou a entrada.', 26: 'A batalha não começou: são precisas pelo menos duas duplas completas.' };

export function loadTourney(h, k) {
  const X = k.read('Tormented Square/TormentedSquare.xml'), M = k.read('Tormented Square/TormentedSquare_Monsters.xml'), T = k.tags(X, 'Time')[0], root = k.attrs(/<TormentedSquare [^>]*>/.exec(X)[0]), D = k.tags(X, 'TournamentCycleDay')[0];
  const enabled = root.Enable === 1, rule = { before: T.StartIn, wait: T.WaitingArea, round: T.Round, rest: T.AfterRound, boss: T.AfterBossRound, notice: T.TownSpawn, users: root.MinUserToStart, teams: root.MinTeamsToStart, level: root.MinLevel };
  const times = new Map(); for (const a of k.tags(k.part(X, 'EventSchedule'), 'Start')) { const m = a.Hour * 60 + a.Minute; times.set(m, [...(times.get(m) ?? []), a.StageType]); }
  const cal = k.calendar([[D.EliminationOne, D.EliminationTwo, D.EliminationThree, D.EliminationFour], [D.SemiFinalOne, D.SemiFinalTwo], [D.Final]], [...times].sort((a, b) => a[0] - b[0]).map(([m, stages]) => ({ m, stages })), D.EliminationOne);
  const extra = k.tags(k.part(X, 'RoundExtraPointReward'), 'Round').map(a => a.PointCount), rates = k.tags(k.part(X, 'EventMonsterAppearanceRate'), 'Round').map(a => a.SpawnRate);
  const rounds = k.tags(k.part(M, 'MonsterRoundSettings'), 'Round').map(a => ({ type: a.MonsterIndex, count: a.MonsterCount, kind: a.MonsterType, point: a.PointCount }));
  const gold = k.tags(k.part(M, 'EventMonsterSettings'), 'Round').map(a => ({ type: a.MonsterIndex, count: a.MonsterCount, kind: a.MonsterType, point: a.PointCount }));
  const spots = k.tags(k.part(M, 'MonsterSpawnSettings'), 'Spawn').map(a => ({ x: a.PosX, y: a.PosY, dist: a.Distance, kind: a.Type }));
  const BC = fs.readFileSync(path.join(k.dataDir, 'BattleCore.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), prizes = new Map(k.tags(k.part(BC, 'TormentedSquare'), 'Reward').map(a => [a.Type, id(a.ItemCat, a.ItemIndex)])), PRIZES = [...prizes.values()];
  const kinds = [...new Set([...rounds, ...gold].map(m => m.type))], lists = () => k.list('dsf', cal, () => ({ semi: [], final: [], winner: [] }));
  const say = (p, t) => h.send(p, { k: 'info', text: t }), all = t => { for (const p of h.players.values()) say(p, t); }, title = t => t.names.join(' / ');
  const err = (p, n, name = '') => { h.send(p, { k: 'dsferr', n }); h.tell(p, (ERR[n] ?? 'Não foi possível entrar no torneio.').replace('%s', name || p.name)); };

  let cycle = null, q = fresh();
  function fresh() { return { state: NONE, round: 0, left: 0, stage: 0, teams: Array.from({ length: TEAMS }, () => null), users: new Map(), r: null, drops: 0, sent: false, count: false }; }
  const entrance = (now = Date.now()) => !!cycle && cycle.open && now < cycle.start && q.state === NONE;

  // ---- entrada
  const teamOf = p => q.teams.findIndex(t => t?.members.includes(p)), key = l => [...l].sort().join('|');
  // EnterDSFCheckUser, na ordem do original.
  function check(p) { if (total(p.char) < rule.level) return 5; if (k.ringed(p)) return 7; if (k.busy(p)) return 11; if (h.pk(p) >= 4) return 12; if (p.duel) return 15; return h.warring(p) ? 16 : 0; }
  // Classificação: quem já passou de fase não joga de novo; na semifinal e na final só a mesma dupla que se classificou (IsGoSemiFinalParty e IsGoFinalParty).
  function qualified(stage, l) {
    const L = lists(), n = l.map(p => p.name), any = t => t.names.some(x => n.includes(x)), same = t => key(t.names) === key(n);
    if (stage === 1) return L.semi.some(any) ? 22 : 0;
    if (stage === 2) return L.final.some(any) ? 23 : L.semi.some(same) ? 0 : L.semi.some(any) ? 21 : 18;
    return L.final.some(same) ? 0 : L.final.some(any) ? 21 : 19;
  }
  function request(p) {
    if (!enabled || p.dead || p.travel) return; const stage = cal.today(); if (!stage) return err(p, 9); if (!entrance()) return err(p, 8);
    const l = p.party?.list; if (l?.length !== PAIR) return err(p, 4); if (l[0] !== p) return err(p, 3); const both = (n, name) => { for (const o of l) err(o, n, name); };
    if (l.some(o => o.zone.n !== MARKET)) return both(10); for (const o of l) { const e = check(o); if (e) return both(e, o.name); }
    const bad = qualified(stage, l); if (bad) return both(bad);
    for (const o of l) { const t = teamOf(o); if (t >= 0 && !q.teams[t].entered) q.teams[t] = null; else if (t >= 0) return both(11); } // o pedido antigo é desfeito e refeito
    const slot = q.teams.findIndex(t => !t); if (slot < 0) return both(14);
    q.teams[slot] = { slot, members: [...l], names: l.map(o => o.name), sum: l.reduce((n, o) => n + total(o.char), 0), points: 0, entered: false, agreed: new Set() };
    for (const o of l) h.send(o, { k: 'dsfask', stage, leader: o === p }); // DB:01 resultado 0: a tela EventInfo nos estados 2 (líder) e 3
  }
  function accept(p, ok) {
    const t = teamOf(p); if (t < 0) return; const team = q.teams[t], drop = (n, name) => { q.teams[t] = null; for (const o of team.members) if (h.players.has(o.id)) err(o, n, name); }; if (team.entered) return;
    if (!ok) return drop(24, p.name); team.agreed.add(p.id); if (team.members.some(o => !team.agreed.has(o.id))) return;
    if (!entrance()) return drop(8); if (team.members.some(o => !h.players.has(o.id) || o.zone.n !== MARKET || o.dead)) return drop(10); for (const o of team.members) { const e = check(o); if (e) return drop(e, o.name); }
    const r = room(); team.entered = true; for (const o of team.members) { q.users.set(o.id, { p: o, team: t }); k.put(r, o); h.send(o, { k: 'dsfin' }); h.travel(o, GATE, r.z); } h.save();
  }
  function room() {
    if (q.r && k.rooms.has(q.r)) return q.r; const r = k.room(DSF, 0, MAP, cycle.start, kinds); q.r = r; Object.assign(r, { phase: 'tsq', tick: () => {}, noDrop: true, noLoss: true, exp: () => 0, out: OUT, slain, died, left, goal: state });
    r.clock = { title: 'A batalha começa em', until: cycle.start }; return r; // NOSSO: o relógio de espera, como nos outros eventos
  }

  // ---- pontos, itens e saídas
  const here = () => [...q.users.values()].filter(u => h.players.has(u.p.id) && u.p.zone === q.r?.z), toAll = o => { for (const u of here()) h.send(u.p, o); }, size = t => [...q.users.values()].filter(u => u.team === t).length;
  // MonsterKillPointCalc: os pontos inteiros vão à dupla de quem deu o último golpe. Nas rodadas de chefe, até 4 caixas da fase caem para quem mais feriu.
  function slain(p, m, hurt) {
    const u = q.users.get(p.id); if (q.state !== PLAY || !m.cup) return; if (u) q.teams[u.team].points += m.cup;
    if (q.round % 5 || q.drops >= DROPS || rand(100) >= DROP_RATE) return; const top = h.players.get([...(hurt ?? m.hurt)].reduce((a, b) => b[1] > a[1] ? b : a, [p.id, -1])[0]);
    if (!top || top.zone !== q.r.z) return; q.drops++; h.toss(top.zone, top.x, top.y, { it: { id: prizes.get(q.stage), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, top.char);
  }
  function died(p) { if (q.users.delete(p.id)) k.stash(p, PRIZES, GC); } // DSFUserDie: sai da conta, a dupla segue com os pontos
  function left(p) { const u = q.users.get(p.id); if (!u) return; q.users.delete(p.id); k.stash(p, PRIZES, GC); if (q.state === NONE && !size(u.team)) q.teams[u.team] = null; }
  // Mais pontos; no empate, o menor nível somado (SaveWinnerPartyPoint).
  const rank = () => q.teams.filter(Boolean).sort((a, b) => b.points - a.points || a.sum - b.sum || a.slot - b.slot), rows = () => rank().map((t, i) => ({ team: t.slot, name: title(t), points: t.points, rank: i + 1, level: t.sum }));
  function state() { const l = rows(); for (const u of here()) h.send(u.p, { k: 'tsq', cup: true, state: q.state, round: q.round, left: Math.max(0, int(q.left / SEC)), teams: l, my: u.team }); } // DB:05

  // ---- rodadas
  // SetMonster: percorre os pontos do arquivo com o tipo pedido e só para depois de passar do limite (por isso um a mais).
  function spawn() {
    const n = q.round - 1, a = rounds[n], b = rand(100) < rates[n] ? gold[n] : null, r = q.r;
    const put = (e, more) => { let c = 0; for (const s of spots) { if (s.kind < e.kind) continue; if (c > e.count) break; const m = r.add(e.type, s.x, s.y, rand(8), s.dist, more); m.cup = e.point; c++; } };
    put(a, { regen: 500 }); if (b) put(b, { once: true });
  }
  const wipe = () => { const z = q.r?.z; if (z) for (const m of z.mobs.wipe()) h.gone(z, m); };
  function set(s) {
    q.state = s;
    if (s === READY) { q.left = rule.wait * MIN; q.r.clock = null; toAll({ k: 'over' }); toAll({ k: 'tsqnames', cup: true, l: rows() }); say2('Torneio do Tormented Square: a batalha está começando.'); } // DB:07; textos 4438 a 4440 (a ordem em que o cliente os mostra é ESTIMADA)
    else if (s === PLAY) { q.left = rule.round * MIN; q.drops = 0; spawn(); say2(q.round === 1 ? 'Quanto tempo você aguenta? Faça o melhor para sobreviver!' : 'Os monstros do Tormented Square ficaram mais fortes!'); }
    else if (s === BREAK) { q.left = (q.round % 5 ? rule.rest : rule.boss) * SEC; bonus(); wipe(); }
    else if (s === END) { q.left = rule.rest * SEC; wipe(); }
    toAll({ k: 'tsqstate', cup: true, state: s }); // DB:04
  }
  const say2 = t => toAll({ k: 'info', text: t }), bonus = () => { for (const t of q.teams) if (t) t.points += (extra[q.round - 1] ?? 0) * size(t.slot); }; // RoundExtraPointReward para cada membro que ainda está na praça

  // SaveWinnerPartyPoint: as melhores duplas com pontos entram na lista da próxima fase; na final, a campeã recebe o prêmio 4.
  function record() {
    const L = lists(), to = L[NEXT[q.stage]], best = rank().filter(t => t.points > 0).slice(0, PASS[q.stage]);
    for (const t of best) if (to.length < ROOM[q.stage] && !to.some(o => key(o.names) === key(t.names))) to.push({ names: t.names, points: t.points });
    to.sort((a, b) => b.points - a.points); k.save(); if (q.stage !== 3 || !best.length) return;
    all(`${title(best[0])}: a dupla campeã do torneio do Tormented Square!`); for (const o of best[0].members) if (h.players.has(o.id)) h.gremory(o, GC, [{ id: prizes.get(4), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }]);
  }
  function result() { const l = rows(); for (const u of here()) h.send(u.p, { k: 'tsqresult', cup: true, stage: q.stage, l, my: u.team }); q.sent = true; record(); } // DB:06
  function finish() { const r = q.r; for (const u of here()) { k.stash(u.p, PRIZES, GC); h.send(u.p, { k: 'tsqstate', state: NONE }); } q.users.clear(); if (r) { k.evict(r, OUT); k.close(r); } q = fresh(); }

  function begin() {
    for (const [pid, u] of [...q.users]) if (!h.players.has(pid) || u.p.zone !== q.r?.z) q.users.delete(pid); q.teams = q.teams.map(t => t?.entered && size(t.slot) ? t : null); if (!q.r) { q = fresh(); return; } q.stage = cycle.stage;
    if (q.stage === 3) for (const t of q.teams) if (t) t.points = 1; // na final todas começam com 1 ponto
    if (q.teams.filter(t => t && size(t.slot) === PAIR).length >= rule.teams && q.users.size >= rule.users) return set(READY);
    if (q.stage === 3 && q.users.size) { result(); q.left = rule.rest * SEC; q.state = END; return; } // sem adversários no dia da final, quem veio vence
    for (const u of here()) err(u.p, 26); finish();
  }
  function beat(ms) {
    q.left -= ms; if (q.state !== END) state();
    if (q.state === READY) { if (q.left <= 20 * SEC && q.left > 0 && !q.count) { q.count = true; toAll({ k: 'count', title: 'A batalha começa em', n: int(q.left / SEC) }); } if (!here().length) return set(END); if (q.left <= 0) { q.round = 1; set(PLAY); } return; } // 0x92 tipo 26
    if (q.state === PLAY) { if (!here().length) return set(END); if (q.left > 0) return; if (q.round < LAST) return set(BREAK); bonus(); state(); set(END); return toAll({ k: 'tsqstate', cup: true, state: CLEAR }); }
    if (q.state === BREAK) { if (!here().length) return set(END); if (q.left <= 0) { q.round++; set(PLAY); } return; }
    if (q.state === END) { if (!q.sent && q.left <= (rule.rest - 3) * SEC) result(); if (q.left <= 0) finish(); }
  }
  let last = 0;
  function tick(now = Date.now()) {
    if (!enabled) return; if (now < last) { last = now; return; } if (now - last < SEC) return; const ms = last ? Math.min(now - last, 5 * SEC) : SEC; last = now;
    if (!cycle && q.state === NONE) { const at = cal.next(now); if (at && (cal.forced || (h.live?.('torneio') ?? true)) && at - now <= rule.notice * MIN) { cycle = { start: at, stage: cal.today(at), open: false, said: new Set() }; all(`Torneio do Tormented Square (${['', 'eliminatória', 'semifinal', 'final'][cycle.stage]}): ${Math.ceil((at - now) / MIN) - rule.before > 0 ? `abre em ${Math.ceil((at - now) / MIN) - rule.before} minuto(s)` : 'a entrada abriu'}.`); } } // 657
    if (cycle) {
      const rest = cycle.start - now, m = Math.ceil(rest / MIN); if (rest <= rule.before * MIN && rest > 5 * SEC) cycle.open = true;
      if (cycle.open && rest > 5 * SEC && !cycle.said.has(m)) { cycle.said.add(m); all(`Torneio do Tormented Square: a entrada fecha em ${m} minuto(s).`); } // 658
      if (rest <= 5 * SEC && cycle.open) { cycle.open = false; all('Torneio do Tormented Square: entrada fechada.'); q.teams = q.teams.map(t => t?.entered ? t : null); } // 659
      if (rest <= 0) { begin(); cycle = null; if (q.state === NONE) cal.stage = null; return; }
    }
    if (q.state !== NONE) { beat(ms); if (q.state === NONE) cal.stage = null; }
  }

  // DB:00 e DB:03: o calendário e as três listas de classificação da tela OrdealSquareEnterMenu.
  function open(p) {
    if (!enabled || !cycle && q.state === NONE && h.live?.('torneio') === false) return h.tell(p, 'O torneio do Tormented Square está desligado.'); const L = lists(), row = t => ({ name: title(t), points: t.points });
    h.send(p, { k: 'dsfwin', stage: cal.today(), open: entrance(), days: cal.stages, hours: [1, 2, 3].map(cal.hours), semi: L.semi.map(row), final: L.final.map(row), winner: L.winner.map(row), next: cal.next() });
  }
  function message(p, d) { if (d.k === 'dsfenter') request(p); else if (d.k === 'dsfaccept') accept(p, !!d.ok); else return false; return true; }
  // GM: a fase pedida começa daqui a StartIn minutos, com a entrada já aberta (só na PoC).
  function rehearse(stage = 1, now = Date.now()) { if (q.state !== NONE) return false; cal.stage = stage; cal.forced = now + rule.before * MIN; cycle = null; last = 0; tick(now); return true; }
  function gone(p) { const t = teamOf(p), team = q.teams[t]; if (!team || team.entered) return; q.teams[t] = null; for (const o of team.members) if (o !== p && h.players.has(o.id)) err(o, 24, p.name); }
  return { enabled, rule, cal, rounds, gold, spots, extra, rates, prizes, kinds, lists, open, message, tick, rehearse, gone, entrance, qualified, get q() { return q; }, get cycle() { return cycle; } };
}
