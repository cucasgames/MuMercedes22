// Confere item por item o item.bmd do cliente com o ItemList.xml do servidor. Só lê.
// Uso: node tools/conferir-itens.mjs            sai com erro se um número de combate ou requisito for diferente
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
const REPO = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..'), SIZE = 708, KEY = [0xfc, 0xcf, 0xab];
// Campo do servidor: [deslocamento no registro do cliente, bytes]. Achado comparando os 4713 itens dos dois lados.
const COMBAT = { TwoHand: [595, 1], DropLevel: [596, 2], SkillIndex: [600, 2], Width: [602, 1], Height: [603, 1], DamageMin: [604, 2], DamageMax: [606, 2], SuccessfulBlocking: [608, 2], Defense: [610, 2], AttackSpeed: [614, 1], WalkSpeed: [615, 1], MagicDurability: [620, 2], MagicPower: [624, 2], CombatPower: [628, 2], AttackRate: [632, 2], ReqStrength: [636, 2], ReqDexterity: [638, 2], ReqEnergy: [640, 2], ReqVitality: [642, 2], ReqCommand: [644, 2], ReqLevel: [646, 2] };
const OTHER = { KindA: [592, 1], KindB: [593, 1], Type: [594, 1], Durability: [616, 2], Overlap: [687, 1], ...Object.fromEntries(['DarkWizard', 'DarkKnight', 'FairyElf', 'MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'].map((c, i) => [c, [657 + i, 1]])) };

export function compare(client = path.join(REPO, 'MuClient/Data/Local/item.bmd'), server = path.join(REPO, 'MuServer/Data/Items/ItemList.xml')) {
  const b = fs.readFileSync(client), n = b.readUInt32LE(0), mine = new Map(), theirs = new Map(); if (b.length !== 8 + n * SIZE) throw new Error('item.bmd: tamanho inesperado');
  for (let i = 0; i < n; i++) { const r = Buffer.from(b.subarray(4 + i * SIZE, 4 + (i + 1) * SIZE)); for (let k = 0; k < SIZE; k++) r[k] ^= KEY[k % 3]; mine.set(r.readUInt16LE(4) * 512 + r.readUInt16LE(6), r); }
  for (const s of fs.readFileSync(server, 'utf8').replace(/<!--[\s\S]*?-->/g, '').split('<Section ').slice(1)) for (const m of s.matchAll(/<Item ([^>]*)\/>/g)) { const a = Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(v => [v[1], v[2]])); theirs.set(/Index="(\d+)"/.exec(s)[1] * 512 + +a.Index, a); }
  const diff = [], both = [...mine.keys()].filter(k => theirs.has(k));
  for (const k of both) for (const [f, [at, w]] of Object.entries({ ...COMBAT, ...OTHER })) { if (theirs.get(k)[f] === undefined) continue; const a = +theirs.get(k)[f], c = mine.get(k).readUIntLE(at, w); if (a !== c) diff.push({ item: `${k >> 9},${k & 511}`, name: theirs.get(k).Name, field: f, server: a, client: c, combat: f in COMBAT }); }
  return { client: mine.size, server: theirs.size, both: both.length, diff };
}
if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const r = compare(), bad = r.diff.filter(d => d.combat); console.log(`cliente ${r.client} itens, servidor ${r.server}, nos dois ${r.both}`); console.log(`ataque, defesa, velocidade, poder e requisitos: ${bad.length} diferenças; demais campos: ${r.diff.length - bad.length}`);
  for (const d of r.diff) console.log(`  ${d.item} ${d.name}: ${d.field} servidor ${d.server}, cliente ${d.client}`); process.exitCode = bad.length ? 1 : 0;
}
