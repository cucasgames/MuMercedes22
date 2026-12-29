// MU Helper. Custo, nível mínimo e tempo: MuHelper.xml e gObjMuBotPayForUse. O que ele faz: OfflineLevelling.cpp (o caçador do próprio servidor, que lê estas mesmas opções) e as telas MacroMain e MacroSub.
import fs from 'node:fs'; import path from 'node:path';
const id = (g, i) => g * 512 + i, BLESS = id(14, 13), LIFE = id(14, 16), ELITE = id(14, 71), MINUTE = 60000, BEAT = 200, NAMES = 12, LETTERS = 15, FRUSTRATED = 4000, BOMBS = [1125, 1126, 1127];
// Posições das opções nos vetores que as telas gravam: MACRO_MAIN_ARRAY_* e MACRO_SUB_ARRAY_*.
export const M = { hunt: 0, huntMax: 1, get: 2, getMax: 3, potion: 4, counter: 5, approach: 6, back: 7, combo: 8, buff: 9, raven: 10, party: 11, heal: 12, drain: 13, punch: 14, repair: 15, all: 16, pick: 17, jewel: 18, set: 19, zen: 20, exc: 21, event: 22, listed: 23, friend: 24, guild: 25, elite: 26, ravenMode: 27, wait: 28, buffItem: 29, dense: 30, muun: 31, bats: 32, mount: 33 };
export const N = { potion: 0, heal: 1, drain: 2, every: 3, secs: 4, partyHeal: 5, partyRate: 6, who1: 7, many1: 8, who2: 9, many2: 10, late1: 11, delay1: 12, cond1: 13, late2: 14, delay2: 15, cond2: 16, bomb1: 17, now1: 18, fuse1: 19, bomb2: 20, now2: 21, fuse2: 22, far: 23, reach: 24, reachMax: 25, swap: 26, swapSecs: 27 };
const SUB = [{ who: N.who1, many: N.many1, late: N.late1, delay: N.delay1, cond: N.cond1, now: N.now1, fuse: N.fuse1 }, { who: N.who2, many: N.many2, late: N.late2, delay: N.delay2, cond: N.cond2, now: N.now2, fuse: N.fuse2 }];
// Valores de quem nunca abriu a janela: escolha nossa.
export function fresh() {
  const main = Array(34).fill(0), sub = Array(28).fill(0); for (const k of ['potion', 'back', 'punch', 'repair', 'pick', 'jewel', 'set', 'zen', 'exc', 'event']) main[M[k]] = 1; main[M.hunt] = main[M.huntMax] = main[M.get] = main[M.getMax] = 8; main[M.wait] = 10;
  Object.assign(sub, { [N.potion]: 5, [N.heal]: 6, [N.drain]: 6, [N.partyRate]: 6, [N.secs]: 10, [N.reach]: 8, [N.reachMax]: 8, [N.now1]: 1, [N.now2]: 1 }); return { main, sub, skills: [0, 0, 0], buffs: Array(6).fill(0), heals: [0, 0], names: [] };
}
export function loadHelper(dataDir, h) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), xml = read('MuHelper.xml'), num = (tag, k) => { const m = new RegExp(`<${tag} [^>]*\\b${k}="([\\d.-]+)"`).exec(xml); if (!m) throw new Error(`MuHelper.xml: falta ${tag} ${k}`); return +m[1]; };
  const rules = { on: num('Helper', 'Enable') === 1, min: num('Helper', 'MinLevel'), max: num('Timing', 'MaxUseTime'), every: num('Cost', 'ChargeInterval'), times: num('Cost', 'GeneralMultiplier') * num('Cost', 'DiscountMultiplier') * num('Cost', 'EventMultiplier') };
  rules.stages = [...xml.matchAll(/<Range Min="(\d+)"\s+Max="(\w+)" ChargeRate="([\d.]+)"/g)].map(m => ({ from: +m[1], to: m[2] === 'Max' ? rules.max : +m[2], rate: +m[3] }));
  const maps = new Map([...read('Map/MapAttribute.xml').matchAll(/<Map [^>]*>/g)].map(m => [+/Number="(-?\d+)"/.exec(m[0])[1], !/EnableMuHelper="0"/.test(m[0])])), aids = new Map([...read('Skills/SkillList.xml').matchAll(/<Skill Index="(\d+)"[^>]*\bBuffIndex="(\d+)"/g)].map(m => [+m[1], +m[2]]));
  const total = c => c.level + (c.ml ?? 0), set = c => c.helper ??= fresh(), level = e => h.top(e) ? e.hp * 100 / h.top(e) : 100, known = (p, n) => n && h.skills.known(p.char).includes(n) ? h.skills.up(h.skills.defs.get(n), p.char) : null;
  const PARTY = [0, 2, 11, 12], HEALS = { 2: [1226, 26], 12: [2007] }; // quem ajuda o grupo e as curas de cada um
  const stage = min => rules.stages.findIndex(s => min >= s.from && min <= s.to), price = (c, min) => Math.trunc((rules.stages[stage(min)] ?? rules.stages.at(-1)).rate * rules.times * total(c));
  const state = (p, more = {}) => h.send(p, { k: 'bot', on: !!p.bot, min: p.bot?.min ?? 0, max: rules.max, stage: stage(Math.max(1, p.bot?.min ?? 1)) + 1, cost: price(p.char, Math.max(1, p.bot?.min ?? 1)), ...more });
  const show = p => h.send(p, { k: 'botset', ...set(p.char), need: rules.min });

  // anywhere: o Helper Plus também começa na cidade.
  function refuse(p, anywhere) {
    const c = p.char, s = set(c); if (!rules.on) return 'O MU Helper está desligado.'; if (total(c) < rules.min) return `O MU Helper funciona a partir do nível ${rules.min}.`; if (p.dead) return 'Você está fora de combate.'; if (p.duel || !maps.get(p.zone.n)) return 'O MU Helper não funciona aqui.';
    if (!anywhere && p.zone.world.attr(p.x, p.y) & 1) return 'O MU Helper só funciona fora da área segura.'; if (p.trade || p.vault || p.stall || p.shop) return 'Feche a troca, o baú ou a loja primeiro.'; if (!s.skills.some(n => known(p, n)) && !s.main[M.punch] && c.cls !== 2) return 'Escolha uma magia ou marque o golpe comum.'; return '';
  }
  function start(p) { if (p.bot) return; const why = refuse(p); if (why) { h.tell(p, why); return state(p); } const now = Date.now(); p.bot = { x: p.x, y: p.y, min: 0, paid: now, next: 0, acted: now, turn: 0, cast: [now, now, now], buffed: 0, healed: 0, second: 0, skip: new Map(), rolls: new Map(), aim: null }; h.began?.(p); h.tell(p, 'MU Helper ligado. Um pouco de zen é gasto a cada 5 minutos.'); state(p); }
  function stop(p, why = 'MU Helper desligado.') { if (!p.bot) return; h.ended?.(p); p.bot = null; p.prey = p.spell = null; if (p.goal?.loot) p.goal = null; h.tell(p, why); state(p); }
  // Um minuto de uso: gObjMuBotPayForUse. Sem zen para pagar, para: o aviso do cliente (texto 3587) diz que o zen não basta.
  function pay(p, now) {
    const b = p.bot; if (p.offline || now - b.paid < MINUTE) return; /* o treino offline tem o próprio preço */ b.paid = now; b.min = Math.min(rules.max, b.min + 1); if (b.min % rules.every === 0) { const v = price(p.char, b.min), short = p.char.zen < v; p.char.zen = Math.max(0, p.char.zen - v); h.save(); h.purse(p); if (short) return stop(p, 'O zen não basta para manter o MU Helper.'); h.tell(p, `O MU Helper gastou ${v.toLocaleString('pt-BR')} de zen.`); }
    if (b.min >= rules.max) return stop(p, `O MU Helper parou: passou de ${Math.trunc(rules.max / 60)} horas de uso.`); state(p);
  }

  const find = (p, ...ids) => { for (const k in p.char.items) if (+k >= 12 && ids.includes(p.char.items[k].id) && h.isBag(+k)) return +k; return -1; };
  const within = (a, b, r) => Math.abs(a.x - b.x) <= r && Math.abs(a.y - b.y) <= r;
  function drinkMana(p, s) { let at = find(p, id(14, 4), id(14, 5), id(14, 6)); if (at < 0 && s.main[M.elite]) at = find(p, ELITE); if (at >= 0) h.drink(p, at); }
  const mates = p => [...(p.party?.list ?? [])].filter(o => o !== p && o.ws && !o.dead && !o.travel && o.zone === p.zone);
  const canCast = (p, d, now) => d && now >= (p.wait[d.id] ?? 0) && !h.skills.short(d, p.char) && h.affords(p, d);

  // Vida: poção, cura própria, Drain Life e cura do grupo (UseHealing).
  function mend(p, s, b, now) {
    const c = p.char, life = level(p); if (s.main[M.potion] && life < s.sub[N.potion] * 10) { const at = find(p, id(14, 0), id(14, 1), id(14, 2), id(14, 3)); if (at >= 0) h.drink(p, at); } if (now < p.ready) return false;
    if (c.cls === 5 && s.main[M.drain] && life < s.sub[N.drain] * 10) { const d = known(p, 214), m = canCast(p, d, now) && foes(p, s, b).find(m => within(p, m, d.range + 1)); if (m) { h.want(p, 214, m.id, m.x, m.y); return true; } }
    const heals = HEALS[c.cls]; if (!heals) return false; const best = heals.find(n => known(p, n)), heal = (n, o) => { if (!canCast(p, known(p, n), now)) return false; h.want(p, n, o.id, o.x, o.y); return true; };
    if (s.main[M.heal] && life < s.sub[N.heal] * 10 && best && heal(best, p)) return true; if (!s.sub[N.partyHeal]) return false;
    let n = s.heals[0]; if (c.cls === 2 && s.sub[N.swap] && now - b.healed >= Math.max(1, s.sub[N.swapSecs]) * 1000) { n = s.heals[1]; b.healed = now; } if (c.cls !== 2 || !n) n = best; const o = n && mates(p).find(o => Math.hypot(o.x - p.x, o.y - p.y) <= 9 && level(o) < s.sub[N.partyRate] * 10); return !!o && heal(n, o);
  }
  // Ajudas: as que faltam em si e, conforme a classe, nos companheiros (UseBuffs).
  function aid(p, s, b, now) {
    if (now < p.ready) return false; const give = (n, o) => { const d = known(p, n); if (!d || !canCast(p, d, now)) return false; h.want(p, n, o.id, o.x, o.y); return true; }, lacks = (o, n) => { const a = aids.get(n); return a > 0 && !o.buffs?.[a]; };
    const list = s.buffs.filter(n => known(p, n)); if (s.main[M.buff]) for (const n of list) if (lacks(p, n) && !(b.tried?.[n] > now) && give(n, p)) { (b.tried ??= {})[n] = now + 3000; return true; }
    const friends = mates(p), helper = PARTY.includes(p.char.cls); if (!friends.length || !(helper ? s.main[M.party] : s.main[M.buff])) return false; let force = false;
    if (helper && s.sub[N.every]) { if (!b.queue?.length) { if (now - b.buffed < Math.max(1, s.sub[N.secs]) * 1000) return false; b.buffed = now; b.queue = friends.flatMap(o => list.filter(n => h.skills.defs.get(n).range > 0).map(n => [o, n])); } force = true; }
    const far = helper && s.sub[N.far] ? s.sub[N.reach] || 8 : h.range; if (force) { while (b.queue.length) { const [o, n] = b.queue.shift(); if (friends.includes(o) && Math.hypot(o.x - p.x, o.y - p.y) <= far && give(n, o)) return true; } return false; }
    for (const o of friends) if (Math.hypot(o.x - p.x, o.y - p.y) <= far) for (const n of list) if (h.skills.defs.get(n).range > 0 && lacks(o, n) && !(b.tried?.[o.id + ':' + n] > now) && give(n, o)) { (b.tried ??= {})[o.id + ':' + n] = now + 3000; return true; } return false;
  }
  // O que pegar do chão (CheckAndPickUpItem). "Todos" não inclui zen; em grupo, o zen tem 1 chance por companheiro.
  function wanted(p, s, b, l) {
    if (s.main[M.all]) return !l.zen; if (!s.main[M.pick]) return false; if (l.zen) { if (!s.main[M.zen]) return false; const n = p.party?.list.length ?? 1; if (!b.rolls.has(l.id)) b.rolls.set(l.id, Math.random() * 100 < 100 / n); return b.rolls.get(l.id); }
    const d = h.items.defs.get(l.it.id); return !!(s.main[M.jewel] && d.ka === 9 || s.main[M.set] && l.it.set || s.main[M.exc] && l.it.exc || s.main[M.event] && d.ka === 11 || s.main[M.listed] && s.names.some(n => title(l.it, d).includes(n.toLowerCase())));
  }
  const title = (it, d) => `${d.name}${it.lv ? ' +' + it.lv : ''}${it.skill ? ' +skill' : ''}${it.luck ? ' +luck' : ''}${it.opt ? ' +option' : ''}`.toLowerCase();
  function gather(p, s, b, now) {
    if (p.goal) return !!p.goal.loot; const r = s.main[M.get]; if (!r) return false; const l = [...h.loots()].filter(l => l.zone === p.zone && within(p, l, r) && !(b.skip.get(l.id) > now) && !(l.owner && l.owner !== p.char && now < l.free) && wanted(p, s, b, l)).sort((x, y) => Math.hypot(x.x - p.x, x.y - p.y) - Math.hypot(y.x - p.x, y.y - p.y))[0];
    if (!l) return false; b.skip.set(l.id, now + 30000); b.acted = now; h.approach(p, l); return true; // quem não coube ou não tem caminho só é tentado de novo depois
  }
  // Conserto, energia do MUUN e durabilidade do Guardião (CheckItems), uma vez por segundo.
  function care(p, s) {
    const c = p.char; if (s.main[M.repair]) { let any = false; for (let i = 0; i < 12; i++) if (c.items[i] && h.fix(c, i)) any = true; if (any) { h.save(); h.purse(p); } }
    if (s.main[M.muun] && c.muun) for (let i = 0; i < 3; i++) if (c.muun[i] && c.muun[i].dur <= 2) { const at = find(p, LIFE); if (at < 0) break; h.feed(p, at, i); }
    if (s.main[M.mount]) { const on = Object.keys(c.items).find(k => c.items[k].on && h.guard(c.items[k])); if (on !== undefined && h.worn(c.items[on])) { const at = find(p, BLESS); if (at >= 0) h.bless(p, at, +on); } }
  }

  // Alvos: os da área, contada de onde o Helper foi ligado; com "revidar de longe", também quem ataca de fora dela.
  function foes(p, s, b) {
    const r = s.main[M.hunt] || 1, now = Date.now(); return p.zone.mobs.list.filter(m => m.foe && !m.shut && !m.dead && !m.gone && !m.trap && h.near(p, m) && !(p.zone.world.attr(m.x, m.y) & 1) && !(b.skip.get(m.id) > now) && (within(b, m, r) || s.main[M.counter] && m.prey === p));
  }
  const near = p => (a, b) => Math.hypot(a.x - p.x, a.y - p.y) - Math.hypot(b.x - p.x, b.y - p.y);
  function choose(p, s, b, now, list) {
    // NOSSO: a 2ª e a 3ª casas sem tempo nem condição marcados revezam com a básica. No original elas nunca saem.
    const loose = i => !s.sub[SUB[i - 1].late] && !s.sub[SUB[i - 1].cond], ds = s.skills.map(n => known(p, n)), hit = (d, m) => !h.check(p, d, m); // a magia da vez e o alvo dela
    if (s.main[M.combo] && p.char.cls === 1 && ds.every(Boolean)) { const d = ds[b.turn % 3]; return canCast(p, d, now) && hit(d, list[0]) ? { d, i: b.turn++ % 3, m: list[0] } : null; }
    for (const i of [1, 2]) {
      const d = ds[i], q = SUB[i - 1]; if (!canCast(p, d, now)) continue; const bomb = BOMBS.includes(d.id);
      if (bomb) { if (!s.sub[q.now] && now - b.cast[i] < Math.max(1, s.sub[q.fuse]) * 1000) continue; const m = list.find(m => hit(d, m)); if (m) return { d, i, m }; continue; } if (loose(i)) continue;
      const many = s.sub[q.cond] ? list.filter(m => s.sub[q.who] ? m.prey === p : true).length >= s.sub[q.many] + 2 : false, due = s.sub[q.late] ? now - b.cast[i] >= Math.max(1, s.sub[q.delay]) * 1000 : false; if ((many || due) && hit(d, list[0])) return { d, i, m: list[0] };
    }
    if (ds[0]) { if (p.char.cls === 9 && s.main[M.bats] && s.sub && known(p, 293) && !list[0].buffs?.[315] && canCast(p, known(p, 293), now)) return { d: known(p, 293), i: 0, m: list[0] }; } const base = [0, 1, 2].filter(i => ds[i] && (!i || loose(i) && !BOMBS.includes(ds[i].id))); for (let k = 0; k < base.length; k++) { const i = base[(b.turn + k) % base.length]; if (canCast(p, ds[i], now) && hit(ds[i], list[0])) { b.turn = (b.turn + k + 1) % base.length; return { d: ds[i], i, m: list[0] }; } }
    // NOSSO: havendo magia que só espera o próprio tempo, espera também, em vez de bater com a arma. Sem mana, bebe; o golpe comum fica para quando não há como lançar.
    if (base.some(i => !h.affords(p, ds[i]))) drinkMana(p, s); if (base.some(i => now < (p.wait[ds[i].id] ?? 0) && !h.skills.short(ds[i], p.char) && h.affords(p, ds[i]) && hit(ds[i], list[0]))) return null; return s.main[M.punch] ? { d: null, i: 0, m: list[0] } : null;
  }
  function fight(p, s, b, now) {
    if (p.prey) { if (p.prey.ws || within(b, p.prey, (s.main[M.hunt] || 1) + 1) || p.prey.prey === p) return true; p.prey = p.spell = null; p.path = []; } if (now < p.ready) return true; const list = foes(p, s, b).sort(near(p)); if (!list.length) return false;
    if (b.aim && b.aim.m && !b.aim.m.dead && p.fought < b.aim.at) { b.skip.set(b.aim.m.id, now + FRUSTRATED); b.aim = null; return true; } // não houve golpe: sem caminho até ele
    if (s.main[M.dense]) { const crowd = m => list.filter(o => within(o, m, 2)).length; list.sort((x, y) => crowd(y) - crowd(x) || near(p)(x, y)); }
    const g = choose(p, s, b, now, list); if (!g) return false; b.acted = now; b.close = !!s.main[M.approach]; /* chega a uma casa antes de lançar */ b.aim = { m: g.m, at: now }; if (g.d) { b.cast[g.i] = now; h.want(p, known(p, s.skills[g.i])?.id === g.d.id ? s.skills[g.i] : g.d.id, g.m.id, g.m.x, g.m.y); if (['self', 'spot'].includes(g.d.shape.kind)) b.aim = null; } else h.hit(p, g.m); return true;
  }
  function tick(p, now) {
    const b = p.bot; if (!b || now < b.next) return; b.next = now + (p.offline?.hit ?? BEAT); const s = set(p.char); if (p.dead || p.travel || p.duel || p.zone.world.attr(p.x, p.y) & 1 && !b.walk) return stop(p); pay(p, now); if (!p.bot) return; if (p.trade || p.vault || p.stall || p.shop || h.held(p)) return;
    if (b.walk) { if (p.path.length || p.timer) return; b.walk = false; Object.assign(b, { x: p.x, y: p.y, acted: now }); } if (now - b.second >= 1000) { b.second = now; care(p, s); if (b.skip.size > 200) { b.skip.clear(); b.rolls.clear(); } }
    if (mend(p, s, b, now) || aid(p, s, b, now)) { b.acted = now; return; } if (p.goal) return; if (!p.prey && gather(p, s, b, now)) return; if (fight(p, s, b, now)) return;
    if (s.main[M.back] && !p.path.length && !p.timer && (p.x !== b.x || p.y !== b.y) && now - b.acted > Math.max(1, s.main[M.wait]) * 1000) { b.acted = now; h.march(p, b.x, b.y); }
  }
  // A pessoa mandou andar: o Helper espera e passa a caçar em volta do lugar novo.
  const strolled = p => { if (p.bot) p.bot.walk = true; };

  const ints = (a, n, top) => Array.isArray(a) && a.length === n && a.every(v => Number.isInteger(v) && v >= 0 && v <= top);
  function ask(p, d) {
    const s = set(p.char); if (d.op === 'start') return start(p); if (d.op === 'stop') return stop(p); if (d.op === 'reset') { p.char.helper = fresh(); h.save(); show(p); return; } if (d.op === 'load') { show(p); return state(p); }
    if (d.op === 'main' && ints(d.a, 34, 3600)) { s.main = d.a.map((v, i) => i === M.wait ? v : [0, 1, 2, 3].includes(i) ? Math.min(8, v) : i === M.ravenMode ? Math.min(2, v) : v ? 1 : 0); s.main[1] = s.main[3] = 8; }
    else if (d.op === 'sub' && ints(d.a, 28, 3600)) s.sub = d.a.map((v, i) => [N.potion, N.heal, N.drain, N.partyRate].includes(i) ? Math.min(10, v) : [N.many1, N.many2].includes(i) ? Math.min(3, v) : v);
    else if (d.op === 'slots' && ints(d.s, 3, 65535) && ints(d.b, 6, 65535) && ints(d.h, 2, 65535)) { const ok = n => known(p, n) ? n : 0; s.skills = d.s.map(ok); s.buffs = d.b.map(ok); s.heals = d.h.map(ok); }
    else if (d.op === 'names' && Array.isArray(d.l) && d.l.length <= NAMES && d.l.every(t => typeof t === 'string')) { const l = d.l.map(t => t.replace(/[\u0000-\u001f<>]/g, '').trim().slice(0, LETTERS)).filter(Boolean); s.names = [...(d.more ? s.names : []), ...l].slice(0, NAMES); } else return; h.save(); if (d.last) { h.tell(p, 'As opções do MU Helper foram guardadas.'); show(p); }
  }
  // Convite de grupo aceito sozinho: só com o Helper ligado.
  const welcome = (to, from) => { if (!to.bot) return false; const m = set(to.char).main; return !!(m[M.friend] && h.friends(to, from) || m[M.guild] && h.kin(to, from)); };
  return { ask, tick, start, stop, strolled, welcome, state, price, rules, set, refuse, wanted };
}
