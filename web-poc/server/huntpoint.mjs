// Pontos de caça: HuntPointSystem.cpp e Plugins/HuntPointSystem.xml. Abates em oito mapas dão pontos, que viram bônus; a cada 12 horas cada mapa puxa para um bônus.
// As 16 missões de item (/huntquest) pedem 75 resets e não foram feitas: o reset nasce desligado (resets.mjs).
import fs from 'node:fs'; import path from 'node:path';
const BASE = 200000, POWER = .6, HOUR = 3600000, WEEK = 7 * 24 * HOUR, OUTLAW = 6, NORMAL = 3, VEIL = 18, int = Math.trunc;
const NAMES = ['Defesa', 'Mana', 'Vida', 'Recuperação de vida', 'Dano', 'Magia', 'Dano crítico', 'Dano excelente', 'Dano elemental', 'Defesa elemental', 'Redução de dano', 'Reflexão de dano', 'SD máximo', 'Ignorar defesa', 'Dano triplo', 'Dano duplo'];
// Dano (4) e redução (10) são porcentagem de um valor que começa em zero e que nada mais aumenta: no original também não mudam o combate.
const KEYS = { 0: ['huDef'], 1: ['mana'], 2: ['life'], 5: ['magMin', 'magMax'], 6: ['huCrit'], 7: ['huExc'], 8: ['huElem'], 9: ['elementGuard'], 11: ['huReflect'], 12: ['sd'], 13: ['huIgnore'], 14: ['huTriple'], 15: ['huDouble'] };
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)\s*=\s*"([^"]*)"/g)].map(m => [m[1], m[2]]));

