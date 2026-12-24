// Chefe em grupo (Boss Battle Together): até cem pessoas contra dois chefes sorteados. Regras de BossBattleEvent.cpp; números de Events/BossBattleTogether.xml.
import { evoOf } from '../web/rules.js';
import { M, tally } from './season.mjs';
const rand = n => Math.floor(Math.random() * n), id = (g, i) => g * 512 + i, SEC = 1000;
export const TOGETHER = 7, PASS = id(13, 479); const MAP = 139, IN = 681, OUT = 17, BOSSES = [919, 921, 922, 923, 924], LIFE = 700000000, SPOT = [122, 145, 133, 152], MAIN = 22, BONUS = 23, CAP = 2000000000;
export function loadTogether(h, k) {
  const x = k.read('BossBattleTogether.xml'), root = k.attrs(/<BossBattleTogether [^>]*>/.exec(x)[0]), T = k.tags(x, 'Time')[0], gifts = k.tags(x, 'Reward').map(a => [1, 2, 3].flatMap(i => a['Cat' + i] >= 0 ? Array(a['Count' + i]).fill(id(a['Cat' + i], a['Index' + i])) : []));
  const conf = { times: k.tags(k.part(x, 'Schedule'), 'Start').map(a => a.Hour * 60 + a.Minute), levels: [[1, Infinity]], open: T.ToOpen / 60, max: root.MaxUser };
  function room(start) {
    const pool = [...BOSSES], two = [0, 1].map(() => pool.splice(rand(pool.length), 1)[0]), r = k.room(TOGETHER, 0, MAP, start, BOSSES), z = r.z; let bosses = [], last = null, bar = 0; r.out = OUT; r.noDrop = true; r.exp = false; r.noLoss = true; r.timer('O evento começa em', start - Date.now());
    const score = p => Math.min(CAP, bosses.reduce((t, m) => t + (m.hurt.get(p.id) ?? 0), 0)), here = () => [...r.people.values()].filter(e => h.players.has(e.p.id) && e.p.zone === z).map(e => e.p), rank = () => here().map(p => ({ p, n: score(p) })).sort((a, b) => b.n - a.n);
    const face = () => r.send({ k: 'bosses', l: bosses.map(m => [z.mobs.nameOf(m.type - 256), Math.max(0, m.hp), m.max]) });
    r.bosses = () => bosses; r.goal = () => { if (bosses.length) face(); };
    r.slain = (p, m) => { if (bosses.includes(m)) last = p; };
    function end(won, now) {
      r.phase = 'end'; r.end = now + T.ToClose * SEC; for (const m of bosses) if (!m.dead) h.vanish(z, m); r.send({ k: 'bosses', l: [] }); r.timer('Você sai em', T.ToClose * SEC); const l = rank(), top = l[0]?.n > 0 ? l[0].p : null;
      l.forEach(({ p, n }, i) => { const got = []; if (won && n >= root.DamageToSuccess) tally(p, M.boss, 1e6); /* NOSSO: o servidor soma 1 por vitória a um pedido de 1.000.000, que nunca se cumpriria; o texto do cliente é "Achieve 1 million damage" */ if (won && n >= root.DamageToSuccess) for (const [j, ok] of [true, p === top, p === last].entries()) if (ok && gifts[j]?.length) { h.gremory(p, j ? BONUS : MAIN, gifts[j].map(g => ({ id: g, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }))); got.push(...gifts[j]); }
        k.result(r, p, 'Chefe em grupo', [won ? 'Os chefes foram vencidos!' : 'O tempo acabou: os chefes não foram vencidos.', `Seu dano: ${n.toLocaleString('pt-BR')} (${i + 1}º lugar)`, ...top ? [`Maior dano: ${top.name}`] : [], ...won && last ? [`Último golpe: ${last.name}`] : [], ...got.length ? [`${got.length} prêmio${got.length > 1 ? 's' : ''} no baú de Gremory`] : won ? [`Prêmio a partir de ${root.DamageToSuccess.toLocaleString('pt-BR')} de dano`] : []]); });
    }
    r.tick = now => {
      if (r.phase === 'wait') { if (now < start) return; if (!here().length) return k.close(r); r.phase = 'ready'; r.end = now + T.ToStart * SEC; r.timer('Os chefes chegam em', T.ToStart * SEC); return; }
      if (r.phase === 'ready') { if (now < r.end) return; for (const n of two) { const at = z.mobs.free(SPOT[0], SPOT[1], SPOT[2] - SPOT[0] + 1, SPOT[3] - SPOT[1] + 1) ?? [127, 148]; bosses.push(r.add(n, ...at, 1, 10, { hp: LIFE, once: true, bare: true })); } r.phase = 'play'; r.end = now + T.PlayDuration * SEC; r.timer('Tempo restante', T.PlayDuration * SEC); r.tell(`${bosses.map(m => z.mobs.nameOf(m.type - 256)).join(' e ')} chegaram!`); return face(); }
      if (r.phase === 'play') { if (bosses.every(m => m.dead)) return end(true, now); if (now >= r.end || !here().length) return end(false, now); if (now - bar >= SEC) { bar = now; face(); const l = rank(); l.forEach(({ p, n }, i) => h.send(p, { k: 'goal', text: `Seu dano (${i + 1}º de ${l.length})`, now: Math.min(n, root.DamageToSuccess), of: root.DamageToSuccess })); } return; }
      if (now >= r.end) { k.evict(r, OUT); if (!here().length || now >= r.end + 10 * SEC) k.close(r); }
    };
    return r;
  }
  function enter(p, now) {
    if (evoOf(p.char) < 4) return 'Chefe em grupo: é preciso ter a 4ª evolução da classe.'; if (h.pk(p) >= 5) return 'Quem está fora da lei não entra neste evento.'; const over = k.used(p, TOGETHER), extra = over && Object.entries(p.char.items).find(([, it]) => it.id === PASS && it.dur > 0); if (over && !extra) return 'Chefe em grupo: você já entrou hoje.';
    const start = k.next(TOGETHER, now), r = [...k.rooms].find(r => r.ev === TOGETHER && r.phase === 'wait') ?? room(start); if (r.people.size >= root.MaxUser) return 'Chefe em grupo: a sala está cheia.';
    k.spend(p, k.ticket(p.char, TOGETHER)); if (extra && --extra[1].dur <= 0) delete p.char.items[extra[0]]; k.count(p, TOGETHER); h.purse(p); h.save(); k.put(r, p); h.travel(p, IN, r.z); return '';
  }
  return { conf, enter, ticket: [[id(20, 109), 1]] };
}
