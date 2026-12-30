// Loja do jogo (tecla X do cliente): catálogo, moedas da conta, baú de compras, presentes, e o que os itens de prazo, selos e amuletos fazem.
// Tudo vem de MuServer/Data/CashShop, ItemOptionManager.xml, BuffEffectManager.xml e PetSettings.ini. Regras: CashShop.cpp, BuffEffectSlot.cpp, ObjCalCharacter.cpp (PremiumItemApply).
// Ninguém ganha moeda jogando: a configuração do servidor não dá nenhuma. Quem administra credita com tools/moedas.mjs.
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, isBag, total } from '../web/rules.js';
import { PASS_CARD, PASS_TICKET } from './season.mjs';
const id = (g, i) => g * 512 + i, int = Math.trunc, attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
const BOX = 200, LONGEST = 4320000, BOOK = '512.2014.124'; // teto de 50 dias por selo: CashShop.cpp, dump 1403147E9
const GONE = 'O prazo deste item acabou.', SOON = 'Ainda não funciona na versão web.';
// Nomes das abas: NOSSOS. As categorias do servidor não têm nome em arquivo nenhum, e as do cliente são outras.
const NAMES = { 57: 'Asas e raros', 56: 'Caixas', 34: 'Pergaminhos', 28: 'Talismãs', 27: 'Especial', 29: 'Exp e selos', 32: 'Eventos', 46: 'Poções', 31: 'Adornos', 30: 'Ajudantes', 58: 'Passes', 59: 'VIP' };
const FRUIT = { [id(13, 54)]: ['str', 'Força'], [id(13, 55)]: ['agi', 'Agilidade'], [id(13, 56)]: ['vit', 'Vitalidade'], [id(13, 57)]: ['ene', 'Energia'], [id(13, 58)]: ['cmd', 'Comando'] };
const CARD = { [id(14, 91)]: 5, [id(14, 169)]: 6 }; // classe que cada carta libera: Summoner e Rage Fighter
const CHARM = { 128: 0, 129: 0, 130: 1, 131: 1, 132: 1, 133: 1, 134: 2 }, charm = i => CHARM[i - id(13, 0)]; // estátua, amuleto e artefato: um de cada tipo ligado
const RAISE = id(13, 69), MOVE = id(13, 70), LUCK = id(14, 11), WORKS = new Set([RAISE, MOVE, LUCK, id(13, 37), id(14, 53), id(14, 70), id(14, 71), id(14, 133), id(13, 46), id(13, 47), id(13, 48), id(14, 162)]);
// Anéis que trocam o corpo: [chave do dano em PetSettings.ini, chaves da experiência com o ajudante Panda ou Esqueleto, zen a mais]. A ordem é a de SkillChangeUse (ObjUseSkill.cpp): vale o último que ele acha.
const SKINS = new Map([[122, ['SkeletonRingAddDamageValue', ['PetWithTransformRingAddExpPercent'], 0]], [78, ['PinkPandaRingAddDamageValue', ['PinkPandaRingAddExpPercent', 'PetWithPinkPandaRingAddExp'], 50]], [77, ['BrownPandaRingAddDamageValue', ['BrownPandaRingAddExpPercent', 'PetWithPinkPandaRingAddExp'], 50]], [76, ['PandaRingAddDamageValue', ['PetWithTransformRingAddExpPercent'], 50]]].map(([i, v]) => [id(13, i), v])), PETS = new Set([id(13, 80), id(13, 123)]);
const MASTER = new Set([id(13, 93), id(13, 94)]), SEAL = new Set([id(13, 43), id(13, 44), id(13, 45), id(13, 62), id(13, 63)]);

// VIP (tipo 4): o prazo é em dias, ao contrário dos outros. Um por conta, de 1 a 4 (VIPSystem.xml); o bilhete é o 13,124 com o nível do VIP. Os bônus estão em plans.mjs.
import { checkPlans, PLANS, setPlans, TIERS } from './plans.mjs';
const PASS = id(13, 124), isVip = o => o.Type === 4 && id(o.Cat, o.Index) === PASS && o.Level >= 1 && o.Level <= 4 && o.Duration > 0;
export const vipOf = (a, now = Date.now()) => a?.vip?.until > now ? { ...a.vip, name: TIERS[a.vip.type], xp: PLANS.l[a.vip.type - 1].xp, drop: PLANS.l[a.vip.type - 1].drop } : null;