// h: tell, send, all(texto), settle(p) refaz os números, players, vip(p), guild(p), kin(a,b), travel, resee, veil(p, segundos), unveil(p), wipe(p, lista), free(mapa,x,y), save
export function loadHuntPoint(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Plugins/HuntPointSystem.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), G = attrs(/<General ([\s\S]*?)\/>/.exec(xml)[1]), W = attrs(/<Battle [^>]*>\s*<General ([\s\S]*?)\/>/.exec(xml)[1]), num = v => String(v).split(',').map(Number);
  const on = /<HuntPointSystem[^>]*Enabled="1"/.test(xml), fightOn = /<Battle[^>]*Enabled="1"/.test(xml), list = [...xml.matchAll(/<Buff (Id=[^>]*)\/>/g)].map(m => attrs(m[1])).map(a => ({ id: +a.Id, name: NAMES[+a.Id] ?? a.Name, on: a.Enabled === '1', up: a.AllowUp === '1', div: +a.HuntDiv, max: +a.Max, pct: a.IsPercent === '1', least: +a.MinWorkPercent, level: +a.MinLevel, ml: +a.MinMasterLevel, resets: +a.MinMasterReset > 0 ? Infinity : +a.MinReset })), buffs = new Map(list.map(b => [b.id, b])), live = list.filter(b => b.on);
  const g = { slow: +G.MonsterDivInactive, fast: +G.MonsterDivActive, raffle: +G.BuffRaffleDiv, bit: +G.BuffPercentSubAdd, after: G.BuffRaffleAfterMaxMonster === '1', first: +G.StarterhuntPoint, day: num(G.MaxDayMonsterPerVip), week: +G.WeekMonsterCount, cut: +G.WeekTransformPercent, maps: num(G.HuntPointMaps), every: +G.AttMapTime * HOUR, weekly: G.ResetWeekly === '1' };
  const w = { on: fightOn, chat: W.CommandSwitch === '1', level: +W.MinLevel, ml: +W.MinMasterLevel, hunts: +W.MinHunts, veil: +W.InvisibleTime, pk: +W.RemovePkTime, time: +W.RemoveTime, death: +W.DeathHuntPercent, exit: +W.ExitHuntPercent, get: +W.ReceiveInactivePercent, more: +W.BuffPercent, same: W.AllowSameGuildBattle === '1', cancel: num(W.CancelBuffList), areas: [...xml.matchAll(/<Area Id="\d+" Map="(\d+)" X1="(\d+)" X2="(\d+)" Y1="(\d+)" Y2="(\d+)"/g)].map(m => m.slice(1).map(Number)).map(([map, x0, x1, y0, y1]) => ({ map, x0, x1, y0, y1 })) };
  const time = () => h.now?.() ?? Date.now(), roll = h.roll ?? (n => Math.floor(Math.random() * n)), pulls = new Map(); let turn = 0;

  // Cada mapa recebe um bônus, sem repetir enquanto houver bônus.
  function deal() { turn = time() + g.every; let l = live.map(b => b.id); const mix = l => { for (let i = l.length - 1; i > 0; i--) { const j = roll(i + 1); [l[i], l[j]] = [l[j], l[i]]; } return l; }; mix(l); if (l.length < g.maps.length) { const n = l.length; for (let i = 0; l.length < g.maps.length; i++) l.push(l[i % n]); mix(l); } pulls.clear(); g.maps.forEach((m, i) => pulls.set(m, l[i])); }
  const day = t => { const d = new Date(t); return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`; }, monday = t => { const d = new Date(t); d.setHours(0, 0, 0, 0); d.setDate(d.getDate() - (d.getDay() + 6) % 7); return d.getTime(); };
  // char.hunt: pt pontos, off inativos, mon abates do dia, week da semana, raf sorteios depois do limite, pct parte de cada bônus.
  function state(c) {
    const o = c.hunt ??= { pt: g.first, off: 0, mon: 0, week: 0, raf: 0, pct: share(), d: day(time()), w: monday(time()) }, d = day(time()), m = monday(time()); if (o.d !== d) Object.assign(o, { d, mon: 0 });
    // Segunda-feira: quem não caçou o bastante perde 5% dos pontos para os inativos; cada semana parada conta.
    if (o.w !== m) { if (g.weekly) for (let n = Math.min(520, Math.round((m - o.w) / WEEK)); n > 0; n--) { if (o.week < g.week) { const v = int(o.pt * g.cut / 100); o.pt -= v; o.off += v; } o.week = 0; } o.w = m; } return o;
  }
  function share() { const n = live.length, each = Math.floor(100 / n * 10) / 10; let rest = Math.round((100 - n * each) * 10); return Object.fromEntries(live.map(b => [b.id, Math.round((each + (rest-- > 0 ? .1 : 0)) * 10) / 10])); }
  const fits = (c, b) => c.level >= b.level && (c.ml ?? 0) >= b.ml && (c.resets ?? 0) >= b.resets;
  const worth = (o, b) => { const p = o.pct[b.id] ?? 0; return b.div ? Math.min(b.max, Math.floor(Math.pow((o.show ?? o.pt) * p / 100 / BASE, POWER) * BASE * .5 / b.div)) : 0; };
  const cache = new WeakMap();
  // O que os pontos somam ao personagem: vai junto com os bônus dos itens. Devolve o mesmo objeto enquanto nada muda.
  function sum(c) {
    if (!on || !c.hunt) return null; const t = {}; for (const b of live) { const v = fits(c, b) && (c.hunt.pct[b.id] ?? 0) >= b.least ? worth(c.hunt, b) : 0; if (v > 0) for (const k of KEYS[b.id] ?? []) t[k] = v; } const s = JSON.stringify(t), old = cache.get(c); if (old?.s === s) return old.t; const out = s === '{}' ? null : t; cache.set(c, { s, t: out }); return out;
  }
  const card = p => { const o = state(p.char), here = pulls.get(p.zone.n); h.send(p, { k: 'huntpt', pt: o.show ?? o.pt, off: o.off, mon: o.mon, max: most(p), week: Math.min(100, Math.floor(o.week * 100 / g.week)), l: live.map(b => [b.name, KEYS[b.id] && fits(p.char, b) && o.pct[b.id] >= b.least ? worth(o, b) : 0, b.pct ? 1 : 0, o.pct[b.id], here === b.id ? 1 : 0]) }); };
  const most = p => g.day[Math.min(h.vip(p), g.day.length - 1)];
  const redo = p => { h.settle(p); card(p); };

  // Tira um décimo de um bônus qualquer e põe no do mapa.
  function raffle(p, b) { const o = p.char.hunt; if (!(o.pct[b.id] < 100)) return; const from = Object.keys(o.pct).filter(k => +k !== b.id && o.pct[k] > g.bit); if (!from.length) return; const k = from[roll(from.length)], fix = v => Math.round(v * 10) / 10; o.pct[k] = fix(o.pct[k] - g.bit); o.pct[b.id] = fix(o.pct[b.id] + g.bit); h.tell(p, `[Pontos de caça] ${b.name}: ${o.pct[b.id].toFixed(1)}%`); }
  function slain(p) {
    const b = on && buffs.get(pulls.get(p.zone.n)); if (!b?.up || !fits(p.char, b)) return; const o = state(p.char); if (o.week < g.week) o.week++;
    if (o.mon >= most(p)) { if (g.after) { if (o.raf % g.raffle) { raffle(p, b); redo(p); } o.raf++; } return; }
    o.mon++; if (o.mon % g.fast === 0 && ++o.pt % 250 === 0) h.tell(p, `[Pontos de caça] Pontos: ${o.pt}`);
    if (o.mon % g.slow === 0 && o.off > 0) { o.pt++; o.off--; if (o.pt % g.raffle === 0) h.tell(p, `[Pontos de caça] Pontos: ${o.pt}, inativos: ${o.off}`); } if (o.mon % g.raffle === 0) { raffle(p, b); redo(p); }
  }

  // ---- batalha de pontos, na arena
  const inside = p => !!p.hunting, area = w.areas[0], able = p => state(p.char).pt >= w.hunts && p.char.level >= w.level && (p.char.ml ?? 0) >= w.ml;
  const label = p => p.name + (h.guild(p) ? ` [${h.guild(p).name}]` : ''), rank = (p, level, count) => { const k = h.pk(p); if (k.level === level && k.count === count) return; k.level = level; k.count = count; h.mark(p); };
  function join(p, n) {
    const a = w.areas[n]; let to = null; for (let i = 0; i < 100 && !to; i++) { const x = a.x0 + roll(a.x1 - a.x0), y = a.y0 + roll(a.y1 - a.y0); if (h.free(a.map, x, y)) to = { map: a.map, x, y, dir: 1 }; } if (!to) return; const o = state(p.char), k = h.pk(p);
    p.hunting = { time: w.veil + w.time, won: 0, kills: 0, pk: [k.level, k.count], x: to.x, y: to.y, ready: false }; o.show = o.pt; h.travel(p, to); for (const n of w.cancel) h.wipe(p, n); h.all(`[Batalha] ${label(p)} entrou!`);
  }
  function command(p) {
    if (!w.on || !w.chat) return h.tell(p, 'A batalha de pontos está desligada.'); if (p.zone.n === area.map) return h.tell(p, 'Este comando não funciona daqui.'); if (p.hunting || p.huntWait) return h.tell(p, 'Você já está na batalha.'); if (!able(p)) return h.tell(p, `Você não cumpre o mínimo: nível ${w.level} e ${w.hunts} pontos de caça.`); if (p.dead || p.zone.event || p.duel || h.busy(p)) return h.tell(p, 'Termine o que está fazendo primeiro.'); p.huntWait = 4;
  }
  const crowd = () => [...h.players.values()].filter(inside);
  // Sai da batalha. how: tempo, fuga ou fim (queda e morte).
  function leave(p, how) {
    const b = p.hunting; if (!b) return; const o = state(p.char), others = crowd().filter(q => q !== p); p.hunting = null; delete o.show; rank(p, ...b.pk); h.unveil(p); o.off += b.won; h.tell(p, `[Batalha] Pontos inativos conquistados: ${b.won}.`); h.send(p, { k: 'over' });
    if (b.time > w.time - w.pk) { // saiu antes da hora: 5% dos pontos vão para quem ficou
      const lost = int(w.exit * (o.off + o.pt) / 100); o.off -= lost; if (o.off < 0) { o.pt += o.off; o.off = 0; } h.tell(p, `[Batalha] Você fugiu e perdeu ${lost} pontos de caça.`); const each = others.length ? int(w.get * int(lost / 100) / others.length) : 0; if (!others.length) h.tell(p, `[Batalha] O servidor ficou com ${lost} pontos de caça.`); for (const q of others) { q.hunting.won += each; h.tell(q, `[Batalha] Você recebeu ${each} pontos inativos.`); }
    }
    if (how === 'time') { const a = w.areas[2] ?? area; h.travel(p, { map: a.map, x: a.x0 + roll(a.x1 - a.x0), y: a.y0 + roll(a.y1 - a.y0), dir: 1 }); } if (how !== 'end') redo(p); h.save();
  }
  // Quem morre perde 3%; quem mata leva 70% disso e fica mais forte até sair.
  function killed(by, p) {
    if (!w.on || !by?.hunting || !p.hunting) return false; const o = state(p.char), a = Math.min(o.pt, Math.ceil(o.pt * w.death / 100)), b = Math.min(o.off, Math.ceil(o.off * w.death / 100)), gain = Math.ceil((a + b) * w.get / 100), k = by.hunting, q = state(by.char); o.pt -= a; o.off -= b;
    h.all(`[Batalha] ${label(by)} derrotou ${label(p)}`); h.tell(p, `[Batalha] Você perdeu ${a + b} pontos de caça.`); k.kills++; k.won += gain; h.tell(by, `[Batalha] Você conquistou ${gain} pontos inativos. Bônus de ${w.more * k.kills}% até sair.`); q.show += int(q.show / 100 * w.more * k.kills); redo(by); return true;
  }
  // Reviveu: a batalha acabou para ela, sem multa.
  const wake = p => { if (p.hunting) { p.hunting.time = -1; leave(p, 'end'); } };
  // Num mapa de caça, atacar quem também cumpre o mínimo leva os dois à arena.
  function duel(p, t) {
    if (!on || !w.on) return null; const g1 = h.guild(p), kin = g1 && g1 === h.guild(t);
    if (w.chat && pulls.get(p.zone.n) > 0 && !(kin && !w.same) && able(p) && able(t) && !p.hunting && !t.hunting) return p.trade || t.trade || p.dead || t.dead ? null : (join(p, 1), join(t, 1), 'Os dois foram levados à batalha de pontos de caça.');
    return null;
  }
  // Na arena, entre quem está na batalha: motivo, '' para deixar ou null quando a regra não é daqui.
  function bar(p, t) {
    if (!on || !w.on || p.zone.n !== area.map || !p.hunting || !t.hunting) return null; const g1 = h.guild(p), kin = g1 && g1 === h.guild(t); if (!w.same && (kin || h.kin(p, t))) return 'Vocês são da mesma guilda.'; if (p.hunting.time > w.time || t.hunting.time > w.time) return 'Ainda não se ataca: alguém está invisível.'; return '';
  }
  const struck = (p, t) => { for (const o of [p, t]) if (o.hunting && o.hunting.time <= w.time) { rank(o, OUTLAW, OUTLAW); o.hunting.time = w.time; } };
  function pulse(p) {
    if (p.huntWait) { if (p.dead || p.travel || p.zone.event) p.huntWait = 0; else if (--p.huntWait) h.tell(p, `[Batalha]: ${p.huntWait}`); else { join(p, 0); h.tell(p, '[Batalha]: Já!'); } }
    const b = p.hunting; if (!b || p.travel || p.dead) return; if (!b.ready) { b.ready = true; if (b.time > w.time) h.veil(p, b.time - w.time); } /* só depois de o mapa abrir: chegar em qualquer mapa tira a invisibilidade */ if (b.time > w.time && (p.x !== b.x || p.y !== b.y)) { h.unveil(p); b.time = w.time; } if (b.time === 0) return leave(p, 'time'); if (b.time < 0) return; if (b.time === w.time) { h.unveil(p); rank(p, OUTLAW, OUTLAW); }
    const left = b.time > w.time ? b.time - w.time : b.time > w.time - w.pk ? w.pk + b.time - w.time : b.time; if (b.time === w.veil + w.time || b.time === w.time || b.time === w.time - w.pk) h.send(p, { k: 'timer', title: b.time > w.time ? 'Invisível' : b.time > w.time - w.pk ? 'Batalha' : 'Pode sair', ms: left * 1000 });
    if (b.time === w.time - w.pk) { h.tell(p, 'Você já pode sair da batalha.'); rank(p, NORMAL, 0); } b.time--; if (p.zone.n !== area.map || p.x < area.x0 || p.x > area.x1 || p.y < area.y0 || p.y > area.y1) leave(p, 'flee');
  }
  const tick = () => { if (time() >= turn) deal(); };
  const says = p => { const o = state(p.char); return `Pontos de caça: ${o.pt} | inativos: ${o.off}`; };
  // Comandos do jogo: /hunt [nome], /huntquest e /huntbattle.
  function say(p, t) {
    const m = /^\/(hunt|huntquest|huntbattle)(?:\s+(\S+))?$/.exec(t); if (!m) return false; if (!on) { h.tell(p, 'Os pontos de caça estão desligados.'); return true; } if (m[1] === 'huntbattle') { command(p); return true; }
    if (m[1] === 'huntquest') { h.tell(p, 'As missões de item dos pontos de caça pedem 75 resets e ainda não existem neste servidor.'); return true; }
    if (m[2]) { const o = [...h.players.values()].find(o => o.name.toLowerCase() === m[2].toLowerCase()); if (o) { h.tell(p, `>>> ${o.name} <<<`); h.tell(p, says(o)); return true; } h.tell(p, 'O personagem está fora do jogo ou não existe.'); }
    h.tell(p, says(p)); card(p); h.send(p, { k: 'huntpt', open: true }); return true;
  }
  deal(); return { on, say, sum, slain, pulse, tick, state, card, duel, bar, struck, killed, wake, leave, join, inside, pulls, worth, buffs, rules: g, battle: w, deal };
}
