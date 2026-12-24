// Comandos especiais de Plugins/LimitedUseCommand.xml (LimitedUseCommand.cpp): presente, compra de zen e de Ruud e a lista dos próximos eventos. Cada um tem a sua chave no painel.
import fs from 'node:fs'; import path from 'node:path';
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), id = (g, i) => g * 512 + i, MIN = 60000;
export const SWITCH = { '/xmasgift': 'cmdpresente', '/buyzen': 'cmdzen', '/buyruud': 'cmdruud', '/eventinfo': 'cmdeventos' };
const SAID = { '/xmasgift': ['Presente de Natal entregue.', 'Você já usou todos os seus presentes de Natal.'], '/buyzen': ['Compra de zen feita.', ''], '/buyruud': ['Compra de Ruud feita.', ''], '/eventinfo': ['', ''] };

// h: items, tell, send, save, purse, live, level(char), vip(conta), coins(conta), grant(conta, moeda, valor), prize(p, tipo, itens), light(p, item, segundos), events(agora) → [[nome, instante | 0 em curso]]
export function loadCommands(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Plugins/LimitedUseCommand.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), num = (a, k) => Number(a[k] ?? 0);
  const list = [...xml.matchAll(/<Command ([^>]*)>([\s\S]*?)<\/Command>/g)].map(([, t, body]) => { const a = attrs(t), r = attrs(/<Reward [^>]*>/.exec(body)?.[0] ?? '');
    // UseHex: o item como o banco o guarda; os que vêm no arquivo só têm tipo, nível e durabilidade.
    const l = [...body.matchAll(/<Item [^>]*>/g)].map(m => attrs(m[0])).map(i => { const b = i.UseHex === '1' ? Buffer.from(i.Hex, 'hex') : null; return { id: b ? id(b[9] >> 4, b[0] | (b[7] & 0x80) << 1) : id(+i.ItemCat, +i.ItemIndex), lv: b ? b[1] >> 3 & 15 : +i.Level, dur: b ? b[2] : 0, mins: +i.ExpireMinutes }; });
    return { n: +a.Id, tag: a.Tag, info: a.SpecialFunction === '1', most: num(a, 'UseCount'), each: a.UseCountLimitType, min: num(a, 'MinLevel'), max: num(a, 'MaxLevel'), vip: Number(a.MinVipType ?? -1), coin: a.CoinType === '2' ? 'goblin' : 'wcoin', price: num(a, 'CoinValue'), zen: num(r, 'Zen'), ruud: num(r, 'Ruud'), l, buffs: [...body.matchAll(/<Buff [^>]*>/g)].map(m => attrs(m[0])).filter(b => b.IsPeriod === '1').map(b => ({ id: id(+b.ItemCat, +b.ItemIndex), secs: b.ExpireMinutes * 60 })) }; });

  // A linha inteira da conversa tem de ser o comando. Devolve false quando não é nenhum deles.
  function run(p, line, now = Date.now()) {
    const c = list.find(c => c.tag === line.trim().toLowerCase()); if (!c) return false; const no = t => { h.tell(p, t); return true; }; if (h.live?.(SWITCH[c.tag]) === false) return no('Este comando está desligado no momento.'); if (p.dead) return no('Agora não.');
    // No original estas três recusas são mudas; aqui dizem o motivo (NOSSO).
    if (c.vip >= 0 && !(h.vip(p.account)?.type > c.vip)) return no('Este comando é só para quem tem VIP.'); const lv = h.level(p.char); if (lv < c.min || lv > c.max) return no(`Este comando vale do nível ${c.min} ao ${c.max}.`);
    const box = c.each === '0' ? p.account : p.char, used = box.cmds?.[c.n] ?? 0, [good, spent] = SAID[c.tag] ?? ['Feito.', 'Você já usou este comando todas as vezes.']; if (c.most > 0 && used >= c.most) return no(spent); if (c.price && h.coins(p.account)[c.coin] < c.price) return no(`Custa ${c.price} ${c.coin === 'wcoin' ? 'WCoin' : 'Goblin Points'}, e você não tem o bastante.`);
    if (c.zen && p.char.zen + c.zen > h.items.MAX_ZEN) return no('Você não consegue carregar mais zen.'); // o original cobra e corta o que passa do limite; aqui a compra é recusada (NOSSO)
    if (c.l.length && !h.prize(p, 17, c.l.map(i => ({ id: i.id, lv: i.lv, skill: 0, luck: 0, opt: 0, dur: i.dur || 1, ...(i.mins && { until: now + i.mins * MIN }) })))) return no('O baú de Gremory está cheio.');
    if (c.price) h.grant(p.account, c.coin, -c.price); if (good) h.tell(p, good); for (const b of c.buffs) { const why = h.light(p, b.id, b.secs); if (why) h.tell(p, why); }
    if (c.zen) p.char.zen += c.zen; if (c.ruud) p.char.ruud = Math.min(2e9, (p.char.ruud ?? 0) + c.ruud); if (c.most > 0) (box.cmds ??= {})[c.n] = used + 1; h.save(); if (c.zen || c.ruud) h.purse(p); if (c.info) info(p, now); return true;
  }
  function info(p, now) { const l = h.events(now); if (!l.length) return h.tell(p, 'Nenhum evento com horário está ligado.'); for (const [name, at] of l) { const m = Math.ceil((at - now) / MIN); h.tell(p, at <= now ? `[${name}] acontecendo agora` : `[${name}] em ${m >= 60 ? `${Math.trunc(m / 60)} h ${m % 60} min` : `${m} min`}`); } }
  return { run, list };
}
