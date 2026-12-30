// O que cai dos monstros, o que as poções fazem e o que pode ser largado. Sorteios de ItemDropControl.cpp; poções de CGUseItemRecv (protocol.cpp) e gObjRestPotionFill (user.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { total } from '../web/rules.js';
const int = Math.trunc, id = (g, i) => g * 512 + i, between = (v, a, b) => v >= a && v <= b;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));

const { zen: ZEN, itens: TIMES, maximo: MOST, chao: FLOOR, dono: OWNER } = JSON.parse(fs.readFileSync(new URL('./precos.json', import.meta.url), 'utf8')); if (!(TIMES >= 1 && TIMES <= 1000 && Number.isInteger(MOST) && MOST >= 1 && MOST <= 50)) throw new Error('precos.json: itens vai de 1 a 1000 e maximo de 1 a 50'); if (!(ZEN >= 1 && ZEN <= 1000)) throw new Error('precos.json: zen vai de 1 a 1000'); // NOSSO: no lugar do ZenDropMultipler
if (!(FLOOR >= 5 && FLOOR <= 600)) throw new Error('precos.json: chao vai de 5 a 600 segundos'); if (!(OWNER >= 0 && OWNER <= FLOOR)) throw new Error('precos.json: dono vai de 0 até o valor de chao'); export const OWNER_TIME = OWNER * 1000, ZEN_TIME = FLOOR * 1000, ITEM_TIME = FLOOR * 1000; // NOSSO: no original, 15 s para o zen, 20 s para os itens e 10 s só para o dono
export function loadDrops(dataDir, items, gear, map = 0, roll = n => Math.floor(Math.random() * n), season = () => false, times = TIMES, most = MOST) { // season: chave do festival no painel
  const read = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), rows = f => [...read(f).matchAll(/<DropItem ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); for (const k in a) if (/^-?\d+$/.test(a[k])) a[k] = +a[k]; if (/^\d+;\d+$/.test(a.SocketCount)) { const [lo, hi] = a.SocketCount.split(';'); a.SocketCount = +lo > 0 ? +hi : 0; } return a; }).filter(a => items.defs.has(id(a.Cat, a.Index)));
  const ini = f => { const t = fs.readFileSync(path.join(dataDir, f), 'latin1'); return k => { const m = new RegExp(`^\\s*${k}\\s*=\\s*(-?[\\d.]+)`, 'm').exec(t); if (!m) throw new Error(`Falta em ${f}: ${k}`); return +m[1]; }; };
  const all = rows('Items/Drop/AllMonsterBag.xml'), common = ini('Common.ini');
  // Itens de evento: só os tipos ligados. 12 são as cartas dos minigames, 14 o pergaminho do Evolution Monster, 18 os símbolos elementais e 19 os sinos das asas (IsEventEnable).
  const flags = ini('Items/Drop/EventItemDrop.ini'), games = f => +/^\s*(?:Event)?Enable\s*=\s*(\d+)/m.exec(read(`Events/MiniGames/${f}.ini`))[1], lit = { 12: games('MuRummy') || games('JewelBingo') || games('NumericBaseBall') || /<BombGame [^>]*Enable="1"/.test(read('Events/MiniGames/BombGame.xml')), 14: /<EvolutionMonster [^>]*Enable="1"/.test(read('Events/EvolutionMonsterEvent.xml')), 18: flags('ElementalSymbolDrop'), 19: flags('WingSolutionDrop'), 8: () => season('cereja') || flags('CherryBlossomEvent'), 21: () => season('bordo') || flags('AutumnEvent') }, festive = rows('Items/Drop/EventItemMonsterBag.xml').filter(e => lit[e.EventType] && e.Rate > 0);
  // Cada mapa tem a sua lista por monstro (EachMonsterMapList.xml); só é lida quando o primeiro monstro de lá cai.
  const books = new Map(), files = new Map([...read('Items/Drop/EachMonsterMapList.xml').matchAll(/<Map Number="(\d+)" FileName="([^"]+)"/g)].reverse().map(m => [+m[1], m[2]])), NONE = new Map();
  const book = n => { if (!books.has(n)) { const by = new Map(); if (files.has(n)) for (const e of rows('Items/Drop/EachMonsterMapDrop/' + files.get(n))) (by.get(e.MonsterID) ?? by.set(e.MonsterID, []).get(e.MonsterID)).push(e); books.set(n, files.has(n) ? by : NONE); } return books.get(n); };
  const each = (n, m, p) => (book(n).get(m.type - 256) ?? []).filter(e => ((e.MonsterElement ?? -1) === -1 || e.MonsterElement === (m.el ?? 0)) && suits(e, p));
  // Peças de conjunto (SetItemMonsterBag.xml): Land of Trials para a guilda dona do castelo e a aliança dela; Acheron para quem venceu a Arca Battle.
  const suitsOf = new Map([...read('Items/Drop/SetItemMonsterBag.xml').matchAll(/<Map Number="(\d+)" DropFlag="(\d+)">([\s\S]*?)<\/Map>/g)].map(([, n, f, b]) => [+n, { flag: +f, l: [...b.matchAll(/<DropItem ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); for (const k in a) if (/^-?\d+$/.test(a[k])) a[k] = +a[k]; return a; }).filter(a => items.defs.has(id(a.Cat, a.Index))) }]));
  const TOP = common('Is28Option') ? 8 : 5;

  const fits = (v, a, b) => (a < 0 || v >= a) && (b < 0 || v <= b), suits = (e, p) => fits(total(p), e.PlayerMinLevel, e.PlayerMaxLevel) && fits(0, e.PlayerMinReset, e.PlayerMaxReset); // não há reset
  const pick = list => { let n = 1 + roll(1000000); for (const e of list) if ((n -= e.Rate) <= 0) return e; return null; };
  // Armas de maestria (Exc -10): um dos jogos de opções do arquivo, com a sorte, a magia e o bônus dele (DrawMasteryExcOption).
  const fixed = new Map(); for (const [, t] of read('Items/Mastery/MasteryWeaponExcellentOption.xml').matchAll(/<Item ([^>]*)\/>/g)) { const a = attrs(t), i = id(+a.Cat, +a.Index); (fixed.get(i) ?? fixed.set(i, []).get(i)).push({ ka: +a.KindA, rate: +a.Rate, luck: +a.LuckRate, skill: +a.SkillRate, more: +a.BonusOption, l: a.ExcOption.split(';').map(Number).filter(n => n >= 0) }); }
  function masterly(d) { const l = fixed.get(d.id); if (!l) return null; let n = 1 + roll(1e6); const s = l.find(s => s.ka === d.ka && (n -= s.rate) <= 0); if (!s) return { skill: 0, luck: 0 }; const bits = s.l.filter(n => n < 6).reduce((b, n) => b | 32 >> n, 0), ext = s.l.filter(n => n >= 6); return { ...(bits && { exc: bits }), ...(ext.length && { ext }), ...(s.more > 0 && { more: s.more }), skill: d.skill && roll(1e6) < s.skill ? 1 : 0, luck: roll(1e6) < s.luck ? 1 : 0 }; }
  const grade = e => e.MaxLevel <= 0 ? 0 : e.MaxLevel <= e.MinLevel ? e.MinLevel : e.MinLevel + roll(e.MaxLevel - e.MinLevel + 1);
  const official = () => { const n = roll(3); return roll(100) < [4, 8, 12][n] ? 3 - n : 0; }; // Option -2: só em excelentes, pingentes e anéis
  function forge(e) {
    const d = items.defs.get(id(e.Cat, e.Index)), best = e.Exc === -10 ? masterly(d) : null; if (best) { const it = { id: d.id, lv: grade(e), opt: e.Option === -1 ? roll(TOP) : e.Option > 0 ? e.Option : 0, ...best }; it.dur = e.Durability || items.durability(d, it.lv, it); return items.whole(it); } const lot = /^-3;(\d+)/.exec(e.Exc), marks = e.Exc === -2 || e.Exc === -10 || lot ? gear.excellent(d, roll, lot ? +lot[1] : undefined) : {}, exc = marks.exc || marks.ext, maybe = (v, n) => v === -1 ? (roll(100) < n ? 1 : 0) : v > 0 ? 1 : 0;
    const it = { id: d.id, lv: grade(e), skill: d.skill ? (exc || e.SetItem === 1 ? 1 : maybe(e.Skill ?? 0, 50)) : 0, luck: maybe(e.Luck ?? 0, 50), opt: e.Option === -1 ? roll(TOP) : e.Option === -2 && (exc || d.ka === 2 || d.ka === 4) ? official() : e.Option > 0 ? e.Option : 0 }; Object.assign(it, marks, e.SetItem === 1 && gear.ancient(d, roll), gear.holes(d, roll, e.SocketCount ?? 0), gear.grades(d, roll)); gear.birth?.(it, e); gear.mark?.(it, d, lot ? +lot[1] : e.Exc === -2 || e.Exc === -10 ? undefined : 0); it.dur = e.Durability || items.durability(d, it.lv, it); return items.whole(it);
  }
  // NOSSO: cada item cai `times` vezes mais. O que falta para isso é sorteado à parte, na mesma lista, tantas vezes quanto a parte dela no sorteio pede: a chance de cada item cresce por igual.
  const extraOf = share => { const n = share * (times - 1), k = int(n); return k + (roll(1e6) < (n - k) * 1e6 ? 1 : 0); };
  // Entre o que cairia, fica o mais raro: joias e itens excelentes, de conjunto ou com soquete na frente, e depois a menor chance na lista original daquele monstro.
  const GEM = new Set([id(14, 13), id(14, 14), id(14, 16), id(14, 22), id(12, 15)]);
  // MainItemDropControl. p: ficha de quem matou; m: monstro; exp: experiência-base que vale para o zen. Devolve [{ it } ou { zen, far }].
  // plus: % a mais de itens de quem mais bateu (selos e amuletos): GetItemDropBonusRate. As faixas do zen e do resto andam junto.
  // again: % do VIP. Cada 100 é mais um sorteio de item, sem zen. NOSSO: na conta do servidor o total do sorteio cresce junto com o bônus, e +200% só levaria os itens de 7,5% para 8%.
  // more: { map, castle, arca }: o mapa onde caiu e o que a pessoa é, para as listas de cada mapa e para os conjuntos.
  function fall(p, m, exp, plus = 0, again = 0, more = {}) {
    const at = more.map ?? map;
    const out = []; if (total(p) <= 20 && roll(10000) < 2000) out.push({ it: { id: id(14, 0), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } });
    const a = plus > 0 ? int(180 * (100 + plus) / 100) : 180, b = a + (plus > 0 ? int(2000 * (100 + plus) / 100) : 2000), r = roll(Math.max(2396, b + 213)); let e = null;
    if (r < a) e = pick(all.filter(e => fits(m.level, e.MonsterMinLevel, e.MonsterMaxLevel) && suits(e, p))); else if (r < b) e = pick(each(at, m, p));
    else if (r === b) { e = pick(festive.filter(e => (typeof lit[e.EventType] !== 'function' || lit[e.EventType]()) && (e.MonsterID === -1 || e.MonsterID === m.type - 256) && fits(m.level, e.MonsterMinLevel, e.MonsterMaxLevel) && suits(e, p) && (e.EventType !== 18 || m.el))); if (e?.EventType === 18) e = { ...e, Index: e.Index + m.el - 1 }; } // EventItemDrop, casa 2180
    else if (r <= b + 12 && suitsOf.has(at)) { const s = suitsOf.get(at); e = s.flag === 1 && !more.castle || s.flag === 2 && !more.arca ? null : pick(s.l.filter(e => fits(m.level, e.MonsterMinLevel, e.MonsterMaxLevel) && suits(e, p))); if (e) return [...out, { it: ancient(e) }]; }
    else if (r < b + 213 && exp > 1) { const zen = int(int(exp / 2) * ZEN); if (zen > 0) { out.push({ zen }); if (roll(10000) < 5) for (let i = 0; i < 4; i++) out.push({ zen, dx: roll(3) - 2, dy: roll(3) - 2 }); } } // de 2181 a 2192: conjuntos; sem lista no mapa, a faixa é do zen
    const R = Math.max(2396, b + 213), odds = new Map(), made = (e, share, make = forge) => { const it = make(e); odds.set(it, share * e.Rate); return it; };
    if (e) out.push({ it: made(e, r < a ? a / R : r < b ? (b - a) / R : 1 / R) });
    for (let n = int(again / 100) + (roll(100) < again % 100 ? 1 : 0); n > 0; n--) { const v = roll(2396), l = v < 180 ? all.filter(e => fits(m.level, e.MonsterMinLevel, e.MonsterMaxLevel) && suits(e, p)) : v < 2180 ? each(at, m, p) : [], o = pick(l); if (o) out.push({ it: made(o, v < 180 ? a / R : (b - a) / R) }); }
    if (times > 1) {
      if (exp > 1 && !out.some(o => o.zen)) { const zen = int(int(exp / 2) * ZEN); if (zen > 0) out.push({ zen }); } // o dinheiro vem sempre, junto com o item: escolha do dono
      const v = again / 100 / 2396, ok = e => fits(m.level, e.MonsterMinLevel, e.MonsterMaxLevel) && suits(e, p), extra = [], add = (list, share, make = forge) => { if (list.length) for (let n = extraOf(share); n > 0; n--) { const e = pick(list); if (e) extra.push(made(e, share, make)); } };
      const s = suitsOf.get(at); if (s && !(s.flag === 1 && !more.castle || s.flag === 2 && !more.arca)) add(s.l.filter(ok), 12 / R, ancient);
      add(all.filter(ok), a / R + 180 * v); add(each(at, m, p), (b - a) / R + 2000 * v); add(festive.filter(e => (typeof lit[e.EventType] !== 'function' || lit[e.EventType]()) && (e.MonsterID === -1 || e.MonsterID === m.type - 256) && ok(e) && e.EventType !== 18), 1 / R);
      // O que passa do teto não cai. O VIP sorteia mais vezes, então escolhe entre mais itens, com o mesmo teto. Cada um numa casa em volta, para dar para ver.
      const fine = it => GEM.has(it.id) || it.exc || it.ext || it.set || it.sock ? 0 : 1, rest = out.filter(o => !o.it), l = [...out.filter(o => o.it), ...extra.map(it => ({ it, dx: roll(3) - 1, dy: roll(3) - 1 }))];
      l.sort((x, y) => fine(x.it) - fine(y.it) || (odds.get(x.it) ?? Infinity) - (odds.get(y.it) ?? Infinity)); return [...rest, ...l.slice(0, most)];
    }
    return out;
  }

  // ---- sacos de prêmio dos eventos: ItemBags/*.xml, na ordem de Bag.cpp. Devolve { it } ou { zen }, sem o que o saco não deu.
  const SHORT = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'], bags = new Map(), num = o => { for (const k in o) if (/^-?\d+$/.test(o[k])) o[k] = +o[k]; return o; };
  const bagOf = f => { if (!bags.has(f)) { const x = read(`ItemBags/${f}.xml`), one = t => num(attrs(new RegExp(`<${t} [^>]*>`).exec(x)?.[0] ?? '')); bags.set(f, { conf: one('BagConfig'), ruud: one('Ruud'), sections: [...x.matchAll(/<DropSection [^>]*>([\s\S]*?)<\/DropSection>/g)].map(([, s]) => [...s.matchAll(/<DropAllow ([^>]*)>([\s\S]*?)<\/DropAllow>/g)].map(([, a, b]) => ({ ...num(attrs(a)), drops: [...b.matchAll(/<Drop ([^>]*)>([\s\S]*?)<\/Drop>/g)].map(([, d, l]) => ({ ...num(attrs(d)), items: [...l.matchAll(/<Item ([^>]*)\/>/g)].map(m => num(attrs(m[1]))) })) }))) }); } return bags.get(f); };
  const setRates = [...read('Items/Ancient/ItemSetType.xml').matchAll(/<Section Index="(\d+)" DropRate="(\d+)"/g)].map(m => [+m[1], +m[2]]), sets = new Map(); for (const [, g, body] of read('Items/Ancient/ItemSetType.xml').matchAll(/<Section Index="(\d+)"\s*(?:Name="[^"]*"\s*)?>([\s\S]*?)<\/Section>/g)) sets.set(+g, [...body.matchAll(/<Item ([^>]*)>/g)].map(m => attrs(m[1])).filter(a => +a.TierI || +a.TierII || +a.TierIII || +a.TierIV).map(a => id(+g, +a.Index)));
  const setLuck = ini('Items/Drop/ItemDropRateControl.ini')('AncItemLuckRate');
  // Item de conjunto sorteado: a seção pelo peso, o item por igual. Ficam de fora os conjuntos de maestria (tipos 14, 15 e 18) e os itens de evento.
  function suit() {
    const open = setRates.map(([g, r]) => [g, r, (sets.get(g) ?? []).filter(i => { const d = items.defs.get(i); return d && ![12, 14, 15, 18, 27, 33, 45, 46, 47, 48, 49, 55, 56].includes(d.ka); })]).filter(e => e[1] && e[2].length); let n = roll(open.reduce((t, e) => t + e[1], 0)); const e = open.find(e => (n -= e[1]) < 0); if (!e) return null;
    const d = items.defs.get(e[2][roll(e[2].length)]), o = roll(100), it = { id: d.id, lv: 0, skill: d.skill ? 1 : 0, luck: roll(100) < setLuck ? 1 : 0, opt: o < 4 ? 3 : o < 12 ? 2 : o < 24 ? 1 : 0, ...gear.ancient(d, roll) }; it.dur = items.durability(d, 0, it); return items.whole(it);
  }
  // Peça de conjunto de um mapa: SetItemDrop. O nível do conjunto vem do arquivo; o atributo a mais é +5 em 80% das vezes (95% nas de maestria).
  function ancient(e) {
    const d = items.defs.get(id(e.Cat, e.Index)), it = { id: d.id, lv: grade(e), skill: d.skill && e.Skill ? 1 : 0, luck: e.Luck === -1 ? (roll(100) < setLuck ? 1 : 0) : e.Luck > 0 ? 1 : 0, opt: 0 }; Object.assign(it, gear.ancient(d, roll, e.SetOption)); it.dur = items.durability(d, it.lv, it); return items.whole(it);
  }
  // O que o saco pode dar a esta pessoa, do mais provável ao menos.
  const inside = (file, p) => { const n = new Map(); for (const s of bagOf(file).sections) { const a = s.find(a => a[SHORT[p.cls]] === 1 && total(p) >= a.PlayerMinLevel && (a.PlayerMaxLevel === 'MAX' || total(p) <= a.PlayerMaxLevel)); for (const d of a?.drops ?? []) for (const e of d.items) if (items.defs.has(id(e.Cat, e.Index)) && !(e.Cat === 14 && e.Index === 15)) n.set(id(e.Cat, e.Index), (n.get(id(e.Cat, e.Index)) ?? 0) + d.Rate / d.items.length); } return [...n].sort((a, b) => b[1] - a[1]).map(e => e[0]); };
  function bag(file, p, map = -1) {
    const { conf, ruud, sections } = bagOf(file), out = []; if (roll(10000) >= (conf.BagUseRate ?? 10000)) return out; if (ruud.GainRate > 0 && roll(10000) < ruud.GainRate) out.push({ ruud: ruud.MinValue + roll(ruud.MaxValue - ruud.MinValue + 1) });
    if (conf.IsPentagramForBeginnersDrop && gear.novice) return [...out, ...gear.novice().map(it => ({ it }))];
    if (conf.SetItemRate > 0 && roll(10000) < conf.SetItemRate) { const it = suit(); if (it) return [...out, { it }]; }
    if (conf.MoneyDrop > 0 && roll(10000) >= conf.ItemRate) return [...out, { zen: conf.MoneyDrop }];
    for (const s of sections) { const a = s.find(a => a[SHORT[p.cls]] === 1 && total(p) >= a.PlayerMinLevel && (a.PlayerMaxLevel === 'MAX' || total(p) <= a.PlayerMaxLevel) && (a.MapNumber === -1 || a.MapNumber === map)); if (!a?.drops.length) continue;
      let n = roll(a.drops.reduce((t, d) => t + d.Rate, 0)); const d = a.drops.find(d => (n -= d.Rate) < 0); if (!d) continue;
      for (const e of d.Type === 1 ? d.items : Array.from({ length: d.Count }, () => d.items[roll(d.items.length)])) { if (!e) continue; if (e.Cat === 14 && e.Index === 15) { if (conf.MoneyDrop > 0) out.push({ zen: conf.MoneyDrop }); continue; } if (!items.defs.has(id(e.Cat, e.Index))) continue; const it = forge({ ...e, MinLevel: e.ItemMinLevel, MaxLevel: e.ItemMaxLevel }); if (e.MuunEvolutionItemIndex > 0) it.evo = id(e.MuunEvolutionItemCat, e.MuunEvolutionItemIndex); out.push({ it }); } }
    return out;
  }

  // Largar no chão: devolve o motivo da recusa ou ''.
  const NO = new Set([id(12, 30), id(12, 31), id(13, 36), id(13, 37), id(13, 39), id(14, 13), id(14, 14), id(14, 16), id(12, 15)]), MAX_LEVEL = +/MaxItemLevelDrop="(\d+)"/.exec(read('PlayerKillSystem.xml'))[1];
  const SPECIAL = new Set([id(14, 11), id(14, 51), id(14, 63)]); // caixas e fogos têm efeito próprio ao cair
  function bound(it) {
    const d = items.defs.get(it.id); if (it.on) return 'Desça da montaria antes.'; if (SPECIAL.has(it.id)) return 'Este item ainda não pode ser largado na versão web.';
    return !d.dump || d.type === 4 || between(it.id, id(13, 135), id(13, 144)) || d.ka === 6 || NO.has(it.id) || between(it.id, id(13, 0), id(13, 3)) || between(it.id, id(12, 0), id(12, 6)) || between(it.id, id(12, 36), id(12, 40)) || (it.lv > MAX_LEVEL && it.id < id(12, 0)) || it.exc || it.set ? 'Este item não pode ser largado no chão.' : '';
  }
  const open = i => between(i, id(14, 0), id(14, 10)) || i === id(4, 7) || i === id(4, 15) || i === id(14, 64); // largados, já nascem sem dono

  // ---- poções
  const rate = k => common(k), HEAL = ['AppleRecRate', 'SmallHealingPotionRecRate', 'HealingPotionRecRate', 'LargeHealingPotionRecRate'].map(rate), MANA = ['Small', '', 'Large'].map(s => rate(s + 'ManaPotionRecRate')), SD = ['Small', '', 'Large'].map(s => rate(s + 'SDPotionRecRate'));
  const BOTH = ['Small', '', 'Large'].map(s => [rate(s + 'ComplexPotionShieldRecRate'), rate(s + 'ComplexPotionHPRecRate')]), MORE = rate('HealPotionsRecBonus'), MORE_MANA = rate('ManaPotionsRecBonus');
  const ELITE = [rate('EliteHealingPotionRecRate'), rate('EliteManaPotionRecRate'), rate('EliteSDPotionRecRate')];
  const family = i => between(i, id(14, 0), id(14, 3)) ? 'hp' : between(i, id(14, 4), id(14, 6)) ? 'mp' : between(i, id(14, 35), id(14, 37)) ? 'sd' : between(i, id(14, 38), id(14, 40)) ? 'both' : i === id(14, 8) ? 'cure' : i === id(14, 70) ? 'elitehp' : i === id(14, 71) ? 'elitemp' : i === id(14, 133) ? 'elitesd' : null;
  // p: jogador no mundo (hp, mp, sd atuais e fill, o que ainda falta entrar); max: { life, mana, sd }. Devolve false se não bebeu.
  function drink(p, it, max, now) {
    const lame = p.buffs?.[240] ? 10 : 1, f = family(it.id); if (!f || now - (p.drank[f] ?? 0) < 100) return false; p.drank[f] = now; const i = it.id & 511, value = items.defs.get(it.id).value;
    const pour = (k, top, t, left) => { t = int(t / lame); const was = p.fill[k]; if (was?.left > 0) p[k] = Math.min(top, p[k] + was.left); p.fill[k] = { max: t, left: t, count: left }; };
    if (f === 'hp') {
      let t = Math.max(0, value * 10 - it.lv * 2) + int(int(max.life) * (HEAL[i] + (it.lv > 0 ? MORE : 0)) / 100);
      if (i === 0 && it.lv < 2) { const rest = p.fill.hp?.left ?? 0; p.hp = Math.min(max.life, p.hp + int((rest + t) / lame)); p.fill.hp = null; } // a maçã entra toda na hora
      else pour('hp', max.life, t, it.lv === 1 ? 2 : 3);
    } else if (f === 'mp') p.mp = Math.min(max.mana, p.mp + int((Math.max(0, value * 10 - it.lv) + int(max.mana * (MANA[i - 4] + (it.lv > 0 ? MORE_MANA : 0)) / 100)) / lame));
    else if (f === 'elitehp') p.hp = Math.min(max.life, p.hp + int(max.life * ELITE[0] / 100 / lame)); // gObjUseElitePotion: entra toda na hora
    else if (f === 'elitemp') p.mp = Math.min(max.mana, p.mp + int(max.mana * ELITE[1] / 100 / lame));
    else if (f === 'sd') pour('sd', max.sd, int(max.sd * SD[i - 35] / 100), 2);
    else if (f === 'elitesd') pour('sd', max.sd, int(max.sd * ELITE[2] / 100), 2);
    else if (f === 'both') { pour('sd', max.sd, int(max.sd * BOTH[i - 38][0] / 100), 4); pour('hp', max.life, int(int(max.life) * BOTH[i - 38][1] / 100), 4); }
    return true;
  }
  // Uma vez por segundo: a vida e o SD da poção entram aos poucos. Devolve true se mudou algo.
  function soak(p, max) {
    let did = false; for (const [k, top] of [['hp', max.life], ['sd', max.sd]]) { const f = p.fill[k]; if (!f || f.left <= 0) continue;
      const part = k === 'hp' ? int(f.max * ({ 2: 54, 4: 25 }[f.count] ?? 34) / 100) : int(f.max / f.count), n = Math.min(f.left, Math.max(1, part)); f.left -= n; p[k] += n; if (p[k] >= top) { p[k] = top; f.left = 0; } did = true; }
    return did;
  }
  return { fall, book, suitsOf, bag, inside, forge, bound, open, family, drink, soak };
}
