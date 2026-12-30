// Missões comuns (MuQuest) e missões guia (GuideQuest). Regras de MuQuest.cpp e GuideQuest.cpp; dados de Data/Quests/*.xml, iguais aos do cliente (muquest.txt e guidequest.txt); falas dos textos do cliente.
// c.mq = { número: { s: ativa/concluída/desistida, n: contagem, d: quando } }; c.gq = { i, n, s }.
import fs from 'node:fs';
import path from 'node:path';
import { openLang } from '../tools/lang.mjs';
import { pt } from './missions-pt.mjs';
import { evoOf, isBag, total } from '../web/rules.js';

export const ACTIVE = 1, DONE = 2, GIVEN_UP = 3, SOLDIER = 257;
const ITEM = 1, HUNT = 2, LEVEL = 3, CLASSIC = 4, REACH = 5, TALK = 6, MAP = 8, KEEP = -1, READY = 2, OVER = 3;
export const EV = { ccWin: 10, ccUser: 11, bcWin: 12, bcDoor: 13, dsWin: 14, dsScore: 15, ccMonster: 16 };
const CLASSES = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'];
const DAY = 86400000, MAX_ZEN = 2e9, NEAR = 9, ZYRO = 568, BUFF = 3, GROUPS = { 1: 0, 2: 1, 3: 1, 4: 1 };
const id = (g, i) => g * 512 + i, int = Math.trunc;
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2].replace(/&apos;/g, "'").replace(/&amp;/g, '&')]));

