// Chefes com hora ou etapa: Selupan (ninho de Raklion), Maya e Nightmare (Kanturu), Medusa e o ataque a Loren Deep.
// Números de Events/Raklion, Events/Kanturu, Events/LorenDeep.xml, MonsterSpawn_Group.xml e Monsters/AI; a ordem das etapas, de Raklion*.cpp, Kanturu*.cpp e CastleDeepEvent.cpp.
import fs from 'node:fs';
import path from 'node:path';
const rand = n => Math.floor(Math.random() * n), pick = l => l[rand(l.length)], id = (g, i) => g * 512 + i, SEC = 1000, MIN = 60 * SEC;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2].trim()) ? +m[2] : m[2]]));
export const NEST = 58, FIELD = 57, TOWER = 39, RUINS = 38, SWAMP = 56, PASS_MAP = 30, SELUPAN = 459, MAYA = 364, NIGHTMARE = 361, MACHINE = 367, MOON = id(13, 38);
const EGGS = new Set([460, 461, 462]), SEATS = 15; // KanturuBattleUserMng
const MOVES = { first: 37, poison: 34, storm: 35, strike: 36, call: 38, heal: 39, freeze: 40, warp: 41, wall: 42, rage: 43 }; // unidades de Monster_Skill.xml do 459
const BASE = ['poison', 'storm', 'strike', 'warp'], PLANS = [BASE, [...BASE, 'freeze'], [...BASE, 'freeze'], [...BASE, 'freeze', 'heal'], [...BASE, 'freeze', 'heal', 'call'], [...BASE, 'freeze', 'heal', 'call'], [...BASE, 'freeze', 'heal', 'call', 'wall']], RAGE = [0, 1, 2, 2, 3, 4, 4];
const DOOR = { maya: 133, nightmare: 134, tower: 135, out: 136, lost: 137, nest: 287 };
const PHASES = [[60, 40, 0, 80, [79, 100]], [40, 60, 0, 50, [78, 124]], [30, 30, 40, 20, [78, 141]], [30, 20, 50, 0, null]]; // elementos 73 a 76 e passagens 5 dos autômatos 8, 9 e 12

