// MUUN: bichos que acompanham a pessoa e dão uma opção. Regras de MuunSystem.cpp e user.cpp (gObjMuunInvenMove, gObjCheckMuunEquipSlot); números de Data/MuunSystem/*.xml, iguais aos .bmd do cliente.
// c.muun: casas 0 e 1 em uso, 2 é a do herói (o cliente só a mostra para quem tem um) e 3 a 102 guardadas. c.mride: casa do MUUN em que a pessoa está montada. No item: until, fim do prazo em ms; evo, MUUN que a pedra evolui; play, segundos em uso.
import fs from 'node:fs';
import path from 'node:path';
import { total } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc, DAY = 86400000;
export const WORN = 3, SIZE = 103, MONICA = 682, LIFE = id(14, 16), CONVERTER = [id(16, 239), id(13, 239)], STONE = [id(16, 240), id(13, 240)], FULL = 120;
const ARIES = id(16, 477), EGGS = new Set([...[142, 143, 144, 145, 146, 147].map(i => id(20, i)), ...[210, 220, 221, 222, 350].map(i => id(13, i))]); // ovos e caixas de MUUN; os do grupo 13 são os antigos
export const RIDE = 4, HERO = 5; // Type do MuunInfo.xml: os 8 que se montam (KindB 64) e os 19 heróis, que só entram na casa 2 (cliente, 0x009674F0)
const PRICE = { muun: 500000, stone: 200000, [id(13, 239)]: 300000, [id(13, 240)]: 1000000 }; // CGMuunItemSellRequestRecv, protocol.cpp:24642; os do grupo 16 (conversor e Wizardry Stone) não se vendem
const NONPVP = new Set([8, 9, 10, 11, 12, 13, 14, 20, 21]), BITS = [64, 32, 16, 8, 4, 2, 1];    // bits do dia da semana, a partir do domingo

// Malhas com brilho, de Data/Local/muunmeshinfo.bmd (registros de 300 bytes), na ordem do cliente (0x01605D30 e RenderMesh, 0x01087FDE): [malha, camada, r, g, b, alpha ou -1 (soma), mínimo, máximo, ritmo, quadros, cor do lugar, imagem].
// Camadas: 0 a malha normal, 1 a 3 os cromos, 9 soma com a luz do vértice, 10 soma sem luz.
const SHEETS = { [id(16, 167)]: { 1: 13 }, [id(16, 168)]: { 5: 13, 6: 15 } }, BASE = 'Data/Item/Texture/';
export function muunMeshes(clientData) {
  const b = fs.readFileSync(path.join(clientData, 'Local/muunmeshinfo.bmd')), n = b.readUInt32LE(0), KEY = [0xFC, 0xCF, 0xAB], out = new Map(); if ((b.length - 8) / n !== 300) throw new Error('muunmeshinfo.bmd fora do esperado');
  for (let i = 0; i < n; i++) {
    const r = Buffer.from(b.subarray(4 + i * 300, 304 + i * 300)).map((v, k) => v ^ KEY[k % 3]), f = k => +r.readFloatLE(k).toFixed(4), who = r.readInt32LE(0), mesh = r.readInt32LE(4), name = r.toString('latin1', 8, 264).split('\0')[0], flags = r.readUInt32LE(292), [pulse, light, tinted, faded] = r.subarray(296, 300), sheet = SHEETS[who]?.[mesh] ?? 0;
    const rgb = tinted ? [264, 268, 272].map(f) : [1, 1, 1], alpha = faded ? f(276) : 1, chrome = flags & 0x200 ? 3 : flags & 4 ? 1 : flags & 8 ? 2 : 0, add = flags & 64, file = name === 'default' ? '' : BASE + name, row = (wave, c, a, lo = 1, hi = 1, speed = 0) => [mesh, wave, ...c, a, lo, hi, speed, sheet, tinted ? 0 : 1, file];
    let o; if (chrome) o = add ? row(chrome, rgb.map(v => +(v * alpha).toFixed(4)), -1) : row(chrome, rgb, alpha);
    else if (light || sheet) o = row(10, rgb, -1, ...(!light ? [] : pulse ? [f(284), f(288), f(280)] : [f(284), f(284), 0]));
    else if (add) { if (!(flags & 2)) continue; o = row(9, rgb, -1); } // 64 sozinho pinta a malha sem imagem: só duas, 16.226 e 16.164, ficam de fora
    else o = alpha < .99 || tinted ? row(9, rgb, alpha) : row(0, rgb, -1);
    if (!out.has(who)) out.set(who, []); out.get(who).push(o);
  } return out;
}
// Desenho de cada um, de Data/Local/muunrenderinfo.bmd (registros de 612 bytes): modelo, escala, deslocamento, ritmos das cinco ações, se o corpo inteiro é desenhado antes das malhas de cima, elas, e as partículas soltas: [imagem, tipo, quantas, r, g, b, tamanho, presas ao corpo].
export function muunLooks(clientData, defs) {
  const b = fs.readFileSync(path.join(clientData, 'Local/muunrenderinfo.bmd')), n = b.readUInt32LE(0), z = (b.length - 8) / n, KEY = [0xFC, 0xCF, 0xAB], out = {}, meshes = muunMeshes(clientData); if (z !== 612) throw new Error('muunrenderinfo.bmd fora do esperado');
  for (let i = 0; i < n; i++) { const r = Buffer.from(b.subarray(4 + i * z, 4 + (i + 1) * z)).map((v, k) => v ^ KEY[k % 3]), id = r.readInt32LE(4), f = k => +r.readFloatLE(k).toFixed(4), model = defs.get(id)?.model; if (model) out[id] = [model, ...[272, 276, 280, 284, 568, 572, 576, 580, 584].map(f), r[600] ? 1 : 0, meshes.get(id) ?? [], [r.toString('latin1', 0x123, 0x227).split('\0')[0], r[0x121], r[0x122], ...[0x228, 0x22c, 0x230, 0x234].map(f), r[0x120]]]; } return out;
}

