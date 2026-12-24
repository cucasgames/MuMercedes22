// Acheron Guardian e Arca Battle: os obeliscos dos mapas 92 (Arca War) e 96 (Debenter), que só existem durante os dois eventos.
// Regras de AcheronGuardianEvent.cpp, ArcaBattle.cpp, gObjMonster.cpp e protocol.cpp; números de Events/AcheronGuardian.xml, Events/ArcaBattle/*.xml e BuffEffectManager.xml.
import fs from 'node:fs'; import path from 'node:path'; import { total } from '../web/rules.js'; import { ASSISTANT, BATTLE, MASTER } from './guild.mjs';
const SEC = 1000, MIN = 60 * SEC, int = Math.trunc, id = (g, i) => g * 512 + i, rand = n => Math.floor(Math.random() * n), pick = l => l[rand(l.length)], MAPS = [92, 96], ENTRY = 426, OUT = 27, ACHERON = 417;
export const LESNAR = 584, SLOUGH = 580, SIGN = id(14, 21), TROPHY = id(13, 147), MAP = id(13, 146), TOWER = 597, CURSED = 626, PILLAR = 603;
const ELEMENTS = ['', 'Fogo', 'Água', 'Terra', 'Vento', 'Trevas'], OPEN = 3, JOIN = 4, WAIT = 5, GATHER = 6, PLAY = 7, RESULT = 8, CLOSE = 9;
const MARKS = 10, MARK_MAX = 255, CREW = 20, TROPHIES = 100; // textos 3392 e 3395 do cliente e CGReqMarkReg
const SEATS = 10; // NOSSO: a consulta de classificação (IGC_ArcaBattle…TopRank) veio vazia; dez é o tamanho da lista de guildas do servidor (MAX_ARCA_BATTLE_GUILD_MASTER_GATE_INFO)
const FIELDS = { 427: 0, 431: 1, 439: 2 }, HOWLERS = new Set([592, 593, 594, 595, 596, 611, 612, 613, 614, 615]); // portões dos três campos
// Bênçãos 179 a 183. O vento tem 30 no arquivo e o texto diz ataque +30, mas as fontes não tratam o efeito 85: vale o texto.
const GIFT = { 1: { atk: 25 }, 2: { def: 50 }, 3: { crit: 5 }, 4: { atk: 30 }, 5: { soak: 10 } };
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]])), num = n => Math.round(n).toLocaleString('pt-BR'), shuffle = l => { for (let i = l.length - 1; i > 0; i--) { const j = rand(i + 1); [l[i], l[j]] = [l[j], l[i]]; } return l; };

