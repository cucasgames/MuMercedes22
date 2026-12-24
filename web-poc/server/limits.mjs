// Raridades com limite: ItemDrop_Realm.xml (tantas por semana no servidor inteiro) e ItemDrop_Character.xml (tantas por dia para cada personagem).
// RealmItemDrop.cpp, CharacterItemDrop.cpp, CreateLimitDropItem e, no DataServer, RealmItemDropDS.cpp e CharacterItemDropDS.cpp.
// Realm: conta quando cai. Character (CheckType 3): conta para quem pega; no limite não cai para a pessoa nem ela pega o que caiu para outra.
import fs from 'node:fs'; import path from 'node:path';
const attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]]));
export function loadLimits(dataDir, file, { items, drops, toss, range, roll = n => Math.floor(Math.random() * n), now = () => Date.now() }) {
  const load = f => {
    const x = fs.readFileSync(path.join(dataDir, 'Items/Drop', f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), cut = t => new RegExp(`<${t}>([\\s\\S]*?)</${t}>`).exec(x)[1], on = /<(?:Realm|Character)ItemDrop [^>]*Enable="1"/.test(x);
    const goods = new Map([...cut('DropLimit').matchAll(/<Item ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.DropID, { ...a, SocketCount: 0 }]; })), foes = [...x.slice(x.indexOf('</DropLimit>')).matchAll(/<Item DropID="(\d+)">([\s\S]*?)<\/Item>/g)].map(([, n, b]) => [+n, new Map([...b.matchAll(/<Monster ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.Index, a.Rate]; }))]).sort((a, b) => a[0] - b[0]);
    return { x, goods, foes: on ? foes : [], check: +(/CheckType="(\d+)"/.exec(x)?.[1] ?? 0) };
  };
  const R = load('ItemDrop_Realm.xml'), C = load('ItemDrop_Character.xml'), RESET = attrs(/<ResetTime ([^>]*)\/>/.exec(R.x)[1]); if (C.check !== 3 || RESET.DayOfMonth !== -1) throw new Error('Limite de queda: modo que o jogo web não trata');
  const following = t => { const d = new Date(t); d.setHours(RESET.Hour, RESET.Min, 0, 0); d.setDate(d.getDate() + (RESET.DayOfWeek - d.getDay() + 7) % 7); if (d.getTime() <= t) d.setDate(d.getDate() + 7); return d.getTime(); };
  let week = null; try { week = JSON.parse(fs.readFileSync(file, 'utf8')); } catch { /* primeira vez */ }
  const realm = () => { if (!week || now() >= week.end) week = { end: following(now()), n: {} }; return week.n; };
  const today = () => { const d = new Date(now()); return d.getFullYear() * 10000 + (d.getMonth() + 1) * 100 + d.getDate(); }, mine = c => { if (c.rare?.day !== today()) c.rare = { day: today(), n: {} }; return c.rare.n; };
  const may = (c, n) => (mine(c)[n] ?? 0) < C.goods.get(n).MaxCount;
  const draw = (S, mob, ok) => S.foes.find(([n, l]) => l.has(mob) && S.goods.has(n) && roll(1000000) < l.get(mob) && ok(n))?.[0] ?? 0;
  // Quem mais bateu, ou cada um do grupo por perto e fora da área segura. O item cai aos pés da pessoa.
  function slain(top, mob) {
    if (!R.foes.some(f => f[1].has(mob)) && !C.foes.some(f => f[1].has(mob))) return; const l = top.party ? top.party.list.filter(o => o.zone === top.zone && Math.hypot(o.x - top.x, o.y - top.y) <= range() && !(o.zone.world.attr(o.x, o.y) & 1)) : [top];
    for (const p of l) {
      const r = draw(R, mob, () => true); if (r) { const n = realm(); if ((n[r] ?? 0) < R.goods.get(r).MaxCount) { n[r] = (n[r] ?? 0) + 1; fs.writeFileSync(file, JSON.stringify(week)); toss(p.zone, p.x, p.y, { it: drops.forge(R.goods.get(r)) }, p.char); } }
      const c = draw(C, mob, n => may(p.char, n)); if (c) { const o = toss(p.zone, p.x, p.y, { it: drops.forge(C.goods.get(c)) }, p.char); if (o) o.rare = c; }
    }
  }
  return { slain, refuse: (c, l) => l.rare && !may(c, l.rare) ? 'Você já pegou o limite deste item por hoje.' : '', took: (c, l) => { if (l.rare) mine(c)[l.rare] = (mine(c)[l.rare] ?? 0) + 1; }, R, C, realm, mine };
}
