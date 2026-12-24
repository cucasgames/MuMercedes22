// Chefes de zona: Lord of Ferea (mapa 112), Nix (113) e God of Darkness (122). Regras de Ferea.cpp, NixiesLake.cpp e GodOfDarkness.cpp; números de Events/FereaBossZone.xml, NixiesBossZone.xml, GodOfDarkness.xml e Monsters/Skills.
// As magias destes chefes que o elemento só anuncia (tipos 30 a 32 e 36 a 38) acontecem aqui.
import fs from 'node:fs'; import path from 'node:path'; import { isBag } from '../web/rules.js';
const rand = n => Math.floor(Math.random() * n), pick = l => l[rand(l.length)], int = Math.trunc, SEC = 1000, HOUR = 3600 * SEC, id = (g, i) => g * 512 + i;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2].trim()) ? +m[2] : m[2]]));
export const FEREA = 112, NIXIES = 113, DARK = 122, LORD = 734, ORB = 735, GENERAL = 733, NIX = 746, STONE = 747, SWAMP = 790, WATER = 793, GOD = 794, SHARD = id(14, 390);
const inside = (p, [a, b, c, d]) => p.x >= a && p.x <= c && p.y >= b && p.y <= d, far = (a, b) => int(Math.hypot(a.x - b.x, a.y - b.y));
const F_ZONE = [20, 106, 48, 140], F_FRONT = [49, 119, 64, 126], F_DOOR = [[49, 121, 52, 124], [53, 120, 57, 125], [58, 120, 60, 124], [61, 119, 64, 126], [60, 125, 60, 125]], F_MOBS = [27, 115, 35, 125]; // Ferea.cpp
const N_ZONE = [14, 202, 47, 236], N_SAFE = [[21, 208, 39, 212], [18, 217, 44, 221], [23, 225, 36, 230]], N_MOBS = [21, 208, 36, 230]; // NixiesLake.cpp
const N_DOOR = [70, 218]; // NOSSO: o ponto em que o cliente pede a entrada não foi achado; aqui é a beira do lago mais perto da toca
const D_ZONE = [173, 7, 195, 30], D_HEAL = [175, 27], FREEZE = 146, ICE = 56, WEAK = 76, FRAIL = 77;

