// Chaos Castle: Survival (CCF): todos contra todos no mapa 97, com eliminatória, semifinal e final no mesmo mês. Entra uma pessoa por vez, sem ingresso nem custo.
// Regras de ChaosCastleFinal.cpp e protocol.cpp (GameServer, dump 14036C000..140372710); números de Events/ChaosCastle_Survival/*.xml e BattleCore.xml.
import fs from 'node:fs'; import path from 'node:path'; import { total } from '../web/rules.js';
const id = (g, i) => g * 512 + i, rand = n => Math.floor(Math.random() * n), SEC = 1000, MIN = 60 * SEC;
export const CCF = 10, MAP = 97, GATE = 443; const OUT = 333, MARKET = 79, USERS = 70, CROWD = 100, GIFTS = 6, GC = 8, BONUS = 3, LIMIT = 200, SHOWN = 50; // vagas, monstros + pessoas, monstros com caixa, GC_REWARD_CHAOS_CASTLE_SURVIVAL_2, pontos a mais de quem vence, teto de GD_Req_Save_CCF_Result, linhas da classificação
const PASS = { 2: 20, 3: 10 }; // textos 4036 e 4037 do cliente: os 20 primeiros vão à semifinal e os 10 primeiros à final
// Respostas AF:05 (CGReqCCF_EnterCheck). Os textos do cliente estão no tratador 0x010361xx (4041, 4117, 851, 4042, 4043, 3363, 4045, 4066 a 4069).
const ERR = { 1: 'Você não tem o nível para o Survival (nível %d ou mais).', 2: 'O Chaos Castle: Survival ainda não abriu.', 5: 'Não há mais vagas no castelo.', 10: 'Hoje não é dia do Chaos Castle: Survival.', 11: 'A entrada é só pelo Mercado de Loren.', 12: 'Feche as outras janelas antes de entrar.', 14: 'Quem está fora da lei não pode entrar.', 15: 'Não se entra no Survival durante um duelo.', 16: 'Não se entra no Survival durante uma guerra de guildas.', 17: 'Não se entra no Survival com montaria.', 18: 'Tire o anel de transformação antes de entrar.', 19: 'A entrada é só em área segura.', 21: 'Sua colocação não basta para esta fase.' }; // 21: NOSSO, para o texto 4042

