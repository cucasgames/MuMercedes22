// Gens: facções Duprian e Vanert, contribuição, classes, prêmio do mês e mapa de batalha. Regras de GensSystem.cpp, GensSystemDS.cpp, CGReqRegGensMember e CGReqSecedeGensMember (protocol.cpp), user.cpp e Data/GensSystem.xml.
import fs from 'node:fs';
import path from 'node:path';
export const DUPRIAN = 1, VANERT = 2, STEWARDS = { 543: DUPRIAN, 544: VANERT }, SIDES = ['', 'Duprian', 'Vanert'];
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+(\.\d+)?$/.test(m[2]) ? +m[2] : m[2]])), int = Math.trunc, LEVEL = 50, MEMORY = 10, MIN = 60000;
export const TITLES = ['', 'Grão-Duque', 'Duque', 'Marquês', 'Conde', 'Visconde', 'Barão', 'Comandante dos Cavaleiros', 'Cavaleiro Superior', 'Cavaleiro', 'Prefeito da Guarda', 'Oficial', 'Tenente', 'Sargento', 'Soldado']; // tradução do texto 3104

// h: players, chars() todos os personagens, tell, send, mark, save, now(), room(c, id, n) se cabem n itens, give(p, id), guild(p), leaveParty(p).
export function loadGens(dataDir, file, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'GensSystem.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), one = n => attrs(new RegExp(`<${n} [^>]*>`).exec(xml)[0]), main = one('GensSystem'), rules = one('General'), pay = one('RewardSettings'), every = +/^\s*GensRankingUpdateTimeHour\s*=\s*(\d+)/m.exec(fs.readFileSync(path.join(dataDir, '../1. DataServer/config.ini'), 'latin1'))[1] * 60 * MIN;
  const classes = [null, ...[...xml.matchAll(/<Gens [^>]*>/g)].map(m => attrs(m[0]))], zones = new Map([...xml.matchAll(/<Map ([^>]*)>([\s\S]*?)<\/Map>/g)].map(m => [attrs(m[1]), m[2]]).filter(([a]) => a.Enable === 1).map(([a, t]) => [a.Number, { family: a.FamilyAccessType, bonus: [null, ...['Duprian', 'Vanert'].map(n => attrs(new RegExp(`<${n} [^>]*>`).exec(t)[0]))] }]));
  const store = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}, keep = () => { fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(store)); fs.renameSync(file + '.novo', file); };
  const side = c => c.gens?.side ?? 0, battle = n => zones.has(n), here = name => [...h.players.values()].find(p => p.name === name);
  // CalcGensClass: até 9999 pontos vale a contribuição; daí em diante, a colocação.
  const classOf = (points, rank) => { if (points < classes[9].ReqContributePoint) { for (let i = 10; i <= 14; i++) if (points >= classes[i].ReqContributePoint) return i; return 0; } for (let i = 1; i <= 8; i++) if (rank <= classes[i].RankingPosition) return i; return 9; };
  // GetNextContributePoint: quanto falta para o próximo posto por pontos; -2 quando só a colocação decide.
  const next = c => { const n = c.gens.points, l = [500, 1500, 3000, 6000, 10000].find(v => n < v); return l ? l - n : -2; };
  const payday = now => { const d = new Date(now).getDate(); return d >= pay.StartDay && d <= pay.EndDay; };
  let last = 0;
  // A classificação é refeita a cada tantas horas; na virada do mês, dentro dos dias de prêmio, marca quem recebe.
  function rank(now = h.now()) {
    last = now; const month = new Date(now).getFullYear() * 12 + new Date(now).getMonth(), turn = store.month !== undefined && store.month !== month, all = h.chars().filter(c => side(c)); if (store.month !== month) { store.month = month; keep(); }
    for (const s of [DUPRIAN, VANERT]) all.filter(c => side(c) === s).sort((a, b) => b.gens.points - a.gens.points).forEach((c, i) => { const g = c.gens; g.rank = i + 1; g.cls = classOf(g.points, g.rank); if (turn && payday(now)) g.reward = g.rank <= pay.MinRankToGainReward && classes[g.cls]?.RewardItemCount > 0 ? 1 : 0; const p = here(c.name); if (p) { h.mark(p); show(p); } });
    h.save();
  }
  const view = c => { const g = c.gens; return g?.side ? { side: g.side, name: SIDES[g.side], points: g.points, cls: g.cls, title: TITLES[g.cls], rank: g.rank, next: next(c) } : { side: 0 }; };
  function show(p, more) { h.send(p, { k: 'gens', ...view(p.char), ...more }); }
  function add(p, n) { const g = p.char.gens; if (!g?.side || n < 1) return 0; g.points += int(n); h.save(); show(p); return n; }
  function sub(p, n) { const g = p.char.gens; if (!g?.side) return; g.points = Math.max(0, g.points - int(n)); h.save(); show(p); }
  // Por que não pode entrar, na ordem do servidor: vale o último motivo.
  function barred(p) { let why = side(p.char) ? 'Você já faz parte de um Gens.' : ''; if (p.char.level < LEVEL) why = `É preciso ter nível ${LEVEL} para entrar em um Gens.`; const g = h.guild(p); if (g) why = g.master === p.name ? 'Quem lidera uma guilda sem Gens não pode entrar.' : 'Saia da guilda antes de entrar em um Gens.'; if (p.party) why = 'Saia do grupo antes de entrar em um Gens.'; return why; }
  function join(p, s) { const why = barred(p); if (why) return h.tell(p, why); p.char.gens = { side: s, points: main.InitialContributePoint, cls: 14, rank: 0, reward: 0, kills: [], at: h.now() }; h.save(); h.mark(p); h.tell(p, `Você agora faz parte do Gens ${SIDES[s]}.`); show(p, { open: true }); }
  function leave(p, npc) { const s = side(p.char); if (STEWARDS[npc] !== s) return h.tell(p, s ? `Fale com a administração do Gens ${SIDES[s]}.` : 'Você não faz parte de um Gens.'); if (h.guild(p)?.master === p.name) return h.tell(p, 'Quem lidera uma guilda não pode sair do Gens.'); delete p.char.gens; h.quests?.(p); h.save(); h.mark(p); h.tell(p, `Você saiu do Gens ${SIDES[s]}.`); show(p); }
  function claim(p) {
    const g = p.char.gens, now = h.now(); if (!g?.side) return h.tell(p, 'Você não faz parte de um Gens.'); if (!payday(now)) return h.tell(p, `O prêmio dos Gens é entregue do dia ${pay.StartDay} ao dia ${pay.EndDay} de cada mês.`); if (g.reward === 2) return h.tell(p, 'Você já recebeu o prêmio deste mês.'); if (g.reward !== 1) return h.tell(p, 'Você não tem prêmio a receber.');
    const c = classes[g.cls]; if (!c?.RewardItemCount) return h.tell(p, 'Você não tem prêmio a receber.'); if (!h.room(p.char, c.RewardItemCat * 512 + c.RewardItemIndex, c.RewardItemCount)) return h.tell(p, `Deixe ${c.RewardItemCount} casas livres no inventário.`); for (let i = 0; i < c.RewardItemCount; i++) h.give(p, c.RewardItemCat * 512 + c.RewardItemIndex); g.reward = 2; h.save(); h.tell(p, `Prêmio do Gens recebido: ${c.RewardItemCount} caixas.`);
  }
  // Conversa com quem administra: devolve true quando já foi tratada; para quem é da facção seguem as missões, com o prêmio e a saída.
  function talk(p, npc) { const s = side(p.char); if (!s) { const why = barred(p); if (why) { h.tell(p, why); return true; } h.send(p, { k: 'gensjoin', side: STEWARDS[npc], name: SIDES[STEWARDS[npc]] }); return true; } if (s !== STEWARDS[npc]) { h.tell(p, `Você faz parte do Gens ${SIDES[s]}.`); return true; } show(p); return false; }

  // Mortes repetidas da mesma pessoa: aviso na terceira, sem pontos a partir da sexta, até passar uma hora.
  function abused(p, name) {
    const g = p.char.gens, l = g.kills ??= [], e = l.find(e => e[0] === name); if (!e) { if (l.length >= MEMORY) l.length = 0; l.push([name, 1]); return false; } e[1]++;
    if (e[1] >= main.AbusingPenaltyLimit) { h.tell(p, 'Você não ganha mais contribuição por vencer esta pessoa.'); return true; } if (e[1] >= main.AbusingPenaltyWarning) h.tell(p, `Atenção: você já venceu esta pessoa ${main.AbusingPenaltyWarning} vezes ou mais. O limite é ${main.AbusingPenaltyLimit}.`); return false;
  }
  function killed(p, t) { // p venceu t
    if (!battle(p.zone.n) || p.zone !== t.zone) return; const a = p.char.gens, b = t.char.gens; if (!a?.side || !b?.side || a.side === b.side) return; if (abused(p, t.name)) return; if (b.points <= 0 && a.points > 0) return;
    const gap = t.char.level - p.char.level, [plus, less] = gap === 0 ? [5, 3] : gap > 0 ? [gap >= 51 ? 7 : gap >= 11 ? 6 : 5, 3] : gap <= -51 ? [1, 1] : gap <= -31 ? [2, 2] : gap <= -11 ? [3, 3] : [5, 3], d = a.cls - b.cls, extra = d < 1 ? 0 : (a.cls >= 9 ? 0 : 2) + Math.min(3, d);
    if (a.cls > 9 && next(p.char) !== -2 && extra + plus >= next(p.char)) h.tell(p, 'Você alcançou uma nova classe no Gens.'); add(p, plus); sub(t, less); h.tell(p, `Contribuição: +${plus}.`); h.tell(t, `Contribuição: -${less}.`); if (extra) { add(p, extra); h.tell(p, `Você ganhou ${extra} pontos extras de contribuição.`); }
  }
  // Entrada no mapa de batalha.
  const enter = (c, n) => { const z = zones.get(n); if (!z) return ''; const s = side(c); return !s ? 'Mapa de batalha: é preciso fazer parte de um Gens.' : z.family && z.family !== s ? 'Este mapa de batalha é do outro Gens.' : ''; };
  const tier = (c, z, a, b, d) => z.bonus[side(c)]?.[c.evo >= 4 ? d : c.evo >= 3 ? b : a] ?? 0;
  const bonus = (c, n) => { const z = zones.get(n); return !z || !side(c) ? { exp: 0, drop: 0 } : { exp: tier(c, z, 'ExpBonus', 'MLExpBonus', 'MJExpBonus'), drop: tier(c, z, 'ItemDropBonus', 'MLItemDropBonus', 'MJItemDropBonus') }; };
  function tick(now = h.now()) { if (now - last >= every) rank(now); for (const p of h.players.values()) { const g = p.char.gens; if (!g?.side) continue; if (main.AbusingResetTime > 0 && now - (g.at ?? 0) >= main.AbusingResetTime * MIN) { g.at = now; g.kills = []; } } }
  return { side, battle, classes, zones, rules, main, pay, classOf, next, view, show, add, sub, join, leave, claim, talk, killed, enter, bonus, rank, tick, payday, barred, store, frame: c => side(c) ? (side(c) - 1) * 14 + Math.max(1, c.gens.cls || 14) : 29, cut: main.DamageReduction };
}
