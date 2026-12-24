// Mapas, portões e viagem: tudo dos arquivos do servidor. Regras de Gate.cpp, MoveCommand.cpp e gObjMoveGate / gObjSetUserRegenPosition (user.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { loadWorld } from './world.mjs';
import { worldOf } from '../web/pastas.js';
import { total } from '../web/rules.js';
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), rand = n => Math.floor(Math.random() * n);

// Onde se volta à cidade em cada mapa: MapClass.cpp, gRegenRect (o canto final não entra no sorteio).
const TOWN = { 0: [130, 116, 151, 137], 1: [106, 236, 112, 243], 2: [197, 35, 218, 50], 3: [174, 101, 187, 125], 4: [201, 70, 213, 81], 7: [14, 11, 27, 23], 8: [187, 54, 203, 69], 33: [82, 8, 87, 14], 34: [133, 41, 140, 44], 51: [40, 214, 43, 224], 79: [56, 74, 58, 77] };
// Quem morre nestes mapas volta por um portão, ou para a cidade de outro mapa.
const BACK = { 6: 50, 37: 138, 38: 139, 39: 137, 41: 118, 42: 118, 57: 287, 58: 287, 62: 22, 63: 294, 80: 335, 81: 335, 91: 417, 95: 417, 100: 417, 110: 417, 112: 511, 113: 522, 116: 561, 117: 562, 118: 563, 119: 564, 120: 565, 122: 567, 123: 591, 124: 591, 125: 591, 126: 591, 127: 591, 128: 617, 129: 618, 130: 619, 131: 620, 133: 634, 134: 643, 135: 648, 136: 659, 137: 670, 138: 675, 140: 682, 141: 694, 142: 699, 143: 704, 144: 713, 145: 718, 146: 728 };
const HOME = { 1: 0, 10: 2, 132: 2, 139: 0, ...Object.fromEntries([24, 25, 26, 27, 28, 29, 36].map(n => [n, 2])) };
export const INSTANCE = 147; // deste mapa em diante só o servidor de instância recebe jogadores

