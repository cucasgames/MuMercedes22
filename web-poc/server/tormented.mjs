// Tormented Square (Batalha): quatro praças por faixa de nível, mapas 103 a 106, seis rodadas de dois minutos com pontos por equipe.
// Regras de DevilSquareNormal.cpp (GameServer, dump 140330BE0..140338A80); números de Events/Tormented Square Battle/*.xml e BattleCore.xml.
// O original só corre no servidor BattleCore; na versão web há um servidor só, que faz as duas partes (NOSSO).
import fs from 'node:fs'; import path from 'node:path'; import { total, isBag } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc, rand = n => Math.floor(Math.random() * n), SEC = 1000, MIN = 60 * SEC;
export const TSQ = 8, LEVINE = 695; // Levine (NpcTalk.cpp, dump 140561730) abre a janela 0x34, que no cliente é OrdealSquareBattleEnter (0x0104D74A, campo 0x1D4)
export const MAPS = [103, 104, 105, 106], GATES = [483, 484, 485, 486]; // GetMapNumber e GetGateNumber
const OUT = 333, MARKET = 79, GOBLINS = [709, 710, 711, 712], ROUNDS = 6, USERS = 20, TEAMS = 20, GC = 11; // MAX_DSN_ROUND, MAX_DSN_USER, MAX_DSN_TEAM, GC_REWARD_TORMENTED_SQUARE_BATTLE
const NONE = 0, READY = 1, PLAY = 2, END = 3, BREAK = 4, CLEAR = 5; // DSN_CUR_STATE
// Respostas DD:01 e DD:02 (DSN_ENTER_ERROR). Os textos são nossos, em português.
const ERR = { 1: 'Quem lidera a equipe saiu: a equipe deixou o Tormented Square.', 3: 'Só quem lidera o grupo pode pedir a entrada.', 8: 'A entrada do Tormented Square (Batalha) não está aberta agora.', 11: 'Feche as outras janelas antes de entrar.', 12: 'Quem está fora da lei não pode entrar.', 13: '%s não está na faixa de nível desta praça.', 14: 'Não há mais vagas para equipes nesta praça.', 15: 'Não é possível entrar durante um duelo.', 16: 'Não é possível entrar durante uma guerra de guildas.', 20: 'O pedido de entrada já foi feito.', 24: '%s cancelou a entrada.', 26: 'Não houve participantes suficientes: o Tormented Square (Batalha) foi cancelado.', 27: 'A praça não comporta tantos participantes.' };

