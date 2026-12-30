// Máquina do Chaos (Goblin, NPC 238, em Noria) e joias usadas direto no item.
// Regras: EnchantItemMix.cpp (melhoria +10 a +15, arma do Chaos e asas), ChaosBox.cpp (combinação comum), gObjItemLevelUp,
// gObjItemRandomLevelUp e gObjItemRandomOption3Up (user.cpp). Chances e valores: ChaosBox.ini e Common.ini.
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, isBag, total } from '../web/rules.js';
const int = Math.trunc, id = (g, i) => g * 512 + i;
import { CARD_MASTER, loadLottery } from './lottery.mjs'; import { M, tally } from './season.mjs'; const SOUL_POTION = 'Poção de Soul';
export const GOBLIN = 238;
const CHAOS = id(12, 15), BLESS = id(14, 13), SOUL = id(14, 14), LIFE = id(14, 16), CREATION = id(14, 22), CHARM = id(14, 53);
const STONE1 = id(12, 404), STONE2 = id(12, 405), STONE3 = id(12, 406), STONE5 = id(12, 99), CREST = id(13, 468), AMULETS = [id(14, 96), id(20, 157)];
const ARMS = [id(2, 6), id(4, 6), id(5, 7)], WINGS1 = [id(12, 0), id(12, 1), id(12, 2), id(12, 41), id(12, 155), id(12, 173), id(21, 0)], WINGS2 = [6147, 6148, 6149, 6150, 6686, 6186, 6193, 6300, 6318, 6413];
const WINGS2_OF = { 6148: [0, 8, 10, 12, 14], 6149: [1, 9], 6147: [2], 6150: [3], 6686: [4], 6186: [5], 6193: [6], 6413: [7], 6300: [11], 6318: [13, 15] };
// s_WingTable: 3ª, 4ª e 5ª asas por classe.
const TABLE = { 3: [6181, 6180, 6182, 6183, 6184, 6187, 6194, 6414, 6611, 6616, 6633, 6302, 6171, 6320, 6338, 10753], 4: [6558, 6559, 6560, 6561, 6562, 6563, 6564, 6565, 6613, 6618, 6634, 6304, 6296, 6322, 6340, 10755], 5: [6324, 6325, 6326, 6327, 6328, 6329, 6330, 6331, 6332, 6333, 6334, 6335, 6336, 6337, 6342, 10757] };
const PLUS_ZEN = [2000000, 2500000, 3000000, 3500000, 4000000, 4500000];
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));

