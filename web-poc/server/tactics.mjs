// Tropas com tática: grupos com líder, autômatos e rotas. Regras de TMonsterAIAutomata.cpp, TMonsterAIElement.cpp, TMonsterAIUtil.cpp e TMonsterAIGroup.cpp; dados de Monsters/AI/*.xml.
import fs from 'node:fs'; import path from 'node:path'; import { dirOf } from './mobs.mjs';
const int = Math.trunc, rand = n => Math.floor(Math.random() * n), far = (a, b) => int(Math.hypot(a.x - b.x, a.y - b.y)), VIEW = 15, AGRO = 7, RING = [[-1, -1], [0, -1], [1, -1], [1, 0], [1, 1], [0, 1], [-1, 1], [-1, 0]]; // RoadPathTable
const NORMAL = 0, MOVE = 1, HEAL = 3, SLOT = ['Normal', 'Move', 'Attack', 'Heal', 'Avoid', 'Help', 'Special', 'Event'], CALL = 30, CURE = 21; // tipos de magia que FindMonsterSkillUnit procura

export function loadTactics(dataDir, h) { // h: players, spells, claw, vanish, put, resee, blast
  const read = f => fs.readFileSync(path.join(dataDir, 'Monsters/AI', f + '.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = (f, n) => [...read(f).matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => Object.fromEntries([...m[0].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], /^-?\d+$/.test(a[2]) ? +a[2] : a[2]])));
  const elements = new Map(rows('Monster_AI_Element', 'Element').map(e => [e.Number, e])), autos = new Map(), groups = new Map(), roads = new Map();
  for (const a of rows('Monster_AI_Automata', 'Automata')) { const k = a.Number * 16 + a.CurrentState; if (!autos.has(k)) autos.set(k, []); autos.get(k)[a.Priority] = a; }
  const units = new Map(rows('Monster_AI_Unit', 'Unit').map(u => [u.Number, { wait: u.DelayTime, auto: u.Automata, acts: SLOT.map(s => elements.get(u['AIClass' + s])) }]));
  for (const g of rows('Monster_AI_Group', 'Group')) { if (!groups.has(g.Number)) groups.set(g.Number, []); groups.get(g.Number).push(g); }
  for (const s of rows('Monster_AI_MovePath', 'Spot')) { if (!roads.has(s.MapNumber)) roads.set(s.MapNumber, []); roads.get(s.MapNumber).push([s.PosX, s.PosY]); }
  const live = new Map(); // grupo -> corpos, na ordem do arquivo

  const open = (m, x, y) => !(m.zone.world.attr(x, y) & 15), go = (m, x, y, n) => m.zone.mobs.stroll(m, x, y, n);
  const mates = m => live.get(m.ai.group) ?? [], lost = m => mates(m).find(o => o !== m && o.dead && o.ai.back !== -1);
  const weak = (m, d) => { let best = null, low = 1e9; for (const o of mates(m)) { if (o.dead || far(o, m) > d) continue; let p = int(o.hp * 100 / (o.max + 1)); if (p < 60) { if (o === m) p = 1; if (p < low) { low = p; best = o; } } } return best; };
  // Quem foi visto entra na lista com 1000; o dano dividido por 50 soma. Escolhe o maior entre os que estão a até sete casas, fora da área segura.
  function target(m) {
    const { feud } = m.ai; let best = null, top = -1;
    for (const p of h.players.values()) { if (p.zone !== m.zone || p.dead || p.travel || far(m, p) > VIEW) { feud.delete(p); continue; } if (!feud.has(p)) feud.set(p, 1000); if (far(m, p) > AGRO || m.zone.world.attr(p.x, p.y) & 1) continue; const v = feud.get(p); if (v > top) { top = v; best = p; } }
    for (const p of feud.keys()) if (h.players.get(p.id) !== p) feud.delete(p); m.ai.agro = top; return best;
  }
  // GetXYToChase: a casa na distância do golpe; se não serve, uma ao lado do alvo. GetXYToEascape é o contrário.
  const shift = (a, b, d) => a < b ? -d : a > b ? d : 0, around = (m, o) => { const k = rand(8); for (let i = 0; i < 8; i++) { const [dx, dy] = RING[(k + i) % 8]; if (open(m, o.x + dx, o.y + dy)) return [o.x + dx, o.y + dy]; } return null; };
  const reachFor = (m, t) => { const d = int(m.reach / Math.SQRT2), x = t.x + shift(m.x, t.x, d), y = t.y + shift(m.y, t.y, d); return open(m, x, y) ? [x, y] : around(m, t); }, flee = (m, t) => { const d = int(m.reach / Math.SQRT2), x = m.x + shift(m.x, t.x, d), y = m.y + shift(m.y, t.y, d); return open(m, x, y) ? [x, y] : around(m, m); };
  const patrol = m => { for (let i = 0; i < 10; i++) { const x = m.x + rand(m.range * 2 + 1) - m.range, y = m.y + rand(m.range * 2 + 1) - m.range; if (open(m, x, y)) return [x, y]; } return null; }, step = (m, at, n = 4) => !!at && go(m, ...at, n); // cinco casas contando a de saída: quatro passos
  // Até a meta: longe dela, passa pelo ponto da rota a menos de vinte casas que fica mais perto da meta.
  function march(m, e) {
    if (m.x === e.X && m.y === e.Y) return step(m, patrol(m)); if (far(m, { x: e.X, y: e.Y }) <= 10) return go(m, e.X, e.Y, 6);
    const l = (roads.get(m.zone.n) ?? []).filter(([x, y]) => far(m, { x, y }) < 20).map(([x, y]) => [far({ x: e.X, y: e.Y }, { x, y }), x, y]).filter(q => q[0]).sort((a, b) => a[0] - b[0]);
    for (const [, x, y] of l.slice(0, 4)) if (go(m, x, y, 6)) return true; return !l.length && go(m, e.X, e.Y, 6);
  }
  const face = (m, p) => { if (m.x !== p.x || m.y !== p.y) m.dir = dirOf(Math.sign(p.x - m.x), Math.sign(p.y - m.y)); };
  function act(m, e, a, p, ground) {
    switch (e.Type) {
      case 11: step(m, a.TransitionType === 2 && p ? reachFor(m, p) : patrol(m)); break;
      case 12: march(m, e); break;
      case 13: { const o = mates(m).find(o => o.ai.rank === 0), lead = o && !o.dead && o !== m && far(m, o) > 6 ? o : null; if (!step(m, lead ? reachFor(m, lead) : a.TransitionType === 2 && p ? reachFor(m, p) : patrol(m))) step(m, patrol(m)); break; }
      case 21: if (p) { face(m, p); ground.hit(m, p); } break;
      case 22: { const at = v => v + rand(5) * (rand(2) ? 1 : -1), x = at(e.X), y = at(e.Y); h.blast(m, x, y); for (const o of [...h.players.values()]) if (o.zone === m.zone && !o.dead && !o.travel && far(o, { x, y }) < 6) h.claw(m, o); break; }
      case 31: m.hp = Math.min(m.max, m.hp + m.hp * .2); break;
      case 32: { const o = weak(m, 6); if (o) h.spells().use(m, o, CURE); break; }
      case 41: if (p) step(m, flee(m, p)); break;
      case 62: { const o = lost(m); if (o) recall(m, o); break; }
    }
  }
  // O Dark Elf traz de volta um morto do grupo, com a vida cheia, a até dez casas de onde nasceu.
  function recall(m, o) {
    h.spells().use(m, m, CALL); const { x0, y0 } = o, z = o.zone, at = z.mobs.free(x0 - 10, y0 - 10, 21, 21) ?? [x0, y0], { ai } = o; if (!o.gone && z.mobs.list.includes(o)) { o.gone = true; o.back = Infinity; z.ground.hide(o); z.mobs.list.splice(z.mobs.list.indexOf(o), 1); }
    const n = h.put(z, o.type - 256, ...at, -1, 10, { el: o.el, x0, y0, shield: o.shield }); if (n) { arm(n, ai); n.next = Date.now() + 5000; const l = live.get(ai.group), i = l.indexOf(o); if (i >= 0) l[i] = n; }
  }
  function fits(m, a, p) {
    const v = a.TransitionValue, d = p && far(m, p); switch (a.TransitionType) {
      case 0: return !p; case 1: return !!p && d <= m.reach; case 2: return !!p && d > m.reach; case 4: return v > m.hp; case 5: return m.max * Math.min(100, Math.max(0, v)) / 100 > m.hp; case 6: return true;
      case 7: return !!p && m.ai.agro >= v; case 8: return !!p && m.ai.agro <= v; case 10: return !!lost(m); case 11: return !!weak(m, 5); case 12: return a.TransitionValueType === m.x && v === m.y; default: return false;
    }
  }
  // Uma volta do autômato: a primeira passagem que serve e ganha no sorteio decide o próximo estado e o que fazer.
  function mind(m, now, ground) {
    const { ai } = m, u = units.get(ai.unit); if (!u) { m.next = now + 1000; return; } if (now < ai.at) { m.next = ai.at; return; } const p = target(m); m.prey = null; m.next = now + 500;
    for (const a of autos.get(u.auto * 16 + ai.state) ?? []) { if (!a || !fits(m, a, p) || rand(100) >= a.TransitionRate) continue; const e = u.acts[a.NextState]; ai.at = now + Math.max(u.wait, a.DelayTime); m.next = ai.at; if (!e) return; act(m, e, a, p, ground); ai.state = a.NextState; if (m.path.length) m.next = now; return; }
  }
  function arm(m, ai) { m.ai = { ...ai, state: NORMAL, at: Date.now() + rand(1000), feud: new Map(), agro: -1 }; m.mind = (now, ground) => mind(m, now, ground); m.felt = (p, dmg) => m.ai.feud.has(p) && m.ai.feud.set(p, m.ai.feud.get(p) + int(dmg / 50)); }
  return {
    groups, units, roads, live, order: (g, k) => { for (const m of live.get(g) ?? []) { const n = m.ai.plan[k]; if (n > 0) { m.ai.unit = n; m.ai.state = NORMAL; } } },
    // Põe o grupo no mapa, parado (StartAI). el: elemento que vale mais que o da ficha.
    raise(z, g, el = 0, more = {}) {
      this.clear(g); const l = []; for (const a of groups.get(g) ?? []) { const at = a.CreateType === 1 ? z.mobs.free(a.StartX - 10, a.StartY - 10, 21, 21) : [a.StartX, a.StartY]; if (!at) continue; const m = h.put(z, a.MonsterIndex, ...at, a.Dir, 10, { ...(el && { el }), ...more }); if (!m) continue; arm(m, { group: g, guid: a.GUID, rank: a.Rank, back: a.RegenType, unit: a.StartAI, plan: [a.StartAI, a.AI01, a.AI02, a.AI03] }); l.push(m); }
      live.set(g, l); return l;
    },
    clear(g) { for (const m of live.get(g) ?? []) if (!m.dead) h.vanish(m.zone, m); live.delete(g); }, wipe() { for (const g of [...live.keys()]) this.clear(g); }, bodies: () => [...live.values()].flat(), MOVE, HEAL,
  };
}
