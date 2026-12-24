// Helper Plus: MuHelperPlus.cpp e a parte HelperPlus e HuntAreas do MuHelper.xml. Reserva um campo livre, leva o personagem até lá e liga o MU Helper; cada campo é de uma pessoa ou grupo.
import fs from 'node:fs'; import path from 'node:path';
const FEE = 50000, NEAR = 10, WAIT = 10000, STUCK = 60000, LOST = 139, FEREA = 112, NIXIES = 113;
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], isNaN(m[2]) ? m[2] : +m[2]]));
// Valores da tela quando nada foi escolhido (InitAutomaticConfig).
export const config = () => ({ area: 0, type: 0, el: 0, deaths: 99, stay: 1 });

// h: tell, send, save, purse, helper, warp(p, portão), can(p, portão) → motivo, march, fits(p, área) → motivo, busy(p), boss(p), vip(p), players, invite(p, o), refresh
export function loadHelperPlus(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'MuHelper.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), base = attrs(/<HelperPlus ([^>]*)>/.exec(xml)[1]), on = base.Enable === 1, part = /<HuntAreas>([\s\S]*?)<\/HuntAreas>/.exec(xml)[1], safe = /<HuntAreaInfo[^>]*UseSafeZoneGate="1"/.test(xml);
  const areas = [...part.matchAll(/<Area ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => ({ n: a.Index, name: a.Name, warp: a.MoveReqIndex, el: a.ElementalMonsterArea === 1, zones: a.Zoning === 1 })), grounds = new Map();
  for (const m of /<HuntAreaInfo[\s\S]*<\/HuntAreaInfo>/.exec(xml)[0].matchAll(/<Area (ID=[^>]*)\/>/g)) { const a = attrs(m[1]); if (!grounds.has(a.ID)) grounds.set(a.ID, { id: a.ID, area: a.Index, map: a.MapNumber, type: a.Type, el: a.Element, x0: a.StartX, y0: a.StartY, x1: a.EndX, y1: a.EndY, door: { x: a.HuntEntranceX, y: a.HuntEntranceY }, spot: { x: a.HuntStartX, y: a.HuntStartY }, gate: a.HuntZoneGate, back: a.SafeZoneGate, who: null, run: false }); }
  const time = () => h.now?.() ?? Date.now(), set = c => c.auto ??= config(), inside = (g, p) => p.zone.n === g.map && p.x >= g.x0 && p.x <= g.x1 && p.y >= g.y0 && p.y <= g.y1;
  const names = p => (p.party?.list ?? []).filter(o => o !== p).map(o => o.name), state = (p, more = {}) => h.send(p, { k: 'plus', on: !!p.plus, l: names(p), ...more });
  const show = p => h.send(p, { k: 'plusset', set: set(p.char), areas: areas.filter(a => !h.fits(p, a)).map(a => [a.n, a.name, a.zones, a.el]), on: !!p.plus, l: names(p) });
  // Campo livre: o primeiro da lista com a área, o tipo e o elemento pedidos. Quem já caça ali à mão fica com o próprio.
  const find = (p, s) => [...grounds.values()].find(g => g.area === s.area && g.type === s.type && (!s.el || g.el === s.el) && (!g.who || !g.run && g.who === p));
  const release = p => { for (const g of grounds.values()) if (g.who === p) { g.who = null; g.run = false; } };

  function refuse(p) {
    if (!on) return 'O Helper Plus está desligado.'; if (base.MinVipLevel >= 0 && h.vip(p) < base.MinVipLevel) return 'O Helper Plus pede VIP.'; if (p.dead || p.travel) return 'Você está fora de combate.'; if (h.busy(p)) return 'Feche as outras janelas primeiro.'; if (p.party && p.party.list[0] !== p) return 'Só quem lidera o grupo pode usar o Helper Plus.'; // texto 5744
    if (p.zone.event || p.duel || p.zone.n === LOST || h.boss(p)) return 'O Helper Plus não funciona aqui.'; const why = h.helper.refuse(p, true); if (why) return why; const a = areas.find(a => a.n === set(p.char).area); return !a ? 'Escolha um campo de caça.' : h.fits(p, a);
  }
  // invite: nomes a convidar; more: vagas que ficam à espera de gente.
  function start(p, { invite = [], more = 0, now = false } = {}) {
    if (p.plus) { if (now) p.plus.need = 0; return; } const why = refuse(p); if (why) { h.tell(p, why); return state(p, { off: true }); } const have = p.party?.list.length ?? 1, need = Math.min(5, have + more); p.plus = { step: 'call', need: need > have && !now ? need : 0, deaths: 0, at: time() };
    for (const n of invite.slice(0, 4)) { const o = [...h.players.values()].find(o => o.name.toLowerCase() === String(n).toLowerCase()); if (o && o !== p) h.invite(p, o); else h.tell(p, `${n} não está no jogo.`); } if (p.plus.need) h.tell(p, 'Esperando o grupo se formar.'); state(p); if (!p.plus.need) go(p);
  }
  // Reserva o campo e viaja: BF:80 e BF:81.
  function go(p) {
    const s = set(p.char), a = p.plus, g = a.ground && a.ground.who === p ? a.ground : find(p, s); if (!g) return stop(p, 'O Helper Plus foi desligado: não há campo de caça livre.'); release(p); g.who = p; g.run = true; a.ground = g; const why = h.can(p, g.gate); if (why) return stop(p, why);
    if ((p.char.zen ?? 0) < base.ReqMoney) return stop(p, 'Zen insuficiente.'); if (base.ReqMoney) { p.char.zen -= base.ReqMoney; h.save(); h.purse(p); } h.tell(p, 'Indo para o campo de caça.'); a.step = 'door'; a.at = time(); h.warp(p, g.gate); state(p, { go: true });
  }
  function stop(p, why = 'O Helper Plus foi desligado.') { if (!p.plus) return; p.plus = null; release(p); if (p.bot) h.helper.stop(p); h.tell(p, why); state(p, { off: true }); }
  // Chama os companheiros com o MU Helper ligado: 50.000 de zen para outro mapa (BF:54).
  function gather(p) {
    for (const o of p.party?.list ?? []) if (o !== p && o.bot && !o.dead && !o.travel && !o.zone.event && !o.plus && !(o.zone === p.zone && Math.hypot(o.x - p.x, o.y - p.y) <= NEAR)) {
      const why = h.can(o, p.plus.ground.gate); if (why) { h.tell(o, why); continue; } if (o.zone.n !== p.zone.n) { if ((o.char.zen ?? 0) < FEE) { h.tell(o, `Você precisa de ${FEE.toLocaleString('pt-BR')} de zen para acompanhar o grupo.`); continue; } o.char.zen -= FEE; h.save(); h.purse(o); } h.join(o, p); o.after = p; }
  }
  const walk = (p, to) => { if (Math.abs(p.x - to.x) <= 2 && Math.abs(p.y - to.y) <= 2) return true; if (!p.path.length && !p.timer) h.march(p, to.x, to.y, 65536); return false; };
  function pulse(p, now) {
    const f = p.after; if (f) { if (!f.plus || !h.players.has(f.id) || p.party !== f.party || p.dead) p.after = null; else if (!p.travel && f.plus.step === 'hunt' && p.zone === f.zone) { if (walk(p, f.plus.ground.spot)) { p.after = null; h.helper.start(p); } } }
    const a = p.plus; if (!a || p.dead || p.travel || a.step === 'back') return; const g = a.ground;
    if (a.step === 'call') { if (p.party && p.party.list[0] !== p) return stop(p); if ((p.party?.list.length ?? 1) >= a.need) go(p); return; } if (p.zone.n !== g.map) return a.step === 'door' && now - a.at < STUCK ? undefined : stop(p);
    if (a.step === 'door') { if (walk(p, g.door)) { a.step = 'wait'; a.at = now; h.tell(p, 'Preparando a entrada no campo de caça.'); if (p.party?.list.length > 1) { gather(p); h.tell(p, 'Esperando os companheiros.'); } } else if (now - a.at > STUCK * 3) stop(p, 'O Helper Plus foi desligado: não achou o caminho até o campo.'); return; }
    if (a.step === 'wait') { const l = p.party?.list ?? [p], close = l.filter(o => o.zone === p.zone && Math.hypot(o.x - p.x, o.y - p.y) <= NEAR).length; if (close >= l.length || now - a.at >= WAIT) { a.step = 'enter'; a.at = now; h.tell(p, 'Entrando no campo de caça.'); } return; }
    if (a.step === 'enter') { if (walk(p, g.spot)) { h.helper.start(p); if (!p.bot) return stop(p); a.step = 'hunt'; h.tell(p, 'Você chegou ao campo de caça. A caçada começou.'); state(p); } else if (now - a.at > STUCK * 3) stop(p, 'O Helper Plus foi desligado: não achou o caminho até o campo.'); return; } if (!p.bot) stop(p);
  }
  // A pessoa voltou à vida: tenta de novo ou, no limite, vai para a área segura. Devolve o portão, ou null.
  function wake(p) {
    const a = p.plus; if (!a?.ground) return null; a.deaths++; if (a.deaths < set(p.char).deaths) { a.step = 'back'; return null; } const g = a.ground.back; stop(p, 'O Helper Plus foi desligado: você passou do limite de mortes.'); return safe && g >= 0 ? g : null;
  }
  // A cada 10 segundos: solta o campo de quem saiu e marca o de quem caça à mão.
  let next = 0; function tick(now) {
    for (const p of h.players.values()) if (p.plus?.step === 'back' && !p.dead && !p.travel) { p.plus.step = 'call'; p.plus.need = 0; go(p); }
    if (now < next) return; next = now + 10000; for (const g of grounds.values()) if (g.who && (!h.players.has(g.who.id) || (g.run ? !g.who.plus : g.who.dead || !inside(g, g.who)))) { g.who = null; g.run = false; }
    for (const p of h.players.values()) if (p.bot && !p.plus && !p.after) for (const g of grounds.values()) if (!g.who && inside(g, p)) g.who = p;
  }
  function message(p, d) {
    if (d.k !== 'plus') return false; const s = set(p.char), int = v => Number.isInteger(v) ? v : -1; if (d.op === 'open') show(p);
    else if (d.op === 'save') { if (areas.some(a => a.n === d.area)) s.area = d.area; if ([0, 1].includes(d.type)) s.type = d.type; if (int(d.el) >= 0 && d.el <= 5) s.el = d.el; if (int(d.deaths) >= 1) s.deaths = Math.min(99, d.deaths); s.stay = d.stay ? 1 : 0; h.save(); }
    else if (d.op === 'start') start(p, { invite: Array.isArray(d.names) ? d.names.filter(n => typeof n === 'string' && n) : [], more: Math.max(0, Math.min(4, int(d.more))), now: !!d.now }); else if (d.op === 'stop') stop(p); else if (d.op === 'cancel') { if (p.plus?.step === 'call') stop(p); } else if (d.op === 'check') h.send(p, { k: 'plusok', i: int(d.i), ok: [...h.players.values()].some(o => o !== p && o.name.toLowerCase() === String(d.name).toLowerCase()) }); return true;
  }
  const leave = p => { p.plus = null; p.after = null; release(p); };
  return { on, areas, grounds, set, refuse, start, stop, pulse, tick, wake, message, find, leave, BOSS: [FEREA, NIXIES] };
}
