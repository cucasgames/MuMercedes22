// Missões de evolução das classes. Regras do servidor: ClassQuest.xml, QuestInfo.cpp, 4thQuestArea.xml, 5thQuestArea.xml e ClassQuestZone.cpp.
// Conversas: quest.bmd diz qual fala vale para cada classe e dialog.txt (Lang.mpr do cliente) traz o texto e as respostas.
import fs from 'node:fs';
import path from 'node:path';
import { openLang } from '../tools/lang.mjs';
import { pt } from './missions-pt.mjs';
import { evoOf, fitsClass, isBag, total } from '../web/rules.js';
const id = (g, i) => g * 512 + i, attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?[\d.]+$/.test(m[2]) ? +m[2] : m[2]]));
const COLUMN = ['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];
const NONE = 0, TAKEN = 1, DONE = 2, ITEM = 1, KILL = 2, GROW_LANCER = 7, ODDS = 1000, NEAR = 25, PARTY = 5, KILL_CAP = 101;
const QUAREL = 407, KEEPER = 408, CENT = 766, EUNICE = 941; // Werewolf Quarel, Gatekeeper e os dois que dão as missões nas salas
const PASS = { [QUAREL]: { quest: 5, gate: 256, zen: 3000000, title: 'Barracas de Balgass', text: 'Ir com o grupo por 3.000.000 de zen?' }, [KEEPER]: { quest: 6, gate: 257, zen: 0, title: 'Refúgio de Balgass', text: 'Entrar com o seu grupo?' } }, PASS_LEVEL = 350;
// Salas da 4ª e da 5ª classe: NPC e portões do construtor de C4thClassQuest e C5thClassQuest.
const ZONES = { 4: { ev: 40, file: '4thQuestArea.xml', npc: CENT, at: [147, 29], lobby: 537, gate: 540, doors: [764, 765], title: 'Sala de Cent' }, 5: { ev: 50, file: '5thQuestArea.xml', npc: EUNICE, at: [103, 29], lobby: 691, gate: 692, doors: [939, 940], title: 'Sala de Eunice' } };
export const TOWN = new Set([764, 939]), SENDERS = new Set([QUAREL, KEEPER, 764, 765, 939, 940]);

export function loadQuests(dataDir, clientData, { maps, items, events, players, near, tell, send, travel, purse, save, collect, evolve, later, toss, prize, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), tags = (t, n) => [...t.matchAll(new RegExp(`<${n} ([^>]*)>`, 'g'))].map(m => attrs(m[1]));
  // Cada linha: número, fala e até três respostas [fala seguinte, ação, texto].
  const lines = new Map(); for (const l of new TextDecoder('euc-kr').decode(openLang(path.dirname(clientData)).read('dialog(kor).txt')).split(/\r?\n/)) { const [n, text, ...v] = l.split('\t').map(s => s.trim()); if (!/^\d+$/.test(n) || !text) continue; const options = []; for (let i = 0; i + 2 < v.length && v[i] !== ''; i += 3) options.push([+v[i], +v[i + 1], pt(v[i + 2])]); lines.set(+n, { text: pt(text), options }); }
  const book = fs.readFileSync(path.join(clientData, 'Local/quest.bmd')), KEY = [0xfc, 0xcf, 0xab], SIZE = 1000;
  // Fala de cada classe: antes, aceita, pronta e concluída.
  function speech(q) { const r = Buffer.from(book.subarray(q * SIZE, q * SIZE + SIZE)).map((v, k) => v ^ KEY[k % 3]), out = Array(16).fill(null); for (let k = 0; k < r.readUInt16LE(0); k++) { const o = 40 + k * 40; for (let c = 0; c < 16; c++) if (r[o + 13 + c] && !out[c]) out[c] = [0, 2, 4, 6].map(z => r.readUInt16LE(o + 30 + z)); } return out; }
  const list = [...read('ClassQuest.xml').matchAll(/<QuestInfo ([^>]*)>([\s\S]*?)<\/QuestInfo>/g)].map(([, a, body]) => { const q = attrs(a); return { i: q.Index, npc: q.SubType, name: pt(String(q.Name)), says: speech(q.Index), jobs: tags(body, 'Job').map(j => ({ type: j.Type, id: j.Type === ITEM ? id(j.ReqItemCat, j.ReqItemIndex) : j.ReqItemCat, lv: j.ItemLevel, need: j.ItemCount, min: j.MonsterMinLevel, max: j.MonsterMaxLevel, rate: j.DropRate, prize: j.RewardType, more: j.RewardSubType, count: j.RewardCount, link: j.LinkConditionIndex, classes: COLUMN.map(c => j[c] ?? 0) })), rules: tags(body, 'Condition').map(c => ({ type: c.Type, quest: c.Index, min: c.MinLevel, max: c.MaxLevel, str: c.ReqStrength, zen: c.ReqMoney, line: c.StartContext })) }; });
  if (list.length !== 15 || list.some((q, i) => q.i !== i || !q.jobs.length)) throw new Error('ClassQuest.xml: esperava 15 missões'); const givers = new Set(list.map(q => q.npc)), NPC_LINE = 'Não há missão para a sua classe aqui.';
  const zones = Object.fromEntries(Object.entries(ZONES).map(([k, z]) => { const x = read(z.file); return [k, { ...z, min: +/MinEnterLevel="(\d+)"/.exec(x)[1], plans: new Map([...x.matchAll(/<Quest Index="(\d+)" Name="[^"]*">([\s\S]*?)<\/Quest>/g)].filter(m => /<Condition/.test(m[2])).map(m => [+m[1], { ...tags(m[2], 'Condition')[0], spawns: tags(m[2], 'Spawn') }])), scale: new Map([.../<MonsterBalance>([\s\S]*?)<\/MonsterBalance>/.exec(x)[1].matchAll(/<Quest Index="(\d+)"[^>]*>([\s\S]*?)<\/Quest>/g)].map(m => [+m[1], new Map(tags(m[2], 'Monster').map(a => [a.Class, a]))])) }]; }));
  const giants = tags(read('5thQuestArea.xml'), 'Giant').map(a => [a.Type, a.Rate]);

  const state = (c, i) => c.quest?.s?.[i] ?? NONE, put = (c, i, v) => { ((c.quest ??= {}).s ??= {})[i] = v; };
  // Tarefas da classe. O XML repete três vezes a da Rune Wizard na segunda missão; o cliente mostra uma só, e aqui ela vale uma vez.
  // Ele também dá à Rune Wizard a missão 3 (combo), que o cliente só tem para o cavaleiro: sem fala, não há como fazê-la, e fica de fora.
  const jobs = (c, q) => { const seen = new Set(); return q.jobs.filter(j => { const k = [j.type, j.id, j.lv, j.link].join(); return q.says[c.cls] && fitsClass(j, c) && !seen.has(k) && seen.add(k); }); };
  const holding = (c, j) => Object.entries(c.items ?? {}).filter(([p, it]) => isBag(+p) && it.id === j.id && it.lv === j.lv), owned = (c, j) => holding(c, j).reduce((n, [, it]) => n + (items.defs.get(j.id).stack ? it.dur : 1), 0);
  const have = (c, q, j) => j.type === ITEM ? owned(c, j) : c.quest?.kills?.q === q.i ? c.quest.kills.n[j.id] ?? 0 : 0;
  const ready = (c, q) => { const l = jobs(c, q); return l.length > 0 && l.every(j => have(c, q, j) >= j.need); };
  const linked = (q, j) => q.rules.filter(r => r.type === -1 || r.type === j.link), cost = (c, q) => jobs(c, q).reduce((n, j) => n + linked(q, j).reduce((m, r) => m + r.zen, 0), 0);
  // Fala de recusa, ou 0. O nível conta o mestre.
  function refuse(c, q) { for (const j of jobs(c, q)) for (const r of linked(q, j)) if ((r.quest !== -1 && state(c, r.quest) !== DONE) || total(c) < r.min || (r.max && r.max < c.level) || (c.zen ?? 0) < r.zen || c.str < r.str) return r.line; return 0; }
  // Missão que o NPC oferece agora: a primeira dele; concluída, a próxima com tarefa para a classe.
  function offer(c, npc) { let at = null; for (const q of list) if (q.npc === npc) { if (!at) { if (c.cls === GROW_LANCER && q.i <= 2) continue; at = q; } else if (state(c, at.i) === DONE && jobs(c, q).length) at = q; } return at; }
  const opening = (c, q) => { const s = state(c, q.i), [before, taken, full, after] = q.says[c.cls] ?? [0, 0, 0, 0]; return s === DONE ? after : s === TAKEN ? ready(c, q) ? full : taken : refuse(c, q) || before; };

  const nameOf = n => monsters.get(n) ?? '', monsters = new Map(tags(read('Monsters/MonsterList.xml'), 'Monster').map(a => [a.Index, String(a.Name)]));
  function show(p) {
    const t = p.quest; if (!t) return; const c = p.char, q = t.q, say = lines.get(t.line), s = state(c, q.i); if (!say) { p.quest = null; send(p, { k: 'quest' }); return tell(p, NPC_LINE); }
    send(p, { k: 'quest', i: q.i, name: nameOf(t.npc), title: q.name, state: s, text: say.text, options: say.options.map(o => o[2]), ...(s !== TAKEN && s !== DONE && say.options.some(o => o[1] === 1) && { zen: cost(c, q) }), ...(s === TAKEN && { ready: ready(c, q), jobs: jobs(c, q).map(j => ({ need: j.need, have: Math.min(j.need, have(c, q, j)), ...(j.type === ITEM ? { it: items.view({ id: j.id, lv: j.lv, skill: 0, luck: 0, opt: 0, dur: 1 }) } : { name: nameOf(j.id) }) })) }) });
  }
  function shut(p, always) { if (!p.quest && !always) return; p.quest = null; send(p, { k: 'quest' }); }
  // Conversa. Devolve false se o NPC não é daqui.
  function talk(p, n) {
    const npc = n.type - 256; if (SENDERS.has(npc)) return gate(p, n, npc), true; if (!givers.has(npc)) return false; const q = offer(p.char, npc); if (!q || !q.says[p.char.cls]) return tell(p, `${nameOf(npc)}: ${NPC_LINE}`), true;
    const room = p.zone.event; if (room && [...room.people.values()].some(e => e.p !== p && e.p.quest)) return tell(p, 'Outra pessoa já está conversando. Espere um pouco.'), true;
    p.quest = { q, npc, body: n, line: opening(p.char, q) }; show(p); return true;
  }
  // Resposta da pessoa: o número da resposta na fala mostrada, ou -1 para o botão de concluir.
  function answer(p, i) {
    const t = p.quest; if (!t) return; if (!near(p, t.body)) return shut(p); const [next, act] = i === -1 ? [lines.get(t.line)?.options.find(o => o[1] === 3)?.[0] ?? t.q.says[p.char.cls][3], 3] : lines.get(t.line)?.options[i] ?? [0, 2];
    if (act === 2) return shut(p); if (act === 1) { const why = accept(p, t.q); if (why < 0) return shut(p); t.line = why || next; return show(p); } if (act === 3) { if (!finish(p, t.q)) return show(p); t.line = next; return show(p); }
    if (act === 4 || act === 5) { const r = p.zone.event; shut(p); return r?.begin?.(p); } t.line = next; show(p);
  }
  // Na sala da 4ª e da 5ª classe, quem está na mesma situação muda junto (CGSetQuestState).
  const crew = (p, q) => { const r = p.zone.event; return r?.quest ? [p, ...[...r.people.values()].map(e => e.p).filter(o => o !== p && o.zone === p.zone && state(o.char, q.i) === state(p.char, q.i))] : [p]; };
  function accept(p, q) { if (state(p.char, q.i) === TAKEN || state(p.char, q.i) === DONE || !jobs(p.char, q).length) return -1; let out = 0; for (const o of crew(p, q)) { const why = refuse(o.char, q); if (why) { if (o === p) return why; continue; } const c = o.char; c.zen -= cost(c, q); put(c, q.i, TAKEN); const l = jobs(c, q).filter(j => j.type === KILL); if (l.length) c.quest.kills = { q: q.i, n: Object.fromEntries(l.map(j => [j.id, 0])) }; purse(o); tell(o, `Missão aceita: ${q.name}`); } save(); return out; }
  function finish(p, q) { if (state(p.char, q.i) !== TAKEN || !ready(p.char, q)) return false; for (const o of crew(p, q)) if (ready(o.char, q)) clear(o, q); save(); return true; }
  const give = (p, it) => { if (items.defs.has(it.id) && items.put(p.char, it) < 0) toss(p.zone, p.x, p.y, { it }, p.char); }, thing = i => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 });
  // Prêmios de QuestClear. force: concluída à força, sem perder o nível mestre (/classup).
  function clear(p, q, force = false) {
    const c = p.char, was = evoOf(c); let points = 0;
    for (const j of jobs(c, q)) {
      if (j.prize === 200 || j.prize === 201) points += j.count; if (j.prize === 201) c.evo = Math.max(2, was);
      if (j.prize === 202) { points += Math.max(0, c.level - 220); c.plus = true; } if (j.prize === 203) c.combo = true; if (j.prize === 205 && !(c.skills ??= []).includes(272)) c.skills.push(272);
      if (j.prize === 204) { c.evo = Math.max(3, was); if (!force) Object.assign(c, { ml: 0, mexp: 0, tree3: 0 }); } if (j.prize === 206) { c.evo = Math.max(4, was); if (!force) c.mexp = 0; if (!prize?.(p, 19, [thing(id(13, 155))])) give(p, thing(id(13, 155))); }
      if (j.prize === 207) { c.evo = 5; for (let i = 0; i < 3; i++) if (collect(p, { id: id(20, 235 + i), lv: 0, o: 80 + i, x: 255, n: 0 }) < 0) toss(p.zone, p.x, p.y, { it: { ...thing(id(20, 235 + i)), o: 80 + i, x: 255 } }, c); } if (j.prize === 208) { let n = roll(giants.reduce((t, g) => t + g[1], 0)); c.giant = giants.find(g => (n -= g[1]) < 0)?.[0] ?? 1; }
      if (j.type === ITEM) { let left = j.need; for (const [k, it] of holding(c, j)) { if (left <= 0) break; if (items.defs.get(j.id).stack && it.dur > left) { it.dur -= left; left = 0; } else { left -= items.defs.get(j.id).stack ? it.dur : 1; delete c.items[k]; } } } else c.quest.kills = null;
      if (j.more === 200) points += j.count;
    }
    c.points = (c.points ?? 0) + points; put(c, q.i, DONE); purse(p); tell(p, `Missão concluída: ${q.name}${points ? `. Pontos ganhos: ${points}` : ''}.`); if (evoOf(c) !== was) evolve(p, evoOf(c));
  }
  // Conclui as missões até a próxima evolução, dando os prêmios: ClassUPCMD.
  const RANK = { 201: 2, 204: 3, 206: 4, 207: 5 };
  function promote(p) { const c = p.char, from = evoOf(c); if (from >= 5) return false; for (const q of list) { const l = jobs(c, q); if (!l.length || state(c, q.i) === DONE || q.i === 0 && [3, 4, 6].includes(c.cls)) continue; clear(p, q, true); if (l.some(j => RANK[j.prize] > from)) break; } save(); return evoOf(c) > from; }

  // ---- itens e mortes. top: quem mais feriu o monstro.
  const party = (p, reach) => p.party ? p.party.list.filter(o => o.zone === p.zone && !o.dead && Math.trunc(Math.hypot(o.x - p.x, o.y - p.y)) <= reach) : [p];
  // Item de missão que o monstro deixa no lugar do resto (MonsterItemDrop), com o dono dele, ou null.
  function drop(top, m) { const n = m.type - 256; for (const p of party(top, Infinity)) for (const q of list) if (state(p.char, q.i) === TAKEN) for (const j of jobs(p.char, q)) if (j.type === ITEM && (j.min === -1 ? n === j.max : m.level >= j.min && m.level <= j.max) && roll(ODDS) < j.rate && owned(p.char, j) < j.need) return { it: { id: j.id, lv: j.lv, skill: 0, luck: 0, opt: 0, dur: 1 }, owner: p.char }; return null; }
  function slain(top, m) { for (const p of party(top, NEAR)) { const k = p.char.quest?.kills, n = m.type - 256; if (!k || !(n in k.n) || k.n[n] >= KILL_CAP) continue; k.n[n]++; const j = list[k.q].jobs.find(j => j.id === n && j.type === KILL); if (k.n[n] <= j.need) tell(p, `${list[k.q].name}: ${nameOf(n)} ${k.n[n]}/${j.need}`); if (p.quest) show(p); } }
  // Só pega item de missão quem a aceitou e ainda precisa dele (GetQuestItem).
  const QUEST_KIND = 55, wants = (c, it) => items.defs.get(it.id).kb !== QUEST_KIND || !list.some(q => q.jobs.some(j => j.type === ITEM && j.id === it.id)) || !c.quest?.kills && list.some(q => state(c, q.i) === TAKEN && jobs(c, q).some(j => j.type === ITEM && j.id === it.id && j.lv === it.lv && owned(c, j) < j.need));

  // ---- passagens: Barracas, Refúgio e salas
  function gate(p, n, npc) {
    const s = PASS[npc]; if (s) { p.pass = { npc, body: n }; return send(p, { k: 'pass', title: s.title, text: s.text }); } const z = Object.values(zones).find(z => z.doors.includes(npc)); p.pass = { npc, body: n };
    send(p, { k: 'pass', title: nameOf(npc), text: TOWN.has(npc) ? `Ir à entrada da sala? Nível mínimo: ${z.min}.` : 'Entrar na sala com o seu grupo?' });
  }
  function go(p) {
    const t = p.pass; p.pass = null; if (!t || !near(p, t.body)) return; const s = PASS[t.npc], c = p.char; if (p.zone.event) return;
    if (s) {
      const fit = o => total(o.char) >= PASS_LEVEL, open = s.quest === 5 ? [TAKEN, DONE].includes(state(c, 5)) : state(c, 6) === TAKEN && c.quest.kills?.q === 6; if (!fit(p)) return tell(p, `É preciso ter nível ${PASS_LEVEL}.`); if (!open) return tell(p, 'Você precisa da missão do Apóstolo Devin para passar.'); if (c.zen < s.zen) return tell(p, 'Zen insuficiente.');
      const l = p.party ? p.party.list.filter(o => o === p || o.zone === p.zone && !o.dead && Math.hypot(o.x - p.x, o.y - p.y) < 10 && fit(o)) : [p]; c.zen -= s.zen; purse(p); for (const o of l) travel(o, s.gate); return;
    }
    const k = Object.keys(zones).find(k => zones[k].doors.includes(t.npc)), z = zones[k]; if (total(c) < z.min) return tell(p, `É preciso ter nível ${z.min}.`); if (TOWN.has(t.npc)) return travel(p, z.lobby);
    const l = [p]; for (const o of p.party?.list ?? []) if (o !== p && o.zone === p.zone && !o.dead && l.length < PARTY) total(o.char) >= z.min ? l.push(o) : tell(p, `${o.name} não tem o nível exigido.`); const r = arena(z, p); for (const o of l) { events.put(r, o); travel(o, z.gate, r.z); } r.rest();
  }
  // Sala de instância. Em repouso, só o NPC; na luta, só os monstros da missão aceita por quem falou.
  function arena(z, owner) {
    const kinds = [z.npc, ...[...z.plans.values()].flatMap(q => q.spawns.map(s => s.Class))], r = events.room(z.ev, 0, 121, Date.now(), kinds), aim = q => z === zones[5] ? [q.SubType, q.SubValue] : q.Type === 1 ? [q.SubType, q.Value] : [0, 1]; let plan = null, killed = 0;
    Object.assign(r, { quest: true, noLoss: false, out: z.lobby, phase: 'rest', end: Infinity });
    r.rest = () => { r.phase = 'rest'; r.end = Infinity; plan = null; r.clean(); r.clock = null; r.send({ k: 'over' }); r.add(z.npc, ...z.at, 1, 0); };
    r.begin = p => { if (r.phase !== 'rest') return; const q = list.find(q => state(p.char, q.i) === TAKEN && z.plans.has(q.i)); if (!q) return; for (const e of r.people.values()) if (e.p.quest) shut(e.p); plan = z.plans.get(q.i); killed = 0; r.phase = 'play'; r.clean();
      for (const s of plan.spawns) { const m = r.add(s.Class, s.StartX, s.StartY, 1, 0, { regen: 1000 }), k = z.scale.get(q.i)?.get(s.Class); if (k && m.attack) m.attack = { ...m.attack, min: Math.trunc(m.attack.min * k.DamageMin), max: Math.trunc(m.attack.max * k.DamageMax), defense: Math.trunc(m.attack.defense * k.Defense) }; }
      if (plan.Type === 2) { r.end = Date.now() + plan.Value * 1000; r.timer('Tempo restante', plan.Value * 1000); } };
    r.tick = now => { if (now >= r.end) { r.tell('O tempo da missão acabou.'); r.rest(); } };
    r.slain = (p, m) => { if (r.phase !== 'play') return; const [n, goal] = aim(plan); if (m.type - 256 === n && ++killed >= goal) { r.phase = 'won'; later(1500, () => { if (events.rooms.has(r)) r.rest(); }); } };
    // Quem criou a sala saindo, ela fecha e os outros voltam à entrada.
    r.left = p => { if (p !== owner || r.phase === 'end') return; r.phase = 'end'; later(0, () => { events.evict(r, z.lobby); events.close(r); }); }; return r;
  }
  // Pontos que as missões concluídas deram (CResetSystem::GetQuestStatPoints): voltam quando o reset zera os atributos. A do Marlon (2) vale os níveis acima de 220.
  const earned = (c, level) => list.filter(q => q.i <= 12 && q.i !== 3 && state(c, q.i) === DONE).reduce((n, q) => n + (q.i === 2 ? Math.max(0, level - 220) : jobs(c, q).reduce((n, j) => n + (j.prize === 200 || j.prize === 201 ? j.count : 0) + (j.more === 200 ? j.count : 0), 0)), 0);
  return { earned, list, lines, zones, state, jobs, have, ready, refuse, cost, offer, talk, answer, go, shut, show, accept, finish, clear, promote, drop, slain, wants, owned, monsters: Object.fromEntries(monsters) };
}