export function loadAcheron(dataDir, file, h) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Events', f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0])), { players, items } = h;
  const inside = t => (t.match(/<MonsterGroupMember>([\s\S]*?)<\/MonsterGroupMember>/) ?? [])[1] ?? '', G = read('AcheronGuardian.xml'), X = read('ArcaBattle/ArcaBattle.xml'), B = read('ArcaBattle/ArcaBattle_BootyMix.xml');
  const guard = { conf: rows(G, 'AcheronGuardianEvent')[0], start: rows(G, 'Start'), spots: rows(G, 'Obelisk'), areas: rows(G, 'Spawn'), kinds: rows(inside(G), 'Monster') }, conf = rows(X, 'ArcaBattleEvent')[0];
  const arena = { start: rows(X, 'Start'), spots: rows(X, 'Obelisk'), auras: rows(X, 'Aura'), groups: rows(X, 'Monster').filter(a => a.Count), areas: rows(X, 'Spot'), kinds: rows(inside(X), 'Monster'), homes: rows(X, 'Spawn') };
  const mix = rows(B, 'Reward').map((r, i) => ({ ...r, l: rows([...B.matchAll(/<Combination Level="(\d+)">([\s\S]*?)<\/Combination>/g)].find(m => +m[1] === i + 1)[2], 'Item') }));
  const saved = { marks: {}, wins: {}, ...(fs.existsSync(file) ? JSON.parse(fs.readFileSync(file)) : {}) }, save = () => fs.writeFileSync(file, JSON.stringify(saved));
  const A = { state: 0, until: 0, ob: null, mobs: [], next: 0, end: 0, ran: '', who: '' }, C = { state: 1, until: 0, called: 0, ran: '', joins: new Map(), users: new Map(), towers: [], packs: [], pillars: [], skip: 0, camp: new Map() }, beat = { at: 0 };
  const here = () => [...players.values()].filter(p => MAPS.includes(p.zone.n) && !p.travel), all = t => { for (const p of players.values()) h.send(p, { k: 'info', text: t }); }, key = g => g?.name.toLowerCase(), guild = p => h.guilds().of(p), rankOf = p => guild(p)?.members[p.name] ?? 0;
  const put = (n, x, y, z, more = {}) => { const m = z.mobs.spawn(n, x, y, more.dir ?? -1, more.still ? 0 : 10, { once: true, ...more }); h.born(z, m); return m; }, wipe = l => { for (const m of l.splice(0)) if (m && !m.dead) h.vanish(m.zone, m); }, due = (l, now, ran) => { const d = new Date(now); return ran !== d.toDateString() && l.some(s => (s.DayOfWeek < 0 || s.DayOfWeek === d.getDay() + 1) && s.Hour === d.getHours() && s.Minute === d.getMinutes()); };
  const area = (z, a) => { const x = Math.min(a.StartX, a.EndX), y = Math.min(a.StartY, a.EndY); return z.mobs.free(x, y, Math.abs(a.EndX - a.StartX) + 1, Math.abs(a.EndY - a.StartY) + 1); }, home = () => { for (const p of here()) if (!p.dead) h.travel(p, OUT); };
  // Entrar exige estar parado, vivo e na área segura.
  const ready = p => p.dead || p.travel || p.timer || !(p.zone.world.attr(p.x, p.y) & 1) ? 'Fique parado na área segura para entrar.' : p.shop || p.duel || p.vault || p.trade?.with ? 'Termine o que está fazendo antes de entrar.' : '';

  // ---- Acheron Guardian: um obelisco amaldiçoado, dez monstros e mais um por minuto
  const wave = (seq, n) => { const a = guard.spots[A.group], z = h.zone(a.MapNumber), k = guard.kinds.find(m => m.Group === A.group && m.SpawnSeq === seq && m.Element === A.el); for (let i = 0; i < n && k; i++) { const at = area(z, pick(guard.areas.filter(s => s.MonsterGroup === A.group))); if (at) A.mobs.push(put(k.Index, ...at, z)); } };
  function rise(now) {
    Object.assign(A, { state: 4, group: rand(3), el: 1 + rand(5), end: now + guard.conf.Duration * MIN, next: now + MIN, who: '' }); const a = guard.spots[A.group]; A.ob = put(CURSED + A.el, a.PosX, a.PosY, h.zone(a.MapNumber), { still: true, bare: true, dir: 1 }); A.ob.el = A.el; wave(1, 10); all('Destruam a horda de espíritos corrompidos e o obelisco amaldiçoado! A entrada é com o Captain Slough.');
  }
  function shut(now, won) { all(won ? 'Vocês protegeram Acheron da horda amaldiçoada.' : 'A horda de espíritos corrompidos desapareceu.'); all('Quem está em Acheron volta para Noria em um minuto.'); wipe(A.mobs); wipe([A.ob]); A.ob = null; A.state = 5; A.until = now + guard.conf.ChannelClose * MIN; }
  function guardian(now) {
    if (!A.state) { if ((h.live?.('acheron') ?? true) && due(guard.start, now, A.ran) && C.state === 1) { A.ran = new Date(now).toDateString(); rise(now); } return; }
    if (A.state === 5) { if (now >= A.until) { home(); A.state = 0; } return; }
    if (now >= A.end) return shut(now, false); if (now >= A.next) { A.next = now + MIN; A.mobs = A.mobs.filter(m => !m.dead); if (A.mobs.length < 50) wave(2, 1); } h.zones.get(A.ob.zone.n) && (A.ob.zone.used = now);
  }
  function felled(p, part) {
    const top = part.map(([i, v]) => [players.get(i), v]).filter(a => a[0]).sort((a, b) => b[1] - a[1])[0]?.[0] ?? p; A.who = top.name; all(`O obelisco amaldiçoado foi destruído por ${p.name}.`);
    for (const o of h.drops.bag('Event_AcheronGuardian_Reward', top.char, top.zone.n)) h.toss(top.zone, top.x, top.y, o, top.char); shut(Date.now(), true);
  }

  // ---- Arca Battle: inscrição, auras, obeliscos e pontos
  const user = p => C.users.get(p.name), fighting = () => C.state === PLAY, listed = p => { const l = C.joins.get(key(guild(p))); return !!l?.has(p.name); }, crowd = f => { for (const p of here()) if (user(p)) f(p); }, note = (t, color = '#ffffff', only) => crowd(p => (!only || only(p)) && h.send(p, { k: 'arca', note: t, color }));
  const guildName = k => h.guilds().data[k]?.name ?? k, place = i => ['Alkmaar', 'Ubaid', 'Debenter'][i], live = () => C.towers.filter(t => t.i !== C.skip), ranking = () => Object.entries(saved.marks).filter(([k]) => h.guilds().data[k]).sort((a, b) => b[1] - a[1]);
  const STEP = { [OPEN]: () => conf.MasterRegTime * MIN, [JOIN]: () => conf.MemberRegTime * MIN, [WAIT]: () => conf.ProgressWait * MIN, [GATHER]: () => conf.PartyWait * MIN, [PLAY]: () => conf.Duration * MIN, [RESULT]: () => 30 * SEC, [CLOSE]: () => conf.ChannelClose * MIN };
  function tower(t, hp) { const a = arena.spots[t.i], m = put(TOWER + t.el, a.PosX, a.PosY, h.zone(a.MapNumber), { still: true, bare: true, dir: 1, hp }); m.tower = t; t.body = m; t.back = 0; }
  function enter(s, now) {
    C.state = s; C.until = s > 1 ? now + STEP[s]() : 0; C.called = 0;
    if (s === OPEN) { if (Object.keys(saved.wins).length) { saved.wins = {}; save(); for (const p of players.values()) bless(p); } C.joins.clear(); C.users.clear(); C.camp.clear(); all('A inscrição para a Arca Battle começou. Quem lidera a guilda fala com Sir Lesnar.'); }
    if (s === WAIT) for (const [k, l] of [...C.joins]) if (l.size < conf.MinGuildMember) { C.joins.delete(k); const g = h.guilds().data[k]; if (g) for (const p of h.guilds().online(g)) h.tell(p, `A participação da guilda ${g.name} na Arca Battle foi cancelada: ${l.size} de ${conf.MinGuildMember} pessoas inscritas.`); }
    if (s === PLAY) {
      const els = shuffle([1, 2, 3, 4, 5]); C.skip = rand(3); C.towers = arena.spots.map((a, i) => ({ i, el: els[i], body: null, back: 0, owner: null, free: null, on: 0, auras: arena.auras.filter(b => b.Index === i + 1).map(b => ({ n: b.MapNumber, x: b.PosX, y: b.PosY, who: null })) })); C.packs = arena.groups.map(() => ({ l: [], next: 0 })); C.pillars = [];
      for (const t of live()) { tower(t, arena.spots[t.i].HP); for (const a of t.auras) C.pillars.push(put(PILLAR, a.x, a.y, h.zone(a.n), { still: true })); } all('A Arca Battle começou!');
    }
    if (s === RESULT) { all('A Arca Battle terminou!'); for (const p of C.packs) wipe(p.l); }
    if (s === CLOSE) finish(now); if (s === 1) { home(); for (const t of C.towers) if (t.body && !t.body.dead) h.vanish(t.body.zone, t.body); for (const q of C.packs) wipe(q.l); wipe(C.pillars); C.joins.clear(); C.users.clear(); C.camp.clear(); C.towers = []; }
  }
  function finish(now) {
    for (const t of live()) if (t.owner) (saved.wins[t.owner] ??= []).push({ el: t.el, until: now + 604800 * SEC, who: Object.keys(h.guilds().data[t.owner]?.members ?? {}) }); const top = h.guilds(); // ganha a guilda inteira de agora, também quem não está no jogo
    crowd(p => { const u = user(p), g = guild(p); if (!g) return; const won = live().some(t => t.owner === key(g)), exp = prize(u.kill); if (top.data[key(g)].master === p.name) for (const o of h.drops.bag(`Event_ArcaBattle_${won ? 'Winner' : 'Loser'}_GuildMaster_Reward`, p.char, p.zone.n)) h.toss(p.zone, p.x, p.y, o, p.char);
      h.exp(p, exp); h.contribute(p, u.points); h.send(p, { k: 'arca', end: 1, won, obs: [1, 2, 3, 4, 5].map(e => { const t = live().find(t => t.el === e); return t ? t.owner ? guildName(t.owner) : '' : null; }), points: u.points, kill: u.kill, booty: u.booty, exp }); });
    saved.marks = {}; save(); for (const t of live()) if (t.body && !t.body.dead) h.vanish(t.body.zone, t.body); wipe(C.pillars); for (const p of players.values()) bless(p);
  }
  const prize = k => k <= 10 ? 300000 : k <= 50 ? 500000 : k <= 100 ? 700000 : k <= 300 ? 1000000 : k <= 500 ? 2000000 : 3000000;
  // Três pessoas da mesma guilda, uma em cada aura, liberam o obelisco para a guilda delas.
  function auras() {
    for (const t of live()) {
      for (const a of t.auras) a.who = here().find(p => p.zone.n === a.n && p.x === a.x && p.y === a.y && !p.dead && user(p)) ?? null; const on = t.auras.filter(a => a.who), k = on.length === 3 ? key(guild(on[0].who)) : null, whole = !!k && on.every(a => key(guild(a.who)) === k); t.on = on.length;
      if (!whole) { if (t.free) t.free = null; continue; } if (t.free === k) continue; t.free = k; if (t.body && !t.body.dead) t.body.hp = t.body.max;
      if (t.owner !== k) { note(`Sua guilda liberou as auras do obelisco de ${place(t.i)}! Ataquem!`, '#66ff66', p => key(guild(p)) === k); note(`A guilda ${guildName(k)} liberou as auras do obelisco de ${place(t.i)}.`, '#ffcc33', p => key(guild(p)) !== k); }
    }
  }
  const status = t => t.owner ? 2 : t.on ? 1 : 0, view = (p, now) => { const g = guild(p), l = g ? here().filter(o => user(o) && guild(o) === g) : [], lead = g && l.find(o => o.name === g.master); return { k: 'arca', s: C.state, ms: Math.max(0, C.until - now), lead: [g?.master ?? '', ...(lead ? [spotOf(lead), `${lead.x}, ${lead.y}`] : ['-', '-'])], obs: live().map(t => [t.el, place(t.i), t.owner ? guildName(t.owner) : '', status(t), t.body && !t.body.dead ? Math.ceil(t.body.hp / t.body.max * 100) : 0]), crew: l.filter(o => o !== lead).slice(0, CREW).map(o => [o.name, o.dead ? 0 : 1, `${o.x}, ${o.y}`]) }; }, spotOf = p => p.zone.n === 96 ? 'Debenter' : p.x < 128 ? 'Alkmaar' : 'Ubaid';
  const CALL = { [OPEN]: m => `Arca Battle: inscrição de quem lidera a guilda aberta por ${m} minuto(s).`, [JOIN]: m => `Arca Battle: inscrição de quem é da guilda aberta por ${m} minuto(s).`, [WAIT]: m => `Arca Battle: a entrada abre em ${m} minuto(s). Espere em um lugar seguro.`, [GATHER]: () => 'A entrada da Arca Battle está aberta. Fale com Sir Lesnar.' };
  function battle(now) {
    if (C.state === 1) { if ((h.live?.('arca') ?? true) && due(arena.start, now, C.ran) && !A.state) { C.ran = new Date(now).toDateString(); enter(OPEN, now); } return; }
    const left = Math.max(1, Math.ceil((C.until - now) / MIN)); if (CALL[C.state] && now - C.called >= MIN) { C.called = now; all(CALL[C.state](left)); } for (const n of MAPS) { const z = h.zones.get(n); if (z) z.used = now; }
    if (C.state === GATHER || C.state >= PLAY) crowd(p => h.send(p, view(p, now)));
    if (C.state === PLAY) {
      auras(); C.packs.forEach((q, i) => { if (i === C.skip || now < q.next) return; wipe(q.l); q.next = now + arena.groups[i].RegenTime * MIN; const z = h.zone(arena.groups[i].MapNumber); for (let n = 0; n < arena.groups[i].Count; n++) { const at = area(z, pick(arena.areas.filter(a => a.MonsterGroup === i))); if (at) q.l.push(put(pick(arena.kinds.filter(k => k.Group === i)).Index, ...at, z)); } });
      for (const t of live()) if (t.body.dead) { t.back ||= now + arena.spots[t.i].RegenTime; if (now >= t.back) tower(t, arena.spots[t.i].OccupyHP); }
    }
    if (now >= C.until) enter(C.state === CLOSE ? 1 : C.state + 1, now);
  }
  const worth = (a, b) => { const d = a - b; return d >= 0 ? d <= 10 ? 5 : d <= 30 ? 3 : d <= 50 ? 2 : 1 : d >= -10 ? 5 : d >= -50 ? 6 : 7; }, trophy = p => h.toss(p.zone, p.x, p.y, { it: { id: TROPHY, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, p.char);
  function slain(p, m, part) {
    if (A.ob && m === A.ob) return felled(p, part); if (!fighting() || !user(p)) return; const u = user(p), n = m.type - 256;
    if (m.tower) { const t = m.tower, k = key(guild(p)), was = t.owner; if (!k) return; u.kill += 50; note(`Sua guilda conquistou o obelisco de ${place(t.i)}!`, '#66ff66', o => key(guild(o)) === k); note(`A guilda ${guildName(k)} conquistou o obelisco de ${place(t.i)}.`, '#ff6666', o => key(guild(o)) !== k); Object.assign(t, { owner: k, free: null, back: 0 }); if (was) note('Sua guilda perdeu o obelisco!', '#ff6666', o => key(guild(o)) === was); return; }
    if (HOWLERS.has(n)) { u.kill += 5; u.points += 3 * worth(p.char.level, m.level); trophy(p); }
  }
  const foes = (a, b) => fighting() && MAPS.includes(a.zone.n) && user(a) && user(b) && guild(a) && guild(b) && key(guild(a)) !== key(guild(b));
  function killed(p, t) { if (!foes(p, t)) return false; const u = user(p), v = user(t); u.kill += 10; u.points += 3 * worth(p.char.level, t.char.level); if (!v.dropped) { v.dropped = true; trophy(p); } return true; }
  // O obelisco só apanha de quem é da guilda que tem as três auras, e nunca da guilda que já é dona dele.
  const bars = (p, m) => { if (!m.tower) return false; const k = key(guild(p)); return !(fighting() && user(p) && k && m.tower.owner !== k && m.tower.free === k); };

  // ---- a bênção da guilda que ficou com um obelisco: sete dias, também depois de morrer
  function bless(p) { if (!p.buffs) return; const l = (saved.wins[key(guild(p))] ?? []).filter(w => w.until > Date.now() && w.who.includes(p.name)), has = new Set(l.map(w => 178 + w.el)); for (const w of l) if (!p.buffs[178 + w.el] && !p.dead) h.buffs.give(p, 178 + w.el, (w.until - Date.now()) / SEC, GIFT[w.el]); h.buffs.drop(p, ...[179, 180, 181, 182, 183].filter(n => p.buffs[n] && !has.has(n))); }

  // ---- conversas com Sir Lesnar e Captain Slough
  const page = (p, m, title, t, l) => { p.desk = { m, own: true, l: l.map(o => o[1]) }; h.send(p, { k: 'castle', head: 'Acheron', title, text: t, l: l.map(o => o[0]) }); }, beside = (p, m) => p.zone === m.zone && Math.abs(p.x - m.x) <= 5 && Math.abs(p.y - m.y) <= 5, bye = p => { p.desk = null; h.send(p, { k: 'castle', shut: true }); }, bag = p => Object.entries(p.char.items).filter(([k]) => +k >= 12), count = (p, i, lv) => bag(p).reduce((n, [, it]) => n + (it.id === i && (lv === undefined || it.lv === lv) ? items.defs.get(i).stack ? it.dur : 1 : 0), 0);
  function spend(p, i, n, lv) { for (const [k, it] of bag(p)) { if (n <= 0) break; if (it.id !== i || lv !== undefined && it.lv !== lv) continue; const q = items.defs.get(i).stack ? it.dur : 1, use = Math.min(q, n); n -= use; if (q > use) it.dur -= use; else delete p.char.items[k]; } h.save(); h.purse(p); }
  const go = (p, n) => { const why = ready(p) || h.refuse(p, n); if (why) return h.tell(p, why); bye(p); if (p.party) h.unparty(p); h.travel(p, n); return true; };
  function step(p) { // entrar no evento
    if (C.state !== GATHER && C.state !== PLAY) return h.tell(p, 'A Arca Battle não está acontecendo agora. Venha durante o evento.'); if (!listed(p)) return h.tell(p, 'Faça antes a inscrição na Arca Battle.'); const why = ready(p); if (why) return h.tell(p, why);
    if (!C.users.has(p.name)) C.users.set(p.name, { points: 0, kill: 0, booty: 0, dropped: false }); if (p.party && conf.DestroyPartyWhenEnter) h.unparty(p); bye(p); h.travel(p, ENTRY);
  }
  function lead(p) {
    const g = guild(p); if (!g || g.master !== p.name) return h.tell(p, 'Só quem lidera a guilda pode inscrevê-la na Arca Battle.'); if (C.joins.has(key(g))) return h.tell(p, 'Sua guilda já está inscrita. Prepare-se para a Arca Battle.'); if (C.state !== OPEN) return h.tell(p, 'Fora do prazo de inscrição de quem lidera.');
    if (Object.keys(g.members).length < conf.MinGuildMember) return h.tell(p, `Só participam guildas com ${conf.MinGuildMember} membros ou mais.`); if ((saved.marks[key(g)] ?? 0) <= MARKS) return h.tell(p, `A guilda precisa ter registrado mais de ${MARKS} Sinais do Lorde.`); if (C.joins.size >= SEATS || ranking().findIndex(([k]) => k === key(g)) >= SEATS) return h.tell(p, 'O limite de guildas foi atingido.');
    C.joins.set(key(g), new Set([p.name])); for (const o of h.guilds().online(g)) h.tell(o, `A guilda ${g.name} está inscrita na Arca Battle. Quem quiser participar se inscreve com Sir Lesnar.`); lesnar(p, p.desk.m);
  }
  function join(p) {
    const g = guild(p), l = g && C.joins.get(key(g)); if (!g) return h.tell(p, 'Só participa da Arca Battle quem tem guilda.'); if (l?.has(p.name)) return h.tell(p, 'Você já está na lista. Prepare-se para a Arca Battle.'); if (C.state !== JOIN) return h.tell(p, 'Fora do prazo de inscrição de quem é da guilda.'); if (!l) return h.tell(p, 'Quem lidera a guilda precisa inscrevê-la primeiro.'); if (l.size >= CREW) return h.tell(p, `Cada guilda leva até ${CREW} pessoas, e a sua já completou.`);
    l.add(p.name); h.tell(p, 'Inscrição feita. Boa sorte!'); lesnar(p, p.desk.m);
  }
  function marks(p, m) {
    const g = guild(p), n = count(p, SIGN, 3), mine = g ? saved.marks[key(g)] ?? 0 : 0, give = v => () => { v = Math.min(v, count(p, SIGN, 3)); if (v < 1) return h.tell(p, 'Você não tem Sinais do Lorde.'); if (C.state !== 1) return h.tell(p, 'Fora do prazo para registrar os sinais.'); const g = guild(p); if (!g || ![MASTER, ASSISTANT, BATTLE].includes(rankOf(p))) return h.tell(p, 'Só quem lidera, assiste ou é mestre de batalha registra sinais.'); if (Object.keys(g.members).length < conf.MinGuildMember) return h.tell(p, `Só participam guildas com ${conf.MinGuildMember} membros ou mais.`); spend(p, SIGN, v, 3); saved.marks[key(g)] = (saved.marks[key(g)] ?? 0) + v; save(); marks(p, m); };
    page(p, m, 'Registro de Sinais do Lorde', `Sua guilda registrou ${num(mine)}. Você tem ${num(n)}. É preciso mais de ${MARKS} para inscrever a guilda.`, [...(n ? [[`Registrar ${Math.min(n, 1)}`, give(1)], ...(n > 10 ? [['Registrar 10', give(10)]] : []), [`Registrar ${num(Math.min(n, MARK_MAX))}`, give(MARK_MAX)]] : []), ['Ver a classificação', () => board(p)], ['Voltar', () => lesnar(p, m)]]);
  }
  const board = p => { const l = ranking(), i = l.findIndex(([k]) => k === key(guild(p))); h.send(p, { k: 'arca', board: l.slice(0, 20).map(([k, n], i) => [i + 1, guildName(k), n]), mine: i < 0 ? null : [i + 1, guildName(l[i][0]), l[i][1]] }); };
  const chance = n => { const r = mix.find(r => n >= r.MinCount && n <= r.MaxCount); return r ? Math.max(0, Math.min(100, r.BaseRate + n * r.AddRate - r.l.length + 1)) : 0; };
  function swap(p, n) { // troféus: a sorte cresce com a quantidade; na falha eles se perdem
    if (n < 1 || n > TROPHIES || count(p, TROPHY) < n) return h.tell(p, 'Faltam Troféus de Batalha.'); const r = mix.find(r => n >= r.MinCount && n <= r.MaxCount), ok = rand(100) < chance(n); let v = rand(1000000), a = r.l.at(-1); for (const o of r.l) { if ((v -= o.Probability) <= 0) { a = o; break; } }
    const it = items.make({ Cat: a.Cat, Index: a.Index, Level: a.Level }); if (a.Durability) it.dur = a.Durability; if (!h.room(p.char, it)) return h.tell(p, 'Abra espaço no inventário.'); spend(p, TROPHY, n); if (!ok) return h.tell(p, 'A troca falhou: os troféus foram perdidos.'); items.put(p.char, it); h.save(); h.purse(p); h.tell(p, `Você recebeu ${items.defs.get(it.id).name}.`);
  }
  function booty(p, m) { const n = count(p, TROPHY), l = [...new Set([1, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, Math.min(n, TROPHIES)])].filter(v => v && v <= n).sort((a, b) => a - b); page(p, m, 'Troca de Troféus de Batalha', n ? `Você tem ${num(n)}. Quanto mais troféus, melhor o prêmio. Na falha eles se perdem.` : 'Você não tem Troféus de Batalha. Eles caem na Arca Battle.', [...l.map(v => [`Trocar ${v} (${chance(v)}% de chance)`, () => { swap(p, v); booty(p, m); }]), ['Voltar', () => lesnar(p, m)]]); }
  function lesnar(p, m) {
    const g = guild(p), l = g && C.joins.get(key(g)); page(p, m, 'Sir Lesnar', 'Veio participar da Arca Battle?', [['Sobre a Arca Battle', () => page(p, m, 'Arca Battle', `Toda quarta, às ${arena.start[0].Hour}h. Três pessoas da mesma guilda, uma em cada aura, liberam o obelisco para a guilda atacar. Quem estiver com ele no fim leva a bênção por sete dias.${l ? ` Inscritos da sua guilda: ${l.size}.` : ''}`, [['Voltar', () => lesnar(p, m)]])],
      ['Registrar Sinais do Lorde', () => marks(p, m)], ['Inscrever a guilda (quem lidera)', () => lead(p)], ['Participar (quem é da guilda)', () => join(p)], ['Trocar Troféus de Batalha', () => booty(p, m)], ['Entrar na Arca Battle', () => step(p)]]);
  }
  function slough(p, m) {
    page(p, m, 'Captain Slough', 'Quer ir a Acheron? Arrisco a vida para chegar lá, então é preciso ter um Mapa Espiritual.', [[`Ir a Acheron (1 Mapa Espiritual, você tem ${num(count(p, MAP))})`, () => { if (!count(p, MAP)) return h.tell(p, 'Você precisa de um Mapa Espiritual para entrar em Acheron.'); const why = ready(p) || h.refuse(p, ACHERON); if (why) return h.tell(p, why); spend(p, MAP, 1); bye(p); h.travel(p, ACHERON); }],
      ...(A.state === 4 ? [['Defender Acheron da horda (evento)', () => { if (A.state !== 4) return h.tell(p, 'O evento terminou.'); const why = ready(p); if (why) return h.tell(p, why); bye(p); h.travel(p, ENTRY); }]] : [])]);
  }
  return {
    A, C, saved, conf, tick(now) { if (now < beat.at) return; beat.at = now + SEC; for (const p of players.values()) if (p.desk?.own && (p.dead || !beside(p, p.desk.m))) bye(p); guardian(now); battle(now); }, slain, killed, bars, foes: (a, b) => foes(a, b) ? 1 : 0, bless, chance, swap, count, listed, lead, join, step, enter: s => enter(s, Date.now()), rise: () => rise(Date.now()),
    ask(p, d) { const s = p.desk; if (!s?.own) return false; if (d.bye || !beside(p, s.m)) { bye(p); return true; } s.l[d.o]?.(); return true; },
    talk(p, m) { const n = m.type - 256; if (n === LESNAR) { lesnar(p, m); return true; } if (n === SLOUGH) { slough(p, m); return true; } return false; },
    kinds: n => MAPS.includes(n) ? [598, 599, 600, 601, 602, PILLAR, ...HOWLERS, 627, 628, 629, 630, 631, 632, 633, 634, 635, 636, 637, 638, 639, 640, 641] : [],
    arrive(p) { bless(p); if (MAPS.includes(p.zone.n) && !A.state && (C.state < GATHER || !user(p))) h.later(0, () => players.get(p.id) === p && MAPS.includes(p.zone.n) && h.travel(p, OUT)); }, // os dois mapas só existem durante os eventos
    // Portões dos campos: antes da batalha não abrem; nela, quem lidera escolhe o campo e o resto da guilda chega ao lado, ou em um dos cinco pontos do campo.
    gate(p, g) {
      if (!MAPS.includes(p.zone.n) || A.state || FIELDS[g.index] === undefined) return false; if (C.state !== PLAY) { h.tell(p, 'Os campos abrem quando a batalha começar.'); return 'no'; } const i = FIELDS[g.index], me = guild(p), boss = me && here().find(o => o.name === me.master && user(o)); if (boss === p) C.camp.set(key(me), i);
      else if (boss && !boss.dead && C.camp.get(key(me)) === i && !(boss.zone.world.attr(boss.x, boss.y) & 1)) { const at = boss.zone.mobs.free(boss.x, boss.y, 4, 4); if (at) { h.set(p, { map: boss.zone.n, x: at[0], y: at[1], dir: p.dir }); return 'go'; } }
      const l = arena.homes.filter(a => a.Group === i), z = h.zone(l[0].MapNumber), at = area(z, pick(l)); if (!at) return false; h.set(p, { map: z.n, x: at[0], y: at[1], dir: p.dir }); return 'go';
    },
    home: p => MAPS.includes(p.zone.n) && !p.zone.event ? ENTRY : 0, // NOSSO: quem morre volta à área segura da entrada
    more: p => [179, 180, 181, 182, 183].some(n => p.buffs?.[n]) ? conf.TowerBuffRewardExp : 0, frozen: () => C.state >= OPEN && C.state <= RESULT ? 'Não se mexe nas guildas durante a Arca Battle.' : '', got(p, it) { if (it.id === TROPHY && user(p)) user(p).booty++; },
    rehearse(p, what) { const now = Date.now(); if (what === 'acheron') { if (A.state) return shut(now, false); if (C.state !== 1) enter(1, now); return rise(now); } if (what === 'arca') { if (A.state) { wipe(A.mobs); if (A.ob) wipe([A.ob]); A.ob = null; A.state = 0; } return enter(OPEN, now); } if (what === 'arca seguinte') return enter(C.state === CLOSE ? 1 : C.state === 1 ? OPEN : C.state + 1, now); },
  };
}
