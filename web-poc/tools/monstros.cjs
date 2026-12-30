// Lê do unpacked_main.exe como o cliente cria cada monstro e NPC que existe nos mapas do servidor: modelo, escala, roupa, armas, velocidades e sons.
// Executa a rotina de criação, 0x0115F7EF, com o número do monstro e o do mapa. Uso: node tools/monstros.cjs   -> dist/monstros-bruto.json; depois, node tools/monstros-pagina.mjs
const fs = require('fs'), path = require('path'), { fork, execFileSync } = require('child_process'), { Emu, pop } = require('./emu.cjs');
const ROOT = path.join(__dirname, '..'), D = path.join(ROOT, '../MuServer/Data/'), DATA = path.join(ROOT, '../MuClient/Data/'), OD = path.join(ROOT, '.toolchain/emsdk/upstream/bin/llvm-objdump' + (process.platform === 'win32' ? '.exe' : '')), EXE = path.join(ROOT, '../MuClient/unpacked_main.exe');
// Criadores das classes de mapa (função virtual 18 de cada uma). O cliente pergunta primeiro à do mapa atual.
const MAPS = [0x7dc0de, 0xadc043, 0xadefbd, 0xae0cd0, 0xae246e, 0x7dfcaa, 0x7e034c, 0x7e5541, 0x7e6d00, 0xaf0198, 0xafa177, 0xb02046, 0xb0ab53, 0xb0f14a, 0xb13bad, 0xb25714, 0xb28971, 0xb29a08, 0xb47ac5, 0xb4a99c, 0xb57312, 0xb61f89, 0xb66ed9, 0xb6dbab, 0xb76e4b, 0xb8e7e3, 0xb94734, 0xb989a8, 0xb9f8bf, 0xba38f9, 0xbaa049, 0xbaeb0f, 0xbb80bf, 0xbbc9b8, 0xbc5d5a, 0xbcd28e, 0xbd2022, 0xbd3523, 0xbd41fd, 0xbd4ef9, 0xbd5c54, 0xbd6994, 0xbd7f52, 0xbd9b24, 0xbdea5c, 0xbe6387, 0xbeb45b, 0xbff690, 0xc07472, 0xc2790d, 0xc2dc74], MAIN = 0x115f7ef;
const WORLD = 0x209a5cc, C = 0x32000000, M = t => 0x40000000 + t * 0x1000, FILL = 0x7f800001 | 0;
const text = (e, a) => { let s = ''; for (let c; (c = e.r8(a++)) && s.length < 90;) s += String.fromCharCode(c); return s; };
// "Este mapa é o meu?": as perguntas pequenas que os criadores fazem são as únicas funções auxiliares que rodam de verdade.
const small = new Map(), asks = t => {
  if (small.has(t)) return small.get(t); const l = execFileSync(OD, ['-d', '--no-show-raw-insn', '--x86-asm-syntax=intel', '--start-address=' + t, '--stop-address=' + (t + 0x90), EXE]).toString().split('\n').filter(x => /^\s*[0-9a-f]+:/.test(x)), k = l.findIndex(x => /:\s+ret/.test(x)), z = l.slice(0, k).join('\n');
  const ok = k >= 0 && k < 45 && l.slice(0, k).every(x => /:\s+(push|mov|movzx|cmp|je|jne|jl|jle|jg|jge|ja|jb|jae|jbe|xor|sub|and|inc|pop|leave|test|jmp|call|add|nop)\b/.test(x)) && !/(jmp|call)\s+(dword|e)/.test(z) && (/0x209a5cc/.test(z) || (!/call/.test(z) && /\[ebp \+ 0x8\], 0x/.test(z))); small.set(t, ok); return ok;
};
// Sons: dois de andar, dois de golpe e o da morte (0x01643449), contados a partir do 210; a variação 9 usa os cinco seguintes.
const { sounds: WAVES } = require('./sons.cjs'), wave = v => (WAVES.get(v) ?? '?' + v).replace(/^Data\//i, '');
function make(f, n, map) {
  const e = new Emu(), H = e.hooks = {}, files = new Map(), own = new Map(); let made = null;
  H[0x6a39a3] = () => 0x3f000000; H[0xc425fd] = H[0xc427ae] = pop(1, E => M(E.arg(0))); H[0x108cc6b] = H[0x108cca5] = 'run';
  H[0x16302a6] = E => { const t = E.arg(0), i = E.arg(3); files.set(t, (text(E, E.arg(1)) + text(E, E.arg(2)) + (i === -1 ? '' : (i < 10 ? '0' : '') + i)).replace(/^Data\\/i, '').replace(/\\/g, '/')); E.w16(M(t) + 0x24, 64); E.w16(M(t) + 0x26, 64); E.w32(M(t) + 0x30, M(t) + 0x400); };
  H[0x162fc32] = () => 0; H[0x172e900] = E => { E.r[4] -= E.r[0]; return E.r[0]; }; H[0x172e1a6] = () => undefined; H[0x1bd9cc1] = () => 0; // o sorteio dá sempre zero
  H[0x6854af] = pop(1, E => { E.w32(E.r[1], E.arg(0)); return E.r[1]; }); H[0x623430] = () => 0; H[0x106be3b] = pop(1, () => 0); H[0x7b1eee] = () => 0;
  H[0x1643449] = E => { own.set(E.arg(0), Array.from({ length: 10 }, (_, i) => E.arg(i + 1) << 16 >> 16)); };
  H[0x115f314] = E => { const a = [0, 1, 2, 3, 4].map(i => E.arg(i)), keep = E.r.slice(); for (let i = 0; i < 0x3600; i += 4) E.w32(C + i, 0); E.run(0x115d4f3, [C, a[1], a[2], a[3], a[4]]); E.r.set(keep); made = a[1]; return C; };
  for (const z of [0xb42962, 0x7e505a, 0x119e6b5, 0x119e628, 0xc3d474, 0x6efda2, 0xa7c39b, 0xad512d, 0x119bb1d]) H[z] = () => 0; H[0xc3b1ab] = H[0x7e52e1] = pop(4, () => 0); H[0x119e864] = pop(1, () => 0);
  for (const z of [0xb7e8e4, 0xb1c6ad, 0xb89a52, 0xb3adc2, 0xae5be6, 0xc0d36b, 0xc16ae5, 0xc1e7b1, 0xad6dc0, 0xbc161a, 0xbf6825, 0x7df607, 0x1619dec, 0x1617468, 0xa6c8a6, 0xa6c87e]) H[z] = 'run'; delete H[f]; H[0xb07eff] = pop(1, E => +[92, 96].includes(E.arg(0))); // a classe dos obeliscos guarda os mapas numa lista montada ao abrir o programa
  e.native = asks; e.w32(WORLD, map); e.limit = 3e5; const r = e.run(f, [n, 50, 50, 1], 0x33000000); if (r !== C || made === null) return null;
  const parts = Array.from({ length: 8 }, (_, k) => { const a = C + 0x1cc + k * 0x3fc, t = e.r16(a); return t === 0xffff || (t === 0 && k < 6) ? 0 : [t, e.r8(a + 2), e.r8(a + 5)]; }), speed = {}; for (let i = 0; i < 40; i++) { const v = e.rf(M(made) + 0x400 + i * 16 + 4); if (v) speed[i] = +v.toFixed(4); }
  const wing = e.r16(C + 0x21ac);
  return { cls: e.r8(C + 0x14), t: made, sub: e.r32(C + 0x32bc), scale: +e.rf(C + 0x32fc).toFixed(4), blend: e.r32(C + 0x32d0), alpha: +e.rf(C + 0x3304).toFixed(3), kind: e.r32(C + 0x32c4), file: files.get(made), files: [...files], parts, wing: wing === 0xffff ? 0 : wing, speed, sounds: Array.from({ length: 5 }, (_, i) => { const v = own.get(made)?.[i + (e.r32(C + 0x32bc) === 9 ? 5 : 0)] ?? -1; return v < 0 ? '' : wave(v + 210); }), by: f.toString(16) };
}
// Tabela de NPCs que o próprio programa traz pronta (0x00A75B3F); o arquivo dela, Data/meta/Npc.mpr, não vem neste cliente.
function builtin() {
  const e = new Emu(), out = {}; e.hooks = { 0x6854af: pop(1, E => { E.w32(E.r[1], E.arg(0)); return E.r[1]; }), 0x623430: () => 0, 0xfcc1a9: E => { E.w32(E.arg(0), E.r32(E.arg(1))); return E.arg(0); }, 0xa7737c: E => { out[E.arg(6)] = { t: E.arg(7), scale: +E.fa(8).toFixed(4), z: +E.fa(10).toFixed(3), file: 'NPC/' + text(E, E.arg(12)), speed: {}, turns: [], by: 'tabela' }; }, 0xa774ca: pop(4, E => { const o = out[E.arg(0)]; o.speed[E.arg(1)] = +E.fa(3).toFixed(4); o.turns.push([E.arg(1), E.arg(2)]); }) };
  e.run(0xa75b3f, [], 0x33000200); return out;
}
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), rd = f => fs.readFileSync(D + f, 'latin1').replace(/<!--[\s\S]*?-->/g, '');
function wanted() {
  const maps = new Map(), add = (n, m) => { if (!(n >= 0 && m >= 0)) return; if (!maps.has(n)) maps.set(n, new Set()); maps.get(n).add(m); };
  for (const m of rd('Monsters/MonsterSpawn.xml').matchAll(/<Map Number="(\d+)"[^>]*>([\s\S]*?)<\/Map>/g)) for (const x of m[2].matchAll(/<Spawn Index="(\d+)"/g)) add(+x[1], +m[1]);
  for (const m of rd('ShopList.xml').matchAll(/<Shop [^>]*>/g)) { const a = attrs(m[0]); add(+a.NPCIndex, +a.MapNumber); } for (const m of rd('Quests/QuestNPCTeleport.xml').matchAll(/<\w+ [^>]*>/g)) { const a = attrs(m[0]), n = a.NPCIndex ?? a.Index ?? a.NPC, w = a.MapNumber ?? a.Map; if (w !== undefined) add(+n, +w); }
  // Eventos: quem nasce por fora do MonsterSpawn.xml, com o mapa de cada um.
  for (const f of ['BloodCastle/BloodCastle_Monster', 'ChaosCastle/ChaosCastle_Monster']) for (const m of rd(`Events/${f}.xml`).matchAll(/<\w+\s+Index="(\d+)"\s+MapNumber="(\d+)"/g)) add(+m[1], +m[2]);
  for (let c = 0; c < 7; c++) for (const n of [132, 133, 134]) add(n, 11 + c);
  for (const f of ['DevilSquare_Classic_Monsters', 'DevilSquare_Classic']) for (const m of rd(`Events/DevilSquare/${f}.xml`).matchAll(/<\w+ [^>]*>/g)) { const a = attrs(m[0]); for (const k of ['Index', 'MonsterIndex']) if (a[k] !== undefined) for (const w of [9, 32]) add(+a[k], w); }
  const DAYS = [72, 69, 70, 71, 69, 70, 71]; for (const m of rd('Events/ImperialGuardian/ImperialGuardian_Monster_Spawn.xml').matchAll(/<Map Day="(\d)"[^>]*>([\s\S]*?)<\/Map>/g)) for (const x of m[2].matchAll(/<Spawn Index="(\d+)"/g)) add(+x[1], DAYS[m[1]]);
  for (const f of ['GoldenInvasion']) for (const m of rd(`Events/${f}.xml`).matchAll(/<Spawn [^>]*>/g)) { const a = attrs(m[0]); for (const k of [1, 2, 3, 4]) add(+a.Index, +(a['MapNumber' + k] ?? -1)); }
  // Invasões, chefes, Kalima, Doppelganger e Illusion Temple.
  for (const [n, ...l] of [[340, 34], [345, 34], [348, 34], [344, 34], [349, 34], [598, 92, 96], [599, 92, 96], [600, 92, 96], [601, 92, 96], [602, 92, 96], [627, 92, 96], [628, 92, 96], [629, 92, 96], [630, 92, 96], [631, 92, 96], [632, 92, 96], [633, 92, 96], [634, 92, 96], [635, 92, 96], [636, 92, 96], [637, 92, 96], [638, 92, 96], [639, 92, 96], [640, 92, 96], [641, 92, 96], [690, 8], [733, 112], [734, 112], [735, 112], [746, 113], [747, 113], [791, 122], [792, 122], [793, 122], [794, 122], [919, 139], [921, 139], [922, 139], [923, 139], [924, 139], [44, 0, 2, 3], [53, 2], [54, 2], [55, 0, 3], [56, 0, 3], [135, 0, 2, 3], [136, 0, 2, 3], [137, 0, 2, 3], [361, 39], [362, 39], [363, 39], [364, 39], [561, 56], [560, 56], [457, 58], [458, 58], [459, 58], [460, 58], [461, 58], [462, 58], [540, 79], [308, 79], [380, 45], [381, 45], [382, 45], [383, 45], [384, 45], [404, 45], [405, 45]]) for (const w of l) add(n, w);
  for (let i = 0; i < 7; i++) add(152 + i, 0); for (let w = 24; w < 29; w++) add(w + 129, w); for (const n of [529, 530, 531, 532, 533, 534, 535, 536, 537, 538, 539, 541, 542, 841, 842, 843, 844, 881, 882, 883, 917, 961, 981]) add(n, 82);
  for (const f of ['IllusionTemple_Renewal/IllusionTemple_Renewal_NPC', 'IllusionTemple_Renewal/IllusionTemple_Renewal_Monster', 'Kanturu/KanturuEvent_Monster', 'Raklion/RaklionHatchery_Monsters']) for (const m of rd(`Events/${f}.xml`).matchAll(/<(?:Monster|NPC|Spawn) [^>]*>/g)) { const a = attrs(m[0].replace('Index =', 'Index=')); add(+(a.Index ?? a.MonsterIndex), +(a.MapNumber ?? (f[0] === 'K' ? 39 : 58))); }
  for (const m of rd('Events/LorenDeep.xml').matchAll(/MonsterIndex="(\d+)"/g)) add(+m[1], 30);
  for (const m of rd('Events/LabyrinthOfDimension/LabyrinthOfDimension.xml').matchAll(/(?:MonsterIndex\d|GoblinMonster Type)="(\d+)"/g)) add(+m[1], 115); // Labirinto: as salas criam os monstros (Labyrinth.cpp)
  for (const m of rd('Events/Tormented Square Battle/TormentedSquare_Battle_Monsters.xml').matchAll(/MapNumber="(\d+)" MonsterIndex="(\d+)"/g)) add(+m[2], +m[1]); for (const n of [709, 710, 711, 712]) add(n, n - 606); // Tormented Square Battle: DevilSquareNormal.cpp põe os monstros das rodadas e o Goblin do Caos (GetGoblinType)
  for (const m of rd('Events/Tormented Square/TormentedSquare_Monsters.xml').matchAll(/<\w+ [^>]*Index="(\d+)"[^>]*>/g)) add(+m[1], 102); // Tormented Square (torneio): DevilSquareFinal.cpp
  for (const n of [215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 277, 278, 283, 285, 286, 287, 288]) add(n, 30); // Castle Siege: siege.mjs põe
  add(465, 62); // Papai Noel: festive.mjs põe
  // Invocações, campos e pedra das magias; os monstros da pedra saem no mapa de cada um.
  for (const n of [150, 151, 821, 822, 890, 918, 962, 982]) add(n, 0); for (const m of rd('Skills/ConfusionStone.xml').matchAll(/<Map Number="(\d+)"\s*MonsterIndex="(-?\d+)"/g)) add(+m[2], +m[1]);
  return maps;
}
function work(list) {
  const table = builtin(), out = {};
  for (const [n, map] of list) { const fail = [], hit = []; let r = null; for (const f of MAPS) { try { const q = make(f, n, map); if (q) hit.push(q); } catch (x) { fail.push(f.toString(16) + ' ' + x.message.slice(0, 80)); } } r = hit[0]; if (!r) try { const q = make(MAIN, n, map); r = q && q.t === 0x7a9 && table[n] ? table[n] : q; } catch (x) { fail.push('geral ' + x.message.slice(0, 90)); } out[n + '@' + map] = { ...r, ...(hit.length > 1 ? { also: hit.slice(1).map(q => q.by + ' ' + q.file) } : {}), ...(fail.length ? { fail } : {}) }; }
  return out;
}
module.exports = { make, builtin, wanted, MAPS, MAIN };
if (process.send) process.on('message', l => { process.send(work(l)); process.disconnect(); });
else if (require.main === module) {
  // Com "novos", só o que ainda não está no arquivo.
  const old = path.join(ROOT, 'dist/monstros-bruto.json'), out = process.argv[2] === 'novos' ? JSON.parse(fs.readFileSync(old)) : {}, all = [...wanted()].flatMap(([n, s]) => [...s].map(m => [n, m])).filter(([n, m]) => !(`${n}@${m}` in out)), N = Math.min(6, all.length);
  Promise.all(Array.from({ length: N }, (_, i) => new Promise((ok, no) => { const c = fork(__filename); c.on('message', o => { Object.assign(out, o); ok(); }); c.on('error', no); c.on('exit', k => k && no(Error('saiu ' + k))); c.send(all.filter((_, k) => k % N === i)); }))).then(() => { fs.writeFileSync(path.join(ROOT, 'dist/monstros-bruto.json'), JSON.stringify(out)); console.log(Object.keys(out).length, 'casos'); });
}
