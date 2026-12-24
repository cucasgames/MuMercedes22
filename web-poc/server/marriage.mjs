// Casamento: /prop, /accept, /teleport e /divorce, na igreja de Devias.
// Fontes: Marry.cpp (Propose, Accept, Divorce, CheckPosition) e GMMng.cpp (406 e CheckTraceMarryCondition). Números: MarriageSystem.xml, PlayerKillSystem.xml e Warps/MoveLevel.xml.
// Fica salvo no personagem: wed, o nome de quem casou com ele. O cliente não tem tela disto: tudo é pela conversa.
import fs from 'node:fs';
import path from 'node:path';
const id = (g, i) => g * 512 + i, ANSWER = 60000, MALE = 0x2C5B, FEMALE = 0x13A4, bit = (mask, cls) => !!(mask & 1 << cls), both = (a, b) => bit(MALE, a) === bit(MALE, b) || bit(FEMALE, a) === bit(FEMALE, b);
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2].trim()])), among = (n, a, b) => n >= a && n <= b;
// Mapas de onde o par não puxa ninguém: eventos, cerco, Crywolf, Kalima, chefes e Arca (GMMng.cpp, dump 1404211C6).
const barred = n => among(n, 11, 32) || n === 9 || n === 34 || n === 36 || n === 39 || among(n, 45, 49) || n === 53 || among(n, 82, 90) || among(n, 96, 99) || n === 139;