export function loadBosses(dataDir, h) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Events', f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0])), { players } = h;
  const inMap = n => [...players.values()].filter(p => p.zone.n === n && !p.zone.event && !p.travel), crowd = (n, zone) => inMap(n).filter(p => inside(p, zone)), living = l => l.filter(p => !p.dead);
  const say = (l, t) => { for (const p of l) h.send(p, { k: 'info', text: t }); }, all = t => say(players.values(), t), name = (z, n) => z.mobs.nameOf(n);
  const put = (z, n, x, y, dir, dist, more = {}) => { const at = !more.still && z.world.attr(x, y) & 13 ? z.mobs.free(x - 3, y - 3, 7, 7) : [x, y]; if (!at) return null; const m = z.mobs.spawn(n, ...at, dir, dist, { once: true, ...more }); h.born(z, m); return m; };
  const scatter = (z, n, [a, b, c, d], more) => { const at = z.mobs.free(a, b, c - a + 1, d - b + 1); return at && put(z, n, ...at, -1, 10, more); };
  const clean = l => { for (const m of l.splice(0)) if (m && !m.dead) h.vanish(m.zone, m); }, near = (m, l, r) => living(l).filter(p => far(p, m) <= r), life = m => m.hp / m.max * 100;
  // Marca no chão: 0 é perigo e 1 é abrigo. O original manda a posição (F9:10, 76:0B e 76:0C) e o cliente desenha o efeito.
  const mark = (n, l, ms, kind = 0) => { for (const p of inMap(n)) h.send(p, { k: 'marks', l: l.map(([x, y, r]) => [x, y, r, ms, kind]) }); };
  const hop = (m, x, y) => h.warpMob(m, x, y), beside = (z, x, y, r = 4) => z.mobs.free(x - r, y - r, 2 * r + 1, 2 * r + 1) ?? [x, y];
  const delay = n => { const e = h.spells().units.get(n)?.parts[0]?.n ?? 0; return e > 0 ? e : 0; };
  // Um golpe de mentira de magia: a ação aparece, o efeito vem depois.
  const show = (m, p, u) => h.spells().cast(m, p, u);

  // ---- Ferea: a esfera, os quatro bandos, o chefe, as minas e o rugido
  const FX = read('FereaBossZone.xml'), HEAL = rows(FX, 'HPRecovery')[0].Value, FS = rows(FX, 'Skills')[0], FT = rows(FX, 'RegenTime')[0], CUTS = rows(FX, 'Phase').map(a => a.Life).filter(v => v > 0), GROUPS = rows(FX, 'Group'), LIMIT = rows(FX, 'SummonMonsterInfo')[0].MaxMonster;
  const F = { state: 'wait', orb: null, boss: null, mobs: [], next: 0, wave: 0, mines: [], bury: 0, beat: 0, phase: 0, used: false, roar: null, tens: 9, alone: 0 };
  const fz = () => h.zone(FEREA), fPeople = () => crowd(FEREA, F_ZONE), outF = p => !inside(p, F_ZONE), doorBits = new Map();
  const areas = shut => F_DOOR.map(a => [...a, 4, shut ? 1 : 0]);
  function door(shut) { const w = fz().world; for (const [a, b, c, d] of F_DOOR) for (let y = b; y <= d; y++) for (let x = a; x <= c; x++) { const i = 3 + y * 256 + x; if (!doorBits.has(i)) doorBits.set(i, w.att[i] & 4); shut ? w.att[i] |= 4 : w.att[i] = w.att[i] & ~4 | doorBits.get(i); } F.shut = shut; for (const p of inMap(FEREA)) h.send(p, { k: 'areas', l: areas(shut) }); }
  function endF(ok, now) { clean(F.mobs); if (F.boss && !F.boss.dead) h.vanish(F.boss.zone, F.boss); if (F.orb && !F.orb.dead) h.vanish(F.orb.zone, F.orb); Object.assign(F, { state: 'wait', orb: null, boss: null, mines: [], roar: null, next: now + (ok ? (FT.SuccessStartBaseHour + rand(FT.SuccessStartAddHour)) * HOUR : FT.FailureStartMin * 60 * SEC) }); door(false); }
  function band(g) { const z = fz(); for (const a of GROUPS) if (a.Number === g) for (let k = 0; k < a.Count; k++) F.mobs.push(scatter(z, a.Index, F_MOBS, { spare: outF, bare: true })); }
  function ferea(now) {
    const z = fz(), here = fPeople(); if (F.orb && F.orb.zone !== z) { F.orb = null; F.mobs = []; F.state = 'wait'; F.next = Math.min(F.next, now); }
    if (F.state === 'wait') { if (now < F.next || !inMap(FEREA).length) return; Object.assign(F, { state: 'orb', wave: 0, orb: put(z, ORB, 24, 123, 1, 0, { still: true, bare: true }) }); return all('A esfera de cristal apareceu na zona do Lord of Ferea.'); }
    if (F.state === 'orb') { if (F.orb.dead) return summonLord(z, now); while (F.wave < CUTS.length && life(F.orb) <= CUTS[F.wave]) band(F.wave++); return; }
    const b = F.boss; if (b.dead) return;
    if (!living(here).length) { all('O Lord of Ferea venceu. A zona foi fechada.'); return endF(false, now); }
    // A cada 10% de vida perdidos, o bando volta a ter 25.
    const t = Math.ceil(life(b) / 10); if (t < F.tens) { F.tens = t; F.mobs = F.mobs.filter(m => m && !m.dead); while (F.mobs.length < LIMIT) { const [x, y] = beside(z, b.x, b.y, 5), m = put(z, 736 + rand(3), x, y, -1, 10, { spare: outF, bare: true }); if (!m) break; F.mobs.push(m); } }
    if (F.bury) { // uma vez por segundo: explode, enterra e avisa. Enquanto isso o chefe não bate
      if (now < F.beat) return; F.beat = now + SEC;
      for (const q of F.mines.filter(q => !q.gone && now >= q.at)) { q.gone = true; mark(FEREA, [[q.x, q.y, 2]], 300, 2); for (const p of living(inMap(FEREA))) if (Math.abs(p.x - q.x) <= 2 && Math.abs(p.y - q.y) <= 2) h.hurt(p, int(p.hp * FS.LandMineDamagePercent / 100), b); }
      if (F.mines.length < F.bury) { const p = pick(near(b, here, 9)), [x, y] = p ? [p.x, p.y] : beside(z, b.x, b.y); F.mines.push({ x, y, at: now + 3 * SEC }); mark(FEREA, [[x, y, 2]], 3 * SEC); } else if (F.mines.every(q => q.gone)) { F.bury = 0; F.mines = []; }
      return;
    }
    if (F.roar) { if (F.roar.guard.dead) { F.roar = null; b.shield = 0; } else if (now >= F.roar.next) { F.roar.next = now + b.pace; b.hp = Math.min(b.max, b.hp + F.roar.n * HEAL); } return; }
    const p = b.prey && !b.prey.dead && inside(b.prey, F_ZONE) && far(b, b.prey) <= b.sees ? b.prey : null; if (p) F.alone = now; else if (now - F.alone > 4 * SEC) { F.alone = now; const q = pick(living(here)), at = beside(z, q.x, q.y); hop(b, ...at); b.prey = q; b.count = 30; for (const m of F.mobs) if (m && !m.dead) hop(m, ...beside(z, ...at)); }
  }
  function summonLord(z, now) { clean(F.mobs); door(true); for (const p of crowd(FEREA, F_FRONT)) h.travel(p, 509); F.boss = put(z, LORD, 27, 122, 3, 20, { spare: outF, act: p => lord(p, Date.now()) }); Object.assign(F, { state: 'fight', orb: null, mines: [], bury: 0, roar: null, phase: 0, used: false, tens: 9, alone: now }); say(inMap(FEREA), 'A esfera se partiu: o Lord of Ferea chegou e a porta se fechou!'); }
  function lord(p, now) {
    const b = F.boss; if (F.bury || F.roar || !inside(p, F_ZONE)) return true; if (far(b, p) <= 3 && rand(100) < 40) { show(b, p, 112); h.claw(b, p); return true; }
    const v = life(b), ph = v > 60 ? 1 : v > 30 ? 2 : v > 20 ? 3 : v > 10 ? 4 : 5; if (ph !== F.phase) { F.phase = ph; F.used = true; } const k = rand(ph >= 3 && F.used ? 3 : 2);
    if (k === 0) { show(b, p, 113); F.bury = ph; F.mines = []; F.beat = now + 5 * SEC; }
    else if (k === 1) { const at = beside(b.zone, p.x, p.y, 1); hop(b, ...at); show(b, p, 114); const r = FS.WhirlWindDistance; mark(FEREA, [[b.x, b.y, r]], 600, 2); for (const o of near(b, inMap(FEREA), r)) h.hurt(o, int(o.hp * FS.WhirlWindDamagePercent / 100), b); }
    else { F.used = false; show(b, p, 115); const l = near(b, fPeople(), FS.RoarDistance); for (const o of l) { o.mp = 0; o.ag = 0; h.vital(o); } const [x, y] = beside(b.zone, b.x, b.y, 3), guard = put(b.zone, GENERAL, x, y, -1, 10, { spare: outF, bare: true }); if (!guard) return true; F.mobs.push(guard); b.shield = Infinity; F.roar = { guard, n: Math.max(1, l.length), next: now + b.pace }; hop(b, 27, 122); say(fPeople(), 'O Lord of Ferea está protegido e se cura enquanto o Ferea General viver.'); }
    return true;
  }

  // ---- Nix: a toca do lago, só com o Fragmento, uma pessoa ou um grupo por vez
  const NX = read('NixiesBossZone.xml'), NT = rows(NX, 'NixiesBossZone')[0], NR = rows(NX, 'RegenTime')[0], STAY = NT.MaxBossZoneEnterTime * 60 * SEC, N = { boss: null, next: 0, since: 0, out: 0, mobs: [], stones: [] };
  const nz = () => h.zone(NIXIES), nPeople = () => crowd(NIXIES, N_ZONE), outN = p => !inside(p, N_ZONE), calm = () => ({ since: 0, act: 0, devil: 0, absorb: 0, until: 0, rain: 0, breath: null, boom: null, squares: null, alone: 0 });
  Object.assign(N, calm());
  function leaveN(t) { for (const p of nPeople()) { if (t) h.tell(p, t); if (!p.dead) h.travel(p, 522); } }
  function nix(now) {
    const z = nz(), here = nPeople(), up = living(here); if (N.boss && N.boss.zone !== z) N.boss = null;
    if (N.out) { if (now >= N.out) { N.out = 0; leaveN(); clean(N.mobs); } return; }
    if (!N.boss || N.boss.dead) { if (now < N.next || !inMap(NIXIES).length) return; N.boss = put(z, NIX, 30, 218, 3, 15, { spare: outN, act: p => cold(p, Date.now()) }); Object.assign(N, calm()); return; }
    const b = N.boss; if (!up.length) { if (N.since) { clean(N.mobs); clean(N.stones); Object.assign(N, calm()); b.hp = b.max; b.shield = 0; b.hurt.clear(); } return; }
    N.since ||= now; if (now - N.since >= STAY) return leaveN('O tempo na toca do Nix acabou.');
    if (N.stones.length) { if (N.stones.every(m => m.dead)) { N.stones = []; b.shield = 0; say(here, 'Os cristais se partiram: o Nix perdeu a proteção!'); } else if (now >= N.until) { clean(N.stones); b.shield = 0; for (let i = 0; i < 20; i++) N.mobs.push(scatter(z, 743 + rand(3), N_MOBS, { spare: outN, bare: true })); say(here, 'Os cristais resistiram: o gelo acordou vinte criaturas.'); } }
    if (N.squares && now >= N.squares.at) { const l = N.squares.l; N.squares = null; for (const p of up) if (l.every(([x, y]) => far(p, { x, y }) > 2)) h.kill(p, b); }
    if (N.breath && now >= N.breath.next) blow(b, up, now); else if (N.boom && now >= N.boom.next) burst(b, up, now);
    const p = up.find(p => p === b.prey) ?? near(b, up, b.sees)[0]; if (p) { N.alone = 0; if (N.stones.length && now >= N.rain) { N.rain = now + 2 * SEC; rain(b, p); } } else if (!N.alone) N.alone = now; else if (now - N.alone >= 4 * SEC) { N.alone = now; b.hp = Math.min(b.max, b.hp + int(b.hp * .5)); }
  }
  function rain(b, p) { show(b, p, 119); for (const o of near(b, nPeople(), 5)) if (!o.buffs[FREEZE] && rand(100) < 5) h.buffs.give(o, FREEZE, 30, {}, { hold: true, by: b }); }
  // O sopro dá uma volta em doze tempos a partir de um lado de quem foi visado. No original o cliente avisa quem foi pego; aqui quem decide é o servidor (largura de 30 graus: ESTIMADO).
  function blow(b, up, now) { const q = N.breath, a = q.from + q.n * 30; for (const o of up) { const t = Math.atan2(o.y - b.y, o.x - b.x) * 180 / Math.PI, d = Math.abs(((t - a) % 360 + 540) % 360 - 180); if (d <= 15 && far(o, b) <= 15) { h.buffs.give(o, ICE, 60, {}, { slow: true, by: b }); h.claw(b, o); } } const r = a * Math.PI / 180; mark(NIXIES, [3, 7, 11].map(k => [Math.round(b.x + Math.cos(r) * k), Math.round(b.y + Math.sin(r) * k), 2]), 700, 2); q.next = now + b.pace; if (++q.n >= 12) { N.breath = null; N.boom = { n: 0, next: now + b.pace, l: null }; } }
  function burst(b, up, now) {
    const q = N.boom; if (q.l) { mark(NIXIES, q.l.map(([x, y]) => [x, y, 2]), 300, 2); for (const p of up) if (q.l.some(([x, y]) => Math.abs(p.x - x) <= 2 && Math.abs(p.y - y) <= 2)) h.hurt(p, int(p.hp * .8), b); q.l = null; if (++q.n >= 3) N.boom = null; else q.next = now + b.pace; return; }
    const l = near(b, up, 9).slice(0, 5); if (!l.length) { N.boom = null; return; } q.l = l.map(p => [p.x, p.y]); show(b, l[0], 121); mark(NIXIES, q.l.map(([x, y]) => [x, y, 2]), delay(121)); q.next = now + delay(121);
  }
  function cold(p, now) {
    const b = N.boss, v = life(b); if (N.breath || N.boom || N.stones.length || !inside(p, N_ZONE)) return true;
    if (!N.squares) { const lines = [80, 50, 5], k = lines.findIndex((c, i) => !(N.devil & 1 << i) && v <= c); if (k >= 0) { N.devil |= 1 << k; const l = N_SAFE.map(([a, y, c, d]) => b.zone.mobs.free(a, y, c - a + 1, d - y + 1) ?? [a, y]); N.squares = { l, at: now + delay(122) }; show(b, p, 122); mark(NIXIES, l.map(([x, y]) => [x, y, 2]), delay(122), 1); say(nPeople(), 'O gelo do diabo vem aí: corra para um dos três abrigos!'); return true; } }
    const lines = [90, 30, 10], k = lines.findIndex((c, i) => !(N.absorb & 1 << i) && v <= c); if (k >= 0) { N.absorb |= 1 << k; N.stones = [-3, 3].map(d => { const [x, y] = beside(b.zone, b.x + d, b.y, 2); return put(b.zone, STONE, x, y, 1, 0, { still: true, bare: true }); }).filter(Boolean); if (N.stones.length) { b.shield = Infinity; N.until = now + 180 * SEC; N.rain = now; say(nPeople(), 'O Nix está protegido: quebre os dois cristais em três minutos!'); return true; } }
    if (now < N.act) return true; N.act = now + 2 * SEC; const s = rand(v <= 90 && !N.squares ? 4 : 3);
    if (s === 0) show(b, p, 117); else if (s === 1) { show(b, p, 118); if (rand(100) < 10 && !(p.buffs[WEAK] && p.buffs[FRAIL])) { h.buffs.give(p, WEAK, 30, { weak: 200 }); h.buffs.give(p, FRAIL, 30, { frail: 200 }); } } else if (s === 2) rain(b, p);
    else { show(b, p, 120); say(nPeople(), 'O sopro gelado do Nix está vindo.'); N.breath = { from: Math.atan2(p.y - b.y, p.x - b.x) * 180 / Math.PI + 90, n: 0, next: now + b.pace }; } return true;
  }
  // Entrada: quem lidera chama o grupo; cada pessoa gasta um Fragmento.
  const shard = p => Object.entries(p.char.items).find(([k, it]) => isBag(+k) && it.id === SHARD);
  function doorN(p) { if (N.out || !N.boss || N.boss.dead) return 'O Nix ainda não apareceu na toca.'; if (nPeople().length) return 'A toca do Nix está ocupada. Aguarde.'; if (!shard(p)) return 'É preciso ter um Fragmento do Espírito da Nixie.'; return ''; }
  function askN(p) { const why = doorN(p); if (why) return h.tell(p, why); const l = p.party?.list ?? [p]; if (l[0] !== p) return h.tell(p, 'Só quem lidera o grupo pode pedir a entrada.'); if (l.some(o => o.zone !== p.zone)) return h.tell(p, 'Todo o grupo precisa estar no mesmo mapa.'); if (l.some(o => !shard(o))) return h.tell(p, 'Alguém do grupo não tem o Fragmento do Espírito da Nixie.'); h.ask(p, p, 'nix', 'Toca do Nix', 'Entrar na toca do Nix?\nCusta 1 Fragmento.', 60 * SEC); }
  function pay(p) { const [k, it] = shard(p); if (--it.dur <= 0) delete p.char.items[k]; h.save(); h.purse(p); }
  const enterN = p => { pay(p); h.travel(p, 531, p.zone); };
  function answer(kind, from, p, ok) {
    if (kind === 'dark') return ok ? enterD(p) : undefined; if (!ok) return from !== p && h.tell(from, `${p.name} não vai à toca do Nix.`); if (p.dead || p.travel || p.zone.n !== NIXIES || p.zone.event) return;
    if (from === p) { const why = doorN(p); if (why) return h.tell(p, why); N.invited = Date.now() + 60 * SEC; const kin = (p.party?.list ?? []).filter(o => o !== p && o.zone === p.zone && far(o, p) <= 12 && !o.asked && shard(o)).slice(0, 4); enterN(p); for (const o of kin) h.ask(p, o, 'nix', 'Toca do Nix', `${p.name} chama para a toca do Nix.\nCusta 1 Fragmento.`, 60 * SEC); return; }
    if (Date.now() > (N.invited ?? 0) || !shard(p)) return h.tell(p, 'Não é mais possível entrar.'); enterN(p);
  }

  // ---- God of Darkness: a água, o pântano e o chefe
  const DX = read('GodOfDarkness.xml'), dt = rows(DX, 'Time')[0], pets = rows(DX, 'Monster'), D = { state: 'open', at: 0, water: null, swamp: null, boss: null, pets: [], in: new Set(), town: 0, next: 0, warned: false, order: 0, doom: 0, walk: false }, CARE = [75, 50, 25, 10], SEATS = 10, SPAWN_CAP = 30;
  const dz = () => h.zone(DARK), dPeople = () => crowd(DARK, D_ZONE), outD = p => !inside(p, D_ZONE);
  function wipeD() { clean(D.pets); for (const k of ['water', 'swamp', 'boss']) { if (D[k] && !D[k].dead) h.vanish(D[k].zone, D[k]); D[k] = null; } }
  function enterD(p) { if (p.dead || p.travel || p.zone.n !== DARK) return; if (D.state === 'end') return h.tell(p, 'O God of Darkness não está aqui agora.'); if (D.in.size >= SEATS) return h.tell(p, 'A sala do God of Darkness está cheia.'); D.in.add(p); h.travel(p, 590, p.zone); }
  function endD(now) { wipeD(); D.state = 'end'; D.town = now + dt.MoveTown * SEC; D.next = now + (dt.RegenMinTime + rand(Math.max(1, dt.RegenMaxTime - dt.RegenMinTime))) * SEC; D.warned = false; }
  function dark(now) {
    for (const p of D.in) if (!players.has(p.id) || !p.travel && (p.zone.n !== DARK || p.zone.event || !inside(p, D_ZONE))) D.in.delete(p); const here = dPeople(); for (const p of here) if (!D.in.has(p) && !p.dead) h.travel(p, 567); const l = here.filter(p => D.in.has(p)), up = living(l);
    if (D.state === 'end') { if (D.town && now >= D.town) { D.town = 0; for (const p of l) if (!p.dead) h.travel(p, 567); } if (!D.warned && now >= D.next - dt.NoticeBeforeBoss * SEC) { D.warned = true; all('O God of Darkness volta em cinco minutos.'); } if (now >= D.next) { D.state = 'open'; all('A sala do God of Darkness está aberta.'); } return; }
    if (D.state === 'open') { if (!up.length) return; const z = dz(), more = { spare: outD, bare: true }; D.water = put(z, WATER, 183, 18, 2, 15, { ...more, act: p => wave(p) }); D.swamp = put(z, SWAMP, 186, 22, 2, 15, { ...more, act: p => mire(p) }); Object.assign(D, { state: 'water', at: now, order: 0, walk: false, doom: 0 }); return say(l, 'O Water Monster e o Swamp Monster despertaram.'); }
    if (D.state === 'water') {
      const w = D.water; if (now - D.at >= dt.WaterMonsterTime * SEC && !up.length) { wipeD(); D.state = 'open'; return; } if (w.dead || life(w) <= 8) { if (!w.dead) h.vanish(w.zone, w); D.water = null; D.boss = put(dz(), GOD, 180, 18, 2, 20, { spare: outD, act: p => gloom(p, Date.now()) }); D.state = 'god'; D.at = now; return say(l, `O God of Darkness apareceu! Há ${int(dt.MainBossTime / 60)} minutos para vencê-lo.`); }
      // Em 75, 50, 25 e 10% ele volta ao canto da sala. O elemento 86 daria a cura, mas o arquivo traz -1: não cura.
      if (!D.walk && D.order < 4 && life(w) <= CARE[D.order]) { D.walk = true; w.tame = true; w.prey = null; } if (D.walk) { w.prey = null; if (far(w, { x: D_HEAL[0], y: D_HEAL[1] }) <= 1) { D.walk = false; w.tame = false; D.order++; } else if (!w.path.length && !w.zone.mobs.stroll(w, ...D_HEAL)) { D.walk = false; w.tame = false; D.order++; } } return;
    }
    if (now - D.at >= dt.MainBossTime * SEC) { say(l, 'O tempo acabou: o God of Darkness não foi vencido.'); return endD(now); }
    if (D.doom && now >= D.doom) { D.doom = 0; if (!D.boss.dead) for (const p of up) if (far(p, D.boss) < 6) h.kill(p, D.boss); }
  }
  function mire(p) { const m = D.swamp, r = rand(100); if (r >= 20) return r < 60 ? false : h.spells().use(m, p); D.pets = D.pets.filter(o => !o.dead); for (const a of pets) { if (D.pets.length >= SPAWN_CAP) break; const o = put(m.zone, a.Index, a.StartX, a.StartY, a.Dir, 10, { spare: outD, bare: true }); if (o) D.pets.push(o); } return true; }
  function wave(p) { if (D.walk) return true; const r = rand(100); if (r < 30) return false; show(D.water, p, r < 65 ? 137 : 136); return true; }
  function gloom(p, now) { const b = D.boss, r = rand(100); if (D.doom) return true; if (r < 20) { D.doom = now + 2 * SEC; mark(DARK, [[b.x, b.y, 6]], 2 * SEC); b.next = now + b.pace; return true; } if (r < 60) return false; return h.spells().use(b, p); }

  // ---- ganchos
  let last = 0; const told = new Map();
  function tick(now) {
    if (now >= last && now - last < 250) return; last = now; if (F.state !== 'wait' || inMap(FEREA).length) ferea(now); if (N.boss || inMap(NIXIES).length) nix(now); if (D.state !== 'open' || inMap(DARK).length) dark(now);
    for (const p of inMap(NIXIES)) { const at = Math.abs(p.x - N_DOOR[0]) <= 1 && Math.abs(p.y - N_DOOR[1]) <= 1; if (at && !told.get(p) && !p.asked && !p.dead) { told.set(p, true); askN(p); } else if (!at) told.delete(p); } for (const p of told.keys()) if (!players.has(p.id) || p.zone.n !== NIXIES) told.delete(p);
  }
  function slain(p, m) {
    const now = Date.now(); if (m === F.boss) { all(`${p.name} venceu o Lord of Ferea!`); endF(true, now); } else if (m === N.boss) { say(inMap(NIXIES), `${p.name} venceu o Nix!`); for (const o of nPeople()) h.loot(o, NIX, m); clean(N.mobs); clean(N.stones); N.out = now + NT.BossZoneKickAwayTime * SEC; N.next = now + (NR.StartBaseHour + rand(NR.StartAddHour)) * HOUR; Object.assign(N, { breath: null, boom: null, squares: null }); say(nPeople(), 'A toca do Nix se fecha em trinta segundos.'); }
    else if (m === D.boss) { all(`${p.name} venceu o God of Darkness!`); D.boss = null; endD(now); }
  }
  const zoneOf = n => ({ [FEREA]: F.state === 'fight' ? F_ZONE : null, [NIXIES]: N_ZONE, [DARK]: D_ZONE })[n];
  // Quem está de um lado da parede não alcança quem está do outro.
  const bars = (p, m) => { const z = p.zone.event ? null : zoneOf(p.zone.n); return !!z && p.ws && inside(p, z) !== inside(m, z); }, block = (p, x, y) => { const z = p.zone.event ? null : zoneOf(p.zone.n); return !!z && inside(p, z) !== inside({ x, y }, z); };
  const cast = { [FEREA]: [730, 731, 732, GENERAL, LORD, ORB, 736, 737, 738], [NIXIES]: [743, 744, 745, NIX, STONE], [DARK]: [SWAMP, 791, 792, WATER, GOD] };
  const when = now => ({ ferea: F.state === 'wait' && F.next > now ? F.next : 0, nix: !(N.boss && !N.boss.dead) && N.next > now ? N.next : 0, trevas: D.state === 'end' && D.next > now ? D.next : 0 }); // para /eventinfo
  return { when, tick, slain, answer, bars, block, F, N, D, areas, door: N_DOOR, kinds: n => cast[n] ?? [], sealed: m => m === N.boss,
    // Portões 588 e 589: a pergunta antes de entrar.
    gate: (p, g) => { if (g.index !== 588 && g.index !== 589) return false; if (D.state === 'end') h.tell(p, 'O God of Darkness não está aqui agora.'); else h.ask(p, p, 'dark', 'God of Darkness', 'Entrar na sala do God of Darkness?', 30 * SEC); return true; },
    arrive: p => { if (p.zone.n === FEREA && !p.zone.event) h.send(p, { k: 'areas', l: areas(!!F.shut) }); },
    home: c => c.map === NIXIES && inside(c, N_ZONE) ? 522 : c.map === DARK && inside(c, D_ZONE) ? 567 : c.map === FEREA && F.state === 'fight' && inside(c, F_ZONE) ? 509 : 0,
    // Atalhos de teste.
    skip: what => { const now = Date.now(); if (what === 'ferea') { if (F.state === 'wait') F.next = 0; } if (what === 'nix') N.next = 0; if (what === 'trevas' && D.state === 'end') D.next = now; } };
}
