// Bônus de experiência e de itens por horário: BonusEvent.cpp. Quem administra liga e escolhe os horários no painel; a lista começa com os do BonusEvent.xml, desligada.
// A experiência soma à taxa do servidor junto com o VIP (ExpCalc.lua, fórmula 0): o 1.5 do arquivo é +150%.
import fs from 'node:fs'; import path from 'node:path';
const MOST = 20, CLOCK = /^([01]\d|2[0-3]):[0-5]\d$/, mins = t => +t.slice(0, 2) * 60 + +t.slice(3), two = n => String(n).padStart(2, '0');
export function readBonus(dataDir) {
  const x = fs.readFileSync(path.join(dataDir, 'Events/BonusEvent.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '');
  return [...x.matchAll(/<Event ([^>]*)\/>/g)].map(([, t]) => { const a = Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], +m[2]])); return { days: a.DayOfWeek === -1 ? [0, 1, 2, 3, 4, 5, 6] : [a.DayOfWeek - 1], from: `${two(a.StartHour)}:${two(a.StartMinute)}`, to: `${two(a.EndHour)}:${two(a.EndMinute)}`, xp: Math.round(a.ExpMultiplier * 100), drop: a.ItemDropBonus }; });
}
// Confere o que veio do painel. Devolve o texto do erro, ou a lista limpa.
export function checkBonus(l) {
  if (!Array.isArray(l) || l.length > MOST) return `São no máximo ${MOST} horários.`; const out = [];
  for (const [i, o] of l.entries()) {
    const n = `Horário ${i + 1}: `, days = [0, 1, 2, 3, 4, 5, 6].filter(d => Array.isArray(o?.days) && o.days.includes(d)); if (!days.length) return n + 'escolha pelo menos um dia.'; if (typeof o.from !== 'string' || typeof o.to !== 'string' || !CLOCK.test(o.from) || !CLOCK.test(o.to)) return n + 'preencha o começo e o fim.'; if (o.from === o.to) return n + 'o começo e o fim são iguais.';
    if (![o.xp, o.drop].every(v => Number.isInteger(v) && v >= 0 && v <= 1000)) return n + 'XP e itens vão de 0 a 1000%.'; if (!o.xp && !o.drop) return n + 'coloque um bônus de XP ou de itens.'; out.push({ days, from: o.from, to: o.to, xp: o.xp, drop: o.drop });
  } return out;
}
// O primeiro da lista que vale agora, como no servidor. NOSSO: pode passar da meia-noite (22:00 às 02:00), e aí o dia é o do começo; o minuto do fim não conta.
export function bonusAt(l, d) {
  const m = d.getHours() * 60 + d.getMinutes(), day = d.getDay(), past = (day + 6) % 7;
  return l.find(o => { const a = mins(o.from), b = mins(o.to); return a < b ? o.days.includes(day) && m >= a && m < b : o.days.includes(day) && m >= a || o.days.includes(past) && m < b; }) ?? null;
}
export function loadBonus(dataDir, h) {
  const start = readBonus(dataDir); let now = null, key = ''; const conf = () => h.site.set.bonus ?? { on: false, l: start }, said = o => [o.xp && `+${o.xp}% de experiência`, o.drop && `+${o.drop}% de itens`].filter(Boolean).join(' e ');
  function tick(t = Date.now()) { const c = conf(), o = c.on ? bonusAt(c.l, new Date(t)) : null, k = o ? JSON.stringify(o) : ''; now = o; if (k === key) return; const had = key; key = k; h.all(o ? `[Bônus] ${said(o)} até ${o.to}.` : had && '[Bônus] O horário de bônus acabou.'); }
  tick(); return { tick, conf, start, get now() { return now; }, get xp() { return now?.xp ?? 0; }, get drop() { return now?.drop ?? 0; }, greet: p => { if (now) h.tell(p, `[Bônus] ${said(now)} até ${now.to}.`); } };
}