export function loadSurvival(h, k) {
  const X = k.read('ChaosCastle_Survival/ChaosCastle_Survival.xml'), M = k.read('ChaosCastle_Survival/ChaosCastle_Survival_Monster.xml'), root = k.attrs(/<ChaosCastleSurvival [^>]*>/.exec(X)[0]), T = k.tags(X, 'Time')[0], D = k.tags(X, 'TournamentCycleDay')[0], G = k.tags(k.part(X, 'RewardRate'), 'Gift')[0];
  const enabled = root.Enable === 1, rule = { before: T.StartIn, wait: 1, play: T.Duration, stay: T.TownSpawn, notice: T.Notify, users: root.MinPlayer, level: root.MinLevel }, ladder = [G.First, G.Second, G.Third, G.Fourth, G.Fifth, G.Sixth];
  const times = k.tags(k.part(X, 'EventSchedule'), 'Start').map(a => ({ m: a.Hour * 60 + a.Minute, stages: [a.Stage1, a.Stage2, a.Stage3].filter(Boolean) })).sort((a, b) => a.m - b.m);
  const cal = k.calendar([[D.EliminationOne, D.EliminationTwo, D.EliminationThree], [D.SemiFinalOne, D.SemiFinalTwo], [D.Final]], times, D.ResetDay);
  const spots = k.tags(M, 'Monster').map(a => ({ n: a.Index, x: a.StartX, y: a.StartY, dir: a.Dir, dist: a.Distance })), kinds = [...new Set(spots.map(s => s.n))];
  const BC = fs.readFileSync(path.join(k.dataDir, 'BattleCore.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), prizes = new Map(k.tags(k.part(BC, 'ChaosCastleSurvival'), 'Reward').map(a => [a.Type, id(a.ItemCat, a.ItemIndex)])), PRIZES = [...prizes.values()];
  const lists = () => k.list('ccf', cal, () => ({ 1: [], 2: [], 3: [], winner: [] })), item = n => ({ it: { id: n, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } });
  const say = (p, t) => h.send(p, { k: 'info', text: t }), all = t => { for (const p of h.players.values()) say(p, t); }, NAME = 'Chaos Castle: Survival';
  let cycle = null, r = null;
  const entrance = (now = Date.now()) => !!cycle && cycle.open && now < cycle.start && (!r || r.phase === 'wait');

  // ---- classificação: os pontos de cada batalha somam na lista da fase (texto 4023, pontuação acumulada)
  function score(p, points, stage) { const L = lists(), l = L[stage]; if (points < 0 || points > LIMIT) return; const e = l.find(e => e.name === p.name); if (e) e.points += points; else l.push({ name: p.name, points }); l.sort((a, b) => b.points - a.points); k.save(); }
  const may = (p, stage) => stage === 1 || lists()[stage - 1].slice(0, PASS[stage]).some(e => e.name === p.name);

  // ---- entrada, na ordem de CGReqCCF_EnterCheck
  function why(p) {
    if (p.zone.n !== MARKET) return 11; if (k.busy(p)) return 12; if (h.pk(p) >= 6) return 14; if (p.duel) return 15; if (h.warring(p)) return 16; if (h.mounted(p)) return 17;
    if (total(p.char) < rule.level) return 1; if (k.ringed(p)) return 18; if (!(p.zone.world.attr(p.x, p.y) & 1)) return 19; const stage = cal.today(); if (!stage) return 10; if (!entrance()) return 2; if (r && r.people.size >= USERS) return 5; return may(p, stage) ? 0 : 21;
  }
  function enter(p) {
    if (!enabled || p.dead || p.travel) return; const n = why(p); h.send(p, { k: 'ccferr', n }); // 0 também fecha a tela
    if (n) { const at = n === 2 ? cal.next() : 0; return h.tell(p, n === 2 && at ? `A entrada do ${NAME} abre em ${Math.max(1, Math.ceil((at - Date.now()) / MIN) - rule.before)} minuto(s).` : ERR[n].replace('%d', rule.level)); }
    if (p.party) { h.unparty(p); h.tell(p, 'Você saiu do grupo: no Survival cada um luta por si.'); } if (!r) build(); k.put(r, p); h.travel(p, GATE, r.z); h.save(); // texto 577
  }

  // ---- o castelo
  function build() {
    const stage = cycle.stage, start = cycle.start; r = k.room(CCF, 0, MAP, start, kinds); const me = r, F = k.floor(me), carry = new Set(); let boxes = 0, warned = false, second = 0;
    const count = () => me.living().length + (me.phase === 'play' ? F.foes().length : 0), e = p => me.people.get(p.id), points = e => e.kills + 2 * e.beaten;
    me.noDrop = true; me.out = OUT; me.exp = () => 0; me.clock = { title: 'O evento começa em', until: start }; me.stage = stage; // RewardUserEXP existe no original, mas a batalha não a chama: sem experiência
    me.goal = () => me.send({ k: 'goal', text: 'Restam no castelo', now: count(), of: null });
    // SetMonster: até 100 no castelo, contando as pessoas; SetItemsToMonster: seis monstros levam a caixa da fase
    const crowd = () => { for (const s of spots.slice(0, Math.max(0, CROWD - me.living().length))) { const at = me.z.world.attr(s.x, s.y) & 8 ? me.z.mobs.free(25, 77, 17, 29) : [s.x, s.y]; if (at) me.add(s.n, ...at, s.dir, s.dist, { once: true }); } for (const m of F.foes().sort(() => Math.random() - .5).slice(0, GIFTS)) carry.add(m); };
    // SendFailMessage e SendCCFWinMessage: uma vez por pessoa
    function grade(o, won) { if (o.told) return; o.told = true; const n = points(o); score(o.p, won ? n + BONUS : n, won && stage === 3 ? 'winner' : stage); k.stash(o.p, PRIZES, GC); h.send(o.p, { k: 'ccfresult', won, stage, points: n, kills: o.kills, beaten: o.beaten }); }
    // GetCurrentCCFWinUser: mais pontos, maior nível total e, no empate, menor experiência de mestre; sem nenhuma vitória só vence quem ficou por último com o castelo vazio
    function best() { const l = me.living().sort((a, b) => points(b) - points(a) || total(b.p.char) - total(a.p.char) || (a.p.char.mexp ?? 0) - (b.p.char.mexp ?? 0)), w = l[0]; return w && (points(w) || (l.length === 1 && !F.foes().length)) ? w : null; }
    function finish(w) {
      me.phase = 'end'; me.end = Date.now() + rule.stay * MIN; me.clean(); if (w) { grade(w, true); h.toss(me.z, w.p.x, w.p.y, item(prizes.get(stage === 3 ? 4 : stage)), w.p.char); if (stage === 3) all(`${w.name} venceu a final do ${NAME}!`); }
      for (const o of me.people.values()) if (o !== w && h.players.has(o.p.id)) grade(o, false); me.timer('Fecha em', rule.stay * MIN); me.send({ k: 'goal' });
    }
    me.tick = now => {
      if (me.phase === 'wait') {
        if (now < start) return; if (me.living().length < rule.users) { me.tell(`O ${NAME} não começou: são precisas pelo menos ${rule.users} pessoas.`); return shut(); } // 592
        me.phase = 'count'; me.end = now + rule.wait * MIN; me.tell(`${NAME}: a batalha começa em 60 segundos.`); return me.timer('A batalha começa em', me.end - now);
      }
      if (me.phase === 'count') { if (!me.living().length) return shut(); if (now < me.end) return; me.phase = 'play'; me.end = now + rule.play * MIN; me.area(F.all, 1, false); crowd(); me.tell(`O ${NAME} começou!`); me.timer('Tempo restante', me.end - now); return me.goal(); } // 591
      if (me.phase === 'end') { if (now >= me.end) shut(); return; }
      if (now >= second && now - second < SEC) return; second = now; F.fall(); const l = me.living(), left = F.foes().length;
      if (!l.length) return finish(null); if (l.length === 1 && !left) return finish(best()); if (now >= me.end) return finish(left ? null : best());
      const n = l.length + left; F.shrink(n > 40 ? 0 : n > 30 ? 1 : n > 20 ? 2 : 3); me.goal(); if (!warned && me.end - now <= 30 * SEC) { warned = true; me.send({ k: 'count', title: 'Fim em', n: Math.trunc((me.end - now) / SEC) }); } // 0x92 tipo 22
    };
    me.slain = (p, m, hurt) => {
      if (rand(2)) F.blast(m); const top = me.people.get(hurt.reduce((a, b) => b[1] > a[1] ? b : a)[0]); if (top) top.kills++; me.goal();
      if (!carry.delete(m) || !top || boxes >= GIFTS) return; const n = rand(100); if (n < ladder[boxes] && (!boxes || n > ladder[boxes - 1])) { boxes++; h.toss(me.z, top.p.x, top.p.y, item(prizes.get(stage)), top.p.char); } // SearchCCFNDropMonsterItem: a caixa i só cai com a sorte dentro da faixa i
    };
    me.beat = p => { const o = e(p); if (o && me.phase === 'play') o.beaten++; }; me.died = p => { const o = e(p); if (o && me.phase === 'play') grade(o, false); };
    me.lost = p => { const o = e(p); if (o && me.phase === 'play') grade(o, false); else if (o) k.stash(p, PRIZES, GC); };
    function shut() { for (const o of [...me.people.values()]) if (h.players.has(o.p.id) && o.p.zone === me.z) k.stash(o.p, PRIZES, GC); k.evict(me, OUT); k.close(me); if (r === me) r = null; cal.stage = null; }
    me.best = best; me.carry = carry; me.boxes = () => boxes;
  }
  let last = 0;
  function tick(now = Date.now()) {
    if (!enabled) return; if (now < last) { last = now; return; } if (now - last < SEC) return; last = now; if (r && !k.rooms.has(r)) r = null; // a sala fecha sozinha se todos saem antes do começo
    if (!cycle && !r) { const at = cal.next(now); if (at && (cal.forced || (h.live?.('survival') ?? true)) && at - now <= rule.notice * MIN) { cycle = { start: at, stage: cal.today(at), open: false, said: new Set() }; all(`${NAME} (${['', 'eliminatória', 'semifinal', 'final'][cycle.stage]}) no Mercado de Loren: ${Math.ceil((at - now) / MIN) - rule.before > 0 ? `abre em ${Math.ceil((at - now) / MIN) - rule.before} minuto(s)` : 'a entrada abriu'}.`); } } // 567
    if (!cycle) return; const rest = cycle.start - now, m = Math.ceil(rest / MIN); if (rest <= rule.before * MIN && rest > 0) cycle.open = true;
    if (cycle.open && rest > 0 && !cycle.said.has(m)) { cycle.said.add(m); all(`${NAME}: a entrada fecha em ${m} minuto(s).`); } if (rest <= 0) { if (!r) cal.stage = null; cycle = null; } // 590
  }

  // AF:03: o calendário; AF:07: a classificação (0 certo, 1 vazia, 2 não se pode ver hoje)
  function open(p) { if (!enabled || !cycle && !r && h.live?.('survival') === false) return h.tell(p, `O ${NAME} está desligado.`); h.send(p, { k: 'ccfwin', stage: cal.today(), open: entrance(), days: cal.stages, hours: [1, 2, 3].map(cal.hours), level: rule.level, next: cal.next() }); }
  function ranking(p, type) {
    const today = cal.today(), ok = type === 1 ? today === 1 : type === 2 ? today === 2 || today === 3 : false; if (!ok) return h.send(p, { k: 'ccfrank', type, n: 2, l: [] }); // CheckRankingReqValid
    const l = lists()[type].slice(0, SHOWN).map((e, i) => ({ rank: i + 1, name: e.name, points: e.points })); h.send(p, { k: 'ccfrank', type, n: l.length ? 0 : 1, l, me: p.name });
  }
  function message(p, d) { if (d.k === 'ccfenter') enter(p); else if (d.k === 'ccfrank') ranking(p, d.type === 2 ? 2 : 1); else return false; return true; }
  function rehearse(stage = 1, now = Date.now()) { if (r) return false; cal.stage = stage; cal.forced = now + rule.before * MIN; cycle = null; last = 0; tick(now); return true; }
  return { enabled, rule, cal, spots, ladder, prizes, kinds, lists, open, message, tick, rehearse, entrance, why, may, score, get room() { return r; }, get cycle() { return cycle; } };
}