const PRIZE = JSON.parse(fs.readFileSync(new URL('./precos.json', import.meta.url), 'utf8')).missoes; if (!(PRIZE >= 1 && PRIZE <= 1000)) throw new Error('precos.json: missoes vai de 1 a 1000'); // NOSSO: zen e experiência dos prêmios, no papel do QuestZenMultipler e do Quest do ExpSystem.xml
export function loadMissions(dataDir, clientData, { items, maps, events, buffs, monsters, roll = n => Math.floor(Math.random() * n), tell, send, purse, save, learn, travel, spot, birth, contribute = () => 0, collect, shop, near, roam, zyro, classic, now = Date.now }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, '');
  const lang = openLang(path.dirname(clientData)), text = f => new TextDecoder('euc-kr').decode(lang.read(f)).split(/\r?\n/).map(l => l.split('\t'));
  // Falas: tipo 1 título, 2 conversa (várias páginas), 3 em andamento, 4 prêmio, 5 diário.
  const KINDS = { 1: 'title', 3: 'wait', 4: 'prize', 5: 'diary' }, says = f => { const out = new Map(); for (const [, t, kind, i] of text(f)) if (+i > 0) { if (!out.has(+i)) out.set(+i, { title: '', talk: [], wait: '', prize: '', diary: '' }); const q = out.get(+i), k = KINDS[kind]; if (+kind === 2) q.talk.push(pt(t.trim())); else if (k && !q[k]) q[k] = pt(t.trim()); } return out; };
  function book(file) {
    const xml = read(file), l = new Map(); for (const [, a, j, r] of xml.matchAll(/<QuestInfo ([^>]*)>\s*<Job ([^>]*)>\s*<Reward ([^>]*)>/g)) {
      const q = attrs(a), J = attrs(j), R = attrs(r), gifts = [1, 2, 3].filter(n => R['RewardItemCat' + n] >= 0 && R['RewardItemCount' + n] > 0).map(n => ({ id: id(R['RewardItemCat' + n], R['RewardItemIndex' + n]), lv: R['RewardItemLevel' + n], n: R['RewardItemCount' + n] }));
      l.set(q.Index, { i: q.Index, name: pt(String(q.Name)), day: q.Day ?? 0, ch: J.Chapter, start: J.StartType, from: J.StartSubType, min: J.MinLevel, max: J.MaxLevel ?? Infinity, cycle: J.RepeatCycle, prior: J.Priority, gens: J.GensCheck, fee: J.Zen ?? 0, fits: CLASSES.map(k => J[k] ?? 0),
        kind: R.QuestKind, a: R.QuestType, b: R.QuestSubType, need: R.TargetCount, mob: R.MonsterClass, rate: R.DropRate, gate: R.GateNumber, map: R.MapNumber, x: R.CoordinateX, y: R.CoordinateY, exp: R.RewardExp * PRIZE, zen: R.RewardZen * PRIZE, gensPoint: R.RewardGensPoint ?? 0, gifts });
    }
    if (l.size !== [...xml.matchAll(/<QuestInfo /g)].length) throw new Error(file + ' fora do esperado'); return new Map([...l].sort((a, b) => a[0] - b[0]));
  }
  const main = book('Quests/MuQuest.xml'), guide = book('Quests/GuideQuest.xml'), talk = says('muqueststring(kor).txt'), chapters = text('guidequeststring(kor).txt').filter(r => +r[3] === -1).map(r => pt(r[1])), quitting = f => /AllowGiveUp="1"/.test(read(f));
  if (main.size !== 484 || guide.size !== 186 || !quitting('Quests/MuQuest.xml') || !quitting('Quests/GuideQuest.xml')) throw new Error('Missões fora do esperado');
  const seats = [...read('Quests/MuQuestNPCMove.xml').matchAll(/<NPC ([^>]*)>/g)].map(m => attrs(m[1])), givers = new Set([...main.values()].filter(q => q.start === 2).map(q => q.from));
  const nameOf = i => items.defs.get(i)?.name ?? '', prey = n => monsters.get(n) ?? '';

  // Linha do objetivo, com os textos 5436 a 5446 do cliente.
  function goal(q) {
    const map = maps.about(q.map).name; switch (q.kind) {
      case ITEM: return nameOf(id(q.a, q.b)); case HUNT: return prey(q.a); case LEVEL: return `Chegar ao nível ${q.a}`; case CLASSIC: return `Concluir a ${{ 1: '1ª', 2: '2ª', 6: '3ª' }[q.a] ?? ''} missão de evolução`; case REACH: return `Ir a ${map} (${q.x}, ${q.y})`; case TALK: return 'Falar com o NPC';
      case MAP: return `Vencer monstros em ${map}`; case EV.ccWin: return 'Vencer o Chaos Castle'; case EV.ccUser: return 'Vencer pessoas no Chaos Castle'; case EV.bcWin: return 'Vencer o Blood Castle'; case EV.bcDoor: return 'Destruir o portão do Blood Castle'; case EV.dsWin: return 'Terminar o Devil Square'; case EV.dsScore: return 'Pontos no Devil Square'; case EV.ccMonster: return 'Vencer monstros no Chaos Castle';
    } throw new Error(`Missão ${q.i}: tipo ${q.kind}`);
  }
  // Quanto falta mostrar: nível, chegada e conversa não têm contagem.
  const counted = q => q.need > 0 && ![LEVEL, REACH, TALK, CLASSIC].includes(q.kind);
  const prizes = q => [...(q.exp > 0 ? [`Experiência: ${q.exp.toLocaleString('pt-BR')}`] : []), ...(q.zen > 0 ? [`Zen: ${q.zen.toLocaleString('pt-BR')}`] : []), ...(q.gensPoint > 0 ? [`Contribuição da Gens: ${q.gensPoint}`] : []), ...q.gifts.map(g => `${nameOf(g.id)}${g.lv ? ' +' + g.lv : ''} x${g.n}`)];
  const face = q => ({ i: q.i, ch: q.ch, name: q.name, min: q.min, goal: goal(q), need: counted(q) ? q.need : 0, gifts: prizes(q), go: q.gate > 0 });
  // O que a página recebe uma vez só. Aba: 2 aprendizado, 3 com prêmio, 4 repetível (as abas do cliente).
  const catalog = { chapters, guide: [...guide.values()].map(q => ({ ...face(q), fits: q.fits })), main: [...main.values()].map(q => ({ ...face(q), tab: q.cycle ? 4 : GROUPS[q.ch] === undefined ? 3 : 2, npc: q.start === 2 ? q.from : 0, fee: q.fee, say: talk.get(q.i) ?? { title: q.name, talk: [q.name], wait: '', prize: '', diary: '' } })) };

  // ---- estado
  const of = (c, i) => c.mq?.[i], put = (c, i) => { (c.mq ??= {})[i] = { s: ACTIVE, n: 0, d: now() }; }, active = c => Object.keys(c.mq ?? {}).map(Number).filter(i => main.has(i) && c.mq[i].s === ACTIVE).map(i => main.get(i));
  const running = (c, ch) => active(c).find(q => q.ch === ch), stock = (c, i) => { const d = items.defs.get(i); return Object.entries(c.items ?? {}).reduce((n, [p, it]) => n + (isBag(+p) && it.id === i ? d?.stack ? it.dur : 1 : 0), 0); };
  const gens = c => c.gens?.side ?? 0;
  function count(c, q, st) { if (q.kind === ITEM) st.n = stock(c, id(q.a, q.b)); else if (q.kind === LEVEL) st.n = total(c); return st.n; }
  function ready(c, q, st = of(c, q.i)) { const n = count(c, q, st); return q.kind === LEVEL ? n >= q.a : n !== 0 && n >= q.need; }
  function fits(c, q, when = now()) {
    const lv = total(c); if (lv < q.min || lv > q.max || !q.fits[c.cls] || q.gens !== KEEP && gens(c) !== q.gens) return false;
    if (q.day && new Date(when).getDay() + 1 !== q.day) return false; return q.prior === KEEP || of(c, q.prior)?.s === DONE;
  }
  // As que começam sozinhas ao chegar ao nível.
  function begin(p) { const c = p.char, l = []; for (const q of main.values()) if (q.start === 1 && total(c) >= q.from && !of(c, q.i) && fits(c, q) && !running(c, q.ch)) { put(c, q.i); l.push(q); } for (const q of l) tell(p, `Nova missão: ${q.name}`); return l.length > 0; }
  function renew(c) { let any = false; for (const i of Object.keys(c.mq ?? {})) { const st = c.mq[i], q = main.get(+i); if (st.s === DONE && (!q || q.cycle && int((now() - st.d) / DAY) >= q.cycle)) { delete c.mq[i]; any = true; } } return any; }
  function show(p, only) { const c = p.char, g = c.gq, o = { k: 'mq', l: active(c).map(q => { const st = of(c, q.i), done = ready(c, q, st); return [q.i, counted(q) ? Math.min(st.n, q.need) : 0, done ? 1 : 0]; }), g: g && guide.has(g.i) ? [g.i, g.n, g.s] : null }, key = JSON.stringify(o); if (only && key === p.mqKey) return; p.mqKey = key; send(p, o); }
  function enter(p) { renew(p.char); begin(p); next(p.char); check(p); show(p); }

  // ---- missão guia: uma de cada vez, na ordem
  const allowed = (c, q) => { const f = q.fits[c.cls]; return !!f && (f === 1 || evoOf(c) - 1 >= f - 1); };
  function next(c) { const g = c.gq; if (g && g.s !== OVER && guide.has(g.i)) return false; for (const q of guide.values()) if (q.i > (g?.i ?? 0) && allowed(c, q)) { c.gq = { i: q.i, n: 0, s: ACTIVE }; return true; } return false; }
  // Objetivos que dependem só da pessoa: nível, itens e missão de evolução.
  function check(p) { const c = p.char, g = c.gq, q = g && guide.get(g.i); if (!q || g.s === OVER || ![ITEM, LEVEL, CLASSIC].includes(q.kind)) return false; const was = `${g.n},${g.s}`; let ok; if (q.kind === ITEM) { g.n = Math.min(q.need, stock(c, id(q.a, q.b))); ok = g.n >= q.need; } else if (q.kind === LEVEL) ok = total(c) >= q.a; else ok = c.quest?.s?.[q.a] === DONE; g.s = ok ? READY : ACTIVE; return was !== `${g.n},${g.s}`; }

  // ---- avanço
  const sameTier = (c, q) => { const ev = q.kind === EV.bcWin || q.kind === EV.bcDoor ? 1 : q.kind === EV.dsWin || q.kind === EV.dsScore ? 2 : 0, lv = total(c); if (!ev) return lv >= q.min && lv <= q.max; const at = (a, b) => events.conf[ev].levels.findIndex(([x, y]) => a >= x && b <= y); return at(q.min, q.max) === at(lv, lv); };
  function step(p, kind, n = 0) {
    const c = p.char; let any = false; for (const q of active(c)) {
      const st = of(c, q.i); if (q.kind !== kind) continue; if (kind === HUNT || kind === MAP) { if (st.n >= q.need || (kind === HUNT ? q.a : q.map) !== n) continue; st.n++; }
      else if (kind === REACH) { if (st.n || q.map !== p.zone.n || q.x !== p.x || q.y !== p.y) continue; st.n = 1; } else if (kind === TALK) { if (st.n || !(q.ch <= 2 ? [SOLDIER] : q.ch === 3 ? [719, 233] : q.ch === 4 ? [720, 237] : [q.from]).includes(n)) continue; st.n = 1; }
      else { if (st.n >= q.need || !sameTier(c, q)) continue; st.n = Math.min(q.need, st.n + (kind === EV.dsScore ? n : 1)); }
      any = true; if (counted(q)) tell(p, `${q.name}: ${goal(q)} ${st.n}/${q.need}`); if (st.n >= q.need) tell(p, `Objetivo cumprido: ${q.name}`);
    } return any;
  }
  const crew = p => p.party ? p.party.list.filter(o => o.zone === p.zone && !o.dead && int(Math.hypot(o.x - p.x, o.y - p.y)) <= NEAR) : [p];
  // Morte de um monstro: vale para o grupo por perto.
  function slain(top, m) {
    const n = m.type - 256; for (const p of crew(top)) { let any = step(p, HUNT, n); any = step(p, MAP, m.zone.n) || any; const g = p.char.gq, q = g && guide.get(g.i); if (q && g.s === ACTIVE && q.kind === HUNT && q.a === n) { if (++g.n >= q.need) { g.s = READY; tell(p, `Missão guia cumprida: ${q.name}`); } any = true; } if (any) show(p); }
  }
  // Item que o monstro deixa para a missão, no lugar do resto.
  function drop(top, m) { for (const q of active(top.char)) if (q.kind === ITEM && q.mob === m.type - 256 && (q.map === -1 || q.map === m.zone.n) && roll(10000) + 1 <= q.rate) return { it: items.make({ Cat: q.a, Index: q.b, Level: 0 }), owner: top.char }; return null; }
  const quarry = new Set([...main.values()].filter(q => q.kind === ITEM && q.mob !== -1).map(q => id(q.a, q.b)));
  const wants = (c, it) => !quarry.has(it.id) || active(c).some(q => q.kind === ITEM && id(q.a, q.b) === it.id && stock(c, it.id) < q.need);
  // A cada segundo: nível, itens e missão de evolução; a cada minuto, as que podem ser repetidas (gObjSecondProc).
  function pulse(p, t = now()) { if (t - (p.mqAt ?? 0) >= 60000) { p.mqAt = t; renew(p.char); } begin(p); next(p.char); check(p); show(p, true); }
  function arrived(p) { let any = step(p, REACH); const g = p.char.gq, q = g && guide.get(g.i); if (q && g.s === ACTIVE && q.kind === REACH && q.map === p.zone.n && q.x === p.x && q.y === p.y) { g.s = READY; any = true; tell(p, `Missão guia cumprida: ${q.name}`); } if (any) { show(p); save(); } return any; }
  const event = (p, kind, n = 0) => { if (step(p, kind, n)) { show(p); save(); } };

  // ---- prêmio
  // 0 entregue, 1 zen demais, 2 sem espaço. Os itens precisam caber todos juntos.
  function reward(p, q) {
    const c = p.char, make = (g, dur) => { const it = items.make({ Cat: int(g.id / 512), Index: g.id % 512, Level: g.lv }); if (dur) it.dur = dur; return birth(it); }, bag = { ...c, items: { ...c.items }, muun: { ...c.muun } }, l = [];
    for (const g of q.gifts) { const cap = items.defs.get(g.id)?.stack; if (cap) { for (let left = g.n; left > 0; left -= cap) l.push(make(g, Math.min(left, cap))); } else for (let k = 0; k < g.n; k++) l.push(make(g)); }
    for (const it of l) if (!collect.is(it.id) && items.put(bag, { ...it }) < 0) return 2; if (q.zen > 0 && (c.zen ?? 0) + q.zen > MAX_ZEN) return 1;
    if (q.zen > 0) c.zen = (c.zen ?? 0) + q.zen; for (const it of l) if (collect.is(it.id)) collect.put(p, it); else items.put(c, it); if (q.exp > 0) learn(p, q.exp); if (q.gensPoint > 0) contribute(p, q.gensPoint); purse(p); return 0;
  }
  const WHY = { 1: 'Você não pode carregar mais zen.', 2: 'Não há espaço no inventário para os prêmios.' };
  function pay(c, q) { let left = q.need; const i = id(q.a, q.b), stack = items.defs.get(i)?.stack; for (const [p, it] of Object.entries(c.items)) { if (left <= 0) break; if (!isBag(+p) || it.id !== i) continue; if (stack && it.dur > left) { it.dur -= left; left = 0; } else { left -= stack ? it.dur : 1; delete c.items[p]; } } }

  // ---- conversa
  // Uma missão por capítulo: a ativa daquele NPC ou a primeira que a pessoa pode aceitar.
  function offers(c, npc) { const l = []; let last = -1; for (const q of main.values()) { if (q.start !== 2 || q.from !== npc) continue; const st = of(c, q.i); if (st ? st.s !== ACTIVE : !fits(c, q)) continue; if (q.ch === last) continue; const run = running(c, q.ch); if (run && run.i !== q.i) continue; l.push([q.i, st ? ready(c, q, st) ? 2 : 1 : 0]); last = q.ch; } return l; }
  const list = p => { const t = p.giver; send(p, { k: 'mqnpc', npc: t.npc, name: prey(t.npc), help: t.npc === SOLDIER, gens: t.npc === 543 || t.npc === 544 || undefined, shop: !!items.shops.get(t.npc)?.length, l: offers(p.char, t.npc) }); };
  // Devolve true se o NPC cuida de missões. O avanço de "falar" vale para qualquer NPC.
  function speak(p, body) { const npc = body.type - 256; if (step(p, TALK, npc)) { show(p); save(); } if (!givers.has(npc)) return false; p.giver = { npc, body }; list(p); return true; }
  const facing = (p, npc) => p.giver?.npc === npc && near(p, p.giver.body);
  function accept(p, i) {
    const c = p.char, q = main.get(i); if (!q || q.start !== 2 || of(c, i) || !fits(c, q) || running(c, q.ch) || !facing(p, q.from)) return false; if ((c.zen ?? 0) < q.fee) return tell(p, 'Zen insuficiente.'), false;
    c.zen = (c.zen ?? 0) - q.fee; put(c, i); if (q.fee) purse(p); tell(p, `Missão aceita: ${q.name}`); show(p); if (p.giver) list(p); save(); return true;
  }
  function finish(p, i) {
    const c = p.char, q = main.get(i), st = q && of(c, i); if (!st || st.s !== ACTIVE || q.start === 2 && !facing(p, q.from)) return false; if (!ready(c, q, st)) return tell(p, 'A missão ainda não foi cumprida.'), false;
    const why = reward(p, q); if (why) return tell(p, WHY[why]), false; if (q.kind === ITEM) { pay(c, q); purse(p); } if (q.cycle === KEEP) delete c.mq[i]; else Object.assign(st, { s: DONE, d: now() });
    tell(p, `Missão concluída: ${q.name}`); begin(p); check(p); show(p); if (p.giver) list(p); save(); return true;
  }
  function quit(p, i) { const c = p.char, q = main.get(i), st = q && of(c, i); if (!st || st.s !== ACTIVE) return false; if (q.cycle === KEEP) delete c.mq[i]; else Object.assign(st, { s: GIVEN_UP, d: now() }); tell(p, `Você desistiu da missão ${q.name}.`); begin(p); show(p); save(); return true; }
  const betray = p => { for (const q of active(p.char)) if (q.gens === 1 || q.gens === 2) quit(p, q.i); }; // quem sai do Gens larga as missões dele
  // Vai ao ponto da missão como o cliente original (main.exe ACCBE5 e AD13ED): no mesmo mapa, anda de onde está; em outro mapa ou sem caminho, passa pelo portão e anda dali.
  function go(p, q) {
    const g = maps.gates.get(q.gate); if (!g || p.zone.event || p.duel) return tell(p, 'Não é possível ir agora.');
    if (p.zone.n === q.map && q.x > 0 && q.y > 0) { if (p.x === q.x && p.y === q.y) return void (arrived(p) || tell(p, 'Você já está no lugar da missão.')); if (roam(p, q.x, q.y)) return; }
    if (total(p.char) < g.level) return tell(p, `É preciso ter nível ${g.level} para ir a ${maps.about(q.map).name}.`); p.bound = q.x > 0 && q.y > 0 ? { map: q.map, x: q.x, y: q.y } : null; travel(p, spot(q.gate));
  }
  // Com o objetivo cumprido, volta ao NPC que deu a missão.
  function back(p, q) {
    if (p.zone.event || p.duel) return tell(p, 'Não é possível ir agora.'); for (const s of seats) {
      if (s.Type !== q.from || !s[CLASSES[p.char.cls]]) continue; if (s.Type === ZYRO && zyro()?.map !== s.MapNumber) continue; if (!maps.has(s.MapNumber)) continue; const w = maps.world(s.MapNumber);
      for (let k = 0; k < 100; k++) { const x = s.StartX + (s.EndX > s.StartX ? roll(s.EndX - s.StartX) : 0), y = s.StartY + (s.EndY > s.StartY ? roll(s.EndY - s.StartY) : 0); if (!(w.attr(x, y) & 12)) return travel(p, { map: s.MapNumber, x, y }); }
    } tell(p, 'Não foi possível achar o NPC desta missão agora.');
  }
  // Ajuda do soldado: ataque e defesa, até o nível 220 e antes da 3ª classe.
  function help(p) { const c = p.char, lv = c.level; if (!facing(p, SOLDIER)) return; if (lv > 220 || evoOf(c) >= 3) return tell(p, 'A ajuda do soldado é para quem está até o nível 220 e antes da 3ª classe.'); const [atk, def] = lv <= 180 ? [int(lv / 3) + 45, int(lv / 5) + 50] : [105, 86]; buffs().give(p, BUFF, int((lv / 6 + 30) * 60), { atk, def }, { power: atk }); }

  // A missão de evolução em andamento ou a próxima, para a aba da janela.
  function job(c) {
    const Q = classic(), q = Q.list.find(q => Q.state(c, q.i) === 1) ?? Q.list.find(q => Q.state(c, q.i) !== DONE && Q.jobs(c, q).length && q.says[c.cls]); if (!q) return {};
    const s = Q.state(c, q.i); return { title: q.name, npc: prey(q.npc), s, l: s === 1 ? Q.jobs(c, q).map(j => ({ need: j.need, have: Math.min(j.need, Q.have(c, q, j)), name: j.type === 1 ? nameOf(j.id) + (j.lv ? ' +' + j.lv : '') : prey(j.id), ...(j.type === 1 && { it: items.view({ id: j.id, lv: j.lv, skill: 0, luck: 0, opt: 0, dur: 1 }) }) })) : [] };
  }
  function claim(p) { const c = p.char, g = c.gq, q = g && guide.get(g.i); if (!q) return; check(p); if (g.s !== READY) return tell(p, 'A missão guia ainda não foi cumprida.'); const why = reward(p, q); if (why) return tell(p, WHY[why]); if (q.kind === ITEM) { pay(c, q); purse(p); } g.s = OVER; next(c); check(p); show(p); save(); }
  function skip(p, whole) { const c = p.char, g = c.gq, q = g && guide.get(g.i); if (!q || g.s !== ACTIVE) return; if (whole) for (const o of guide.values()) if (o.ch === q.ch) g.i = o.i; g.s = OVER; next(c); check(p); show(p); save(); }
  function ask(p, d) {
    const q = main.get(d.i), g = p.char.gq && guide.get(p.char.gq.i), st = q && of(p.char, q.i); if (d.op === 'yes') return void accept(p, d.i); if (d.op === 'done') return void finish(p, d.i); if (d.op === 'quit') return void quit(p, d.i); if (d.op === 'help') return help(p); if (d.op === 'bye') { p.giver = null; return; } if (d.op === 'shop') return p.giver && near(p, p.giver.body) ? shop(p, p.giver.body) : undefined;
    if (d.op === 'go') { if (st?.s !== ACTIVE) return; return ready(p.char, q, st) && q.start === 2 ? back(p, q) : go(p, q); } if (d.op === 'all') return show(p); if (d.op === 'job') return send(p, { k: 'mqjob', ...job(p.char) }); if (d.op === 'days') return send(p, { k: 'mqdays', l: events.info(p).map(e => [e.name, e.used, e.limit]) }); if (d.op === 'gclaim') return claim(p); if (d.op === 'gskip') return skip(p, d.all === true); if (d.op === 'ggo' && g && p.char.gq.s === ACTIVE) return go(p, g);
  }
  return { betray, main, guide, catalog, givers, enter, pulse, arrived, slain, drop, wants, event, speak, ask, show, offers, fits, ready, of, renew, accept, finish, quit, claim, skip, facing, reward, seats, active, goal, counted };
}
