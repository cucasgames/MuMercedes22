// Transforma dist/monstros-bruto.json (tools/monstros.cjs) em web/monstros.json: uma ficha por monstro ou NPC, no formato que a página carrega.
// Uso: node tools/monstros-pagina.mjs   Avisa os modelos que não existem no cliente.
import fs from 'node:fs'; import path from 'node:path'; import { loadItems } from '../server/items.mjs'; import { armed, glow, swings } from '../web/outfit.js';
const ROOT = path.resolve(import.meta.dirname, '..'), DATA = path.join(ROOT, '../MuClient/Data'), raw = JSON.parse(fs.readFileSync(path.join(ROOT, 'dist/monstros-bruto.json'))), items = loadItems(path.join(ROOT, '../MuServer/Data'), DATA).defs;
const ITEM = 2797, HUMAN = 2710, MONSTER = 0x7a9, T = 25; // primeiro item, corpo do jogador e primeiro monstro na lista de modelos do cliente
const dirs = new Map(), real = f => { // nome exato no disco: o cliente não diferencia maiúsculas
  let at = DATA, out = []; for (const p of f.split('/')) { if (!dirs.has(at)) dirs.set(at, new Map(fs.existsSync(at) ? fs.readdirSync(at).map(n => [n.toLowerCase(), n]) : [])); const n = dirs.get(at).get(p.toLowerCase()); if (!n) { missing.add(f); return f; } out.push(n); at = path.join(at, n); } return out.join('/');
};
const missing = new Set(), two = n => String(n).padStart(2, '0'), SPECIAL = { 1058: 'Skill/Skeleton01', 1059: 'Skill/Skeleton02', 1060: 'Skill/Skeleton03', 1062: 'Monster/DarkSkeletonWarrior', 1063: 'Monster/DarkSkeletonArcher', 1064: 'Monster/DarkSkeletonWarriorGeneral', 1073: 'Skill/unitedsoldier_renew', 1074: 'Skill/illusionist' }; // 0x0164381F e 0x01643838
// Corpo sem armadura: 76 modelos por peça a partir do 14099 (elmo, armadura, calça, luva e bota), um por classe.
const bare = t => t >= 14099 && t < 14099 + 5 * 76 ? `Player/${['Helm', 'Armor', 'Pant', 'Glove', 'Boot'][Math.trunc((t - 14099) / 76)]}Class${two((t - 14099) % 76 + 1)}.bmd` : null, GATE = { 1046: 'Skill/HellGate' };
const home = f => (fs.existsSync(path.join(DATA, 'Player', f)) ? 'Player/' : 'Item/') + f; // os conjuntos mais novos ficam em Item
const out = {};
for (const [key, r] of Object.entries(raw).sort(([a], [b]) => /^286@30$/.test(b) - /^286@30$/.test(a) || a.split('@')[0] - b.split('@')[0] || a.split('@')[1] - b.split('@')[1])) { // o 286 só existe de verdade no castelo, com modelo próprio
  const [n, map] = key.split('@').map(Number); if (out[n] || r.t === undefined || n === 364 || key === '106@38' || r.t === MONSTER && Object.entries(raw).some(([q, o]) => q.startsWith(n + '@') && o.t !== MONSTER)) continue; /* o corpo genérico só vale se nenhum mapa tem o próprio */ // 364, Maya: o cliente não traz o modelo 121; quem se vê é o cenário do mapa 39
  const k = { scale: r.scale }, item = t => items.get(t - ITEM), gear = [], light = v => v & 255 ? v & 255 : 0;
  const attach = [6, 7].flatMap(i => { const p = r.parts?.[i]; if (!p) return []; const d = item(p[0]); if (!d) return missing.add(`${key} item ${p[0]}`), []; gear[i - 6] = [d.id, d.kb, d.two]; return [{ file: real('Item/' + d.model), bone: p[2], id: d.id, lv: light(p[1]), glow: glow(d.id) }]; });
  if (r.wing) { const d = item(r.wing); attach.push({ file: real('Item/' + d.model), bone: 47, z: 15, keys: .25 * T, id: d.id, lv: 0, glow: glow(d.id) }); }
  if (r.t === HUMAN) {
    const body = [1, 2, 3, 4, 5].flatMap(i => r.parts[i] ? [r.parts[i]] : []); k.skeleton = 'Player/player.bmd'; [k.idle, k.walk] = armed(1, gear[0] ?? null, gear[1] ?? null); k.fight = swings(1, gear[0] ?? null, gear[1] ?? null);
    if (SPECIAL[r.sub]) k.parts = [real(SPECIAL[r.sub] + '.bmd')]; else { k.parts = body.map(([t]) => real(bare(t) ?? home(item(t).model))); if (body.some(p => p[1])) k.lv = body.map(([t, lv]) => [t - ITEM, lv]); }
  } else {
    const names = new Map(r.files), monster = r.t >= MONSTER && r.t < 2560, prop = r.t < 200, file = r.file ?? (prop ? `Object${map + 1}/Object${two(r.t + 1)}` : r.t === 1105 ? 'Skill/Ball01' : GATE[r.t] ? GATE[r.t] : `Monster/Monster${two(r.t - MONSTER + 1)}`), v = r.speed;
    k.skeleton = real(file + '.bmd'); k.idle = 0; k.walk = monster ? 2 : 0; k.parts = [k.skeleton, ...[1, 2, 3, 4, 5].flatMap(i => r.parts?.[i] && names.get(r.parts[i][0]) ? [real(names.get(r.parts[i][0]) + '.bmd')] : [])];
    if (v[0]) k.idleKeys = v[0] * T; if (monster) { if (v[2]) k.walkKeys = v[2] * T; k.fight = { blows: [3, 4, 4], keys: (v[3] ?? .33) * T, more: 0, draw: 0, shock: 5, shockKeys: (v[5] ?? .5) * T, die: 6, dieKeys: (v[6] ?? .55) * T }; }
  }
  if (r.sounds?.some(Boolean)) k.cries = r.sounds.map(s => s && real(s)); if (r.z) k.z = r.z; if (attach.length) k.attach = attach; if (r.blend >= 0 || r.blend === -2) k.glow = r.blend; if (r.kind >= 0 || r.kind === -2) k.hide = r.kind; if (r.alpha < 1) k.ghost = 1; out[n] = k;
}
// Dois casos que a execução não resolve: a elfa 257 é montada por 0x0117D571 (classe elfa, conjunto 24 inteiro +13, que lhe dá a aura, asa 12.3 e 70 acima do chão) e SetPlayerStop a deixa sempre na pose de voo (0x01173397); e o 891 tem ritmo próprio. Fichas lidas à mão na etapa de Lorencia.
out[257] = { scale: 1, skeleton: 'Player/player.bmd', cls: 2, idle: 25, walk: 25, idleKeys: .3 * T, aura: 13, lv: [7, 8, 9, 10, 11].map(g => [g * 512 + 24, 13]), parts: ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'].map(p => real(`Player/${p}Male25.bmd`)), z: 70, attach: [{ file: real('Item/Wing04.bmd'), bone: 47, z: 15, keys: .25 * T, id: 12 * 512 + 3, lv: 0 }] }; out[891].idleKeys = .175 * T;
out[106].maps = [39]; // a armadilha é um objeto do mapa: o cliente só traz o modelo dela no 39, e no 38 ninguém a vê
out[603] = { scale: 1, skeleton: 'Monster/ObeliskSmall.bmd', idle: 0, walk: 0, parts: ['Monster/ObeliskSmall.bmd'] }; // o pilar pequeno das auras da Arca: o cliente o desenha como efeito (0x00B0898A)
delete out[283].hide; // a estátua do castelo só some fora do cerco (0x00B1DAE2): o servidor avisa
const round = (_, v) => typeof v === 'number' ? +v.toFixed(4) : v;
fs.writeFileSync(path.join(ROOT, 'web/monstros.json'), '{\n' + Object.entries(out).map(([n, k]) => `"${n}":${JSON.stringify(k, round)}`).join(',\n') + '\n}\n');
console.log(Object.keys(out).length, 'fichas;', missing.size, 'modelos ausentes:', [...missing].join(' '));
