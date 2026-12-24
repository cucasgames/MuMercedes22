// Monster Soul: os conversores 14,460 a 14,464. MonsterSoul.cpp (GameServer), MonsterSoul_DS.cpp (DataServer), Items/Drop/MonsterSoulConversion.xml e MonsterSoulReward.xml.
// O conversor sai da loja de Ruud. Cada semana sorteia o monstro de cada nível; com as almas completas, ele se troca por prêmios.
// No item: soul { end, area, n, st } com st 0 juntando, 1 completo, 2 vencido. Na ficha: souls { week, left }.
import fs from 'node:fs'; import path from 'node:path';
import { refusal } from '../web/rules.js';
const id = (g, i) => g * 512 + i, attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]])), MIN = 60000, SPAN = 15;
const NAMES = ['', 'Ruud', 'Elemental', 'Acessórios']; // Text.bmd 4679, 5482 e 5483
export function loadSouls(dataDir, file, { items, drops, tell, send, purse, save, room, monster, map, now = () => Date.now(), roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Items/Drop', f + '.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), X = read('MonsterSoulConversion'), num = (t, k) => attrs(new RegExp(`<${t} [^>]*>`).exec(X)[0])[k];
  const WEEKLY = num('MonsterSoulConversion', 'WeeklyPurchasesNumber'), RESET = attrs(/<WeeklyReset [^>]*>/.exec(X)[0]), KINDS = new Map();
  for (const [, t] of /<ConverterSettings>([\s\S]*?)<\/ConverterSettings>/.exec(X)[1].matchAll(/<Converter ([^>]*)\/>/g)) { const a = attrs(t); KINDS.set(id(a.Cat, a.Index), { level: a.Level, req: a.ReqSoulNumber, areas: [] }); }
  for (const [, lv, body] of /<MonsterSettings>([\s\S]*?)<\/MonsterSettings>/.exec(X)[1].matchAll(/<Converter Level="(\d+)">([\s\S]*?)<\/Converter>/g)) for (const [, t] of body.matchAll(/<Area ([^>]*)\/>/g)) { const a = attrs(t); [...KINDS.values()].find(k => k.level === +lv).areas.push({ id: a.ID, map: a.MapNumber, mob: a.MonsterIndex, need: a.ReqSoulNumber, rate: a.DropRate }); }
  const PRIZES = new Map([...read('MonsterSoulReward').matchAll(/<Converter Level="(\d+)">([\s\S]*?)<\/Converter>/g)].map(([, lv, b]) => [+lv, new Map([...b.matchAll(/<Category Number="(\d+)">([\s\S]*?)<\/Category>/g)].map(([, n, c]) => [+n, [...c.matchAll(/<RewardKind [^>]*>([\s\S]*?)<\/RewardKind>/g)].map(([, r]) => [...r.matchAll(/<Reward ([^>]*)\/>/g)].map(m => attrs(m[1])))]))]));
  // A semana vale até a próxima quinta às 10:30: GetNextResetTime e InitWeekInfo.
  const following = t => { const d = new Date(t); d.setHours(RESET.Hour, RESET.Minute, RESET.Second, 0); d.setDate(d.getDate() + (RESET.Day - d.getDay() + 7) % 7); if (d.getTime() <= t) d.setDate(d.getDate() + 7); return d.getTime(); };
  let week = null; try { week = JSON.parse(fs.readFileSync(file, 'utf8')); } catch { /* primeira vez */ }
  function current() {
    const t = now(); if (week && t < week.end) return week; const picks = {};
    for (const k of KINDS.values()) { const l = [...k.areas], out = []; while (out.length < k.req && l.length) out.push(l.splice(roll(l.length), 1)[0].id); picks[k.level] = out; }
    week = { end: following(t), picks }; fs.writeFileSync(file, JSON.stringify(week)); return week;
  }
  const kind = i => KINDS.get(i), is = i => KINDS.has(i), areas = it => (it.soul?.l ?? []).map(([a, n]) => ({ ...kind(it.id).areas.find(x => x.id === a), n }));
  // Dez minutos antes da virada até um minuto depois não se vende: IsBuyTime.
  function selling() { const d = new Date(now()); if (d.getDay() !== RESET.Day) return true; const m = d.getHours() * 60 + d.getMinutes(), r = RESET.Hour * 60 + RESET.Minute; return m < r - 10 || m > r + 1; }
  const left = c => { const w = current().end; if (c.souls?.week !== w) c.souls = { week: w, left: WEEKLY }; return c.souls.left; };
  // CanBuyConverter: um de cada nível na mochila e três compras por semana.
  function refuse(c, i) { if (!is(i)) return ''; if (Object.values(c.items).some(it => it.id === i)) return 'Não é possível carregar mais de um conversor de almas deste nível.'; if (!selling()) return 'Os conversores estão sendo carregados de magia. Volte em alguns minutos.'; return left(c) > 0 ? '' : 'Você já comprou os três conversores desta semana.'; }
  function bought(c, it) { if (!is(it.id)) return; const w = current(); it.soul = { end: w.end, st: 0, l: w.picks[kind(it.id).level].map(a => [a, 0]) }; left(c); c.souls.left--; }
  function check(it) { if (it.soul?.st === 0 && it.soul.end <= now()) it.soul.st = 2; return it.soul?.st; }
  // GainSoul: cada monstro da área tem 45% de chance de dar uma alma.
  function gain(p, type) {
    let any = false; for (const it of Object.values(p.char.items)) {
      if (!is(it.id) || check(it) !== 0) continue; for (const g of it.soul.l) { const a = kind(it.id).areas.find(x => x.id === g[0]); if (a?.mob !== type || g[1] >= a.need || roll(1000000) >= a.rate) continue; g[1]++; any = true; if (areas(it).every(x => x.n >= x.need)) { it.soul.st = 1; tell(p, 'As almas necessárias foram reunidas. Use o conversor para trocar por itens.'); } }
    } if (any) { save(); purse(p); }
  }
  // MonsterDie: quem matou, ou o grupo no mesmo mapa a menos de 15 casas.
  function slain(p, type, mates) { for (const o of mates?.length ? mates.filter(o => o.zone === p.zone && Math.trunc(Math.hypot(o.x - p.x, o.y - p.y)) < SPAN) : [p]) gain(o, type); }
  const choices = i => [...PRIZES.get(kind(i).level).keys()].map(n => ({ n, name: NAMES[n] }));
  // Botão direito no conversor: abre a escolha. Devolve false se não é conversor.
  function use(p, from) {
    const it = p.char.items[from]; if (!it || !is(it.id)) return false; const st = check(it);
    if (st === 2) tell(p, 'O prazo acabou e o conversor perdeu o efeito.'); else if (st !== 1) tell(p, 'Ainda faltam almas neste conversor.'); else send(p, { k: 'soul', at: from, name: items.defs.get(it.id).name, l: choices(it.id) }); return true;
  }
  // UseConverter: um prêmio de cada RewardKind; pede 4 por 4 casas livres.
  function convert(p, from, n) {
    const c = p.char, it = c.items[from]; if (!it || !is(it.id) || p.trade || p.vault || p.stall || p.dead || check(it) !== 1) return; const list = PRIZES.get(kind(it.id).level).get(n); if (!list) return;
    if (!room(c)) return tell(p, 'Deixe um espaço de 4 por 4 livre no inventário.'); const got = [];
    for (const l of list) { let r = roll(1000000); const a = l.find(a => (r -= a.Rate) < 0); if (a) got.push(drops.forge({ ...a, Cat: a.ItemCat, Index: a.ItemIndex, MinLevel: a.ItemMinLevel, MaxLevel: a.ItemMaxLevel })); }
    delete c.items[from]; for (const o of got) items.put(c, o); save(); purse(p); send(p, { k: 'soulbye' }); tell(p, `Você ganhou: ${got.map(o => items.defs.get(o.id).name + (o.dur > 1 && o.id === id(12, 288) ? ` x${o.dur}` : '')).join(', ')}.`);
  }
  function message(p, d) { if (d.k !== 'soul') return false; if (Number.isInteger(d.at) && Number.isInteger(d.n)) convert(p, d.at, d.n); return true; }
  const day = t => new Date(t).toLocaleString('pt-BR', { day: '2-digit', month: '2-digit', hour: '2-digit', minute: '2-digit' });
  // Dica: Text.bmd 5469 a 5472 e 5488. Sem dono (na loja), mostra os monstros da semana.
  function tips(it) {
    if (!is(it.id)) return []; const w = current(), st = check(it) ?? 0, l = it.soul ? areas(it) : w.picks[kind(it.id).level].map(a => ({ ...kind(it.id).areas.find(x => x.id === a), n: 0 }));
    if (st === 2) return [['r', 'O prazo acabou e o conversor perdeu o efeito.']]; return [...l.map(a => [a.n >= a.need ? 's' : 'a', `Alma de ${monster(a.mob)} (${map(a.map)}): ${a.n}/${a.need}`]), st === 1 ? ['s', 'Almas reunidas! Clique com o botão direito para trocar.'] : ['o', `Junte as almas até ${day(it.soul?.end ?? w.end)}.`]];
  }
  if (KINDS.size !== 5 || PRIZES.size !== 5 || [...KINDS.values()].some(k => !k.areas.length)) throw new Error('Arquivos do Monster Soul incompletos');
  return { is, use, message, convert, slain, refuse, bought, tips, left, current, selling, choices, following, WEEKLY };
}