export function loadTormented(h, k) {
  const X = k.read('Tormented Square Battle/TormentedSquare_Battle.xml'), M = k.read('Tormented Square Battle/TormentedSquare_Battle_Monsters.xml'), T = k.tags(X, 'Time')[0];
  const enabled = k.attrs(/<TormentedSquareBattle [^>]*>/.exec(X)[0]).Enable === 1;
  // Time: StartIn é nBeforeEnterMinute, WaitingArea nAfterEnterMinute, Round nEachRoundMinute, AfterRound nAfterRoundSecond, TownSpawn nCommentTime (LoadDSNScheduleScript).
  const rule = { before: T.StartIn, wait: T.WaitingArea, round: T.Round, rest: T.AfterRound, notice: T.TownSpawn };
  const times = k.tags(k.part(X, 'EventSchedule'), 'Start').map(a => a.Hour * 60 + a.Minute).sort((a, b) => a - b);
  const units = k.tags(k.part(X, 'EntryLevel'), 'Square').map(a => ({ min: a.MinLevel === 'MAX' ? Infinity : a.MinLevel, max: a.MaxLevel === 'MAX' ? Infinity : a.MaxLevel, minUsers: a.MinPlayers, maxUsers: a.MaxPlayers }));
  const rates = k.tags(k.part(X, 'ChaosGoblinAppearanceRate'), 'Round').map(a => a.SpawnRate); // pela ordem do arquivo, lida pelo índice da rodada (como o dump)
  const hops = k.tags(k.part(X, 'ChaosGoblinTeleportSettings'), 'Teleport').slice(0, 6).map(a => ({ n: a.Number, hp: a.MinimumHP }));
  // Cada Square recomeça a contagem: a 1ª linha é a rodada 1, a 2ª a rodada 2 (DSNReadMonsterNode).
  const read = t => { const l = MAPS.map(() => []); for (const a of k.tags(k.part(M, t), 'Square')) if (l[a.Number] && l[a.Number].length < ROUNDS) l[a.Number].push({ type: a.MonsterIndex, map: a.MapNumber, box: [a.StartX, a.StartY, a.EndX, a.EndY], count: a.RoundMaxMonster, point: a.Point, respawn: a.Respawn }); return l; };
  const regular = read('RegularMonsters'), special = read('EventMonsters');
  const BC = fs.readFileSync(path.join(k.dataDir, 'BattleCore.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), prizes = new Map(k.tags(k.part(BC, 'TormentedSquareBattle'), 'Reward').map(a => [a.Type, id(a.ItemCat, a.ItemIndex)])); // UBF_REWARD_KIND_DSN
  const BOXES = [1, 2, 3, 4].map(t => prizes.get(t)); // caixas do Goblin (14,265..268): ficam com quem sai da praça
  const bagFiles = fs.readdirSync(path.join(k.dataDir, 'ItemBags')), bagOf = n => bagFiles.find(f => f.startsWith(`Monster_(${n})_`))?.slice(0, -4);
  const kinds = i => [...new Set([...regular[i], ...special[i]].map(m => m.type).concat(GOBLINS[i]))];
  const say = (p, t) => h.send(p, { k: 'info', text: t }), all = t => { for (const p of h.players.values()) say(p, t); };
  const err = (p, n, name = '') => { h.send(p, { k: 'tsqerr', n }); h.tell(p, (ERR[n] ?? 'Não foi possível entrar.').replace('%s', name || p.name)); };

  // ---- relógio da entrada (Proc_DSNState_None): aviso 660 TownSpawn minutos antes, 661 a cada minuto da entrada aberta, 662 ao fechar 5 s antes
  let forced = 0, cycle = null; const squares = MAPS.map((_, i) => fresh(i));
  function fresh(i) { return { i, map: MAPS[i], state: NONE, round: 0, left: 0, teams: Array.from({ length: TEAMS }, () => null), users: new Map(), r: null, goblin: false, startUsers: 0, sent: false, count: false }; }
  function next(now = Date.now()) { if (forced > now) return forced; const d = new Date(now); d.setHours(0, 0, 0, 0); for (let n = 0; n < 2; n++) { for (const m of times) { const v = new Date(d); v.setMinutes(m); if (+v > now) return +v; } d.setDate(d.getDate() + 1); } return 0; }
  const entrance = (now = Date.now()) => !!cycle && cycle.open && now < cycle.start;
  const minutes = ms => Math.max(0, Math.ceil(ms / MIN));

  // ---- equipes
  const userCount = q => q.users.size, teamOf = q => q.teams.findIndex(t => !t);
  const used = q => q.teams.reduce((n, t) => n + (t ? t.members.length : 0), 0); // Find_EmptyUserSlotCount conta as vagas já tomadas
  const where = p => { for (const q of squares) { const t = q.teams.findIndex(t => t?.members.includes(p)); if (t >= 0) return { q, t }; } return null; };
  // EnterDSNCheckUser: faixa de nível, janela aberta, fora da lei, duelo e guerra de guildas.
  function check(p, i) { const lv = total(p.char), u = units[i]; if (lv < u.min || lv > u.max) return 13; if (p.shop || p.trade || p.vault || p.mixing) return 11; if (h.pk(p) >= 4) return 12; if (p.duel) return 15; return 0; }
  // CGReqDSNEnter: o líder (todos conferidos) ou alguém sozinho toma uma vaga de equipe; quem está no Mercado de Loren responde em DD:02.
  function request(p, i) {
    i = int(i); if (!enabled || !(i >= 0 && i < MAPS.length) || p.dead || p.travel) return; const q = squares[i];
    if (where(p)) return err(p, 20); if (q.state !== NONE || !entrance()) return err(p, 8);
    const l = p.party?.list ?? [p]; if (p.party && p.party.list[0] !== p) return err(p, 3);
    if (p.party ? l.length + used(q) > USERS : used(q) >= USERS) return err(p, 27); if (!p.party && h.pk(p) >= 5) return err(p, 12);
    for (const o of l) { const e = check(o, i); if (e) { for (const m of l) if (m.zone.n === MARKET) err(m, e, o.name); return; } }
    const slot = teamOf(q); if (slot < 0) { for (const m of l) if (m.zone.n === MARKET) err(m, 14, p.name); return; }
    // SetParty: os membros pela ordem do grupo, com nível total para o desempate
    q.teams[slot] = { slot, members: [...l], party: !!p.party, names: l.map(o => o.name), levels: l.map(o => total(o.char)), sum: l.reduce((n, o) => n + total(o.char), 0), size: l.length, points: 0, rank: 1, entered: false, agreed: new Set() };
    for (const o of l) if (o.zone.n === MARKET) h.send(o, { k: 'tsqask', room: i, leader: p.name, party: !!p.party }); // DD:01 resultado 0: o cliente abre OrdealSquareBattleCnt
  }
  // CGReqAcceptEnterDSN: cancelar desfaz a equipe; quando todos aceitam, entram na praça pelo portão dela.
  function accept(p, ok) {
    const w = where(p); if (!w) return; const { q, t } = w, team = q.teams[t]; if (team.entered && team.members.every(o => q.users.has(o.id))) return;
    if (!ok) { q.teams[t] = null; for (const o of team.members) if (h.players.has(o.id)) err(o, 24, p.name); return; }
    team.agreed.add(p.id); if (team.members.some(o => !team.agreed.has(o.id))) return;
    for (const o of team.members) { const e = check(o, q.i); if (e) { q.teams[t] = null; for (const m of team.members) err(m, e, o.name); return; } }
    if (q.state !== NONE) { q.teams[t] = null; for (const m of team.members) err(m, 8); return; }
    const r = room(q); for (const o of team.members) { if (!h.players.has(o.id) || o.dead) continue; q.users.set(o.id, { p: o, team: t }); k.put(r, o); h.send(o, { k: 'tsqin', room: q.i }); h.travel(o, GATES[q.i], r.z); }
    team.entered = true; h.save();
  }
  // Zona da praça (cada praça é uma cópia do terreno, como as outras salas de evento).
  function room(q) {
    if (q.r && k.rooms.has(q.r)) return q.r; const r = k.room(TSQ, q.i, q.map, cycle.start, kinds(q.i)); q.r = r; r.phase = 'tsq'; r.tick = () => {}; r.noDrop = true; r.exp = () => 0; r.out = OUT; r.noLoss = true; r.square = q;
    r.clock = { title: 'A batalha começa em', until: cycle.start }; // NOSSO: o relógio de espera, como nos outros eventos da versão web
    r.slain = (p, m) => slain(q, p, m); r.died = p => died(q, p); r.left = p => left(q, p); r.soften = (m, dmg) => GOBLINS.includes(m.type - 256) ? 1 : dmg; // o Goblin do Caos leva 1 de dano por golpe (ObjAttack.cpp)
    r.goal = () => state(q); return r;
  }
  // ---- pontos (gObjLifeCheck): Point / 10 * (10 - membros) + Point / membros vai para a equipe de quem matou
  function slain(q, p, m) {
    const u = q.users.get(p.id), n = m.type - 256; if (n === GOBLINS[q.i]) goblinDrop(q, m); if (!u || m.tsqRound === undefined) return;
    const a = regular[q.i][m.tsqRound], b = special[q.i][m.tsqRound], point = a?.type === n ? a.point : b?.type === n ? b.point : 0, team = q.teams[u.team]; if (!team || team.size <= 0 || !point) return;
    team.points += int(point / 10) * (10 - team.size) + int(point / team.size);
  }
  // SearchDSNDropMonsterItem: o saco do Goblin do Caos cai onde está quem mais o feriu.
  function goblinDrop(q, m) { const top = [...m.hurt].reduce((a, b) => b[1] > a[1] ? b : a, [0, 0])[0], p = h.players.get(top), f = bagOf(m.type - 256); if (!p || !f || p.zone !== q.r?.z) return; for (const o of h.drops.bag(f, p.char, q.map)) h.toss(p.zone, p.x, p.y, o, p.char); }
  // GD_Req_SaveDSNNormal_RewardInfomation_UBF: as caixas do Goblin saem da mochila e vão ao baú de Gremory, com o aviso 720.
  function stash(p) {
    const got = new Map(); for (const [pos, it] of Object.entries(p.char.items)) if (isBag(+pos) && BOXES.includes(it.id)) { delete p.char.items[pos]; got.set(it.id, (got.get(it.id) ?? 0) + 1); }
    for (const [n, c] of got) { for (let i = 0; i < Math.min(c, 10); i++) h.gremory(p, GC, [{ id: n, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }]); h.tell(p, `[BattleCore] ${c} × ${h.items.defs.get(n)?.name ?? ''} foi para o baú de Gremory.`); }
    if (got.size) { h.purse(p); h.save(); }
  }
  // DSNUserDie: quem morre sai da praça; a equipe fica com os pontos enquanto alguém dela estiver lá.
  function died(q, p) { if (!q.users.delete(p.id)) return; stash(p); }
  // Leave_DSN: quem lidera um grupo e sai tira a equipe inteira (KickPartyMemberWithoutMe, resposta 1).
  function left(q, p) {
    const u = q.users.get(p.id); if (!u) return; q.users.delete(p.id); stash(p); const team = q.teams[u.team];
    if (team?.party && team.members[0] === p) for (const o of team.members) if (o !== p && q.users.has(o.id) && o.zone === q.r?.z) { q.users.delete(o.id); stash(o); err(o, 1); h.travel(o, OUT); }
  }
  // NotExistEventMapScoreZero: equipe sem ninguém nas praças perde os pontos.
  const empty = q => { for (const t of q.teams) if (t && !t.members.some(o => h.players.has(o.id) && MAPS.includes(o.zone.n))) t.points = 0; };
  // CalcRank: mais pontos, depois maior nível somado, depois o índice menor.
  function rank(q) { const l = q.teams.filter(Boolean); for (const t of l) t.rank = 1 + l.filter(o => t.points < o.points || (t.points === o.points && (t.sum < o.sum || (t.sum === o.sum && t.slot > o.slot)))).length; return l; }
  const row = t => ({ team: t.slot, name: t.names[0], points: t.points, rank: t.rank, level: t.sum });
  // Send_DSN_PlayState (DD:05): pontos de todas as equipes, segundos que faltam e a equipe de cada um.
  function state(q) { empty(q); const l = rank(q).map(row); for (const [pid, u] of q.users) if (u.p.zone === q.r?.z) h.send(u.p, { k: 'tsq', state: q.state, round: q.round, left: Math.max(0, int(q.left / SEC)), teams: l, my: u.team }); }
  const toAll = (q, o) => { for (const u of q.users.values()) if (u.p.zone === q.r?.z) h.send(u.p, o); };

  // ---- monstros da rodada (SetMonster): os comuns renascem, os de evento aparecem uma vez, o Goblin do Caos pela chance da rodada, uma vez por batalha
  function spawn(q) {
    const r = q.r, z = r.z, n = q.round - 1, put = (e, more) => { const [a, b, c, d] = e.box, at = z.mobs.free(a, b, c - a, d - b); if (!at) return null; const m = r.add(e.type, ...at, rand(8), 0, more); m.tsqRound = n; return m; };
    const a = regular[q.i][n], b = special[q.i][n];
    if (a) for (let i = 0; i < Math.min(a.count, 200); i++) put(a, a.respawn ? { regen: SEC } : { once: true });
    if (b) for (let i = 0; i < Math.min(b.count, 200); i++) put(b, b.respawn ? { regen: SEC } : { once: true });
    if (!q.goblin && rand(100) < (rates[n] ?? 0) && a) { const m = put({ ...a, type: GOBLINS[q.i] }, { once: true }); if (m) { q.goblin = true; m.tsqHops = 0; m.felt = p => { hop(q, m); q.r.z.mobs.flee(m, p); }; toAll(q, { k: 'tsqgoblin' }); } } // DD:08
  }
  // ChaosGoblinTeleport: a cada regra cujo número é o de saltos já dados e a vida está no limite, o Goblin salta até 8 casas.
  function hop(q, m) { if (m.dead) return; const o = hops.find(o => o.n === m.tsqHops && m.hp <= o.hp); if (!o) return; m.tsqHops++; const at = q.r.z.mobs.free(m.x - 8, m.y - 8, 16, 16); if (at) h.warpMob(m, ...at); }
  const wipe = q => { const z = q.r?.z; if (!z) return; for (const m of z.mobs.wipe()) h.gone(z, m); };

  function set(q, s) {
    q.state = s;
    if (s === READY) { q.left = rule.wait * MIN; toAll(q, { k: 'over' }); toAll(q, { k: 'tsqnames', l: q.teams.filter(Boolean).map(row) }); q.r.clock = null; } // o relógio de espera sai; o placar mostra o tempo // DD:07
    else if (s === PLAY) { q.left = rule.round * MIN; spawn(q); if (q.round === 1) q.startUsers = userCount(q); }
    else if (s === BREAK) { q.left = rule.rest * SEC; wipe(q); } // o dump usa AfterRound também depois das rodadas de chefe
    else if (s === END) { q.left = rule.rest * SEC; wipe(q); }
    toAll(q, { k: 'tsqstate', state: s }); // DD:04
  }
  // GiveRewardItem: tipo de prêmio pela praça, colocação e quantos começaram a rodada 1; vai ao baú de Gremory de quem está na praça.
  function reward(q) {
    for (const t of rank(q)) {
      if (t.points <= 0) continue; const diff = (q.startUsers & 255) - t.rank, value = diff !== 0 ? q.i + int(2 * diff / 13) : q.i; let type = value + (q.i > 0 ? 7 : 4) + (t.rank === 1 ? 1 : 0) + 1; type = Math.min(type, 14);
      const it = prizes.get(type); if (!it) continue; for (const o of t.members) if (q.users.has(o.id) && o.zone === q.r?.z) { h.gremory(o, GC, [{ id: it, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }]); h.tell(o, `Prêmio do Tormented Square: ${h.items.defs.get(it)?.name ?? ''}, no baú de Gremory.`); }
    }
    h.save();
  }
  // SendDSNResult (DD:06): pontos de todas as equipes.
  function result(q) { empty(q); const l = rank(q).sort((a, b) => a.rank - b.rank).map(row); for (const u of q.users.values()) if (u.p.zone === q.r?.z) h.send(u.p, { k: 'tsqresult', room: q.i, l, my: u.team }); }
  // EndUserMove: as caixas vão ao baú e todos voltam ao Mercado de Loren.
  function finish(q) { for (const u of [...q.users.values()]) { if (!h.players.has(u.p.id) || u.p.zone !== q.r?.z) continue; stash(u.p); h.send(u.p, { k: 'tsqstate', state: NONE }); h.travel(u.p, OUT); } if (q.r) k.close(q.r); squares[q.i] = fresh(q.i); }

  // ---- um segundo de cada praça (Proc_DSN)
  function beat(q, now, ms) {
    if (q.state === NONE) {
      if (!cycle || now < cycle.start || cycle.begun.has(q.i)) return; cycle.begun.add(q.i);
      // CheckUsersOnConnect e CanStartDSNBattle: só fica quem está na praça; equipes que não entraram são desfeitas
      for (const [pid, u] of [...q.users]) if (!h.players.has(pid) || u.p.zone !== q.r?.z) q.users.delete(pid); q.teams = q.teams.map(t => t?.entered ? t : null);
      if (!q.r) return; const n = userCount(q), u = units[q.i];
      if (n >= u.minUsers && n <= u.maxUsers) return set(q, READY);
      for (const o of [...q.users.values()]) { err(o.p, 26); h.travel(o.p, OUT); } q.users.clear(); k.close(q.r); squares[q.i] = fresh(q.i); return;
    }
    q.left -= ms;
    if (q.state === READY) { if (q.left <= 20 * SEC && q.left > 0 && !q.count) { q.count = true; toAll(q, { k: 'count', title: 'A batalha começa em', n: int(q.left / SEC) }); } if (q.left > 0) state(q); if (!userCount(q)) return set(q, END); if (q.left <= 0) { q.round++; set(q, PLAY); state(q); } return; } // 0x92 tipo 27
    if (q.state === PLAY) { if (q.left > 0) state(q); if (q.left <= 0) { if (q.round !== ROUNDS) set(q, BREAK); else { state(q); set(q, END); toAll(q, { k: 'tsqstate', state: CLEAR }); } } else if (!userCount(q)) { state(q); set(q, END); } return; }
    if (q.state === BREAK) { state(q); if (q.left <= 0) { q.round++; set(q, PLAY); } if (!userCount(q)) set(q, END); return; }
    if (q.state === END) { if (q.left <= (rule.rest - 3) * SEC && q.left > 0 && !q.sent && q.round === ROUNDS && userCount(q) > 0) { result(q); reward(q); q.sent = true; } if (q.left <= 0) finish(q); }
  }
  let last = 0;
  function tick(now = Date.now()) {
    if (!enabled) return; if (now < last) { last = now; return; } if (now - last < SEC) return; const ms = last && now > last ? Math.min(now - last, 5 * SEC) : SEC; last = now;
    const start = cycle?.start ?? next(now);
    if (!cycle && start && (forced || (h.live?.('tormented') ?? true)) && now + rule.notice * MIN >= start && now < start) { cycle = { start, said: new Set(), open: false, begun: new Set() }; all(`[Tormented Square] abre em ${minutes(start - now)} minuto(s).`); } // 660
    if (cycle) {
      const rest = cycle.start - now, m = minutes(rest);
      if (rest <= rule.before * MIN && rest > 5 * SEC && !cycle.open) cycle.open = true;
      if (cycle.open && m > 0 && rest > 5 * SEC && !cycle.said.has(m)) { cycle.said.add(m); all(`[Tormented Square] fecha em ${m} minuto(s).`); } // 661
      if (rest <= 5 * SEC && cycle.open) { cycle.open = false; all('[Tormented Square] está fechado.'); for (const q of squares) for (let t = 0; t < TEAMS; t++) if (q.teams[t] && !q.teams[t].entered) q.teams[t] = null; } // 662
    }
    for (const q of squares) beat(q, now, ms);
    if (cycle && now >= cycle.start && squares.every(q => q.state === NONE)) { cycle = null; if (forced && forced <= now) forced = 0; }
  }
  // Levine (NPC 695) no Mercado de Loren: as quatro praças com a faixa de nível (textos 4473 a 4478); só a do nível do personagem fica ativa (ESTIMADO).
  function talk(p, n) {
    if (n.type - 256 !== LEVINE) return false; if (!enabled || !cycle && h.live?.('tormented') === false) { h.tell(p, 'O Tormented Square (Batalha) está desligado.'); return true; }
    const lv = total(p.char), s = cycle?.start ?? next(); h.send(p, { k: 'tsqwin', rooms: units.map((u, i) => ({ min: u.min, max: u.max === Infinity ? 0 : u.max, on: lv >= u.min && lv <= u.max })), open: entrance(), left: s ? s - Date.now() : 0, before: rule.before, times: times.map(m => `${String(int(m / 60)).padStart(2, '0')}:${String(m % 60).padStart(2, '0')}`) }); return true;
  }
  function message(p, d) { if (d.k === 'tsqenter') request(p, d.room); else if (d.k === 'tsqaccept') accept(p, !!d.ok); else return false; return true; }
  // GM: a próxima batalha começa daqui a StartIn minutos, com a entrada já aberta (só na PoC).
  function rehearse(now = Date.now()) { forced = now + rule.before * MIN; cycle = null; last = 0; tick(now); return forced; }
  // UserClose: quem ainda não entrou sai do pedido ao sair do jogo.
  function gone(p) { const w = where(p); if (w && !w.q.teams[w.t].entered) { const team = w.q.teams[w.t]; w.q.teams[w.t] = null; for (const o of team.members) if (o !== p && h.players.has(o.id)) err(o, 24, p.name); } }
  return { enabled, rule, times, units, rates, hops, regular, special, prizes, squares, talk, message, tick, rehearse, gone, request, accept, next, entrance, get cycle() { return cycle; }, home: n => MAPS.includes(n) ? OUT : 0, kinds };
}