export function loadChaos(dataDir, { relics, ears, cards, cores, mastery, grades = () => ({}), collect, special, fate, items, drops, tell, send, purse, save, near, levy, collect2, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1'), ini = f => { const t = read(f); return k => { const m = new RegExp(`^\\s*${k}\\s*=\\s*(-?\\d+)`, 'm').exec(t); if (!m) throw new Error(`Falta em ${f}: ${k}`); return +m[1]; }; };
  const box = ini('ChaosBox.ini'), common = ini('Common.ini'), xml = read('Items/ExcellentOptions.xml').replace(/<!--[\s\S]*?-->/g, '');
  const KINDS = ['Normal', 'Enhanced', 'Socket', 'Pentagram'], plus = KINDS.map(k => [10, 11, 12, 13, 14, 15].map(l => box(`Mix${l}Rate_${k}`))), lucky = KINDS.map(k => box('MixAddLuckRate_' + k)), CHARMS = box('TOLMaxPercent');
  const SOUL_RATE = common('UseSoulRate'), SOUL_LUCK = common('UseSoulWithLuckRate'), LIFE_RATE = common('UseLifeRate'), TOP = common('Is28Option') ? 7 : 4;
  const forClass = n => box(`Wing${n}CreateWingForClass`) === 1, late = new Set([...read('Items/Item380Option.xml').matchAll(/<Item ([^>]*)\/>/g)].map(m => attrs(m[1])).filter(a => a.Option1).map(a => id(+a.Cat, +a.Index)));
  // Opções próprias das asas: uma lista por tipo de asa e quantas cada uma pode receber.
  const blocks = [...xml.matchAll(/<Wings>([\s\S]*?)<\/Wings>/g)].map(m => m[1]).join(''), options = [...blocks.matchAll(/<Option ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => ({ n: +a.Number, kb: +a.ItemKindB, rate: +a.Rate, value: +a.Value, name: a.Name }));
  const COUNT = ['Zero', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Eight', 'Nine'], amounts = new Map([...(/<Wing>([\s\S]*?)<\/Wing>/.exec(xml)?.[1] ?? '').matchAll(/<Kind ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => [+a.B, COUNT.map(c => +a[c] || 0)]));

  const def = i => items.defs.get(i), qty = it => def(it.id).stack ? Math.max(1, it.dur) : 1, chance = n => roll(100) + 1 <= n;
  const pocket = p => Object.entries(p.char.items).filter(([k]) => isBag(+k)).map(([k, it]) => [+k, it]), have = (p, i, not = -1) => pocket(p).reduce((t, [k, it]) => t + (it.id === i && k !== not ? qty(it) : 0), 0);
  function spend(p, i, n, not = -1) { for (const [k, it] of pocket(p)) { if (n <= 0) return; if (it.id !== i || k === not) continue; const q = qty(it), took = Math.min(q, n); n -= took; if (took === q) delete p.char.items[k]; else it.dur = q - took; } }
  const fresh = (i, more = {}) => { const it = { id: i, lv: 0, skill: 0, luck: 0, opt: 0, ...more }; it.dur = more.dur ?? items.durability(def(i), it.lv, it); return it; };
  const relevel = (it, lv) => { const d = def(it.id), was = items.durability(d, it.lv, it); it.lv = lv; const max = items.durability(d, lv, it); it.dur = was > 0 ? int(max * it.dur / was) : max; }; // a durabilidade acompanha o nível
  const reset = it => { it.lv = 0; it.dur = Math.min(it.dur, items.durability(def(it.id), 0, it)); };
  function draw(kb, count) { const open = options.filter(o => o.kb === kb && o.rate > 0); let bits = 0, n = Math.min(count, open.length); while (n > 0) { const i = roll(open.length); if (roll(10000) + 1 > open[i].rate) continue; bits |= 1 << (5 - open[i].n); open.splice(i, 1); n--; } return bits; }
  const many = kb => { const t = amounts.get(kb); if (!t) return 0; let r = roll(10001); return Math.max(0, t.findIndex(v => (r -= v) <= 0)); };
  const small = rate => { const c = int(rate / 5), k = roll(3); return { skill: chance(c + 6) ? 1 : 0, luck: chance(c + 4) ? 1 : 0, opt: chance(c + 4 + k * 4) ? 3 - k : 0 }; };

  // ---- receitas da tela de melhoria e criação. sub: [item, quantidade] fixos; free: itens que a pessoa dosa; kind(it): serve como principal.
  const kind = (it, ...kb) => kb.includes(def(it.id).kb), jewels = n => [[CHAOS, n], [BLESS, n], [SOUL, n], [CREATION, n]], arm = it => ARMS.includes(it.id) && it.lv >= 4 && it.opt > 0 && !it.set;
  const relic = (tier, ok, sub, zen) => ({ ok, sub, free: [], rate: () => 100, zen: () => zen, make: () => fresh(id(20, 113 + tier), { dur: 1 }), result: id(20, 113 + tier) });
  const wing = (tier, from, stone, sub, max, zen, luck) => ({
    ok: it => it.id === from, sub, free: [stone], charm: true, rate: (it, n) => Math.min(max, 5 * n[0]), zen: () => zen, result: TABLE[tier][0], show: p => TABLE[tier][forClass(tier) ? p.char.cls : 0],
    make: p => { const i = TABLE[tier][forClass(tier) ? p.char.cls : roll(16)]; let bits = tier === 3 ? draw(def(i).kb, many(def(i).kb)) : 0; if (roll(2)) { if (roll(1000) < 300) bits |= 32; } else if (roll(1000) < 400) bits |= 16; const k = roll(4), r = roll(1000); return fresh(i, { ...grades(def(i), roll), luck: chance(luck) ? 1 : 0, opt: k && r < [0, 120, 60, 30][k] ? k : 0, ...(bits && { wing: bits }) }); },
  });
  const MIX = {
    arma: { ok: it => it.lv >= 4 && it.opt > 0 && !it.set && it.id < id(12, 0), sub: [], free: [CHAOS, BLESS, SOUL], worth: true, start: [1, 0, 0], rate: (it, n) => Math.min(100, int(((items.price(it)?.buy ?? 0) + 40000 * n[0] + 100000 * n[1] + 70000 * n[2]) / 20000)), zen: r => r * 10000, result: ARMS[0],
      make: (p, r) => { const s = small(r); return fresh(ARMS[roll(3)], { lv: roll(5), ...s }); },
      fail: it => { if (it.skill && !roll(2)) it.skill = 0; if (it.opt && !roll(2)) it.opt--; if (it.lv > 0) it.lv = roll(it.lv); it.dur = items.durability(def(it.id), it.lv, it); } },
    base1: relic(1, arm, [[CHAOS, 1], [BLESS, 1], [SOUL, 1]], 10000), base2: relic(2, it => kind(it, 23) && it.lv >= 9 && it.opt > 0, [[id(13, 14), 1], [CHAOS, 1]], 5000000),
    base3: relic(3, it => kind(it, 24, 26, 27) && it.lv >= 9 && it.opt > 0, [[id(13, 52), 1], ...jewels(50)], 10000000), base4: relic(4, it => kind(it, 25) && it.lv >= 13 && it.opt > 0, [[id(13, 466), 1], [CREST, 50], ...jewels(60)], 15000000),
    base5: relic(5, it => kind(it, 76) && it.lv >= 13 && it.opt > 0, [[id(20, 158), 100], [CREST, 100], ...jewels(100)], 15000000),
    asa1: { ok: it => it.id === id(20, 114), sub: [], free: [STONE1], charm: true, rate: (it, n) => 5 * (n[0] + 4), zen: () => 1000000, result: WINGS1[0], make: (p, r) => fresh(WINGS1[roll(7)], small(r)) },
    asa2: { ok: it => it.id === id(20, 115), sub: [], free: [STONE2], charm: true, rate: (it, n) => Math.min(box('Wing2MixMaxRate'), 5 * n[0] + 53), zen: () => 10000000, result: WINGS2[0],
      make: p => { const i = forClass(2) ? +Object.keys(WINGS2_OF).find(w => WINGS2_OF[w].includes(p.char.cls)) : WINGS2[roll(10)], r = roll(100), k = roll(3); let bits = 0; if (!roll(5)) { bits = draw(def(i).kb, 1); if (roll(2)) bits |= 32; } return fresh(i, { luck: chance(box('Wing2MixLuckRate')) ? 1 : 0, opt: r < [4, 10, 20][k] ? 3 - k : 0, ...(bits && { wing: bits }) }); } },
    asa3: wing(3, id(20, 116), STONE3, [], box('RelicWing3MixMaxRate'), 10000000, box('Wing3MixLuckRate')), asa3p: wing(3, id(13, 53), STONE3, [[id(13, 52), 1], ...jewels(30)], box('FeatherWing3MixMaxRate'), 10000000, box('Wing3MixLuckRate')),
    asa4: wing(4, id(20, 117), STONE3, [], box('RelicWing4MixMaxRate'), 20000000, box('Wing4MixLuckRate')), asa4p: wing(4, id(13, 467), STONE3, [[id(13, 466), 1], [CREST, 50], ...jewels(30)], box('FeatherWing4MixMaxRate'), 20000000, box('Wing4MixLuckRate')),
    asa5: wing(5, id(20, 118), STONE5, [], box('RelicWing5MixMaxRate'), 20000000, box('Wing5MixLuckRate')),
  };
  // Núcleo das asas: WingCoreMix (616) e WingCoreLevelUpMix (618 a 632). Na falha, abaixo do nível 8 cai um; do 8 em diante volta a 0.
  if (cores) Object.assign(MIX, {
    nucleo: { ok: it => it.id === id(20, 159), sub: [[id(20, 158), 50], ...jewels(100)], free: [], rate: () => box('WingCoreRate'), zen: () => box('WingCoreRequireMoney'), result: cores.list[0], make: () => cores.birth() },
    nucleoNivel: { ok: it => cores.isCore(it) && it.lv < 15, free: [], of(it) { const u = cores.steps[it.lv]; return { sub: [[u.item, u.n]], rate: () => u.rate, zen: () => u.zen, result: it.id, next: { ...it, lv: it.lv + 1 } }; }, up: it => { it.lv++; }, fail: it => { it.lv = it.lv < 8 ? Math.max(0, it.lv - 1) : 0; } },
  });
  // Artefatos: UpgradeArtifactItemLevelInventory (falha: cai um nível) e UpgradeArtifactItemGradeInventory (dois artefatos com as mesmas
  // opções; o primeiro sobe as opções para o grau seguinte, o segundo é gasto; na falha o primeiro fica como estava). Taxas de 1 em 1.000.000.
  if (relics) Object.assign(MIX, {
    artNivel: { ok: it => !!relics.enhance(it), free: [], of(it) { const u = relics.enhance(it); return { sub: [[u.item, u.n]], rate: () => u.rate / 10000, zen: () => u.zen, result: it.id, next: { ...it, lv: Math.min(relics.MAX_LEVEL, it.lv + 1) } }; }, up: relics.levelUp, fail: relics.levelDown, lost: 'A combinação falhou e o artefato perdeu um nível.' },
    artGrau: { ok: it => !!relics.upgrade(it), free: [], twin: true, of(it) { const u = relics.upgrade(it), next = { ...it, art: [...it.art] }; relics.raise(next); return { sub: [[u.item, u.n]], rate: () => u.rate / 10000, zen: () => u.zen, result: it.id, next }; }, up: relics.raise, fail: () => {}, lost: 'A combinação falhou. O segundo artefato e as pedras foram gastos.' },
  });
  // Brincos: EarringItem_UpgradeInInventory. Na falha cai um nível; do 7 em diante volta a 0.
  if (ears) MIX.brinco = { ok: it => ears.is(it) && it.lv < 15, free: [], of(it) { const u = ears.steps[it.lv]; return { sub: [[u.item, u.n]], rate: () => u.rate, zen: () => u.zen, result: it.id, next: { ...it, lv: it.lv + 1 } }; }, up: it => relevel(it, it.lv + 1), fail: it => relevel(it, it.lv >= 7 ? 0 : Math.max(0, it.lv - 1)) };
  // Cartas da 5ª classe (combinações 3001 a 3010): sempre dão certo; pile é quanto gasta do próprio item principal.
  const PIECES = [id(20, 238), id(20, 164)], deal = (key, show, draw) => ({ ok: it => PIECES.includes(it.id), five: true, pile: box(key + 'CrystalCount'), sub: [[BLESS, box(key + 'BlessCount')]], free: [], rate: () => 100, zen: () => box(key + 'ReqMoney'), result: show, card: draw });
  for (let n = 1; n < 6; n++) MIX['carta' + n] = deal('CardOptionLevel' + n, id(20, 212 + n), c => cards.draw.kind(c, 108 + n)); ['Blue', 'Green', 'Purple'].forEach((k, i) => { MIX['elite' + (i + 1)] = deal('CardElite' + k, id(20, 228 + i), c => cards.draw.elite(c, 40 + i)); });
  MIX.magia = { ...deal('CardSkill', id(20, 165), c => cards.draw.skill(c)), show: p => cards.skills.find(s => s.cls === p.char.cls).id }; MIX.cristal = { ...deal('EnhancementStone', id(20, 239), null), ok: it => it.id === PIECES[1], make: () => fresh(id(20, 239), { dur: 1 }) };
  // Melhoria +10 a +15: 0 comum e asa, 1 excelente, de conjunto, nível 380 e do Arcanjo. 2 com encaixes, 3 pentagrama.
  const LUCKY = id(14, 189), MASTER = new Set(['mestre', 'alma', 'fase', 'faseElite']);
  const graded = it => { const d = def(it.id); return d.ka === 6 ? 0 : it.exc || it.ext || it.set || late.has(it.id) || [6, 8].includes(d.type) ? 1 : it.sock ? 2 : it.pent ? 3 : 0; };
  const step = it => ({ sub: [[BLESS, it.lv - 8], [SOUL, it.lv - 8], [CHAOS, 1]], rate: plus[graded(it)][it.lv - 9] + (it.luck ? lucky[graded(it)] : 0), zen: PLUS_ZEN[it.lv - 9] });
  const jewelable = it => { const d = def(it.id); if (d.type === 4) return false; /* item da sorte: AllowEnchantLuckyItemByJewels=0 */ if (it.id === id(4, 7) || it.id === id(4, 15) || it.id === id(0, 41)) return false; if (d.ka === 6) return [23, 24, 25, 26, 27, 28, 76, 80, 106].includes(d.kb) || it.id === id(12, 268); return it.id < id(12, 0); };
  const pend = 'Este item não serve para esta combinação.';

  // O que a tela mostra para o item principal da casa at. n: quantos de cada material dosado; charm: talismãs da sorte; amulet: usa proteção.
  // Imposto do castelo: soma no preço de toda combinação e vai para o cofre da dona.
  const due = (p, q) => { const tax = q.zen ? levy?.(p, q.zen) ?? 0 : 0; return tax ? { ...q, tax, zen: q.zen + tax } : q; }, pay = (p, q) => { p.char.zen -= q.zen; if (q.tax) collect2(q.tax); };
  // De onde vem a chance e o que acontece se falhar, para a tela.
  const parts = (mix, q) => { const l = []; if (mix === 'nivel') { const k = graded(q.it); l.push(['base', plus[k][q.it.lv - 9]]); if (q.it.luck) l.push(['sorte', lucky[k]]); if (q.charm) l.push(['talismã', q.charm * (q.it.pent ? 10 : 1)]); } else if (q.charm && q.rate < 100) l.push(['base', q.rate - q.charm], ['talismã', q.charm]); return l; };
  const risk = (mix, q) => q.rate >= 100 ? '' : mix === 'nivel' ? q.guard ? 'o item volta a +0' : 'o item é destruído' : ears?.is(q.it) && mix === 'mestre' ? 'o brinco volta a +0' : mix.startsWith('fase') ? 'a opção do item cai' : mix === 'artNivel' ? 'o artefato perde um nível' : mix === 'artGrau' ? 'o segundo artefato e as pedras são perdidos' : mix === 'nucleoNivel' || mix === 'brinco' ? q.it.lv >= (mix === 'brinco' ? 7 : 8) ? 'volta a +0' : 'perde um nível' : mix === 'arma' ? 'o item fica, mas pode perder nível, opção e habilidade' : 'o item principal e os materiais são perdidos';
  // Chances de cada página, antes de pôr o item: [linha, ...]. Os números são os mesmos dos sorteios.
  const steps = (l, first = 1) => l.reduce((o, r, i) => { const z = o.at(-1); if (z && z[2] === r) z[1] = first + i; else o.push([first + i, first + i, r]); return o; }, []).map(([a, b, r]) => (a === b ? `+${a}` : `+${a}\u00a0a\u00a0+${b}`) + `:\u00a0${r}%`).join('; ');
  const stones = (mix, name) => { const at = n => Math.min(100, MIX[mix].rate(null, [n])); let n = 0; while (n < 255 && at(n + 1) > at(n)) n++; return `${at(0) ? `${at(0)}% sem pedra, ` : ''}+5% por ${name}, até ${at(n)}% (com ${n})`; }, more = `Cada talismã da sorte soma 1% (até ${CHARMS}).`;
  const ODDS = { nivel: [`Comum e asa: ${steps(plus[0], 10)}`, `Excelente, de conjunto ou nível 380: ${steps(plus[1], 10)}`, `Com encaixes: ${steps(plus[2], 10)}`, `Pentagrama: ${steps(plus[3], 10)}`, `Item com sorte soma ${lucky[0]}%. ${more}`, `No pentagrama, ${def(LUCKY).name} soma 10%.`], alma: ['80%'], arma: ['Depende do preço do item e das joias que você puser.'],
    asa1: [stones('asa1', 'pedra'), more], asa2: [stones('asa2', 'pedra'), more], asa3: [`Com a relíquia: ${stones('asa3', 'pedra')}`, `Com a pena: ${stones('asa3p', 'pedra')}`, more], asa4: [`Com a relíquia: ${stones('asa4', 'pedra')}`, `Com a pena: ${stones('asa4p', 'pedra')}`, more], asa5: [stones('asa5', 'pedra'), more],
    ...(cores && { nucleo: [`${MIX.nucleo.rate()}%`], nucleoNivel: [steps(cores.steps.map(u => u.rate))] }), ...(ears && { brinco: [steps(ears.steps.map(u => u.rate))] }), ...(relics && { artNivel: [steps(relics.ENHANCE.map(r => r.rate / 10000))], artGrau: [relics.GRADE.map(r => `grau ${r.req}: ${r.rate / 10000}%`).join('  ')] }) };
  if (mastery) for (const [k, i] of [['fase', 0], ['faseElite', 1]]) ODDS[k] = [`Subir a opção: ${mastery.CHANCE[0][i]}%`, `Subir o nível: ${mastery.CHANCE[1][i]}%`, `Item com sorte soma 10%. ${more}`]; ODDS.mestre = ['Muda conforme o item. Aparece ao colocá-lo.'];
  for (const k of ['base1', 'base2', 'base3', 'base4', 'base5', 'cristal', 'magia', 'carta1', 'carta2', 'carta3', 'carta4', 'carta5', 'elite1', 'elite2', 'elite3']) ODDS[k] = ['100%'];
  const quote = (...a) => { const q = due(a[0], appraise(...a)); return q.why ? q : { ...q, parts: parts(a[1], q), risk: risk(a[1], q) }; }, match = (p, at) => p.box?.type === 256 + CARD_MASTER ? lot(p, at) : due(p, spot(p, at)), lottery = loadLottery(dataDir, { forge: drops?.forge, roll });
  // Chaos Card Master: uma carta por vez, sem mais nada, sem custo e sem falha.
  function lot(p, at) {
    const list = [...new Set(at)].filter(isBag).map(k => p.char.items[k]).filter(Boolean), name = 'Carta do caos'; if (!list.length) return { why: 'Coloque a carta na caixa.' }; if (list.some(it => !lottery.cards.has(it.id))) return { name, why: 'Aqui só entram cartas do caos.' }; if (list.length > 1) return { name, why: 'Só uma carta por vez.' };
    const out = lottery.draw(list[0].id); return out ? { name, r: { out: () => out }, n: 0, rate: 100, zen: 0 } : { name, why: 'A carta não sorteou nenhum item. Tente de novo.' };
  }
  function appraise(p, mix, at, n = [], charm = 0, amulet = false) {
    const it = isBag(at) ? p.char.items[at] : null; if (!it) return { why: 'Coloque o item principal.' };
    const row = (i, need, free = false) => ({ id: i, need, have: have(p, i, at), free, name: def(i).name }), luck = Math.max(0, Math.min(CHARMS, charm, have(p, CHARM, at)));
    if (mix === 'nivel') {
      if (!jewelable(it) && !it.pent || def(it.id).ka === 32 || it.set && [45, 46, 47, 48, 49, 56].includes(def(it.id).ka)) return { why: pend }; if (it.lv < 9) return { why: 'O item precisa estar em +9 ou mais. Até o +9, use as joias direto no item.' }; if (it.lv > 14) return { why: 'Este item já está em +15.' };
      const token = it.pent ? LUCKY : CHARM, luck = Math.max(0, Math.min(it.pent ? 1 : CHARMS, charm, have(p, token, at))), s = step(it), a = AMULETS.find(i => have(p, i, at) > 0), sub = s.sub.map(([i, k]) => row(i, k)), guard = amulet && a !== undefined; return { it, sub, charm: luck, token, charms: have(p, token, at), amulet: a, guard, rate: Math.min(100, s.rate + luck * (it.pent ? 10 : 1)), zen: s.zen, result: { ...it, lv: it.lv + 1 }, short: sub.some(r => r.have < r.need), warn: !guard };
    }
    if (mastery && MASTER.has(mix)) {
      let m = null, q; const seen = l => l.map(r => ({ id: r.id, need: r.n, have: r.have, free: false, name: def(r.id).name }));
      if (mix === 'alma') { if (!mastery.soul(it)) return { why: 'Só armaduras comuns de conjunto servem aqui.' }; q = { sub: [], rate: 80, zen: 0, result: { id: mastery.HERO, lv: 0 } }; }
      else if (mix === 'mestre') { const l = mastery.list(it); if (!l.length) return { why: mastery.why(it) }; const pick = Number.isInteger(n[0]) ? ((n[0] % l.length) + l.length) % l.length : 0; m = l[pick]; const extra = mastery.charmed(it) ? luck : 0; q = { m, pick, choices: l.length, charm: extra, charms: mastery.charmed(it) ? have(p, CHARM, at) : 0, sub: seen(m.sub.map(r => ({ ...r, have: mastery.have(p, r, at) }))), rate: Math.min(100, m.rate + extra), zen: m.zen, result: { id: m.out, lv: m.lv }, short: qty(it) < m.main.n }; }
      else { const s = mastery.stage(it, mix === 'faseElite'); if (!s) return { why: 'Só armas, escudos e armaduras lendários abaixo de +15 com a opção no máximo servem aqui.' }; q = { m: s, charm: luck, charms: have(p, CHARM, at), sub: seen(s.sub.map(([id, k]) => ({ id, n: k, have: have(p, id, at) }))), rate: Math.min(100, s.rate + luck), zen: s.zen, result: s.up ? { ...it, lv: it.lv + 1, opt: 0 } : { ...it, opt: (it.opt ?? 0) + 1 } }; }
      return { it, charm: 0, charms: 0, ...q, short: !!q.short || q.sub.some(r => r.have < r.need) };
    }
    let m = Object.hasOwn(MIX, mix) ? MIX[mix] : null; if (!m || !m.ok(it)) return { why: pend }; if (m.of) m = { ...m, ...m.of(it) }; if (m.five && evoOf(p.char) < 5) return { why: 'As cartas são de quem tem a 5ª classe.' }; if (m.worth && !items.price(it)) return { why: 'O preço deste item ainda não é calculado na versão web.' };
    const count = m.free.map((i, k) => Math.max(0, Math.min(255, Number.isInteger(n[k]) ? n[k] : m.start?.[k] ?? 1))).map((c, k) => Math.min(c, have(p, m.free[k], at)));
    const sub = [...(m.pile ? [{ id: it.id, need: m.pile, have: have(p, it.id), free: false, name: def(it.id).name }] : []), ...m.sub.map(([i, k]) => row(i, k)), ...(m.twin ? [twin(p, it, at)] : []), ...m.free.map((i, k) => row(i, count[k], true))], extra = m.charm ? luck : 0, rate = Math.min(100, m.rate(it, count) + extra); return { it, m, sub, count, charm: extra, charms: m.charm ? have(p, CHARM, at) : 0, rate, zen: m.zen(rate), result: m.next ?? { id: m.show?.(p) ?? m.result, lv: 0 }, short: sub.some(r => r.have < r.need) || rate <= 0 };
  }
  const twin = (p, it, at) => { const k = Object.keys(p.char.items).map(Number).find(q => q !== at && isBag(q) && relics.same(p.char.items[q], it)) ?? -1; return { id: it.id, need: 1, have: k >= 0 ? 1 : 0, free: false, name: def(it.id).name + ' com as mesmas opções', at: k }; };
  const place = (p, it) => { const k = items.put(p.char, it); if (k < 0) throw new Error('sem lugar para o resultado'); return k; }, room = (p, i) => { const probe = { items: { ...p.char.items } }; return items.put({ ...p.char, items: probe.items }, { id: i, lv: 0, dur: 1 }) >= 0; };
  const biggest = list => list.reduce((a, b) => { const [x, y] = [def(a), def(b)]; return y.w * y.h > x.w * x.h ? b : a; });
  const over = (p, good, t, at) => { save(); purse(p); send(p, { k: 'mixed', good, text: t, at }); };
  function enchant(p, mix, at, n, charm, amulet) {
    const q = quote(p, mix, at, n, charm, amulet); if (q.why) return tell(p, q.why); if (q.short) return tell(p, 'Faltam materiais.'); if (p.char.zen < q.zen) return tell(p, 'Zen insuficiente.'); const { it } = q;
    if (MASTER.has(mix)) return refine(p, mix, at, q);
    if (mix !== 'nivel' && !q.m.card && !q.m.up) { // o lugar do resultado é conferido antes de cobrar, com o item principal já fora
      const list = mix === 'arma' ? ARMS : mix === 'asa1' ? WINGS1 : mix === 'asa2' ? WINGS2 : TABLE[+mix[3]] && mix.startsWith('asa') ? TABLE[+mix[3]] : mix === 'nucleo' ? cores.list : [q.m.result], left = { ...p.char.items }; if (!q.m.pile) delete left[at];
      if (![...new Set([biggest(list), ...list])].every(i => room({ char: { ...p.char, items: left } }, i))) return tell(p, 'Não há espaço no inventário para o resultado.');
    }
    pay(p, q); const good = chance(q.rate); if (q.m?.pile) { const k = q.m.card?.(p.char); for (const r of q.sub) spend(p, r.id, r.need); if (!k) { const out = q.m.make(p), i = place(p, out); return over(p, true, `Combinação bem-sucedida: ${def(out.id).name}.`, i); } if (collect(p, k) < 0) { p.char.zen += q.zen; if (q.tax) collect2(-q.tax); for (const r of q.sub) place(p, fresh(r.id, { dur: r.need })); return over(p, false, 'O armazém de cartas está cheio. Nada foi gasto.'); } return over(p, true, `Combinação bem-sucedida: ${cards.kinds.get(k.id).name}.`); } for (const r of q.sub) if (r.at !== undefined) delete p.char.items[r.at]; else spend(p, r.id, r.need, at); if (q.charm) spend(p, q.token ?? CHARM, q.charm, at);
    if (mix === 'nivel') {
      if (q.guard) spend(p, q.amulet, 1, at); if (good) { relevel(it, it.lv + 1); return over(p, true, `Combinação bem-sucedida: ${def(it.id).name} +${it.lv}.`, at); }
      if (q.guard) { reset(it); return over(p, false, 'A combinação falhou. O amuleto protegeu o item, que voltou a +0.', at); } delete p.char.items[at]; return over(p, false, 'A combinação falhou e o item foi destruído.');
    }
    if (good && q.m.up) { q.m.up(it); return over(p, true, `Combinação bem-sucedida: ${def(it.id).name} +${it.lv}.`, at); } if (!good && q.m.fail) { q.m.fail(it); return over(p, false, q.m.lost ?? 'A combinação falhou e o item perdeu força.', at); } spendMain(p, at); if (!good) return over(p, false, 'A combinação falhou.'); const out = q.m.make(p, q.rate), k = place(p, out); over(p, true, `Combinação bem-sucedida: ${def(out.id).name}.`, k);
  }
  // Maestria e lendários: a falha gasta o item principal, menos nas fases dos lendários, em que só a opção cai.
  function refine(p, mix, at, q) {
    const { it, m } = q, fase = mix.startsWith('fase'); let out = null; if (mix === 'mestre') out = mastery.make(m, it); else if (mix === 'alma') out = fresh(mastery.HERO, { dur: 1 });
    if (out) { const left = { ...p.char.items }; if (qty(it) <= (m?.main.n ?? 1)) delete left[at]; if (!room({ char: { ...p.char, items: left } }, out.id)) return tell(p, 'Não há espaço no inventário para o resultado.'); }
    pay(p, q); const good = chance(q.rate); if (mix === 'mestre') for (const r of m.sub) mastery.spend(p, r, at); else for (const r of q.sub) spend(p, r.id, r.need, at); if (q.charm) spend(p, CHARM, q.charm, at);
    if (!good && ears?.is(it)) { relevel(it, 0); return over(p, false, 'A combinação falhou. O brinco voltou a +0.', at); }
    if (fase) { mastery.grow(it, m.up, good); return over(p, good, good ? `Combinação bem-sucedida: ${def(it.id).name} +${it.lv}, opção +${it.opt * 4}.` : 'A combinação falhou e a opção do item caiu.', at); }
    const need = def(it.id).stack ? m?.main.n ?? 1 : 1; if (def(it.id).stack && it.dur > need) it.dur -= need; else delete p.char.items[at]; if (!good) return over(p, false, 'A combinação falhou.'); const k = place(p, out); over(p, true, `Combinação bem-sucedida: ${def(out.id).name}.`, k);
  }
  function spendMain(p, at) { const it = p.char.items[at]; if (qty(it) > 1) it.dur--; else delete p.char.items[at]; }

  // ---- combinação comum: a caixa recebe itens da mochila e a receita sai do que está nela.
  const ticket = (a, b, out, key, name) => ({ name, need: [[a, 1, 0], [b, 1, 0], [CHAOS, 1]], charm: true, rate: box(key), zen: 500000, out: () => fresh(out, { dur: 1 }) });
  const potion = (from, out, key, name) => ({ name, need: [[from, 3]], charm: true, rate: box(key + 'SuccessRate'), zen: box(key + 'RequireMoney'), out: () => fresh(out, { dur: 1 }) });
  const siege = (jewel, lv, zen, name) => ({ name, need: [[jewel, 25, undefined, true]], rate: 100, zen, out: n => fresh(id(14, 7), { lv, dur: n * 10 }) });
  const REGULAR = [ticket(id(13, 16), id(13, 17), id(13, 18), 'BloodCastleInvitation', 'Capa da invisibilidade (Blood Castle)'), ticket(id(14, 17), id(14, 18), id(14, 19), 'DevilSquareInvitation', 'Convite do Devil Square'), ticket(id(13, 49), id(13, 50), id(13, 51), 'IllusionTempleInvitation', 'Pergaminho de sangue (Illusion Temple)'),
    { name: 'Fruta', need: [[CREATION, 1], [CHAOS, 1]], charm: true, rate: 90, zen: 3000000, level: 10, out: () => { const r = roll(100); return fresh(id(13, 15), { lv: r < 30 ? 0 : r < 55 ? 1 : r < 75 ? 2 : r < 95 ? 3 : 4, dur: 255 }); } },
    ...(relics ? [{ name: 'Artefato aranha', need: [[relics.MAP.fragment, box('SpiderFragmentCount')], [CREATION, box('SpiderJoCCount')]], rate: box('SpiderSuccessRate'), zen: box('SpiderReqMoney'), out: () => relics.make() }] : []), siege(BLESS, 0, 100000, 'Poção de Bless'), siege(SOUL, 1, 50000, SOUL_POTION), potion(id(14, 3), id(14, 35), 'SmallSDPotionMix', 'Poção pequena de SD'), potion(id(14, 38), id(14, 36), 'SDPotionMix', 'Poção de SD'), potion(id(14, 39), id(14, 37), 'LargeSDPotionMix', 'Poção grande de SD')];
  // Pedra lapidar (EarringItemMix): 2 anéis excelentes dão 2, 2 colares excelentes 3, 2 brincos 4 e 10 joias iguais 1. Dez Soul seguem dando poção.
  const LAPIS = [LIFE, CREATION, id(14, 31), id(14, 42), CHAOS];
  function lapis(list) {
    if (!ears) return null; const all = f => list.length === 2 && list.every(f), rare = it => !!(it.exc || it.ext), n = all(it => def(it.id).ka === 4 && rare(it)) ? 2 : all(it => def(it.id).ka === 2 && rare(it)) ? 3 : all(it => ears.is(it)) ? 4 : LAPIS.includes(list[0].id) && list.every(it => it.id === list[0].id) && list.reduce((t, it) => t + qty(it), 0) === 10 ? 1 : 0;
    return n ? { name: `Pedra lapidar (${n})`, r: { out: () => fresh(id(13, 510), { dur: n }) }, n, rate: 100, zen: 50000 } : null;
  }
  // Dinorant e as quatro etapas do Fenrir: PegasiaChaosMix e Fenrir_01Level_Mix a Fenrir_04Upgrade_Mix. Na falha a caixa inteira é perdida, inclusive o Fenrir da quarta etapa.
  const UNIRIA = id(13, 2), FENRIR = id(13, 37), HORNS = [id(13, 35), id(13, 36)], SPIRIT = [404, 405, 406].map(i => id(12, i)), HORN = [[id(13, 32), 20, id(13, 33), 20, HORNS[0], 'FragmentOfHorn'], [id(13, 34), 10, HORNS[0], 5, HORNS[1], 'BrokenHorn']];
  function beast(list) {
    const n = i => list.reduce((t, it) => t + (it.id === i ? qty(it) : 0), 0), only = (...l) => list.every(it => l.includes(it.id) || it.id === CHARM), charm = n(CHARM), end = (name, ok, need, rate, zen, out) => !ok ? { name, why: `Quantidade errada: ${need}.` } : charm > CHARMS ? { name, why: `No máximo ${CHARMS} talismãs da sorte.` } : { name, r: { out }, n: 0, rate: Math.min(100, rate + charm), zen };
    if (n(UNIRIA) && only(UNIRIA, CHAOS)) return end('Dinorant', n(UNIRIA) === 10 && n(CHAOS) === 1 && list.every(it => it.id !== UNIRIA || it.dur === 255), '10 Unirias com a durabilidade cheia e 1 Jewel of Chaos', 70, 500000, () => { let din = roll(100) < 30 ? 1 << roll(3) : 0; if (!roll(5)) din |= 1 << roll(3); return fresh(id(13, 3), { dur: 255, skill: 1, ...(din && { din }) }); });
    for (const [a, na, b, nb, out, key] of HORN) if (n(a) && n(b) && only(a, b, CHAOS)) return end(def(out).name, n(a) === na && n(b) === nb && n(CHAOS) === 1, `${na} ${def(a).name}, ${nb} ${def(b).name} e 1 Jewel of Chaos`, box(key + 'MixMaxSuccessRate'), 0, () => fresh(out, { dur: 1 }));
    if (n(HORNS[1]) && only(HORNS[1], LIFE, CHAOS)) return end('Fenrir', n(HORNS[1]) === 1 && n(LIFE) === 3 && n(CHAOS) === 1, '1 Broken Horn, 3 Jewels of Life e 1 Jewel of Chaos', box('HornOfFenrirMixMaxSuccessRate'), 10000000, () => fresh(FENRIR, { skill: 1 }));
    if (!n(FENRIR)) return null; const rest = list.filter(it => ![FENRIR, LIFE, CHAOS, CHARM, ...SPIRIT].includes(it.id)); if (rest.some(it => it.id >= id(12, 0) || !(it.opt > 0))) return null; const arm = rest.filter(it => it.id < id(6, 0)), name = 'Evoluir o Fenrir', prices = rest.map(it => items.price(it)?.buy);
    if (prices.some(v => v === undefined)) return { name, why: 'O preço deste item ainda não é calculado na versão web.' }; const worth = Math.min(1000000, prices.reduce((t, v) => t + v, 0));
    return end(name, n(FENRIR) === 1 && n(LIFE) === 5 && n(CHAOS) === 1 && rest.length > 0 && (!arm.length || arm.length === rest.length), '1 Fenrir, 5 Jewels of Life, 1 Jewel of Chaos e só armas ou só armaduras com opção', Math.min(79, int(worth / 10000) + 5 * SPIRIT.reduce((t, i) => t + n(i), 0)), 10000000, () => fresh(FENRIR, { dur: 255, skill: 1, fen: arm.length ? 1 : 2 }));
  }
  function spot(p, at) {
    const list = [...new Set(at)].filter(isBag).map(k => p.char.items[k]).filter(Boolean); if (!list.length) return { why: 'Coloque os itens na caixa.' }; const sum = new Map(), low = new Map(); for (const it of list) { sum.set(it.id, (sum.get(it.id) ?? 0) + qty(it)); low.set(it.id, Math.max(low.get(it.id) ?? 0, it.lv)); }
    if (list.some(it => it.on)) return { why: 'Guarde a montaria antes de combinar.' }; const rare = special?.(list) ?? fate?.melt(list) ?? lapis(list) ?? beast(list); if (rare) return rare; const charm = sum.get(CHARM) ?? 0, kinds = [...sum.keys()].filter(i => i !== CHARM), r = REGULAR.find(r => kinds.length === r.need.length && r.need.every(([i, , lv]) => sum.has(i) && (lv === undefined || low.get(i) === lv)) && (r.charm || !charm)); if (!r) return { why: 'Os itens não formam nenhuma combinação.' };
    if (r.need.some(([i, n, , upTo]) => upTo ? sum.get(i) > n : sum.get(i) !== n)) return { name: r.name, why: r.need[0][3] ? 'No máximo 25 joias por vez.' : `Quantidade errada: ${r.need.map(([i, n]) => `${n} ${def(i).name}`).join(', ')}.` };
    if (charm > CHARMS) return { name: r.name, why: `No máximo ${CHARMS} talismãs da sorte.` }; if (total(p.char) < (r.level ?? 0)) return { name: r.name, why: `Exige nível ${r.level}.` }; return { name: r.name, r, n: sum.get(r.need[0][0]), rate: Math.min(100, r.rate + charm), zen: r.zen };
  }
  function combine(p, at) {
    const q = match(p, at); if (q.why) return tell(p, q.why); if (p.char.zen < q.zen) return tell(p, 'Zen insuficiente.'); if (q.it) { pay(p, q); for (const k of new Set(at)) if (isBag(k) && p.char.items[k] !== q.it) delete p.char.items[k]; const good = chance(q.rate); if (good) q.it.up = 1; return over(p, good, good ? 'O item recebeu a opção do nível 380.' : 'A combinação falhou. O item ficou como estava.'); } const out = q.r.out(q.n), left = { ...p.char.items }; for (const k of new Set(at)) if (isBag(k)) delete left[k];
    if (!room({ char: { ...p.char, items: left } }, out.id)) return tell(p, 'Não há espaço no inventário para o resultado.'); pay(p, q); p.char.items = left; if (!chance(q.rate)) return over(p, false, 'A combinação falhou.'); if (q.name === SOUL_POTION) tally(p, M.soul); const k = place(p, out); over(p, true, `Combinação bem-sucedida: ${def(out.id).name}.`, k);
  }

  // O que uma joia faz neste item: a chance que a página mostra é a mesma que polish sorteia. null: não é joia; why: por que não serve.
  function omen(a, b) {
    if (![BLESS, SOUL, LIFE].includes(a?.id) || !b) return null; const no = 'Esta joia não pode ser usada neste item.', name = def(a.id).name, d = def(b.id), lv = b.lv ?? 0; if (!jewelable(b)) return { name, why: no };
    if (a.id === BLESS) return lv >= 6 ? { name, why: 'Jewel of Bless só vai até +6.' } : { name, rate: 100, next: `+${lv + 1}` };
    if (a.id === SOUL) { if (lv >= 9) return { name, why: 'Jewel of Soul só vai até +9.' }; const back = lv >= 7 ? 0 : Math.max(0, lv - 1); return { name, rate: b.luck ? SOUL_LUCK : SOUL_RATE, luck: b.luck ? SOUL_LUCK - SOUL_RATE : 0, next: `+${lv + 1}`, back, risk: back === lv ? 'o item fica em +0' : lv >= 7 ? 'o item volta a +0' : `o item cai para +${back}` }; }
    if (d.kb === 80) return { name, why: no }; if ((b.opt ?? 0) >= TOP) return { name, why: 'Este item já tem a opção máxima.' }; return { name, rate: LIFE_RATE, next: 'opção adicional um passo maior', risk: b.opt ? 'o item perde toda a opção adicional' : 'o item fica sem opção' };
  }
  // Escrito na própria joia.
  const NOTES = { [BLESS]: ['Chance de sucesso: 100%'], [SOUL]: [`Chance de sucesso: ${SOUL_RATE}%`, `Em item com sorte: ${SOUL_LUCK}%`, 'Se falhar até +6: cai um nível', 'Se falhar em +7 ou +8: volta a +0'], [LIFE]: [`Chance de sucesso: ${LIFE_RATE}%`, 'Se falhar: o item perde a opção adicional'] };
  { const old = items.tips; items.tips = (it, c) => { const l = old?.(it, c) ?? []; return NOTES[it.id] ? [...l, ...NOTES[it.id].map(t => ['w', t])] : l; }; }

  // ---- joia largada em cima de um item, ou pilha em cima de pilha igual. null: não é o caso; '': feito; texto: recusa.
  function polish(p, from, to) {
    const a = p.char.items[from], b = p.char.items[to]; if (!isBag(from) || from === to || !a || !b) return null; const d = def(a.id);
    if (a.id === b.id && a.lv === b.lv && d.stack > 1 && isBag(to)) { const n = Math.min(d.stack - qty(b), qty(a)); if (n <= 0) return null; b.dur = qty(b) + n; if (n === qty(a)) delete p.char.items[from]; else a.dur = qty(a) - n; return ''; }
    const f = omen(a, b); if (!f) return null; if (f.why) return f.why; const good = roll(100) < f.rate;
    if (a.id === LIFE) { if (!good) b.opt = 0; else { if (def(b.id).ka === 6 && !b.opt) kindOf(b); b.opt++; } } else relevel(b, good ? b.lv + 1 : f.back);
    spendMain(p, from); return '';
  }
  // A primeira Jewel of Life numa asa sorteia o tipo da opção.
  function kindOf(b) { const kb = def(b.id).kb; let w = b.wing ?? 0; if (kb === 24 || kb === 27) { w &= ~32; if (!roll(2)) w |= 32; } else if ([25, 76, 106].includes(kb)) { w &= ~48; if (!roll(2)) { if (roll(1000) < 400) w |= 16; } else if (roll(1000) < 300) w |= 32; } else if (kb === 28) { w &= ~16; if (!roll(2)) w |= 16; } if (w) b.wing = w; else delete b.wing; }

  const list = v => Array.isArray(v) ? v.slice(0, 32).filter(Number.isInteger) : [];
  return {
    MIX, REGULAR, quote, match, enchant, polish, jewelable, ODDS,
    // A página pergunta ao passar com a joia por cima de um item.
    foretell(p, d) { const f = omen(p.char.items[d.from], p.char.items[d.to]); if (f) { const { back, ...r } = f; send(p, { k: 'odds', from: d.from, to: d.to, ...r }); } }, lottery, talk(p, npc) { p.box = npc; send(p, { k: 'goblin', card: npc.type === 256 + CARD_MASTER, odds: ODDS }); },
    // Pedidos da tela: mix (consulta ou combina) e box (caixa comum).
    ask(p, d) {
      if (!p.box || !near(p, p.box)) { p.box = null; send(p, { k: 'goblinbye' }); return tell(p, 'Fale com o Goblin do Chaos primeiro.'); }
      if (d.k === 'mix') { const mix = String(d.mix ?? ''), at = Number.isInteger(d.at) ? d.at : -1, charm = Number.isInteger(d.charm) ? d.charm : 0; if (d.go === true) return enchant(p, mix, at, list(d.n), charm, d.amulet === true); const { it, m, result, ...q } = quote(p, mix, at, list(d.n), charm, d.amulet === true); if (it && result && !result.dur) result.dur = 1; return send(p, { k: 'quote', mix, at, ...q, ...(q.sub && { sub: q.sub.map(r => ({ ...r, view: items.view({ id: r.id, lv: 0, dur: 1 }) })) }), ...(result && { result: items.view({ dur: 1, ...result }) }) }); }
      if (d.go === true) return combine(p, list(d.at)); const q = match(p, list(d.at)), { name, why, rate, zen } = q; send(p, { k: 'boxed', name, why, rate, zen, risk: why || rate >= 100 ? '' : q.it ? 'o item fica como está, mas as joias são perdidas' : 'os itens da caixa são perdidos' });
    },
  };
}