export function loadCash(dataDir, h) {
  const { items, tree } = h, read = f => fs.readFileSync(path.join(dataDir, f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), rows = (f, tag) => [...read(f).matchAll(new RegExp(`<${tag} ([^>]*?)/?>`, 'g'))].map(m => attrs(m[1])), num = o => { for (const k in o) if (/^-?\d+$/.test(o[k])) o[k] = +o[k]; return o; };
  const pet = (t => k => { const m = new RegExp(`^${k}\\s*=\\s*(-?\\d+)`, 'm').exec(t); if (!m) throw new Error('Falta em PetSettings.ini: ' + k); return +m[1]; })(read('PetSettings.ini'));
  const infos = new Map(rows(`CashShop/${BOOK}/CashItem_Info.xml`, 'Item').map(num).map(o => [o.ID, o])), packs = new Map(); for (const o of rows(`CashShop/${BOOK}/CashItem_Package.xml`, 'Package').map(num)) (packs.get(o.ID) ?? packs.set(o.ID, []).get(o.ID)).push(o.UniqueID2);
  // Bless of Light (efeito 88): soma na conta dos selos (BuffEffectSlot.cpp:1352), para qualquer nível; acaba ao morrer ou sair (BlessOfLightBuffMode 0 do Common.ini).
  const LIGHT = new Set(rows('Items/ItemOptionManager.xml', 'Item').map(num).filter(o => o.Cat === 14 && o.Option1 === 88).map(o => id(14, o.Index)));
  const quench = p => { let n = 0; for (const i of LIGHT) if (p.char.seals?.[i]) { delete p.char.seals[i]; n++; } if (n) { wake(p); h.vital(p); } };
  // Ajuda de cada pergaminho, selo e bebida: opções do ItemOptionManager.xml, número do ícone do BuffEffectManager.xml (o com NoticeType 1 quando há dois).
  const gifts = new Map(rows('Items/ItemOptionManager.xml', 'Item').map(num).map(o => [id(o.Cat, o.Index), o])), signs = new Map(), kinds = new Map(); for (const o of rows('BuffEffectManager.xml', 'Buff').map(num)) if (o.ItemIndex >= 0 && o.ItemType >= 12) { const i = id(o.ItemType, o.ItemIndex); if (!signs.has(i) || o.NoticeType === 1) { signs.set(i, o.Index); kinds.set(i, o.EffectType); } }
  const GIVES = { 1: 'pace', 2: ['min', 'max', 'mag', 'curse'], 3: 'def', 4: 'life', 5: 'mana', 6: 'expMore', 7: 'dropMore', 8: 'expNone', 14: ['min', 'max'], 15: 'mag', 27: 'curse', 53: 'healLife', 54: 'healMana', 55: 'crit', 56: 'exc', 70: 'sd', 88: 'expMore', 155: 'expFifth', 162: 'fury', 163: 'pace', 164: 'life', 165: 'mana', 166: 'ag' }; // de 162 a 166, os contratos: os textos estão em BuffEffectManager.xml
  const PER = { 66: 'ag', 67: 'sd' }, HARD = { [id(14, 97)]: 'critDmg', [id(14, 98)]: 'excDmg' }; // por nível; e Battle/Strength, que só aumentam o golpe crítico e o excelente (ObjAttack.cpp:1118)
  function adds(i, c) {
    const o = gifts.get(i), out = {}, add = (k, v) => { out[k] = (out[k] ?? 0) + v; }; if (!o || !signs.has(i)) return null; if (HARD[i]) return { [HARD[i]]: o.Value1 };
    for (const [n, v] of [[o.Option1, o.Value1], [o.Option2, o.Value2]]) { if (!n) continue; if (PER[n]) add(PER[n], v * total(c)); else if (n === 8) add('expNone', 1); else if (GIVES[n]) for (const k of [GIVES[n]].flat()) add(k, v); else return null; } return out;
  }

  // ---- o catálogo
  const nobody = { level: 1, cls: 0 }, exc = o => typeof o.Exc === 'number' && o.Exc >= 0 ? 32 >> o.Exc : 0;
  // O item que a ficha descreve, já com o prazo contado a partir de agora.
  function forge(o, now = Date.now()) {
    const d = items.defs.get(id(o.Cat, o.Index)); if (!d) return null; const it = { id: d.id, lv: o.Level, skill: o.Skill, luck: o.Luck, opt: o.Option, dur: 0 }; const e = exc(o); if (e) { if (d.ka === 6) it.wing = e; else it.exc = e; }
    it.dur = o.Durability || (d.stack ? 1 : items.durability(d, it.lv, it)); if (o.Type === 2 && o.Duration > 0) it.until = now + o.Duration * 60000; return it;
  }
  function works(o) {
    const i = o && id(o.Cat, o.Index), d = items.defs.get(i); if (!d) return false; if (o.Type === 1) return !!adds(i, nobody); if (isVip(o)) return true; if (o.Type === 3) return CARD[i] !== undefined; if (o.Type === 5) return i === PASS_TICKET; if (o.Type === 6) return PASS_CARD[i] !== undefined; if (o.Type > 3) return false;
    return (d.part >= 0 || WORKS.has(i) || h.box?.(i, o.Level) || h.lot?.(i) || h.lucky?.(i) || !!FRUIT[i] || charm(i) !== undefined || o.Cat === 14 && !!adds(i, nobody) || h.scroll(i));
  }
  const span = m => m % 1440 === 0 ? `${m / 1440} dia${m === 1440 ? '' : 's'}` : m % 60 === 0 ? `${m / 60} h` : `${m} min`, face = o => { const d = items.defs.get(id(o.Cat, o.Index)); return { i: d.id, lv: o.Level, name: isVip(o) ? `VIP ${TIERS[o.Level]}` : d.name + (o.Level ? ` +${o.Level}` : ''), n: o.Type === 5 || d.stack || FRUIT[d.id] || o.Cat === 13 && o.Durability > 0 && o.Durability < 255 ? o.Durability || 1 : 0, time: o.Type >= 1 && o.Type <= 4 && o.Duration > 0 ? span(o.Type === 4 ? o.Duration * 1440 : o.Duration) : '' }; };
  const sales = rows(`CashShop/${BOOK}/CashItem_List.xml`, 'Item').map(num).filter(o => o.CanBuy && NAMES[o.ShopCategory]).map(o => {
    const parts = (o.PackageID ? packs.get(o.PackageID) ?? [] : [o.UniqueID2]).map(k => infos.get(k)).filter(k => k && items.defs.has(id(k.Cat, k.Index))), all = o.PackageID ? packs.get(o.PackageID)?.length : 1;
    return { key: o.GUID, cat: o.ShopCategory, coin: o.CoinType, price: o.CoinValue, back: o.GPRewardValue, gift: !!o.CanGift, pack: !!o.PackageID, luck: !!o.RandomItemSelect, parts, ok: parts.length > 0 && parts.length === all && parts.every(works) };
  }).filter(o => o.parts.length), byKey = new Map(sales.map(o => [o.key, o]));
  // Os quatro planos à venda (um bilhete só, nível de 1 a 4). Preço, prazo e venda podem mudar no painel; o bilhete já comprado guarda o prazo que tinha.
  const offers = [1, 2, 3, 4].map(n => sales.find(o => o.parts.length === 1 && isVip(o.parts[0]) && o.parts[0].Level === n)), sold = offers.map(o => ({ price: o.price, days: o.parts[0].Duration, on: true }));
  const plans = () => ({ free: PLANS.free, l: PLANS.l.map((p, i) => ({ ...sold[i], ...p })) }), actual = e => { const o = infos.get(e.o); return o && isVip(o) ? { ...o, Duration: e.days ?? sold[o.Level - 1].days } : o; };
  function rule(o) { setPlans(o); plans().l.forEach((p, i) => { const s = offers[i]; s.price = p.price; s.off = !p.on; s.parts[0].Duration = p.days; }); } rule(typeof checkPlans(h.site?.set.vip) === 'string' ? null : h.site.set.vip);
  // Pelo painel: dá, troca ou tira o VIP de uma conta. O prazo conta de agora; tipo 0 tira.
  function crown(a, type, days, p) { if (type) a.vip = { type, until: Date.now() + Math.round(days * 864e5) }; else delete a.vip; h.save(); if (!p) return; if (type) greet(p); else h.tell(p, 'Seu VIP acabou.'); h.crest?.(p); refresh(p); }
  const ZONES = [1, 0], cats = ZONES.map(coin => [...new Set(sales.filter(o => o.coin === coin).map(o => o.cat))]);
  // O bastante para a página desenhar o item em 3D.
  const sketch = o => { const v = items.view(forge(o)); return { id: v.id, lv: v.lv, exc: v.exc, w: v.w, h: v.h, model: v.model, form: v.form, pose: v.pose, ka: v.ka, kb: v.kb, part: v.part, classes: v.classes, wing: v.wing }; };
  // Uma aba do catálogo por vez, para a mensagem não ficar enorme.
  const page = (cat, q) => (q ? [...new Map(sales.filter(o => !o.off && o.parts.some(k => items.defs.get(id(k.Cat, k.Index)).name.toLowerCase().includes(q))).map(o => [`${o.coin},${o.price},${o.parts.map(k => k.ID)}`, o])).values()].slice(0, 90) : sales.filter(o => !o.off && o.cat === cat)).map(o => { const l = o.parts.map(face); return { key: o.key, coin: o.coin, price: o.price, ok: o.ok, gift: o.gift, luck: o.luck, name: o.pack ? `Pacote: ${l[0].name}` : l[0].name, ...(o.pack ? { l: l.map(f => `${f.name}${f.n > 1 ? ` x${f.n}` : ''}${f.time ? ` (${f.time})` : ''}`) } : {}), it: sketch(o.parts[0]), i: l[0].i, lv: l[0].lv, n: l[0].n, time: o.pack ? '' : l[0].time, text: o.pack ? '' : hint(o.parts[0]) }; });
  const WORD = { pace: 'velocidade de ataque', min: 'dano', mag: 'magia', curse: 'maldição', def: 'defesa', life: 'vida', mana: 'mana', expMore: '% de experiência', dropMore: '% de itens deixados', healLife: '% da vida recuperada', healMana: '% da mana recuperada', critDmg: 'dano crítico', excDmg: 'dano excelente', crit: '% de chance crítica', exc: '% de chance excelente', sd: 'SD', ag: 'AG', zenMore: '% de zen', minus: '% de dano recebido a menos', expFifth: '% de experiência na 5ª classe', fury: '% de dano final', killManaPart: 'mana ao matar' };
  const words = a => Object.entries(a ?? {}).map(([k, v]) => k === 'expNone' ? 'não ganha experiência' : k === 'killManaPart' ? 'recupera mana ao matar monstros' : WORD[k] ? `+${v}${WORD[k][0] === '%' ? '' : ' '}${WORD[k]}` : '').filter(Boolean).join(', ');
  const hint = o => { const i = id(o.Cat, o.Index); return isVip(o) ? (p => `${p.xp ? `+${p.xp}% de experiência, ` : ''}${p.drop ? `+${p.drop}% de itens dos monstros, ` : ''}${p.bau} abas no baú, para todos os personagens da conta`)(PLANS.l[o.Level - 1]) : PER[gifts.get(i)?.Option1] ? `+${gifts.get(i).Value1} de ${PER[gifts.get(i).Option1].toUpperCase()} por nível` : words(CHARMS[i] ?? adds(i, nobody) ?? null); };

  // ---- a conta: moedas e baú
  const vault = a => { const b = a.cash ??= { next: 1, l: [] }; return b; }, coins = a => a.coins ??= { wcoin: 0, goblin: 0 }, KEY = ['wcoin', 'goblin'];
  const refresh = (p, more = {}) => { const a = p.account, b = vault(a); h.send(p, { k: 'cash', vip: vipOf(a) && { name: vipOf(a).name, until: a.vip.until }, wcoin: coins(a).wcoin, goblin: coins(a).goblin, box: b.l.map(e => ({ ...face(actual(e)), it: sketch(actual(e)), u: e.n, from: e.from, text: e.text })), ...more }); };
  const show = p => refresh(p, { open: true, zones: ZONES.map((coin, i) => ({ name: coin ? 'Goblin Point' : 'WCoin', coin, cats: cats[i].map(c => [c, NAMES[c]]) })) });
  const log = (...l) => h.log?.(l.join(' '));
  // Quem ainda não pode comprar isto: CheckBuyCondition, CashShop.cpp:1830.
  function barred(a, p, s) {
    for (const o of s.parts) { const i = id(o.Cat, o.Index); if (CARD[i] !== undefined && (a.cards?.includes(CARD[i]) || vault(a).l.some(e => id(infos.get(e.o).Cat, infos.get(e.o).Index) === i))) return 'A conta já tem esta carta.'; if (o.Type === 6 && h.season) { const no = h.season.card(p, i); if (no) return no; } if (isVip(o) && vipOf(a)?.type > o.Level) return `Sua conta já é VIP ${vipOf(a).name}.`; if ((MASTER.has(i) || i === id(13, 181)) && evoOf(p.char) < 3) return 'Só um personagem mestre pode comprar este selo.'; if (i === id(14, 162) && (p.char.ext ?? 0) >= 2) return 'O inventário já tem todas as expansões.'; } return '';
  }
  function pay(p, s, to, from, text) {
    const mine = coins(p.account), k = KEY[s.coin]; if (!s.ok) return SOON; if (mine[k] < s.price) return 'Você não tem moedas suficientes.'; const l = s.luck ? [s.parts[Math.floor(Math.random() * s.parts.length)]] : s.parts, box = vault(to); if (box.l.length + l.length > BOX) return 'O baú da loja está cheio.';
    mine[k] -= s.price; if (s.back > 0) mine.goblin += s.back; for (const o of l) box.l.push({ n: box.next++, o: o.ID, at: Date.now(), ...(isVip(o) && { days: o.Duration }), ...(from && { from, text }) }); return '';
  }
  function buy(p, key) {
    const s = byKey.get(key); if (!s || s.off) return h.tell(p, 'Este item não está à venda.'); const why = barred(p.account, p, s) || pay(p, s, p.account); if (why) return h.tell(p, why);
    log('compra', p.account.name, p.name, key, s.price, KEY[s.coin]); h.save(); h.tell(p, 'Compra feita: o item está no baú da loja.'); refresh(p);
  }
  function gift(p, key, name, text) {
    const s = byKey.get(key); if (!s?.gift || s.off) return h.tell(p, 'Este item não pode ser dado de presente.'); const to = h.owner(String(name ?? '')); if (!to) return h.tell(p, 'Não existe personagem com este nome.'); if (to === p.account) return h.tell(p, 'Escolha um personagem de outra conta.');
    text = String(text ?? '').replace(/[\u0000-\u001f\u007f]/g, '').slice(0, 40); const why = pay(p, s, to, p.name, text); if (why) return h.tell(p, why);
    log('presente', p.account.name, p.name, '->', to.name, key, s.price, KEY[s.coin]); h.save(); h.tell(p, `Presente enviado a ${name}.`); refresh(p); const o = h.online(to); if (o) { h.tell(o, `${p.name} mandou um presente: ele está no baú da loja.`); refresh(o); }
  }
  // Usar algo do baú: o selo começa a valer, a carta libera a classe e o resto vai para a mochila.
  function use(p, n) {
    const b = vault(p.account), at = b.l.findIndex(e => e.n === n), o = b.l[at] && actual(b.l[at]); if (!o) return h.tell(p, 'Este item não está mais no baú.'); if (p.trade || p.dead) return h.tell(p, 'Agora não.'); const i = id(o.Cat, o.Index);
    if (i === id(14, 162) && (p.char.ext ?? 0) >= 2) return h.tell(p, 'O inventário já tem todas as expansões.');
    if (o.Type === 1) { const why = light(p, i, o.Duration * 60); if (why) return h.tell(p, why); }
    // Como no servidor (CashShop.cpp:1067 e IGC_VipAdd), nível menor que o atual não vale e o prazo novo soma ao que resta. NOSSO, pedido pelo dono: o que resta de um nível mais barato é convertido pelo peso; no servidor, viraria dia por dia.
    else if (isVip(o)) { const a = p.account, now = Date.now(), v = vipOf(a, now); if (v?.type > o.Level) return h.tell(p, `Sua conta já é VIP ${v.name}: use este quando o prazo acabar.`); const rest = v ? v.until - now : 0, kept = v ? rest * PLANS.l[v.type - 1].peso / PLANS.l[o.Level - 1].peso : 0, days = ms => (ms / 864e5).toLocaleString('pt-BR', { maximumFractionDigits: 1 }); if (v && v.type !== o.Level) h.tell(p, `Os ${days(rest)} dias que restavam de VIP ${v.name} viraram ${days(kept)} de VIP ${TIERS[o.Level]}.`); a.vip = { type: o.Level, until: Math.round(now + kept + o.Duration * 864e5) }; log('vip', a.name, TIERS[o.Level], new Date(a.vip.until).toISOString()); greet(p); h.crest?.(p); }
    else if (o.Type === 5 || o.Type === 6) { const no = h.season.grant(p, i, o.Durability); if (no) return h.tell(p, no); }
    else if (o.Type === 3) { const l = p.account.cards ??= []; if (l.includes(CARD[i])) return h.tell(p, 'A conta já tem esta carta.'); l.push(CARD[i]); h.tell(p, 'A classe nova já pode ser criada na tela de personagens.'); }
    else { const it = forge(o); if (items.put(p.char, it) < 0) return h.tell(p, 'Não há espaço no inventário.'); h.tell(p, `${items.defs.get(i).name} foi para o inventário.`); h.purse(p); }
    b.l.splice(at, 1); h.save(); refresh(p);
  }

  // ---- selos e bebidas: valem por personagem, em tempo real, e continuam depois da morte
  // c.seals: { item: fim em ms }. Devolve o motivo da recusa ou ''.
  function light(p, i, secs, most = LONGEST) {
    const c = p.char, now = Date.now(), l = c.seals ??= {}; if (MASTER.has(i) && evoOf(c) < 3) return 'Só um personagem mestre usa este selo.'; if (SEAL.has(i) && evoOf(c) >= 3 && i !== id(13, 45)) return 'Um personagem mestre usa os selos de mestre.';
    const left = Math.max(0, ((l[i] ?? 0) - now) / 1000); if (left + secs > most) return 'O tempo deste item já está no máximo.'; for (const k in l) if (+k !== i && kinds.get(+k) === kinds.get(i)) delete l[k]; l[i] = now + (left + secs) * 1000; wake(p); h.vital(p); return ''; // um do mesmo tipo troca o outro
  }
  // Põe na tela o ícone de cada um: ao entrar, ao renascer e ao usar.
  function wake(p) { const now = Date.now(), l = p.char.seals ?? {}; for (const n of signs.values()) if (p.buffs[n]?.seal && !Object.keys(l).some(i => signs.get(+i) === n)) h.buffs.drop(p, n); for (const i in l) { if (l[i] <= now) { delete l[i]; continue; } h.buffs.drop(p, signs.get(+i)); h.buffs.give(p, signs.get(+i), (l[i] - now) / 1000, {}, { seal: true }); } }

  // ---- o que tudo isso soma à ficha, com as chaves da árvore (tree.mjs)
  const CHARMS = { [id(13, 128)]: { crit: 10 }, [id(13, 129)]: { exc: 10 }, [id(13, 130)]: { life: 50 }, [id(13, 131)]: { mana: 50 }, [id(13, 132)]: { life: 100, sd: 500 }, [id(13, 133)]: { mana: 100, ag: 500 }, [id(13, 134)]: { dropMore: gifts.get(id(13, 134))?.Value1 ?? 0 } };
  const JEWEL = { 109: c => ({ healLife: 3, mana: int(c.mana * 4 / 100) }), 110: c => ({ healLife: 3, life: int(c.life * 4 / 100) }), 111: () => ({ healLife: 3, zenMore: 30 }), 112: () => ({ healLife: 3, minus: 4 }), 113: () => ({ healLife: 3, exc: 10 }), 114: () => ({ healLife: 3, pace: 7 }), 115: () => ({ healLife: 3, killManaPart: 1 }) };
  const RING = { 0: 'WizardRing', 3: 'GloryRing' }, kept = new WeakMap(), alive = (it, now) => it && it.dur > 0 && !(it.until <= now);
  // Anel que troca o corpo: o id do que vale, ou 0. No desenho e nos números.
  function skin(c, now = Date.now()) { const l = [10, 11].map(p => c.items?.[p]).filter(it => alive(it, now)); for (const i of SKINS.keys()) if (l.some(it => it.id === i)) return i; return 0; }
  function sum(c) {
    if (!c.items) return null; const now = Date.now(), l = []; for (const i in c.seals ?? {}) if (c.seals[i] > now) l.push(+i); const worn = [9, 10, 11].map(p => c.items[p]).filter(it => alive(it, now) && it.id >> 9 === 13), on = Object.keys(c.items).filter(p => isBag(+p) && c.items[p].on && charm(c.items[p].id) !== undefined && alive(c.items[p], now)).map(p => c.items[p].id);
    const mine = worn.filter(it => JEWEL[it.id - id(13, 0)] || it.id === id(13, 107) || it.id === id(13, 20) && RING[it.lv]); const twist = skin(c, now), pal = twist && alive(c.items[8], now) && PETS.has(c.items[8].id); if (!l.length && !mine.length && !on.length && !twist) return null; const key = [l, twist, pal, evoOf(c), mine.map(it => `${it.id}+${it.lv}`), on, total(c), c.life, c.mana].join('|'), old = kept.get(c); if (old?.key === key) return old.t;
    const t = {}, add = o => { for (const k in o) t[k] = (t[k] ?? 0) + o[k]; }; for (const i of l) add(adds(i, c)); if (t.expFifth) { if (evoOf(c) >= 5) add({ expMore: t.expFifth }); delete t.expFifth; } if (twist) { const [dmg, exp, zenMore] = SKINS.get(twist), v = pet(dmg); add({ min: v, max: v, mag: v, curse: v, ...(zenMore && { zenMore }) }); if (pal) add({ expMore: exp.reduce((t, k) => t + pet(k), 0) }); } for (const i of on) add(CHARMS[i]); const rings = new Set();
    for (const it of mine) { const f = JEWEL[it.id - id(13, 0)]; if (f) { add(f(c)); continue; } const n = it.id === id(13, 107) ? 'LethalRing' : RING[it.lv]; if (rings.has(n)) continue; rings.add(n); const a = pet(n + 'AddDamagePercent'), m = pet(n + 'AddMagicDamagePercent'); (t.boosts ??= []).push(['phys', { pct: a }], ['mag', { pct: m }]); add({ pace: pet(n + 'AddAttackSpeed') }); }
    kept.set(c, { key, t }); return t;
  }
  // Itens com prazo vencido: ficam onde estão, sem efeito (SetPeriodItemExpire). A durabilidade zero é como o resto do jogo reconhece um item sem efeito.
  function expire(p, now = Date.now()) {
    let gone = 0, look = false; for (const [k, it] of Object.entries(p.char.items)) if (it.until <= now && !(it.dur <= 0 && !it.on)) { it.dur = 0; delete it.on; gone++; look ||= +k < 12; h.tell(p, `O prazo acabou: ${items.defs.get(it.id).name}.`); }
    if (Object.values(p.char.seals ?? {}).some(t => t <= now)) { for (const k in p.char.seals) if (p.char.seals[k] <= now) delete p.char.seals[k]; gone++; } if (!gone) return; h.save(); if (look) h.show(p); h.purse(p); h.vital(p);
  }
  // Pedidos de crédito de tools/moedas.mjs: um arquivo cada, na pasta creditos ao lado das contas. Assim quem administra não mexe nas contas com o servidor ligado.
  function grant(a, k, n) { coins(a)[k] = Math.max(0, coins(a)[k] + n); h.save(); const p = h.online(a); if (p) { h.tell(p, n > 0 ? `Você recebeu ${n.toLocaleString('pt-BR')} ${k === 'wcoin' ? 'WCoin' : 'Goblin Points'}.` : 'Seu saldo da loja foi ajustado.'); refresh(p); } }
  function credit() {
    if (!h.desk || !fs.existsSync(h.desk)) return; for (const f of fs.readdirSync(h.desk).filter(f => f.endsWith('.json'))) {
      const file = path.join(h.desk, f); let o = null; try { o = JSON.parse(fs.readFileSync(file, 'utf8')); } catch { /* arquivo estragado: fica anotado e sai da fila */ } const a = o && h.account(String(o.conta ?? '')), k = KEY.includes(o?.moeda) ? o.moeda : null, n = Number.isSafeInteger(o?.valor) ? o.valor : 0;
      if (a && k && n) { grant(a, k, n); } log('credito', f, a ? a.name : 'conta desconhecida', k ?? '?', n, a && k && n ? 'feito' : 'recusado'); fs.rmSync(file);
    }
  }
  // Avisa o VIP em vigor ao entrar e ao usar, e o fim do prazo.
  function greet(p) { quench(p); const v = vipOf(p.account); if (v) h.tell(p, `VIP ${v.name} até ${new Date(v.until).toLocaleString('pt-BR', { dateStyle: 'short', timeStyle: 'short' })}: +${v.xp}% de experiência e +${v.drop}% de itens.`); }
  function lapse(p, now) { const v = p.account.vip; if (v && v.until <= now) { delete p.account.vip; h.save(); h.crest?.(p); h.tell(p, `Seu VIP ${TIERS[v.type]} acabou.`); } }
  let next = 0; const tick = now => { if (now < next) return; next = now + 1000; credit(); for (const p of h.players.values()) if (!p.travel) { expire(p, now); lapse(p, now); } };

  // ---- usar da mochila. Devolve undefined quando o item não é daqui, '' quando usou e o motivo quando não.
  function drink(p, from) {
    const c = p.char, it = c.items[from], i = it.id, left = () => { if (--it.dur <= 0) delete c.items[from]; }; if (it.until <= Date.now()) return GONE;
    if (charm(i) !== undefined) { if (it.on) { delete it.on; return ''; } if (Object.values(c.items).some(o => o.on && charm(o.id) === charm(i))) return 'Já há um item deste tipo ligado.'; it.on = 1; h.tell(p, `${items.defs.get(i).name} está ligado.`); return ''; }
    if (i >= id(14, 85) && i <= id(14, 87)) { const why = light(p, i, gifts.get(i).Time, gifts.get(i).Time * 2 - 1); if (why) return why; left(); return ''; }
    if (LIGHT.has(i) && signs.has(i)) { quench(p); const why = light(p, i, gifts.get(i).Time); if (why) return why; left(); h.tell(p, `${items.defs.get(i).name}: ${words(adds(i, nobody))} por ${gifts.get(i).Time / 60} minutos. Acaba se você morrer ou sair do jogo.`); return ''; }
    if (FRUIT[i]) { const [k, n] = FRUIT[i], base = h.classes[c.cls][k] ?? 0, v = Math.min(it.dur * 10, (c[k] ?? 0) - base); if (Object.keys(c.items).some(p => +p < 12)) return 'Tire tudo o que está vestindo antes de usar a fruta.'; if (v <= 0) return `Não há pontos de ${n} para devolver.`; h.lower(p, k, v); delete c.items[from]; h.tell(p, `${v} pontos de ${n} voltaram para você distribuir.`); return ''; }
    if (i === RAISE) { const d = c.fell; if (!d || !returns(p.zone.n, d.map) || p.zone.event || h.war(p.zone.n) || h.war(d.map)) return 'O talismã não pode ser usado aqui.'; const why = h.fare(p, d.map); if (why) return why; delete c.items[from]; delete c.fell; h.travel(p, d); return ''; }
    if (i === MOVE) { if (it.dur > 1) { if (!ROAM.has(p.zone.n) || p.zone.event || h.war(p.zone.n)) return 'O talismã não pode ser usado aqui.'; it.dur--; c.spot = { map: p.zone.n, x: p.x, y: p.y }; h.tell(p, 'Lugar guardado. Use o talismã de novo para voltar aqui.'); return ''; } const d = c.spot; if (!d || !ROAM.has(p.zone.n) || p.zone.event || h.war(p.zone.n)) return 'O talismã não pode ser usado aqui.'; const why = h.fare(p, d.map); if (why) return why; delete c.items[from]; delete c.spot; h.travel(p, d); return ''; }
    return undefined;
  }
  // Mapas em que cada talismã serve: IsCharmOfMoveMap e IsCharmOfRaiseMap, protocol.cpp.
  const ROAM = new Set([0, 1, 2, 3, 4, 6, 7, 8, 10, 33, 37, 38, 51, 56, 57, 112, 113, 122]), within = (n, ...l) => l.some(v => Array.isArray(v) ? n >= v[0] && n <= v[1] : n === v), returns = (now, was) => !within(now, 9, [11, 32], 36, 53, 91, 92, [95, 99], [45, 49]) && !within(was, 9, [11, 32], 36, [45, 49], 53, [82, 90], 98, 99);
  // Morreu: guarda o lugar para o Talisman of Resurrection.
  const fell = p => { quench(p); if (!p.zone.event) p.char.fell = { map: p.zone.n, x: p.x, y: p.y }; };
  // Item com prazo não se vende, não se troca e não se conserta depois de vencido.
  const until = it => it.until ? `Vale até ${new Date(it.until).toLocaleString('pt-BR', { dateStyle: 'short', timeStyle: 'short' })}` : '';
  const tips = it => { if (it.id >> 9 === 16) return []; const out = [], a = CHARMS[it.id] ?? (gifts.has(it.id) && it.id >= id(13, 0) && !gifts.get(it.id).Slot ? adds(it.id, nobody) : null); if (a) out.push(['a', words(a)]); if (LIGHT.has(it.id)) out.push(['s', `Vale ${gifts.get(it.id).Time / 60} minutos; acaba se morrer ou sair do jogo`]); const j = it.id >> 9 === 13 && JEWEL[it.id & 511]; if (j) out.push(['a', { 109: '+4% de mana máxima', 110: '+4% de vida máxima' }[it.id & 511] ?? words(Object.fromEntries(Object.entries(j({ life: 0, mana: 0 })).filter(([k]) => k !== 'healLife')))], ['a', '+3% da vida recuperada']); if (it.until && items.defs.get(it.id).ka !== 12) out.push(['s', it.until <= Date.now() ? GONE : until(it)]); return out; };

  const ask = (p, d) => d.k === 'cash' ? show(p) : d.k === 'cashpage' ? h.send(p, { k: 'cashpage', cat: d.cat, l: page(d.cat, String(d.q ?? '').trim().toLowerCase().slice(0, 20)) }) : d.k === 'cashbuy' ? buy(p, d.key) : d.k === 'cashgift' ? gift(p, d.key, d.name, d.text) : d.k === 'cashuse' ? use(p, d.u) : undefined;
  credit(); return { plans, rule, crown, skin, greet, ask, credit, grant, sum, tick, wake, drink, light, fell, tips, expire, sales, infos, cats, page, coins, vault, NAMES, works, adds, signs };
}