export function loadMarriage(dataDir, h) { // h: items, players, chars, tell, all, send, near, purse, save, toss, total, pk, battle, enter, travel, now
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), xml = read('MarriageSystem.xml'), tag = n => attrs(new RegExp(`<${n}\\s([^>]*)>`).exec(xml)?.[1] ?? ''), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s([^>]*)>`, 'g'))].map(m => attrs(m[1]));
  const R = tag('MarrySystem'), L = tag('Location'), W = tag('WeddingSettings'), G = tag('WeddingGift'), list = n => rows(new RegExp(`<${n}[\\s\\S]*?</${n}>`).exec(xml)?.[0] ?? '', 'Item').map(a => ({ side: +a.Side, id: id(+a.ItemCat, +a.ItemIndex), n: +a.ItemCount }));
  const set = { on: R.Enable === '1', level: +R.ReqLevel, zen: +R.ReqMoney, divorce: R.AllowDivorce === '1', same: W.Homosexual === '1', needs: W.ReqSpecialItem === '1' ? list('WeddingSettings') : [], gifts: G.Enable === '1' ? list('WeddingGift') : [], map: +L.MapNumber, x0: +L.StartX, y0: +L.StartY, x1: +L.EndX, y1: +L.EndY };
  const levels = rows(read('Warps/MoveLevel.xml'), 'Move'), blocked = new Set(rows(read('PlayerKillSystem.xml'), 'PK').filter(a => a.CanTeleportByMarry === '0').map(a => +a.Level));
  const now = h.now ?? Date.now, asks = new Map(), inChurch = p => p.zone.n === set.map && !p.zone.event && among(p.x, set.x0, set.x1) && among(p.y, set.y0, set.y1), find = name => [...h.players.values()].find(p => p.name.toLowerCase() === name.toLowerCase());
  const owned = (p, i) => Object.entries(p.char.items).filter(([, it]) => it.id === i), has = (p, side) => set.needs.filter(e => e.side === side).every(e => owned(p, e.id).reduce((t, [, it]) => t + (it.dur || 1), 0) >= e.n);
  const take = (p, side) => { for (const e of set.needs.filter(e => e.side === side)) { let left = e.n; for (const [k, it] of owned(p, e.id)) { if (!left) break; const n = Math.min(left, it.dur || 1); left -= n; if (n >= (it.dur || 1)) delete p.char.items[k]; else it.dur -= n; } } };
  const gift = (p, side) => { for (const e of set.gifts.filter(e => e.side === side)) for (let i = 0; i < e.n; i++) { const it = { id: e.id, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; if (h.items.put(p.char, it) < 0) h.toss(p, it); } };

  function propose(p, name) {
    const q = find(name); if (!q || q.travel) return 'Este personagem não está no jogo.'; if (q === p) return 'Você não pode casar com você mesmo. Procure alguém pelo servidor.'; if (!set.on) return 'O casamento está desligado.';
    if (p.char.wed || q.char.wed) return 'Um dos dois já é casado.'; if (!set.same && both(p.char.cls, q.char.cls)) return 'Neste servidor, o casamento é entre uma classe masculina e uma feminina.';
    if (p.char.zen < set.zen || q.char.zen < set.zen) return `Falta zen: cada um paga ${set.zen.toLocaleString('pt-BR')}.`; if (h.total(p.char) < set.level || h.total(q.char) < set.level) return `Os dois precisam ter nível ${set.level} ou mais.`;
    if (!inChurch(p) || !inChurch(q)) return `Os dois precisam estar no altar da igreja de Devias (${set.x0} a ${set.x1}, ${set.y0} a ${set.y1}).`; if (!has(p, 1) || !has(q, 2)) return 'Falta o item exigido para casar.';
    asks.set(q, { p, at: now() }); h.tell(q, `${p.name} quer casar com você. Responda com /accept em até 60 segundos.`); h.tell(p, 'Seu pedido foi enviado.'); return '';
  }
  function accept(p) {
    const a = asks.get(p), q = a?.p; if (!a) return 'Ninguém pediu você em casamento.'; if (now() - a.at > ANSWER || !h.players.has(q.id)) { asks.delete(p); return 'O prazo para responder acabou.'; }
    if (!inChurch(p) || !inChurch(q)) return 'Os dois precisam estar no altar da igreja de Devias.'; if (p.char.wed || q.char.wed) { asks.delete(p); return 'Um dos dois já é casado.'; }
    if (p.char.zen < set.zen || q.char.zen < set.zen) return 'Um dos dois não tem zen suficiente.'; if (!has(p, 2) || !has(q, 1)) return 'Falta o item exigido para casar.'; // o original confere o zen com uma conta que nunca recusa; aqui vale a regra do pedido
    asks.delete(p); asks.delete(q); take(p, 2); take(q, 1); for (const [me, other, side] of [[p, q, 2], [q, p, 1]]) { me.char.wed = other.name; me.char.zen -= set.zen; h.tell(me, 'Parabéns! Vocês se casaram! Use /teleport para ir até o seu par.'); gift(me, side); for (const o of h.players.values()) if (h.near(o, me)) h.send(o, { k: 'rocket', x: me.x, y: me.y }); }
    h.save(); h.purse(p); h.purse(q); h.all(`Felicidades aos recém-casados: ${q.name} e ${p.name}!`); return '';
  }
  function divorce(p) {
    const name = p.char.wed; if (!name) return 'Você não é casado.'; if (!set.divorce) return 'O divórcio não é permitido.'; delete p.char.wed; const c = h.chars().find(c => c.name === name); if (c?.wed === p.name) delete c.wed; const q = find(name); if (q) h.tell(q, `${p.name} se divorciou de você.`); h.save(); return h.tell(p, 'Vocês se divorciaram.'), '';
  }
  function visit(p) {
    if (!p.char.wed) return 'Você não é casado.'; const q = find(p.char.wed); if (!q) return 'O seu par não está no jogo.'; if (q.dead || q.travel || p.dead || p.travel) return 'Agora não.';
    const n = q.zone.n, mine = h.total(p.char), at = levels.find(a => +a.MapNumber === n && among(q.x, +a.StartX, +a.EndX) && among(q.y, +a.StartY, +a.EndY)); if (q.zone.event || p.zone.event || barred(n) || h.battle(n) || h.closed(q)) return 'Não dá para ir até onde o seu par está.';
    if (!at) return 'Não dá para ir até onde o seu par está.'; const min = +at.Level, max = +(at.MaxLevel ?? -1); if (mine < min) return `É preciso ter nível ${min} ou mais para ir até lá.`; if (max > 0 && mine > max) return `O nível máximo para ir até lá é ${max}.`;
    if (h.busy(p)) return 'Feche a janela aberta antes.'; const why = h.enter(p, n); if (why) return why; if (blocked.has(h.pk(p))) return 'Quem está fora da lei não pode ir até o par.'; h.travel(p, { map: n, x: q.x, y: q.y, dir: q.dir }); return '';
  }
  return { set, levels, blocked, find,
    leave(p) { asks.delete(p); for (const [q, a] of asks) if (a.p === p) asks.delete(q); },
    // Comandos da conversa. true: era um deles.
    say(p, t) { const m = /^\/(prop|accept|teleport|divorce)(?:\s+(\S+))?$/i.exec(t); if (!m) return false; const c = m[1].toLowerCase(), why = c === 'prop' ? m[2] ? propose(p, m[2]) : 'Escreva /prop e o nome de quem você quer pedir.' : c === 'accept' ? accept(p) : c === 'divorce' ? divorce(p) : visit(p); if (why) h.tell(p, why); return true; }
  };
}
