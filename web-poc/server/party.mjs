// Grupo: convite, saída, vida dos companheiros e divisão da experiência. Regras de CGPartyRequestRecv, CGPartyDelUser (protocol.cpp), PartyClass.cpp e gObjExpPartyRenewal (user.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { total as levelOf } from '../web/rules.js';
export const MAX_PARTY = 5;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], +m[2]])), int = Math.trunc;

// h: send, tell, learn, combat, limit(p) e ask(quem, tipo, convidado, título, texto).
export function loadParty(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'ExpSystem.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), tag = n => attrs(new RegExp(`<${n} [^>]*>`).exec(xml)[0]);
  const range = tag('ExpSystem').PartyExpGainRange, a = tag('PartyRegAddExp'), b = tag('PartySetAddExp'), same = [0, a.One, a.Two, a.Three, a.Four, a.Five], mixed = [0, a.One, b.Two, b.Three, b.Four, b.Five];
  const share = (n, hp, max) => max ? Math.max(0, Math.min(100, int(hp * 100 / max))) : 0;
  const state = p => ({ i: p.party.list.indexOf(p), hp: share(p, p.hp, h.top(p)), mp: share(p, p.mp, h.mana(p)) });
  const list = g => { for (const p of g.list) h.send(p, { k: 'party', me: g.list.indexOf(p), l: g.list.map(o => ({ id: o.id, name: o.name, map: o.zone.n, ...state(o) })) }); g.last = ''; };
  // Vida, mana e lugar de cada um, só quando mudam.
  function beat() { const done = new Set(); return players => { done.clear(); for (const p of players) { const g = p.party; if (!g || done.has(g)) continue; done.add(g); const l = g.list.map(o => ({ ...state(o), map: o.zone.n, x: o.x, y: o.y })), s = JSON.stringify(l); if (s === g.last) continue; g.last = s; for (const o of g.list) if (!o.travel) h.send(o, { k: 'partyhp', l }); } }; }
  const penalty = p => p.party ? Math.max(...p.party.list.map(o => o.char.pk?.level ?? 3)) : p.char.pk?.level ?? 3; // UpdatePKPartyPanalty: vale o pior do grupo
  // Motivo para não convidar, na ordem do servidor.
  function refuse(p, t) {
    if (!t || t === p) return 'Escolha outra pessoa para o grupo.'; if (p.party?.list.length >= MAX_PARTY) return 'O grupo já está completo.'; if (p.duel || t.duel) return 'Não se forma grupo durante um duelo.';
    if (h.castle(p)) return 'Não se forma grupo dentro do Chaos Castle.'; if (p.asked || t.asked || p.waiting || t.waiting || p.shop || t.shop || p.mixing || t.mixing) return `${t.name} está ocupado agora.`;
    if (p.party && p.party.list[0] !== p) return 'Só quem lidera o grupo pode convidar.'; if (t.party) return `${t.name} já está em um grupo.`; return h.gens?.(p, t) ?? '';
  }
  function invite(p, t) { const why = refuse(p, t); if (why) return h.tell(p, why); h.ask(p, t, 'party', 'Grupo', `${p.name} convida você para um grupo.`); h.tell(p, `Você convidou ${t.name} para o grupo.`); }
  function answer(p, t, ok) {
    if (!ok) return h.tell(p, `${t.name} recusou o convite.`); if (p.zone !== t.zone) return h.tell(p, 'Vocês precisam estar no mesmo mapa.'); if (h.castle(p) || h.castle(t) || t.party || p.duel || t.duel || (p.party && (p.party.list[0] !== p || p.party.list.length >= MAX_PARTY))) return h.tell(p, 'Não foi possível formar o grupo.');
    p.party ??= { list: [p], last: '' }; p.party.list.push(t); t.party = p.party; h.tell(p, `${t.name} entrou no grupo.`); h.tell(t, `Você entrou no grupo de ${p.party.list[0].name}.`); list(p.party);
  }
  // Sai do grupo. Sobrando um, o grupo acaba; saindo quem lidera, a liderança passa para quem vem depois.
  function leave(p, by = p) {
    const g = p.party; if (!g) return; const lead = g.list[0]; g.list.splice(g.list.indexOf(p), 1); p.party = null; h.send(p, { k: 'party', me: -1, l: [] }); h.tell(p, by === p ? 'Você saiu do grupo.' : 'Você foi retirado do grupo.');
    if (g.list.length < 2) { for (const o of g.list) { o.party = null; h.send(o, { k: 'party', me: -1, l: [] }); h.tell(o, 'O grupo foi desfeito.'); } g.list = []; return; }
    for (const o of g.list) h.tell(o, `${p.name} saiu do grupo.`); if (lead === p) for (const o of g.list) h.tell(o, `${g.list[0].name} agora lidera o grupo.`); list(g);
  }
  function kick(p, i) { const t = p.party?.list[i]; if (!t) return; if (t !== p && p.party.list[0] !== p) return h.tell(p, 'Só quem lidera o grupo pode retirar alguém.'); leave(t, p); }
  function lead(p, i) { const g = p.party, t = g?.list[i]; if (!t || t === p) return; if (g.list[0] !== p) return h.tell(p, 'Só quem lidera o grupo pode passar a liderança.'); g.list[i] = p; g.list[0] = t; for (const o of g.list) h.tell(o, `${t.name} agora lidera o grupo.`); list(g); }
  // Reparte a experiência entre quem está a até `range` casas do monstro. dmg: parte da vida que o grupo inteiro tirou. at: onde o monstro caiu.
  function split(g, m, dmg, at, worth) {
    const l = g.list.filter(p => p.zone === at.zone && Math.trunc(Math.hypot(p.x - at.x, p.y - at.y)) <= range); if (!l.length) return; const total = l.reduce((n, p) => n + levelOf(p.char), 0), top = l.reduce((a, b) => levelOf(b.char) > levelOf(a.char) ? b : a);
    const base = worth(top, Math.min(1, dmg)), rate = (new Set(l.map(p => p.char.cls)).size >= 3 ? mixed : same)[l.length]; for (const p of l) if (!p.dead) h.learn(p, h.limit(p, base * rate * levelOf(p.char) / total, m));
  }
  return { invite, answer, leave, kick, lead, list, split, penalty, beat: beat(), range, same, mixed };
}
