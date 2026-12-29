// Evolution Monster: vencido, volta mais forte no mesmo lugar, até falhar. Regras de EvoMon.cpp; números de Events/EvolutionMonsterEvent.xml (tipo 0, o das cartas).
import { POCKET } from './minigames.mjs'; import fs from 'node:fs'; import path from 'node:path';
const rand = n => Math.floor(Math.random() * n), int = Math.trunc, SEC = 1000, id = (g, i) => g * 512 + i, attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2] === '' ? '' : +m[2]]));
export const EVO = 681, GOLD = 690, BOOK = id(14, 244); const TOP = 255, REACH = 10, MOVES = [101, 102, 103], SUMMON_OFF = new Set([10, 30, 31, 34, 35, 39, 41, 42, 58, 63, 92, 96, 97, 102]); // CheckAvailableUsingSummonBookRegion
export function loadEvo(dataDir, h) {
  const x = fs.readFileSync(path.join(dataDir, 'Events/EvolutionMonsterEvent.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), part = t => new RegExp(`<${t}>([\\s\\S]*?)</${t}>`).exec(x)?.[1] ?? '', type0 = t => attrs([...part(t).matchAll(/<Run [^>]*>/g)].map(m => m[0]).find(r => /Type="0"/.test(r))), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0]));
  const M = type0('MonsterSettings'), T = type0('EventTimeSettings'), starts = new Map(rows(part('MonsterMapLevel'), 'EvoMon').map(a => [a.MapNum, a.SetLevel])), boxes = rows(part('EvolutionMonsterBox'), 'Box'), COLS = Object.keys(boxes[0]).filter(k => /^RewardProb/.test(k)).length;
  const { players } = h, own = new Map(), owed = new Map(); // de quem é cada monstro; quem tem prêmio a receber
  const count = lv => lv < M.AppearType1 ? 1 : lv < M.AppearType2 ? 2 : 3, power = (n, r) => r === 1 ? n : (r ** n - 1) / (r - 1); // acima de 124 seriam quatro magias, mas o 681 só tem três
  // Os números do nível. No nível 1 são os do MonsterList.
  function shape(m, lv) {
    m.zone.mobs.mold(m, m.evo.gold ? GOLD : EVO); const a = { ...m.attack }, n = lv - 1; m.evo.lv = lv; m.bare = true; if (n > 0) { m.max = int(M.HPV ** n * m.max + power(n, M.HPV) * M.HPP * M.HPV); a.min += M.DmgV * n; a.max += M.DmgV * n; a.defense = int(M.DefV ** n * a.defense + power(n, M.DefV) * M.DefP * M.DefV); a.rate = Math.max(1, int(lv * lv / M.AttackRV)); a.block = int(lv * M.SuccessBV); }
    m.attack = a; m.hp = m.max; m.shield = 0; m.act = p => { if (m.evo.lv <= m.evo.base) return false; h.spells().cast(m, p, MOVES[rand(count(m.evo.lv))]); return true; };
  }
  const kin = p => (p.party?.list ?? [p]).filter(o => players.has(o.id)), busy = p => owed.has(p.id) || own.has(p.id);
  // Monstro que já nasce no mapa: ganha a memória de evolução na primeira vez que alguém bate.
  const wake = m => { if (m.evo) return m.evo; const base = starts.get(m.zone.n) ?? 1; m.evo = { lv: base, base, home: [m.x0, m.y0], field: true, owner: null, until: 0, gold: false, next: 0 }; m.turn = () => again(m); m.bare = true; return m.evo; };
  // O primeiro a bater vira dono, se nem a pessoa nem alguém do grupo no mesmo mapa tem outro.
  function touch(p, m) { const n = m.type - 256; if (n !== EVO && n !== GOLD || !p.ws || m.zone.event) return; const e = wake(m); if (e.owner || kin(p).some(o => o.zone === p.zone && busy(o))) return; e.owner = p; own.set(p.id, m); e.until = Date.now() + stay(e.lv); h.tell(p, 'Este Evolution Monster agora evolui para você.'); }
  const stay = lv => (M.DisappearTime + M.DisappearTimeV * (lv - 1)) * SEC, free = e => { if (e.owner) own.delete(e.owner.id); e.owner = null; e.until = 0; };
  function again(m) { const e = m.evo, at = e.at; if (at) { [m.x0, m.y0] = at; e.at = null; shape(m, e.next); e.until = Date.now() + stay(e.lv); if (e.gold) h.stage(m.zone); if (e.owner && players.has(e.owner.id)) h.tell(e.owner, `O Evolution Monster voltou no nível ${e.lv}.`); } else home(m); }
  function home(m) { const e = m.evo; free(e); e.gold = false; [m.x0, m.y0] = e.home; shape(m, e.base); }
  function lose(m, now) { const e = m.evo; if (e.field) { m.back = now + 120 * SEC; m.once = false; } else m.back = Infinity; free(e); e.at = null; }
  function slain(p, m) {
    if (!m.evo) return; const e = m.evo, now = Date.now(), o = e.owner, lv = e.lv; if (!o || !players.has(o.id) || o.dead || o.zone !== m.zone || Math.hypot(o.x - m.x, o.y - m.y) >= REACH) { if (o && players.has(o.id)) h.tell(o, 'Você estava longe demais: o Evolution Monster não evoluiu.'); return lose(m, now); }
    // Prêmio de quem está perto, a partir do nível 2.
    if (lv > 1) for (const q of kin(o)) if (!q.dead && q.zone === m.zone && Math.hypot(q.x - m.x, q.y - m.y) < REACH && !owed.has(q.id)) { owed.set(q.id, { lv: e.gold ? TOP : lv, at: now + 800, until: 0 }); }
    const c = o.char; c.evoMax = Math.min(TOP, Math.max(lv + 1, c.evoMax ?? 0)); c.evoKills = (c.evoKills ?? 0) + 1; h.save(); const n = c.evoMax, odds = Math.max(50, int(int(25500 * M.ChangePro / Math.sqrt(Math.max(1, n - 1)) * (M.ProV * 100)) / 10000));
    if (rand(10000) >= odds || e.gold) { h.tell(o, 'O Evolution Monster não conseguiu evoluir.'); return lose(m, now); }
    e.next = n; e.at = [m.x, m.y]; m.back = now + T.MonsterRegenTime * SEC; h.tell(o, `O Evolution Monster evoluiu: volta no nível ${n} em ${T.MonsterRegenTime} segundos.`);
    if (lv >= 31 && rand(10000) < M.ChangeSpecPro) { e.gold = true; for (const q of players.values()) h.send(q, { k: 'info', text: `${o.name} fez surgir um Evolution Monster dourado!` }); }
  }
  // Cinco cartas viradas, dez segundos para escolher uma. A caixa já sai da faixa do nível; as outras quatro são só o que a tela mostra.
  const box = lv => { const c = Math.min(COLS - 1, int(lv / 10)) + 1; let r = rand(10000) + 1; return boxes.find(b => (r -= b['RewardProb' + c]) <= 0) ?? null; };
  function choose(p, i) {
    const w = owed.get(p.id); if (!w?.until) return; owed.delete(p.id); const b = box(w.lv); if (!b) return h.send(p, { k: 'cardsbye' }); i = i >= 0 && i < 5 ? i : 0; const it = { id: id(b.ItemCat, b.ItemIndex), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }, name = h.items.defs.get(it.id).name;
    h.send(p, { k: 'card', i, l: Array.from({ length: 5 }, (_, j) => j === i ? b.Index : boxes[rand(boxes.length)].Index) }); if (h.items.put(p.char, it) < 0) h.toss(p.zone, p.x, p.y, { it }, p.char); else h.tell(p, `${name}: ${POCKET} O botão direito abre a caixa.`); h.purse(p); h.save(); for (const o of kin(p)) if (o.zone === p.zone) h.tell(o, `${p.name} ganhou ${name}.`);
  }
  let last = 0;
  function tick(now) {
    if (now >= last && now - last < 250) return; last = now; for (const [n, w] of owed) { const p = players.get(n); if (!p) { owed.delete(n); continue; } if (p.travel) continue; if (!w.until && now >= w.at) { w.until = now + T.RewardWaitTime * SEC; h.send(p, { k: 'cards', ms: T.RewardWaitTime * SEC }); } else if (w.until && now >= w.until + 1500) choose(p, 0); }
    for (const [n, m] of own) { const e = m.evo, p = players.get(n); if (h.zones.get(m.zone.key) !== m.zone) { own.delete(n); continue; } if (m.dead) { if (e.at && (!p || p.zone !== m.zone)) lose(m, now); continue; } if (p && now < e.until) continue; if (p) h.tell(p, 'O Evolution Monster se foi.'); if (e.field) { h.vanish(m.zone, m); const z = m.zone, [x, y] = e.home, nova = z.mobs.spawn(EVO, x, y, -1, m.dist); own.delete(n); Object.assign(nova, { zone: z }); h.born(z, nova); } else { own.delete(n); h.vanish(m.zone, m); } }
  }
  // Pergaminho 14,244: chama um de nível 1, que já nasce com dono.
  function call(p) {
    const z = p.zone; if (z.event || SUMMON_OFF.has(z.n) || z.n >= 24 && z.n <= 29 || z.n === 36 || z.world.attr(p.x, p.y) & 1) return 'Este pergaminho não funciona aqui.'; if (own.has(p.id)) return 'Você já tem um Evolution Monster.'; if (owed.has(p.id)) return 'Escolha primeiro a carta do prêmio.'; if (kin(p).some(o => o.zone === z && busy(o))) return 'Alguém do grupo já tem um Evolution Monster.';
    const at = z.mobs.free(p.x - 2, p.y - 2, 5, 5); if (!at) return 'Não há espaço para o monstro.'; const m = z.mobs.spawn(EVO, ...at, -1, 10, { once: true }); m.zone = z; m.evo = { lv: 1, base: 1, home: at, field: false, owner: p, until: Date.now() + stay(1), gold: false, next: 0 }; m.turn = () => again(m); m.bare = true; own.set(p.id, m); h.stage(z); h.born(z, m); return '';
  }
  return { touch, slain, tick, call, choose, shape, wake, own, owed, box, boxes, kinds: z => z.mobs.list.some(m => m.type === 256 + EVO) ? [EVO, GOLD] : [] };
}
