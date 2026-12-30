// Ritmo dos golpes e das magias: lê as tabelas do GameServer (zSources/GameServer/AttackSpeedDataTable.h) e grava server/attack-speed.json.
// Também acerta web/magias/indice.json: onde a gravação não pegou o movimento (caiu no 161, 162 ou outro que a tabela não dá à magia), usa o da tabela.
// Uso: node tools/magias/ritmo.mjs   (rode depois de "gravar.cjs indice")
import fs from 'node:fs';
const src = fs.readFileSync(new URL('../../../zSources/GameServer/AttackSpeedDataTable.h', import.meta.url), 'utf8'), at = f => new URL('../../' + f, import.meta.url);
const table = name => { const from = src.indexOf(name + '[]'), l = src.slice(from).split(/\r?\n/), out = []; for (const s of l.slice(2)) { if (/^\};/.test(s)) break; if (/^\t\{/.test(s)) out.push(s.replace(/[{}f\t]/g, '').split(',').map(v => v.trim()).filter(Boolean).map(Number)); } if (!out.length || out.flat().some(v => !Number.isFinite(v))) throw new Error('Tabela não entendida: ' + name); return out; };
const near = v => +v.toFixed(4), actions = {}, skills = {};
for (const [n, len, type, base, more, cap, top] of table('g_AttackSpeedActionData')) actions[n] = [len, type, near(base), near(more), cap, near(top)];
for (const [n, gap, keep, a, b, c, d, hits, add, mul] of table('g_AttackSpeedSkillData')) skills[n] = { ...(gap && { gap: 1 }), ...(hits && { hits: [hits, near(add), near(mul)] }), by: {} };
for (const [n, cls, arm, ...l] of table('g_AttackSpeedSkillActionData')) { const k = skills[n]; (k.by[cls] ??= {})[arm] = l.filter(Boolean); }
fs.writeFileSync(at('server/attack-speed.json'), JSON.stringify({ actions, skills }));
const file = at('web/magias/indice.json'), index = JSON.parse(fs.readFileSync(file)); let fixed = 0;
for (const [n, k] of Object.entries(index)) {
  if (+n === 47 || +n === 59) { k.act = -1; k.pace = [.25, .004, 0]; k.speed = .25; continue; } // a Impale não tem movimento próprio no cliente: usa o golpe da lança; o 59 é o efeito do combo, em cima do alvo
  const l = Object.values(skills[n]?.by ?? {}).flatMap(o => Object.values(o).flat()); if (!l.length || l.includes(k.act)) continue;
  const a = actions[l[0]]; k.act = l[0]; k.pace = [a[2], a[1] === 1 ? a[3] : 0, a[1] === 2 ? a[3] : 0]; k.speed = a[2]; fixed++;
}
fs.writeFileSync(file, JSON.stringify(index)); console.log(Object.keys(actions).length, 'movimentos,', Object.keys(skills).length, 'magias,', fixed, 'movimentos acertados');