export function loadMuuns(dataDir, { items, tree }) {
  const rows = f => [...fs.readFileSync(path.join(dataDir, 'MuunSystem', f + '.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<(\w+)\s([^>]*?)\/>/g)].map(m => ({ tag: m[1], ...Object.fromEntries([...m[2].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], /^-?\d+$/.test(a[2]) ? +a[2] : a[2]])) }));
  const infos = new Map(rows('MuunInfo').map(a => [id(a.ItemCat, a.ItemIndex), a])), options = rows('MuunOption'), extras = rows('MuunAddOption'), swap = rows('MuunExchange'), before = new Map();
  if (infos.size < 380 || options.length < 70) throw new Error('MuunSystem fora do esperado'); const next = i => { const a = infos.get(i); return !a || a.EvolutionItemIndex < 0 ? -1 : id(a.EvolutionItemCat, a.EvolutionItemIndex); }; for (const i of infos.keys()) if (next(i) >= 0) before.set(next(i), i);
  const pick = (l, n, lv) => l.find(o => o.Index === n && lv >= o.PlayerMinLevel && (o.PlayerMaxLevel === 'MAX' || lv <= o.PlayerMaxLevel));
  const is = i => infos.has(i), isStone = i => { const d = items.defs.get(i); return d?.ka === 12 && d.kb === 0; }, own = i => items.defs.get(i)?.ka === 12 || CONVERTER.includes(i) || STONE.includes(i), rank = i => infos.get(i)?.Rank ?? 0, kind = i => infos.get(i)?.Type ?? 0, dead = (it, now = Date.now()) => !!it.until && now >= it.until;
  // Prazo ao entrar no inventário: 1 por datas, 2 em dias, 3 em minutos (o servidor multiplica por 60: MuunSystem.cpp:4513).
  function term(it, now = Date.now()) { const a = infos.get(it.id); if (!a || it.until) return it; it.until = a.SetPeriod === 2 ? now + a.Duration * DAY : a.SetPeriod === 3 ? now + a.Duration * 60000 : Date.parse(String(a.OptionEndDate ?? '').replace(' ', 'T')) || 1; return it; }
  const room = c => { for (let p = WORN; p < SIZE; p++) if (!c.muun?.[p]) return p; return -1; };
  function put(c, it) { const p = room(c); if (p < 0) return -1; (c.muun ??= {})[p] = term({ ...it, dur: it.dur || (CONVERTER.includes(it.id) ? 0 : 255) }); return p; }

  // ---- opção de cada um em uso
  // As dos MUUN Tempest já evoluídos seguem a condição Tempest.
  function effect(it, c) { const a = infos.get(it.id), lv = total(c), o = a && pick(options, a.OptionIndex, lv), x = a && pick(extras, a.AddOptionIndex, lv); if (!o || !x) return null; const t = a.Grade === 2 && next(it.id) < 0 ? 'Tempest' : '', v = o['Value' + it.lv] ?? 0, add = (x['Value' + it.lv] ?? 0) + (a.Grade === 2 ? lift.tempest?.(c) ?? 0 : 0); return { type: o.Type, base: v, best: x.Type === 1 ? v * add : x.Type === 2 ? v + add : v, how: x.Type, add, when: o[t + 'ConditionType'], a: o[t + 'ConditionValue1'], b: o[t + 'ConditionValue2'], wait: a.SkillDelayTime, text: o.Description, name: o.Name }; }
  function meets(e, it, c, map, now) {
    const d = new Date(now), h = d.getHours(), lv = total(c); switch (e.when) { case 0: return true; case 1: return map === e.a; case 2: return lv >= e.a && (e.b === 'MAX' || lv <= e.b); case 3: return h >= e.a && h < e.b; case 4: return !!(e.a & BITS[d.getDay()]); case 7: return (it.play ?? 0) >= e.a * 60; default: return false; }
  }
  const lift = {}, state = new WeakMap(), kept = new WeakMap(), worn = c => [0, 1, 2].map(i => c.muun?.[i]);
  // Uma vez por segundo: conta o tempo em uso e refaz as condições. Devolve true quando alguma mudou.
  function tick(c, map, now = Date.now(), beat = true) {
    const l = worn(c).map(it => { const e = it && it.dur > 0 && effect(it, c); if (!e) return ''; if (beat && e.when === 7 && (it.play ?? 0) < e.a * 60) it.play = (it.play ?? 0) + 1; return meets(e, it, c, map, now) ? dead(it, now) ? 'b' : 'a' : 'x'; }), key = l.join(), was = state.get(c); state.set(c, key); return was !== undefined && was !== key;
  }
  const active = (c, map = 0) => { if (!state.has(c)) tick(c, map, Date.now(), false); const l = state.get(c).split(','); return worn(c).map((it, i) => { const e = it && it.dur > 0 && effect(it, c); return e && (l[i] === 'a' || l[i] === 'b') ? { it, i, ...e, value: l[i] === 'a' ? e.best : e.base, extra: l[i] === 'a' } : null; }).filter(Boolean); };
  // Soma para a conta dos números. pve vale contra monstros e pvp, contra pessoas.
  function sum(c) {
    if (!c.muun) return null; if (!state.has(c)) tick(c, 0, Date.now(), false); const key = [state.get(c), total(c), lift.tempest?.(c) ?? 0, ...worn(c).map(it => it && [it.id, it.lv, it.dur > 0].join(':'))].join('|'), old = kept.get(c); if (old?.key === key) return old.t; const l = active(c); if (!l.length) { kept.set(c, { key, t: null }); return null; }
    const side = () => ({ atk: 0, max: 0, skill: 0, exc: 0, crit: 0, def: 0, cut: 0 }), t = { muun: { pve: side(), pvp: side() } }, NAME = { 1: 'atk', 2: 'def', 3: 'exc', 4: 'crit', 5: 'skill', 6: 'cut', 7: 'max', 8: 'atk', 9: 'def', 10: 'exc', 11: 'crit', 12: 'skill', 13: 'cut', 14: 'max' }, TOP = { 15: 'fixCut', 16: 'expMore', 17: 'zenMore', 18: 'elementHit', 19: 'elementGuard', 20: 'elementHit', 21: 'elementGuard' };
    for (const e of l) { if (NAME[e.type]) { t.muun.pve[NAME[e.type]] += e.value; if (!NONPVP.has(e.type)) t.muun.pvp[NAME[e.type]] += e.value; } else if (e.type === 22) t.muun.pvp.atk += int(e.value * 40 / 100); else if (TOP[e.type]) t[TOP[e.type]] = (t[TOP[e.type]] ?? 0) + e.value; }
    kept.set(c, { key, t }); return t;
  }
  // Junta com o que as montarias dão, sem criar um objeto novo a cada pergunta.
  const pairs = new WeakMap(); function join(a, c) { const b = sum(c); if (!b) return a; if (!a) return b; const old = pairs.get(b); if (old?.a === a) return old.t; const t = { ...a }; for (const k in b) t[k] = typeof b[k] === 'number' ? (t[k] ?? 0) + b[k] : b[k]; pairs.set(b, { a, t }); return t; }

  // ---- mover e usar. Devolvem '' ou o motivo da recusa.
  function clash(c, it, skip) {
    for (let i = 0; i < WORN; i++) { const o = c.muun[i]; if (!o || i === skip) continue; if (o.id === it.id || next(o.id) === it.id || next(o.id) < 0 && before.get(o.id) === it.id) return 'Não se usam dois MUUNs iguais.'; if (rank(o.id) === 4 && rank(it.id) === 4 && !dead(o) && !dead(it) && o.id !== ARIES && it.id !== ARIES) return 'Só um MUUN de posto 4 no prazo pode ser usado por vez.'; } return '';
  }
  function move(c, a, b) {
    const it = c.muun?.[a]; if (!it || a === b || !(b >= 0 && b < SIZE)) return 'Movimento inválido.'; if (c.muun[b]) return use(c, a, b); if (b < WORN) { if (!is(it.id)) return 'Só MUUN entra nesta casa.'; if (kind(it.id) === HERO !== (b === 2)) return b === 2 ? 'Esta casa é só dos MUUNs de herói.' : 'Um MUUN de herói só entra na casa do herói.'; const why = clash(c, it, a); if (why) return why; } delete c.muun[a]; c.muun[b] = it; if (a < WORN || b < WORN) state.delete(c); if (a === c.mride) delete c.mride; return '';
  }
  // Montar no MUUN de uma das duas casas, ou descer (-1): CGReqRideSelect. castle: nos mapas do Chaos Castle ninguém monta.
  function ride(c, at, castle) { if (at === -1) { delete c.mride; return ''; } if (castle) return 'No Chaos Castle não se usam montarias.'; if (at !== 0 && at !== 1 || kind(c.muun?.[at]?.id) !== RIDE) return 'Neste MUUN não se monta.'; c.mride = at; return ''; }
  const steed = c => c.mride !== undefined && kind(c.muun?.[c.mride]?.id) === RIDE ? c.muun[c.mride].id : 0;
  // Vender ao NPC. Devolve o motivo da recusa.
  const price = i => is(i) ? PRICE.muun : isStone(i) ? PRICE.stone : PRICE[i] ?? 0;
  function sell(c, at) { const it = c.muun?.[at]; if (!it) return 'Não há item neste lugar.'; const n = items.defs.get(it.id)?.noSell ? 0 : price(it.id); if (!n) return 'Este item não pode ser vendido.'; if ((c.zen ?? 0) + n > items.MAX_ZEN) return 'Você não consegue carregar mais zen.'; delete c.muun[at]; c.zen = (c.zen ?? 0) + n; if (at < WORN) state.delete(c); if (at === c.mride) delete c.mride; return ''; }
  // Soltar um item em cima de outro: subir de nível, evoluir ou alimentar o conversor.
  function use(c, a, b) {
    const s = c.muun?.[a], t = c.muun?.[b]; if (!s || !t || a < WORN || b < WORN || a === b) return 'As misturas de MUUN só valem para os que estão guardados.';
    if (CONVERTER.includes(t.id)) {
      const pts = swap.filter(r => r.tag === 'Muun'), stone = isStone(s.id); let n; if (is(s.id)) { const r = pts.find(p => p.Rank === rank(s.id))?.RankPoint ?? 0, l = pts.find(p => p.Level === s.lv)?.LevelPoint ?? 0; n = s.lv ? l * r : l * (r + r * r); } else if (stone) n = 2; else if (CONVERTER.includes(s.id)) n = int(s.dur); else return 'O conversor não aceita este item.';
      delete c.muun[a]; if (t.dur + n < FULL) t.dur += n; else c.muun[b] = { id: STONE[CONVERTER.indexOf(t.id)], lv: 0, dur: 255 }; return '';
    }
    if (isStone(s.id)) { if (!is(t.id) || s.evo !== t.id) return 'Esta pedra não é deste MUUN.'; if (t.lv !== rank(t.id) + 1) return 'O MUUN precisa estar no nível máximo.'; if (next(t.id) < 0) return 'Este MUUN já evoluiu.'; t.id = next(t.id); t.lv = 0; delete c.muun[a]; return ''; }
    if (is(s.id) && s.id === t.id) { if (!s.lv || !t.lv) return 'Um MUUN evoluído não sobe de nível.'; if (s.lv !== 1) return 'O MUUN gasto precisa estar no nível 1.'; if (t.lv >= 5 || t.lv >= rank(t.id) + 1) return 'Este MUUN já está no nível máximo.'; t.lv++; delete c.muun[a]; return ''; } return 'Estes itens não se juntam.';
  }
  // Jewel of Life da mochila enche a durabilidade.
  function mend(c, from, to) { const j = c.items[from], t = c.muun?.[to]; if (j?.id !== LIFE || !t || !is(t.id)) return 'Use uma Jewel of Life em cima de um MUUN.'; if (t.dur >= 255) return 'Este MUUN já está inteiro.'; t.dur = 255; if (--j.dur <= 0) delete c.items[from]; state.delete(c); return ''; }
  // Clique direito: põe na primeira casa livre ou guarda.
  function flip(c, at) { const it = c.muun?.[at]; if (!it) return 'Não há item neste lugar.'; if (at < WORN) { const p = room(c); return p < 0 ? 'O inventário de MUUN está cheio.' : move(c, at, p); } if (!is(it.id)) return isStone(it.id) ? 'Arraste a pedra para cima do MUUN.' : 'Arraste um MUUN para cima do conversor.'; const hero = kind(it.id) === HERO, p = (hero ? [2] : [0, 1]).find(i => !c.muun[i]); return p === undefined ? hero ? 'A casa do herói está ocupada.' : 'As duas casas estão ocupadas.' : move(c, at, p); }

  // ---- desgaste e ataque
  // Cada MUUN em uso perde o dobro do dano recebido, dividido duas vezes por 400. Devolve true quando o número inteiro mudou.
  function hurt(c, dmg) { let seen = false; if (!(dmg > 0)) return false; for (const it of worn(c)) if (it?.dur > 0) { const was = int(it.dur); it.dur -= dmg * 2 / 160000; if (it.dur < 1) it.dur = 0; if (int(it.dur) !== was) seen = true; } return seen; }
  // Golpes prontos. clocks: hora do próximo, por casa.
  function ready(c, clocks, now) { const out = []; for (const e of active(c)) { if (e.type !== 50 && e.type !== 53) continue; const wait = e.how === 3 && e.extra ? e.wait / e.add : e.wait, k = clocks[e.i]; if (k?.id !== e.it.id) { clocks[e.i] = { id: e.it.id, at: now + wait }; continue; } if (now < k.at) continue; k.at = now + wait; out.push(e); } return out; }
  const blow = (c, e, defense, person) => { const v = e.value * total(c) + 10, d = person ? int(v / 2) - defense : v - defense; return Math.max(1, int(c.level / 10), d); };

  // ---- troca da Monica
  const deals = swap.filter(r => r.tag === 'Item'), bags = new Map(swap.filter(r => r.tag === 'Bag').map(r => [r.Index, r]));
  const offer = d => { const b = bags.get(d.ItemBagIndex); return { need: id(d.Cat, d.Index), many: d.ItemCount, it: { id: id(b.ItemCat, b.ItemIndex), lv: b.ItemMinLevel, dur: 255, ...(b.MuunEvoItemIndex && { evo: id(b.MuunEvoItemCat, b.MuunEvoItemIndex) }) } }; }, offers = deals.map(offer);
  function trade(c, n) { const o = offers[n]; if (!o) return 'Troca inválida.'; const l = Object.keys(c.muun ?? {}).filter(k => +k >= WORN && c.muun[k].id === o.need).slice(0, o.many); if (l.length < o.many) return 'Você não tem os itens que a troca pede.'; for (const k of l) delete c.muun[k]; put(c, o.it); return ''; }

  // ---- textos da dica
  const DAYS = ['dom', 'seg', 'ter', 'qua', 'qui', 'sex', 'sáb'], SAY = { 1: v => `Ataque, magia e maldição +${v}`, 2: v => `Defesa +${v}`, 3: v => `Dano excelente +${v}`, 4: v => `Dano crítico +${v}`, 5: v => `Poder das magias +${v}`, 6: v => `Dano recebido -${v}`, 7: v => `Ataque, magia e maldição máximos +${v}`, 15: v => `Conserto ${v}% mais barato`, 16: v => `Experiência +${v}%`, 17: v => `Zen dos monstros +${v}%`, 18: v => `Dano elemental +${v}`, 19: v => `Defesa elemental +${v}`, 22: v => `Ataque, magia e maldição contra pessoas +${v}`, 50: v => `Ataca o seu alvo (força ${v})` };
  const PLAIN = { 8: 1, 9: 2, 10: 3, 11: 4, 12: 5, 13: 6, 14: 7, 20: 18, 21: 19, 53: 50 }, word = (e, v) => (SAY[PLAIN[e.type] ?? e.type] ?? (x => `${e.name} ${x}`))(v) + (PLAIN[e.type] ? ' (só contra monstros)' : '');
  const when = e => e.when === 2 ? `nível ${e.a}${e.b === 'MAX' ? ' ou mais' : ' a ' + e.b}` : e.when === 3 ? `das ${e.a}h às ${e.b}h` : e.when === 4 ? e.a === 127 ? 'todos os dias' : DAYS.filter((_, i) => e.a & BITS[i]).join(', ') : e.when === 7 ? `${e.a} minutos em uso` : e.when === 1 ? 'em um mapa' : 'sempre';
  function tips(it, c) {
    if (CONVERTER.includes(it.id)) return [['a', `Energia ${int(it.dur)} de ${FULL}`], ['s', 'Arraste MUUNs ou pedras de evolução para cima.']]; if (isStone(it.id) && it.evo !== undefined) return [['a', `Evolui ${items.defs.get(it.evo)?.name ?? '?'}`]]; const a = infos.get(it.id); if (!a) return []; const e = c && effect(it, c), l = [...a.Type === RIDE ? [['a', 'Dá para montar: use o botão de montaria.']] : a.Type === HERO ? [['a', 'Herói: usa a casa própria.']] : [], ['s', it.lv ? `Nível ${it.lv} de ${a.Rank + 1}` : 'Evoluído']];
    if (e) { l.push(['a', word(e, e.base)], ['s', 'Vale: ' + when(e)]); if (!dead(it) && e.how !== 3) l.push(['a', `No prazo: ${word(e, e.best)}`]); if (!dead(it) && e.how === 3) l.push(['a', `No prazo: ataca ${e.add} vezes mais rápido`]); } l.push(it.until && !dead(it) ? ['s', `Prazo até ${new Date(it.until).toLocaleString('pt-BR', { day: '2-digit', month: '2-digit', year: 'numeric', hour: '2-digit', minute: '2-digit' })}`] : ['s', it.until ? 'Prazo do bônus vencido' : `Prazo do bônus: ${a.SetPeriod === 3 ? a.Duration + ' minutos' : (a.Duration ?? '?') + ' dias'}`]); return l;
  }
  const look = c => [0, 1, 2].map(i => i === c.mride && steed(c) ? 0xFFFF : c.muun?.[i]?.id ?? 0xFFFF), egg = i => EGGS.has(i);
  return { lift, kind, ride, steed, price, sell, is, isStone, own, rank, next, dead, term, room, put, effect, active, tick, sum, join, move, use, mend, flip, hurt, ready, blow, offers, trade, tips, look, egg, infos, options };
}
