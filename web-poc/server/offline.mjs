// Treino offline: OfflineLevelling.cpp e Plugins/OffLevelling.xml. /offlevel deixa o personagem caçando com as opções do MU Helper depois que a página fecha.
import fs from 'node:fs'; import path from 'node:path';
const HOUR = 3600000, REACH = 12, BARRED = [2031, 883, 884, 1234], DEFENDED = 60000;
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], +m[2]]));

// h: tell, helper, known(p,n), save, purse, vip(p), hop, depart(p), hostile(p) → segundos desde a última defesa, plus(p)
export function loadOffline(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Plugins/OffLevelling.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), G = attrs(/<General ([\s\S]*?)\/>/.exec(xml)[1]), T = attrs(/<Timing ([\s\S]*?)\/>/.exec(xml)[1]), maps = new Map([...xml.matchAll(/<Map (Number=[^>]*)\/>/g)].map(m => attrs(m[1])).map(a => [a.Number, a]));
  const on = /<OffLevelling[^>]*Enable="1"/.test(xml), rules = { every: G.ChargeInterval * 1000, coin: G.CoinType, price: G.CoinValue, max: G.MaxDuration * HOUR, vip: G.MaxVipDuration * HOUR, safe: G.ImmortalToPlayers === 1, calm: G.ImmortalToMonsters === 1, death: G.DisconnectAfterDeath === 1, hit: G.HitInterval }, time = () => h.now?.() ?? Date.now();
  const open = () => { const d = new Date(time()), m = d.getHours() * 60 + d.getMinutes(), a = T.StartHour * 60 + T.StartMinute, b = T.EndHour * 60 + T.EndMinute; return a <= b ? m >= a && m <= b : m >= a || m <= b; };
  const charge = p => { const m = maps.get(p.zone.n), n = m && m.CoinType !== -1 ? m.CoinValue : rules.price; if ((p.char.zen ?? 0) < n) return false; p.char.zen -= n; h.save(); return true; };
  function refuse(p) {
    if (!on) return 'O treino offline está desligado.'; if (p.offline) return 'O treino offline já está ligado.'; if (p.dead || p.travel) return 'Você está fora de combate.'; if (h.hostile(p) < DEFENDED) return 'Espere um minuto depois de se defender de outro jogador.'; if (p.trade || p.vault || p.shop || p.box || p.stall || p.mixing || p.duel || p.zone.event) return 'Termine o que está aberto primeiro.';
    if (maps.get(p.zone.n)?.Disable) return 'O treino offline não funciona neste mapa.'; if (p.zone.world.attr(p.x, p.y) & 1) return 'Saia da área segura antes.'; if (!open()) return 'O treino offline está fora do horário.'; const s = h.helper.set(p.char), n = s.skills[0]; if (BARRED.includes(n)) return 'A magia básica do MU Helper não serve para o treino offline.';
    return n && h.known(p, n) || p.party && s.buffs.some(n => n && h.known(p, n)) ? '' : 'Escolha uma magia básica no MU Helper primeiro.';
  }
  function start(p) {
    const why = refuse(p); if (why) return h.tell(p, why); if (!p.bot) { h.helper.start(p); if (!p.bot) return; } if (!charge(p)) return h.tell(p, `O treino offline custa ${rules.price} de zen por hora, e você não tem.`); const now = time(); p.offline = { since: now, paid: now, x: p.x, y: p.y, hit: rules.hit }; p.bot.x = p.x; p.bot.y = p.y;
    h.purse(p); h.tell(p, `Treino offline ligado por até ${h.vip(p) ? rules.vip / HOUR : rules.max / HOUR} horas. A página vai fechar; entre de novo quando quiser.`); const ws = p.ws; ws.close(1000, 'treino offline');
  }
  // A conexão caiu: quem está em treino fica no mapa sem página.
  function hold(p) { if (!p.offline || p.dead) return false; p.ws = { readyState: 3, send() {}, close() {}, terminate() {} }; return true; }
  function pulse(p) {
    const o = p.offline; if (!o || p.ws.readyState === 1 || p.travel) return; const now = time(), over = p.dead ? rules.death : !p.bot && !h.plus(p) || !open() || now - o.since > (h.vip(p) ? rules.vip : rules.max); if (now - o.paid > rules.every) { o.paid = now; if (!charge(p)) return h.depart(p); } if (over) return h.depart(p);
    if (!p.dead && (Math.abs(p.x - o.x) > REACH || Math.abs(p.y - o.y) > REACH)) h.hop(p, o.x, o.y);
  }
  const shielded = (p, by) => !!p?.offline && (by?.ws ? rules.safe : rules.calm);
  return { on, rules, maps, refuse, start, hold, pulse, shielded, open };
}
