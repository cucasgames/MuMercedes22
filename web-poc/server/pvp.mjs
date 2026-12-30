// Combate entre jogadores, sistema de PK e herói e duelo. Regras de PkCheck (ObjBaseAttack.cpp), ObjAttack.cpp, gObjPlayerKiller, gObjCheckSelfDefense, gObjPkDownTimeCheck, gObjPlayerDie (user.cpp) e NewPVP.cpp.
import fs from 'node:fs';
import path from 'node:path';
import { total } from '../web/rules.js';
import { MISS } from './combat.mjs';
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), int = Math.trunc;
export const NORMAL_PK = 3, HERO = 1, DEFENSE = 60000, ASK_DUEL = 10000, WIN = 10;
const PREFIX = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'], ARENA = 64, GATES = [[295, 296], [297, 298], [299, 300], [301, 302]], HOME = 17;

export function loadPvp(dataDir, h) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), ini = read('CalcCharacter.ini'), common = read('Common.ini');
  const xml = read('PlayerKillSystem.xml'), one = n => attrs(new RegExp(`<${n} [^>]*>`).exec(xml)[0]), main = one('PlayerKillSystem'), clear = one('PKClearCommand');
  const levels = new Map([...xml.matchAll(/<PK Level="\d+" [^>]*ReqPoint[^>]*>/g)].map(m => attrs(m[0])).map(a => [+a.Level, a])), minimum = +main.MinLevelForPK, divisor = +main.PointDeductionDivisor, more = +main.MurdererPointIncrease;
  const number = (t, k) => { const m = new RegExp(`^${k}\\s*=\\s*([\\d.]+)`, 'm').exec(t); if (!m) throw new Error('Falta: ' + k); return +m[1]; };
  const toShield = PREFIX.map(p => number(ini, p + 'DamageDevideToSD')), rates = PREFIX.map(a => PREFIX.map(b => +(new RegExp(`^\\[PvPDamage\\][\\s\\S]*?^${a}To${b}_PvPDamageRate\\s*=\\s*([\\d.]+)`, 'm').exec(ini)?.[1] ?? 100))), inDuel = number(common, 'DamageReduction');
  const maps = new Map([...read('Map/MapAttribute.xml').matchAll(/<Map [^>]*>/g)].map(m => attrs(m[0])).map(a => [+a.Number, { safe: a.PvPConfig === '1', pk: a.PkLevelIncrease !== '0', rate: +(a.PvPDamage ?? 100) }]));
  const pk = p => p.char.pk ??= { level: NORMAL_PK, count: 0, time: 0 }, roll = n => Math.floor(Math.random() * n);

  // ---- quem pode atacar quem. Devolve o motivo da recusa ou ''.
  const guarded = p => p.zone.world.attr(p.x, p.y) & 1;
  function refuse(p, t) {
    if (crowd.has(p) || crowd.has(t)) return 'Quem assiste não luta.'; if (p === t || t.dead || t.travel || p.zone !== t.zone) return 'Alvo inválido.'; if (p.duel || t.duel) return p.duel && p.duel === t.duel ? p.duel.state === 'fight' ? '' : 'Espere a rodada começar.' : 'Quem está em duelo só enfrenta o próprio adversário.';
    const room = p.zone.event; if (room) return room.fight ? room.fight(p, t) : h.castle(p) ? room.phase === 'play' ? '' : 'Espere o evento começar.' : 'Neste evento não se ataca outro jogador.';
    const bar = h.arena?.(p, t) ?? null; if (bar !== null) return bar; if (maps.get(p.zone.n)?.safe) return 'Neste mapa não se ataca outro jogador.'; if (p.char.level < minimum || t.char.level < minimum) return `Só se luta com outro jogador a partir do nível ${minimum}.`; const f = h.foes?.(p, t) ?? 0; if (f < 0) return 'Vocês são do mesmo Gens.'; if (!f && h.ally(p, t)) return 'Vocês são da mesma guilda.'; if (guarded(p) || guarded(t)) return 'Não se ataca na área segura.'; return '';
  }
  // Um golpe: acerto pela taxa de PvP e pelo nível, dano pela defesa e o resto repartido entre SD e vida.
  function strike(p, t, a, b, spell) {
    const [hit] = a.pvp, [, dodge] = b.pvp, la = total(p.char), lb = total(t.char), x = int(hit * 10000 / Math.max(1, hit + dodge)) / 10000, y = int(la * 10000 / (la + lb)) / 10000; let chance = int(x * 100 * 2 * y); if (lb - la >= 100) chance -= 5;
    if (roll(100) > chance) return { kind: MISS, dmg: 0, life: 0, sd: 0, cost: 0 };
    const r = h.combat.strike(p.char, a, { block: 0, defense: b.defense + (b.tree?.muun ? b.tree.muun.pvp.def + b.tree.muun.pvp.cut : 0), absorb: 0, person: true, resist: b.tree?.resist }, spell); if (r.kind === MISS) return { ...r, life: 0, sd: 0 }; let dmg = h.combat.shelter(b, r.dmg);
    dmg = dmg * rates[p.char.cls][t.char.cls] / 100 * (maps.get(p.zone.n)?.rate ?? 100) / 100; if (h.castle(p)) dmg = dmg * 50 / 100; if (p.duel) dmg = dmg * inDuel / 100; dmg = int(dmg * (h.scale?.(p, t) ?? 100) / 100);
    const sd = shield(p, t, a, b, dmg, 0); return { ...r, dmg, sd, life: dmg - sd };
  }

  // Quanto do dano vai para o SD. used: o que este mesmo golpe já tirou.
  const shield = (p, t, a, b, dmg, used) => { const left = Math.trunc(t.sd) - used; return left > 0 ? Math.min(left, int(dmg * Math.max(0, Math.min(100, toShield[p.char.cls] - (a.tree?.sdCut ?? 0) + (b.tree?.sdKeep ?? 0))) / 100)) : 0; };
  // O combo soma sem passar pela defesa nem pelas taxas de classe (100% no CalcCharacter.ini); só a taxa do mapa vale: ObjAttack.cpp:3180.
  function link(p, t, a, b, r, n) { n = int(n * (maps.get(p.zone.n)?.rate ?? 100) / 100); const sd = shield(p, t, a, b, n, r.sd); r.dmg += n; r.sd += sd; r.life += n - sd; }

  // ---- legítima defesa: quem apanha pode revidar por um minuto sem virar PK.
  function defend(p, t) { // p atacou t
    t.struck = Date.now();
    if (pk(t).level > 4 || p.duel || p.zone.event || h.foes?.(p, t) > 0) return; if (p.guard?.has(t.id) && p.guard.get(t.id) > Date.now()) return;
    t.guard ??= new Map(); const fresh = !(t.guard.get(p.id) > Date.now()); if (fresh && t.guard.size >= 7) return; t.guard.set(p.id, Date.now() + DEFENSE); if (fresh) for (const o of [p, t]) h.tell(o, `Legítima defesa: ${p.name} atacou ${t.name}!`);
  }
  function calm(p, now) { if (p.guard) for (const [id, until] of p.guard) if (now > until || !h.players.has(id)) { p.guard.delete(id); const o = h.players.get(id); if (o) h.tell(p, `A legítima defesa contra ${o.name} terminou.`); } }
  // ---- PK e herói. Níveis: 1 herói, 3 normal, 4 aviso, 5 fora da lei, 6 assassino.
  const NAMES = { 1: 'Herói', 2: 'Quase herói', 3: 'Normal', 4: 'Fora da lei (aviso)', 5: 'Fora da lei, nível 1', 6: 'Fora da lei, nível 2' };
  function settle(p, was) { const k = pk(p); if (k.level !== was) { h.mark(p); h.tell(p, k.level === HERO ? 'Você agora é um herói!' : `Sua situação agora: ${NAMES[k.level]}.`); } if (k.level === 4 && was !== 4) h.tell(p, 'Atenção: matar mais alguém fará de você um fora da lei.'); h.save(); }
  function killer(p, t) {
    if (p.zone.event || p.duel || !(maps.get(p.zone.n)?.pk ?? true) || h.war?.(p, t)) return; if (p.guard?.has(t.id) && p.guard.get(t.id) > Date.now()) return; // em legítima defesa não conta
    const k = pk(p), v = pk(t).level, was = k.level;
    // No servidor original quem mata um assassino para antes da regra que faz o herói (user.cpp:8063), e ela só vale para alguém do grupo dele. Aqui ela vale também para o próprio assassino.
    if (v >= 6 || h.penalty(t) >= 6 && v < 5) { if (k.level > 3 || t.char.level <= 20) return; k.count = Math.max(-3, k.count - 1); if (k.count <= -3) { k.level = HERO; k.time = 0; } h.tell(p, k.count <= -3 ? 'Você venceu assassinos e protegeu o continente.' : `Assassino vencido: ${-k.count} de 3 para virar herói.`); return settle(p, was); }
    if (v >= 5 || h.penalty(t) >= 5) return; k.count = k.level > 3 ? k.count + 1 : 1; k.level = k.count >= 3 ? 6 : k.count + 3; k.time = 0; k.kills = (k.kills ?? 0) + 1; settle(p, was);
  }
  // Caçar monstros limpa a situação: metade do nível do monstro por morte.
  function atone(p, level) {
    const k = pk(p); if (k.level === NORMAL_PK) return; k.time += level >= 2 ? int(level / divisor) : 1; const was = k.level;
    if (k.level > 3) { const need = k.count > 3 ? more : +levels.get(k.count === 3 ? 5 : 4).ReqPoint; if (k.time <= need) return; k.time = 0; k.count = Math.max(0, k.count - 1); k.level = k.count >= 3 ? 6 : 3 + k.count; } else { if (k.time <= more) return; k.time = 0; k.count++; k.level++; } settle(p, was);
  }
  // Limpar a situação por zen: PKClearCommand.
  function pardon(p) { const k = pk(p), cost = +clear.Cost * (clear.CostMultiplyByKillCount === '1' ? Math.max(1, k.count) : 1); if (clear.Enable !== '1') return 'Este comando está desligado.'; if (k.level <= 3) return 'Você não tem mortes para limpar.'; if ((p.char.zen ?? 0) < cost) return `São necessários ${cost.toLocaleString('pt-BR')} de zen.`; p.char.zen -= cost; const was = k.level; Object.assign(k, { level: 3, count: 0, time: 0 }); settle(p, was); return ''; }
  // O que cai de quem morre. Devolve a casa do item, ou -1. Fora da lei perde primeiro o que veste.
  function spill(p, byPlayer) {
    const k = pk(p).level, rule = levels.get(Math.max(3, Math.min(6, k))); if (roll(100) >= +rule[byPlayer ? 'ItemLoseRateOnPlayerKill' : 'ItemLoseRateOnMonsterKill']) return -1; const top = +main.MaxItemLevelDrop, dear = it => main.DropExpensiveItems !== '1' && (it.exc || it.set), l = p.char.items ?? {};
    if (k >= 4) for (let i = 0; i < 24; i++) { const n = roll(12), it = l[n]; if (it && it.lv < top && !dear(it) && !h.bound(it)) return n; } for (let i = 0; i < 64; i++) { const n = 12 + roll(64), it = l[n]; if (it && it.lv <= top && !dear(it) && !h.bound(it)) return n; } return -1;
  }
  const outlaw = p => h.penalty(p) > 4, fare = p => +(levels.get(Math.max(3, Math.min(6, pk(p).level))).WarpChargeMultiplier), stuck = p => main.PKCanUseMapMove !== '1' && pk(p).level >= 5;

  // ---- duelo: quatro arenas, dez pontos.
  const arenas = GATES.map((gates, n) => ({ n, gates, busy: null })), price = h.fee;
  const level = Math.max(...GATES[0].map(n => h.gate(n).level));
  function check(p, t) {
    if (!t || t === p) return 'Escolha outra pessoa para o duelo.'; if (p.duel || t.duel) return 'Já existe um duelo em andamento.'; if (p.asked || t.asked || p.waiting || t.waiting || t.shop || t.mixing) return `${t.name} está ocupado agora.`; if (p.zone.event || t.zone.event) return 'Não se duela neste lugar.';
    for (const o of [p, t]) { if (o.char.level < level) return `O duelo exige nível ${level}.`; if ((o.char.zen ?? 0) < price) return `O duelo custa ${price.toLocaleString('pt-BR')} de zen para cada um.`; if (pk(o).level >= 6) return `${o.name} é fora da lei e não pode duelar.`; if ([...o.guard?.values() ?? []].some(u => u > Date.now())) return 'Não se duela durante a legítima defesa.'; }
    return arenas.every(a => a.busy) ? 'Todas as arenas estão ocupadas.' : '';
  }
  // Assistir: invisível, até dez por arena (CNewPVP::JoinChannel; portões 303 a 306). Devolve o motivo da recusa ou ''.
  const SEATS = 10, WATCH = 303, crowd = new Map();
  function watch(p, n) {
    const d = arenas[n]?.busy; if (!d) return 'Não há duelo nesta arena agora.'; if (p.duel || p.asked || p.waiting) return 'Termine o que está fazendo primeiro.'; if ([...crowd.values()].filter(w => w.d === d).length >= SEATS) return 'Esta arena já está cheia.'; if (total(p.char) < h.gate(WATCH + n).level) return `Só a partir do nível ${h.gate(WATCH + n).level}.`;
    if (p.party) h.quit(p); h.go(p, WATCH + n); crowd.set(p, { d, on: false }); return '';
  }
  function seats() { for (const [p, w] of crowd) { if (p.left || !p.travel && p.zone.n !== ARENA) { crowd.delete(p); if (!p.left) h.show(p); } else if (!p.travel && !w.on) { w.on = true; h.hide(p); } } }
  function challenge(p, t) { const why = check(p, t); if (why) return h.tell(p, why); h.ask(p, t, 'duel', 'Duelo', `${p.name} desafia você para um duelo.\nCusto: ${price.toLocaleString('pt-BR')} de zen.`, ASK_DUEL); h.tell(p, `Você desafiou ${t.name}.`); }
  function accept(p, t, ok) {
    if (!ok) return h.tell(p, `${t.name} recusou o duelo.`); const why = check(p, t), a = arenas.find(a => !a.busy); if (why || !a) return [p, t].forEach(o => h.tell(o, why || 'Todas as arenas estão ocupadas.'));
    for (const o of [p, t]) { o.char.zen -= price; h.purse(o); if (o.party) h.quit(o); } const d = a.busy = { a, who: [p, t], score: [0, 0], state: 'count', at: Date.now(), said: 9 }; p.duel = t.duel = d; seat(d); h.all(`Duelo: ${p.name} contra ${t.name}, arena ${a.n + 1}.`); board(d);
  }
  const seat = d => d.who.forEach((o, i) => { if (!o.dead) h.go(o, d.a.gates[i]); }), board = d => d.who.forEach((o, i) => h.send(o, { k: 'duel', state: d.state, names: d.who.map(w => w.name), score: d.score, me: i, foe: d.who[1 - i].id }));
  function point(p, t) { const d = p.duel; if (!d || d !== t.duel || d.state !== 'fight') return; const i = d.who.indexOf(p); d.score[i]++; d.at = Date.now(); d.said = 99; if (d.score[i] >= WIN) { d.state = 'end'; h.all(`Duelo: ${p.name} venceu ${t.name}!`); h.glory(p); } else d.state = 'rest'; board(d); }
  function finish(d, gone) { if (d.a.busy !== d) return; d.a.busy = null; for (const [o, w] of [...crowd]) if (w.d === d) { crowd.delete(o); h.show(o); h.tell(o, 'O duelo acabou.'); h.go(o, HOME); } for (const o of d.who) { o.duel = null; if (o === gone) continue; h.send(o, { k: 'duel', state: 'over' }); if (o.zone.n === ARENA) h.go(o, HOME); if (gone) h.tell(o, `${gone.name} abandonou o duelo.`); } }
  function tick(now) {
    seats(); for (const { busy: d } of arenas) if (d) { const t = now - d.at; if (d.state === 'count' || d.state === 'end') { const total = d.state === 'count' ? 6 : 10, left = total - int(t / 1000); if (left < 6 && left > 0 && left !== d.said) { d.said = left; for (const o of d.who) h.tell(o, d.state === 'count' ? `O duelo começa em ${left}…` : `Volta à cidade em ${left}…`); } if (t > total * 1000) { if (d.state === 'end') { finish(d); continue; } d.state = 'fight'; for (const o of d.who) { h.wipe(o); h.refill(o); h.tell(o, 'Duelo!'); } board(d); } }
      else if (d.state === 'rest' && t > 5000) { seat(d); for (const o of d.who) h.refill(o); d.state = 'fight'; d.at = now; board(d); } }
  }
  return { watch, crowd, pk, refuse, strike, link, defend, calm, killer, atone, pardon, spill, outlaw, fare, stuck, challenge, accept, point, finish, tick, arenas, NAMES, maps, minimum, levels };
}