export function loadMaps(dataDir, clientData, startGates) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), tags = (f, re) => [...read(f).matchAll(re)].map(m => attrs(m[0]));
  const files = new Map(); for (const a of tags('Map/MapList.xml', /<Map [^>]*>/g)) if (!files.has(+a.Number) && fs.existsSync(path.join(dataDir, 'Map/Terrains', a.File))) files.set(+a.Number, a.File); // o primeiro de cada número é o estado normal
  const views = new Map(tags('Map/MapAttribute.xml', /<Map [^>]*>/g).map(a => [+a.Number, +a.ViewRange || 15])), names = new Map(tags('Monsters/MonsterSpawn.xml', /<Map [^>]*>/g).map(a => [+a.Number, a.Name]));
  const gates = new Map(tags('Warps/GateSettings.xml', /<Gate [^>]*>/g).map(a => [+a.Index, { index: +a.Index, enter: a.Flag === '1', map: +a.MapNumber, x0: +a.StartX, y0: +a.StartY, x1: +a.EndX, y1: +a.EndY, target: +a.Target, dir: +a.Direction, level: +a.MinLevel }]));
  // Mapas de batalha dos Gens: sem facção não se entra (IsMapBattleZone e IsMoveMapBattleZone).
  const gens = read('GensSystem.xml'), on = tag => new Set([...gens.matchAll(new RegExp(`<${tag} [^>]*>`, 'g'))].map(m => attrs(m[0])).filter(a => a.Enable === '1').map(a => +(a.Number ?? a.Index))), battle = on('Map'), battleWarp = on('Warp');
  const warps = new Map(tags('Warps/MoveReq.xml', /<Warp [^>]*>/g).map(a => [+a.Index, { index: +a.Index, name: a.ServerName, min: +a.MinLevel, max: +a.MaxLevel, zen: +a.ReqMoney, vip: +a.ReqVipLevel, gate: +a.GateNumber, hard: +a.DifficultyOrder, abc: +a.AlphabetOrder, battle: battleWarp.has(+a.Index) }]));
  // Terreno que só existe no servidor, sem cenário no cliente: não há o que mostrar, então ninguém entra.
  const bare = [...files.keys()].filter(n => n !== 115 && !fs.existsSync(path.join(clientData, `World${worldOf(n)}/EncTerrain${worldOf(n)}.map`))); for (const n of bare) files.delete(n); // 115: as salas do Labirinto são pedaços de outros mapas (0x00BB03F8)
  // Casa sorteada dentro de uma área, evitando parede, buraco e casa ocupada.
  const free = (w, x0, y0, wide, high, bits) => { for (let i = 0; i < 200; i++) { const x = x0 + rand(Math.max(1, wide)), y = y0 + rand(Math.max(1, high)); if (!(w.attr(x, y) & bits)) return { x, y }; } return null; };
  const worlds = new Map(), world = n => { if (!worlds.has(n)) { if (!files.has(n)) throw new Error('Mapa sem terreno: ' + n); worlds.set(n, loadWorld(dataDir, files.get(n))); } return worlds.get(n); };
  // Gate.cpp, GetGate: o destino é o Target do portão; sem Target, o próprio portão.
  const exit = n => { const g = gates.get(n), t = g && gates.get(g.target || n); return t && files.has(t.map) ? t : null; };
  const land = g => { const w = world(g.map); return { map: g.map, dir: g.dir, ...(free(w, g.x0, g.y0, g.x1 - g.x0, g.y1 - g.y0, 14) ?? { x: g.x0, y: g.y0 }) }; };
  const town = n => { const [a, b, c, d] = TOWN[n] ?? TOWN[0], p = free(world(n), a, b, c - a, d - b, 12); if (p) return { map: n, dir: 1, ...p }; const w = [...warps.values()].find(v => exit(v.gate)?.map === n); return w ? land(exit(w.gate)) : town(0); };
  const respawn = n => BACK[n] && exit(BACK[n]) ? land(exit(BACK[n])) : town(HOME[n] ?? n);
  const birth = cls => land(exit(startGates[cls]));
  // Portão pisado. Os números são os do servidor; Gate.bmd do cliente traz os mesmos.
  const entries = new Map(); for (const g of gates.values()) if (g.enter && exit(g.index)) entries.set(g.map, [...entries.get(g.map) ?? [], g]);
  const at = (map, x, y) => entries.get(map)?.find(g => x >= g.x0 && x <= g.x1 && y >= g.y0 && y <= g.y1) ?? null;
  const it = (c, p) => c.items?.[p]?.id, pet = (g, i) => g * 512 + i;
  // Motivo para não atravessar um portão, ou ''. entry: portão pisado, que também tem nível próprio.
  function refuse(c, t, wings, entry) {
    const need = Math.max(t.level, entry?.level ?? 0); if (t.map >= INSTANCE) return 'Este mapa só existe no servidor de instância.'; if (battle.has(t.map)) { const why = out.duty(c, t.map); if (why) return why; }
    if (t.map === 7 && Object.values(c.items ?? {}).some(o => o.on && [2, 3].some(i => o.id === pet(13, i)))) return 'Você não pode entrar aqui montado.'; const ring = i => it(c, 10) === pet(13, i) || it(c, 11) === pet(13, i), fly = wings || [3, 37].some(i => it(c, 8) === pet(13, i)) || [10, 39, 40].some(ring);
    if (((t.map === 10 || t.map === 132) && !fly && !ring(41)) || (t.map === 39 && !fly)) return 'Falta o equipamento exigido para entrar aqui: é preciso poder voar.';
    return total(c) < need ? `É preciso ter nível ${need} ou mais para entrar aqui.` : '';
  }
  // Comando de mover: MoveCommand.cpp, Move.
  function fare(c, w) {
    if (w.vip > 0) return 'Este mapa exige conta VIP.'; if (w.max > 0 && total(c) > w.max) return `O nível máximo para ir a este mapa é ${w.max}.`;
    if (total(c) < w.min) return `É preciso ter nível ${w.min} ou mais para entrar aqui.`; return c.zen < w.zen ? 'Zen insuficiente.' : '';
  }
  // Pasta do cenário no cliente, lida da função 0x01641294 do main.exe: os andares de Kalima, Blood Castle, Chaos Castle e das minas dividem a primeira pasta. O mapa pequeno tem um arquivo por mapa: 0x009D35E8.
  const maps = new Set(fs.readdirSync(path.join(clientData, 'Interface/GFx/NaviMap')).map(f => f.toLowerCase()));
  const lang = /<Map>([\s\S]*?)<\/Map>/.exec(fs.readFileSync(path.join(dataDir, 'Langs/English.xml'), 'latin1'))?.[1] ?? '', events = new Map([...lang.matchAll(/<Msg ID="(\d+)" Text="([^"]*)"/g)].map(m => [+m[1], m[2].replace('Imperial Fortress', 'Fortaleza Imperial')])); // salas de evento só têm nome aqui
  const about = n => { const f = `Navimap${String(n + 1).padStart(2, '0')}.OZP`; return { map: n, world: n + 1, name: names.get(n) ?? events.get(n) ?? `Mapa ${n}`, file: maps.has(f.toLowerCase()) ? f : '' }; };
  const out = { files, bare, gates, warps, world, exit, land, town, respawn, birth, at, refuse, fare, about, view: n => views.get(n) ?? 15, has: n => files.has(n), duty: () => 'Mapa de batalha dos Gens: é preciso ter uma facção.' }; return out;
}

// NPCs que mudam de cidade de tempos em tempos: QuestNPCTeleport.xml. Começam no lugar do MonsterSpawn.xml e depois sorteiam um lugar em outro mapa (CQeustNpcTeleport::Run).
export function loadRovers(dataDir) {
  const xml = fs.readFileSync(path.join(dataDir, 'Quests/QuestNPCTeleport.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), every = +/TeleportTime="(\d+)"/.exec(xml)[1] * 1000, [list, born] = ['MonsterList', 'MonsterSpawn'].map(f => fs.readFileSync(path.join(dataDir, `Monsters/${f}.xml`), 'latin1').replace(/<!--[\s\S]*?-->/g, ''));
  const home = n => { for (const [, map, body] of born.matchAll(/<Map Number="(\d+)"[^>]*>([\s\S]*?)<\/Map>/g)) { const m = new RegExp(`<Spawn Index="${n}"[^>]*>`).exec(body); if (m) { const a = attrs(m[0]); return { map: +map, x: +a.StartX, y: +a.StartY, dir: +a.Dir }; } } return null; };
  return [...xml.matchAll(/<NPC Type="(\d+)">([\s\S]*?)<\/NPC>/g)].map(([, n, body]) => { const spots = [...body.matchAll(/<Position [^>]*>/g)].map(m => attrs(m[0])).map(a => ({ map: +a.MapNumber, x: +a.X, y: +a.Y, dir: +a.Dir })); return { npc: +n, name: new RegExp(`<Monster Index="${n}"[^>]*\\bName="([^"]*)"`).exec(list)?.[1] ?? '', spots, spot: home(n) ?? spots[0], every, next: Date.now() + every, body: null }; });
}