export function loadRaids(dataDir, h) { // h: o mesmo dos eventos, com spells(), zone(n), refuse e buffs
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0])), { players, maps } = h;
  const all = t => { for (const p of players.values()) h.send(p, { k: 'info', text: t }); }, inMap = n => [...players.values()].filter(p => p.zone.n === n && !p.zone.event), alive = n => inMap(n).filter(p => !p.dead && !p.travel);
  const say = (l, t) => { for (const p of l) h.send(p, { k: 'info', text: t }); }, mins = ms => Math.max(1, Math.ceil(ms / MIN));
  const put = (z, a, more = {}) => { const at = !more.still && z.world.attr(a.StartX, a.StartY) & 13 ? z.mobs.free(a.StartX - 3, a.StartY - 3, 7, 7) : [a.StartX, a.StartY]; if (!at) return null; const m = z.mobs.spawn(a.Index, ...at, a.Dir ?? -1, a.Distance ?? 0, { once: true, ...more }); h.born(z, m); return m; };
  const clean = (z, l) => { for (const m of l.splice(0)) if (m && !m.dead) h.vanish(z, m); }, some = l => l.some(m => !m.dead), clock = (list, now) => { let best = Infinity; for (const a of list) { const d = new Date(now); d.setHours(a.Hour, a.Minute, 0, 0); if (+d <= now) d.setDate(d.getDate() + 1); best = Math.min(best, +d); } return best; };

  // ---- Raklion: os quinze ovos chamam a Selupan; cinco minutos depois a porta fecha
  const RX = read('Events/Raklion/RaklionHatchery.xml'), rt = rows(RX, 'Time')[0], cut = Object.values(rows(RX, 'SkillPatterns')[0]), crew = rows(read('Events/Raklion/RaklionHatchery_Monsters.xml'), 'Monster');
  const nest = { state: 'idle', eggs: [], boss: null, crew: [], until: 0, act: 0, plan: -1 };
  const hatch = z => { nest.eggs = crew.filter(a => a.Group === 1).map(a => put(z, a, { still: true })).filter(Boolean); }, callUp = z => { for (const [i, a] of crew.filter(a => a.Group === 2).entries()) if (!nest.crew[i] || nest.crew[i].dead) nest.crew[i] = put(z, a); };
  const shut = () => ['closed', 'rest'].includes(nest.state);
  function brood(now) {
    const z = h.zone(NEST), b = nest.boss, prey = () => b.prey && !b.prey.dead && b.prey.zone === z ? b.prey : alive(NEST).filter(p => Math.hypot(p.x - b.x, p.y - b.y) <= b.sees).sort((p, q) => Math.hypot(p.x - b.x, p.y - b.y) - Math.hypot(q.x - b.x, q.y - b.y))[0];
    if (nest.state === 'idle') { if (!nest.eggs.length) hatch(z); else if (!some(nest.eggs)) { nest.state = 'call'; nest.until = now + rt.BossAppearance * SEC; } return; }
    if (nest.state === 'call') { if (now < nest.until) return; nest.boss = put(z, crew.find(a => a.Group === 0), { act: () => true }); nest.state = 'fight'; nest.until = now + rt.BossZoneClose * SEC; nest.plan = -1; nest.act = now + rt.SelupanSkillHitDelay; const t = `A Selupan apareceu. O portão do ninho fecha em ${mins(rt.BossZoneClose * SEC)} minutos.`; return say([...inMap(NEST), ...inMap(FIELD)], t); }
    if (nest.state === 'rest') { if (now < nest.until) return; clean(z, nest.crew); nest.eggs = []; nest.boss = null; nest.state = 'idle'; hatch(z); return say([...inMap(NEST), ...inMap(FIELD)], 'O portão do ninho está aberto.'); }
    if (b.dead || nest.state === 'closed' && !alive(NEST).length) { if (!b.dead) h.vanish(z, b); clean(z, nest.crew); nest.state = 'rest'; nest.until = now + (rt.EventStartBaseHour * 60 + rand(rt.EventStartAddHour * 60 + 1)) * MIN; return say([...inMap(NEST), ...inMap(FIELD)], `O portão do ninho abre em ${mins(nest.until - now)} minutos.`); }
    if (nest.state === 'fight' && now >= nest.until) { nest.state = 'closed'; say([...inMap(NEST), ...inMap(FIELD)], 'O portão do ninho fechou.'); }
    if (now < nest.act || b.hold > now) return; nest.act = now + rt.SelupanSkillHitDelay; const spells = h.spells(), p = prey();
    if (nest.plan < 0) { nest.plan = 0; return spells.cast(b, p ?? b, MOVES.first); }
    const life = b.hp * 100 / b.max; let n = cut.findIndex(v => life > v); if (n < 0) n = cut.length;
    if (n !== nest.plan) { nest.plan = n; b.rage = RAGE[n] * 300; b.fury = RAGE[n] ? Infinity : 0; if (RAGE[n]) { spells.cast(b, b, MOVES.rage); b.rage = RAGE[n] * 300; b.fury = Infinity; return; } }
    const move = pick(PLANS[n]); if (move === 'call') { spells.cast(b, b, MOVES.call); return callUp(z); } if (['heal', 'wall'].includes(move)) return spells.cast(b, b, MOVES[move]); if (!p) return; b.prey ??= p; b.count = 30; spells.cast(b, p, MOVES[move]);
  }

  // ---- Kanturu. Cada etapa dura o tempo do XML; a batalha segue para a próxima quando os monstros caem.
  const KX = read('Events/Kanturu/KanturuEvent.xml'), part = n => new RegExp(`<${n}[^>]*>([\\s\\S]*?)</${n}>`).exec(KX)[1], times = n => rows(part(n), 'Cycle').map(a => a.Time * SEC), horde = rows(read('Events/Kanturu/KanturuEvent_Monster.xml'), 'Monster');
  const TS = times('BattleStandBy'), TM = times('BattleOfMaya'), TN = times('BattleOfNightMare'), TT = times('TowerOfRefinement'), LIMIT = rows(part('BattleOfMaya'), 'Battle').map(a => a.Time * SEC), ICE = attrs(/<BattleOfMaya[^>]*>/.exec(KX)[0]).IceStormCastRate;
  const HANDS = { left: [362, 202, 83], right: [363, 189, 82] }, STEPS = [
    ['wait', TS[1]], ['soon', TS[2]], ['door1', TM[1], 1], ['calm1', TM[2]], ['horde1', LIMIT[0]], ['hand1', 0], ['end1', TM[5]], ['next1', TM[6]], ['door2', TM[7], 1], ['horde2', LIMIT[1]], ['hand2', 0], ['end2', TM[10]], ['next2', TM[11]], ['door3', TM[12], 1], ['horde3', LIMIT[2]], ['hands', 0], ['end3', TM[15]], ['won', TM[16]], ['next3', TM[17]],
    ['fall', TN[1]], ['wake', TN[2]], ['nightmare', TN[3]], ['dawn', TN[4]], ['tower', TT[1], 1], ['seal', TT[2], 1], ['closing', TT[3]], ['leave', TT[4]]], AT = Object.fromEntries(STEPS.map((s, i) => [s[0], i]));
  const K = { step: 0, until: 0, limit: 0, mobs: [], hands: [], maya: null, boss: null, shower: 0, phase: 0, told: '' }, world = f => { const b = fs.readFileSync(path.join(dataDir, 'Map/Terrains', f)); return b; }, OPEN = world('39_KanturuBoss_Open.att'), CLOSE = world('39_KanturuBoss_Close.att');
  // O que muda no chão quando a Torre abre, em faixas para a página.
  const strips = []; for (let y = 0; y < 256; y++) for (let x = 0; x < 256; x++) { const k = 3 + y * 256 + x, d = OPEN[k] ^ CLOSE[k]; for (let bit = 1; bit < 256; bit <<= 1) if (d & bit) { const l = strips.at(-1); if (l && l[3] === y && l[2] === x - 1 && l[4] === bit && l[5] === (OPEN[k] & bit ? 1 : 0)) l[2] = x; else strips.push([x, y, x, y, bit, OPEN[k] & bit ? 1 : 0]); } }
  const lay = open => { (open ? OPEN : CLOSE).copy(h.zone(TOWER).world.att, 0); for (const p of inMap(TOWER)) ground(p); }, isTower = () => K.step >= AT.tower, ground = p => h.send(p, { k: 'areas', l: strips.map(([a, b, c, d, bit, on]) => [a, b, c, d, bit, isTower() ? on : 1 - on]) });
  const tell = t => say(inMap(TOWER), t), throwOut = g => { for (const p of inMap(TOWER)) if (!p.dead) h.travel(p, g); }, name = () => STEPS[K.step][0], permit = () => !!STEPS[K.step][2];
  const spawnGroup = g => { const z = h.zone(TOWER); for (const a of horde) if (a.Group === g && a.Index !== MAYA) K.mobs.push(put(z, a)); };
  function go(n, now) {
    K.step = AT[n]; const s = STEPS[K.step], z = () => h.zone(TOWER); K.until = s[1] ? now + s[1] : 0; if (n.startsWith('horde')) K.limit = K.until;
    if (n === 'wait') { clean(z(), K.mobs); clean(z(), K.hands); if (K.maya) h.vanish(z(), K.maya); if (K.boss && !K.boss.dead) h.vanish(z(), K.boss); K.maya = K.boss = null; lay(false); }
    if (n === 'soon') say([...inMap(37), ...inMap(RUINS), ...inMap(TOWER)], 'A máquina do portal de Kanturu abre em 1 minuto.');
    if (n === 'door2' || n === 'door3') tell('A próxima batalha começa em 1 minuto.');
    if (n === 'horde1' || n === 'horde2' || n === 'horde3') { K.maya ??= put(z(), horde.find(a => a.Index === MAYA), { still: true, shut: true, dir: 3 }); spawnGroup(n === 'horde3' ? 1 : 0); }
    if (n === 'hand1' || n === 'hand2' || n === 'hands') { K.until = K.limit; K.shower = now + 20 * SEC; K.hands = (n === 'hand1' ? ['left'] : n === 'hand2' ? ['right'] : ['left', 'right']).map(k => { const [i, x, y] = HANDS[k], m = put(z(), { Index: i, StartX: x, StartY: y, Dir: 2 }, { shield: now + 3 * SEC, born: now, pace: 2000, act: p => { if (now2(m) > 60 && rand(2)) h.spells().use(m, p, 2); else h.spells().use(m, p, 0); return true; } }); return m; }); }
    if (n === 'won') tell('Vença o Nightmare que controla a Maya para entrar na Torre do Refino.');
    if (n === 'fall') { if (K.maya) h.vanish(z(), K.maya); K.maya = null; throwOut(DOOR.nightmare); }
    if (n === 'nightmare') { K.phase = 0; spawnGroup(2); const m = K.boss = put(z(), { Index: NIGHTMARE, StartX: 78, StartY: 141, Dir: 2 }, { act: p => { const [a, b] = PHASES[K.phase], r = rand(100); return h.spells().use(m, p, r < a ? 0 : r < a + b ? 1 : 2); } }); }
    if (n === 'dawn') clean(z(), K.mobs);
    if (n === 'tower') { lay(true); tell('O Nightmare foi vencido. O caminho para a Torre do Refino está aberto.'); }
    if (n === 'seal') tell('O caminho da Torre do Refino será selado de novo.');
    if (n === 'closing') tell('A força do mal chega à Torre do Refino. Em breve todos voltam para a área segura das ruínas.');
    panel(now);
  }
  const now2 = m => (Date.now() - m.born) / SEC;
  function fail(now) { tell('O tempo da batalha se esgotou. Todos voltam para a área segura das ruínas.'); throwOut(DOOR.lost); go('wait', now); }
  const fighting = () => /^(horde|hand|nightmare)/.test(name());
  function panel(now) { const on = fighting(), d = { k: 'kanturu', info: on, users: inMap(TOWER).length, mobs: [...K.mobs, ...K.hands, K.boss].filter(m => m && !m.dead).length, ms: K.until - now }, t = `${on}${d.users}/${d.mobs}/${name()}`; if (t === K.told) return; K.told = t; for (const p of inMap(TOWER)) h.send(p, d); }
  function shake() { const m = K.maya; if (!m) return; for (const p of alive(TOWER)) { h.spells().cast(m, p, 26); const r = [9, 10, 11].map(i => p.char.items[i]).find(o => o?.id === MOON && o.dur > 0); if (!r && !p.dead) h.kill(p, m); } }
  let second = 0;
  function kanturu(now) {
    const n = name(); if (!K.until) go('wait', now); if (now >= second && now - second < SEC && !fighting()) return; const beat = now < second || now - second >= SEC; if (beat) second = now;
    if (fighting()) {
      if (beat) panel(now); if (!alive(TOWER).length && !inMap(TOWER).some(p => p.travel) || now >= K.until) return fail(now);
      if (n.startsWith('horde')) { if (beat && K.maya && rand(10000) <= ICE) for (const p of alive(TOWER)) h.spells().cast(K.maya, p, 25); if (!some(K.mobs)) { K.mobs = []; go({ horde1: 'hand1', horde2: 'hand2', horde3: 'hands' }[n], now); } return; }
      if (n.startsWith('hand')) { if (now >= K.shower) { K.shower = now + 20 * SEC; shake(); } if (!some(K.hands)) { K.hands = []; go({ hand1: 'end1', hand2: 'end2', hands: 'end3' }[n], now); } return; }
      const b = K.boss, [, , , low, to] = PHASES[K.phase]; if (b.dead) return go('dawn', now);
      if (to && b.hp * 100 / b.max <= low) { h.spells().use(b, b, 30); spawnGroup(6); b.shield = now + SEC; h.warpMob(b, ...to); b.prey = null; K.phase++; }
      return;
    }
    if (now < K.until) return; if (n === 'leave') { throwOut(DOOR.out); return go('wait', now); } if (n === 'dawn') return go('tower', now); go(STEPS[K.step + 1][0], now);
  }
  function why(p) {
    if (p.zone.n !== RUINS) return 'A entrada fica nas ruínas de Kanturu.'; const c = p.char, w = i => c.items[i]?.id, ring = i => w(10) === i || w(11) === i;
    if (isTower() && permit()) return ''; if (!permit()) return 'A entrada está fechada agora.'; if (inMap(TOWER).length >= SEATS) return 'Já há quinze pessoas na batalha.';
    if (![9, 10, 11].some(i => w(i) === MOON && c.items[i].dur > 0)) return 'É preciso usar o Pingente da Pedra da Lua.'; const pets = Object.values(c.items).filter(o => o.on).map(o => o.id), mounted = i => w(8) === i || pets.includes(i);
    if (mounted(id(13, 2))) return 'Não se entra montado no Uniria.'; if ([10, 39, 40, 41].some(i => ring(id(13, i)))) return 'Não se entra com anel de transformação.'; return h.refuse(p, DOOR.maya);
  }
  const about = (p, now = Date.now()) => { const n = name(), many = inMap(TOWER).length, left = mins(K.until - now); let a, b = '', c = ''; if (isTower()) { a = 'O caminho para a Torre do Refino está aberto.'; b = permit() ? `Fecha em ${Math.ceil((K.until - now) / 3600000)} h.` : 'A Torre está sendo selada.'; } else if (n === 'nightmare' || n === 'fall' || n === 'wake') a = `${many} pessoas lutam contra o Nightmare.`; else if (n === 'wait' || n === 'soon') { a = 'A força do Nightmare invadiu a Torre.'; b = `A entrada reabre em ${left} min.`; } else { a = 'A batalha contra a Maya está em andamento.'; b = permit() ? 'A entrada está aberta.' : `${many} pessoas tentam abrir o caminho para a Torre.`; } c = isTower() ? '' : 'É preciso usar o Pingente da Pedra da Lua. No máximo quinze pessoas.'; return { k: 'kanturu', door: [a, b, c], can: permit() }; };
  const talk = (p, n) => { if (n.type - 256 !== MACHINE) return false; h.send(p, about(p)); return true; };
  const ask = (p, d) => { const near = [...p.zone.mobs.list].some(m => m.type - 256 === MACHINE && Math.hypot(m.x - p.x, m.y - p.y) <= 5); if (!near) return; if (!d.go) return h.send(p, about(p)); const no = why(p); if (no) return h.tell(p, no); h.send(p, { k: 'kanturu', shut: true }); h.travel(p, isTower() ? DOOR.tower : DOOR.maya); };

  // ---- Medusa: MonsterSpawn_Group.xml
  const gx = read(fs.existsSync(path.join(dataDir, 'Monsters/MonsterSpawn_Group.xml')) ? 'Monsters/MonsterSpawn_Group.xml' : 'Events/MonsterSpawn_Group.xml'), gs = rows(/<GroupSettings>([\s\S]*?)<\/GroupSettings>/.exec(gx)[1], 'Group')[0], areas = rows(gx, 'Area'), pack = rows(/<MonsterSettings>([\s\S]*?)<\/MonsterSettings>/.exec(gx)[1], 'Monster'), hours = rows(gx, 'Spawn');
  const medusa = { mobs: [], until: 0, at: gs.Enable ? clock(hours, Date.now()) : Infinity };
  function swamp(now = Date.now()) { const z = h.zone(gs.MapNumber); clean(z, medusa.mobs); const a = pick(areas); medusa.until = now + gs.Duration * MIN; for (const q of pack) for (let i = 0; i < q.Count; i++) { const at = z.mobs.free(a.StartX, a.StartY, a.EndX - a.StartX + 1, a.EndY - a.StartY + 1); if (!at) continue; const m = put(z, { Index: q.Index, StartX: at[0], StartY: at[1], Distance: q.MoveRange }, { hp: q.HP }); m.attack = { ...m.attack, min: q.DamageMin, max: q.DamageMax, defense: q.Defense, rate: q.AttackRate, block: q.DefenseRate }; m.told = q.Index === gs.BossMonsterIndex; medusa.mobs.push(m); } all('A Medusa e suas ajudantes invadiram o Pântano da Calmaria!'); }

  // ---- Loren Deep: três ondas em Loren, uma a cada dez minutos
  const LX = read('Events/LorenDeep.xml'), kinds = rows(/<AssaultTypeSettings>([\s\S]*?)<\/AssaultTypeSettings>/.exec(LX)[1], 'Assault'), waves = rows(/<AssaultGroupSettings>([\s\S]*?)<\/AssaultGroupSettings>/.exec(LX)[1], 'Assault'), force = rows(/<AssaultGroupMember>([\s\S]*?)<\/AssaultGroupMember>/.exec(LX)[1], 'Assault'), start = rows(LX, 'Start');
  const deep = { on: false, type: 0, left: [], mobs: [], end: 0, begin: 0, at: attrs(/<LorenDeepEvent[^>]*>/.exec(LX)[0]).Enable ? clock(start, Date.now()) : Infinity, warned: false };
  function loren(now = Date.now(), type = 0) { let r = rand(100); deep.type = type || (kinds.find(k => (r -= k.AppearanceRate) < 0) ?? kinds[0]).Type; clean(h.zone(PASS_MAP), deep.mobs); Object.assign(deep, { on: true, begin: now, end: 0, left: waves.filter(w => w.Type === deep.type) }); all('O ataque a Loren Deep começou!'); }
  function siege(now) { for (const w of deep.left.filter(w => now >= deep.begin + w.SpawnTime * MIN)) { deep.left.splice(deep.left.indexOf(w), 1); const z = h.zone(PASS_MAP); for (const q of force) if (q.Type === deep.type && q.MonsterGroup === w.MonsterGroup) for (let i = 0; i < q.MonsterCount; i++) { const at = z.mobs.free(q.StartX, q.StartY, +q.EndX - q.StartX, +q.EndY - q.StartY); if (at) deep.mobs.push(put(z, { Index: q.MonsterIndex, StartX: at[0], StartY: at[1], Distance: 30 }, { deep: true })); } } if (!deep.left.length && !deep.end) deep.end = now + 10 * MIN; if (deep.end && now >= deep.end) { deep.on = false; clean(h.zone(PASS_MAP), deep.mobs); all('O ataque a Loren Deep terminou. Obrigado por defender o continente.'); } }

  // Quem pode aparecer em cada mapa, para a página carregar os corpos de antemão.
  const cast = { [NEST]: crew.map(a => a.Index), [TOWER]: [...horde.map(a => a.Index), 361, 362, 363], [gs.MapNumber]: pack.map(q => q.Index) }, kinds2 = n => n === PASS_MAP ? deep.on ? force.filter(q => q.Type === deep.type).map(q => q.MonsterIndex) : [] : cast[n] ?? [];

  // ---- ganchos
  function slain(p, m) {
    const n = m.type - 256; if (n === SELUPAN && m === nest.boss) all(`${p.name} venceu a Selupan!`); if (EGGS.has(n) && m.zone.n === NEST) say(inMap(NEST), `Ovos restantes: ${nest.eggs.filter(e => !e.dead).length}`); if (m.told) all(`${p.name} venceu a Medusa!`);
    if (m.deep && [300, 301, 303].includes(n)) all(`${p.name} repeliu o ataque de ${m.zone.mobs.nameOf(n)} em Loren!`);
  }
  // Motivo para não entrar pelo chão ou pelo menu de mapas.
  const refuse = map => map === NEST && shut() ? 'O portão do ninho está fechado.' : map === TOWER ? 'A entrada é pela máquina do portal, nas ruínas de Kanturu.' : '';
  // Quem volta ao jogo não reaparece no meio de uma batalha.
  const home = n => n === TOWER ? DOOR.lost : n === NEST ? DOOR.nest : 0;
  const arrive = p => { if (p.zone.n === TOWER && !p.zone.event) { ground(p); K.told = ''; } else h.send(p, { k: 'kanturu', info: false }); };
  let last = 0;
  // A página troca a música nas batalhas do ninho da Selupan e de Kanturu.
  const mood = () => { for (const p of players.values()) { const n = p.zone.event ? 0 : p.zone.n, s = n === NEST && ['fight', 'closed'].includes(nest.state) ? 'luta' : n === TOWER && fighting() ? name().startsWith('nightmare') ? 'pesadelo' : 'luta' : ''; if ((p.mood ?? '') !== s) h.send(p, { k: 'mood', s: p.mood = s }); } };
  function tick(now) {
    if (now >= last && now - last < 250) return; last = now; mood(); if (nest.state !== 'idle' || inMap(NEST).length) brood(now); kanturu(now);
    if (now >= medusa.at) { medusa.at = clock(hours, now); if (h.live?.('medusa') ?? true) swamp(now); } if (medusa.until && now >= medusa.until) { medusa.until = 0; if (some(medusa.mobs)) all('A Medusa e suas ajudantes se foram.'); clean(h.zone(SWAMP), medusa.mobs); }
    const on = h.live?.('loren') ?? true; if (on && deep.at - now < 5 * MIN && !deep.warned) { deep.warned = true; all('O ataque a Loren Deep começa em 5 minutos.'); } if (now >= deep.at) { deep.at = clock(start, now); deep.warned = false; if (on) loren(now); } if (deep.on) siege(now);
  }
  // Para /eventinfo: quando cada um abre; 0, em curso ou aberto.
  const when = now => ({ medusa: medusa.until ? 0 : medusa.at, selupan: nest.state === 'rest' ? nest.until : 0, kanturu: name() === 'wait' && K.until > now ? K.until : 0, loren: deep.on ? 0 : deep.at });
  return { when, tick, slain, kinds: n => [...new Set(kinds2(n))], refuse, home, arrive, talk, ask, why, nest, K, name, go, medusa, deep, swamp, loren, spots: () => [NEST, TOWER, SWAMP, PASS_MAP], summon: m => m.type - 256 === SELUPAN && callUp(m.zone) };
}
