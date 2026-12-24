// De onde cada mapa tira os seus arquivos e quais pisos se movem. Tudo lido do unpacked_main.exe; map é o número do mapa no servidor.
const span = (map, ...l) => l.some(v => Array.isArray(v) ? map >= v[0] && map <= v[1] : map === v), two = n => String(n).padStart(2, '0');
const blood = n => span(n, [11, 17], 52), chaos = n => span(n, [18, 23], 53, 97), kalima = n => span(n, [24, 29], 36), temple = n => span(n, [45, 50], 98, 99), doppel = n => span(n, [82, 90]), kubera = n => span(n, [123, 127]), abyss = n => span(n, [128, 130]);

// Pasta World com o relevo, a mistura de pisos e os objetos colocados: 0x01641294. Arca War (92) e Debenter da Arca (96) usam o cenário do mapa anterior: 0x00B07DB3. O mapa 32 (Devil Square 5 a 7) usa tudo do 9: 0x0163897B.
export const worldOf = n => n === 32 ? 10 : blood(n) ? 12 : chaos(n) ? 19 : kalima(n) ? 25 : temple(n) ? 99 : doppel(n) ? 83 : span(n, [102, 106]) ? 103 : kubera(n) ? 124 : span(n, 92, 96) ? n : n + 1;
// Pasta Object com os modelos: 0x01653983. No mapa 128 os objetos 66 a 70 vêm da 129.
export const modelsOf = (n, type = -1) => n === 128 && type >= 66 && type <= 70 ? 129 : blood(n) ? 12 : chaos(n) ? 19 : kalima(n) ? 25 : temple(n) ? 47 : doppel(n) ? 83 : kubera(n) ? 124 : abyss(n) ? 131 : n === 131 ? 132 : n === 132 ? 133 : worldOf(n);
// Luz do chão: 0x0163901C e 0x00BA6E6F (as cinco minas de Kubera dividem a pasta e mudam a luz).
export const lightOf = n => 'TerrainLight' + (kubera(n) ? ['_Fire', '_Water', '_Earth', '_Wind', '_Dark'][n - 123] : '') + '.OZB';

// Pisos por número de camada: 0x01639725. Os extras começam no 15; o 14 é um piso com transparência.
export function tilesOf(n) {
  const w = `World${abyss(n) ? 129 : worldOf(n)}/`, alpha = w + 'AlphaTile01.OZT', t = ['Grass01', 'Grass02', 'Ground01', 'Ground02', 'Ground03', 'Water01', 'Wood01', 'Rock01', 'Rock02', 'Rock03', 'Rock04', 'Rock05', 'Rock06', 'Rock07'].map(f => w + 'Tile' + f + '.OZJ');
  if (n === 51) t[2] = w + 'AlphaTileGround01.OZT'; if (n === 39) t[3] = w + 'AlphaTileGround02.OZT'; if (temple(n)) t[4] = w + 'AlphaTileGround03.OZT'; if (span(n, 91, 92)) t[9] = alpha; if (span(n, 73, 74)) t[10] = alpha;
  if (n === 63 || doppel(n)) t[11] = 'Object64/song_lava1.OZJ'; if (span(n, 80, 81)) t[12] = alpha; t[14] = alpha; for (let i = 1; i <= 84; i++) t[14 + i] = `${w}ExtTile${two(i)}.OZJ`; return t;
}
// Capim por número de camada: mesma rotina; não há nos mapas de 0x0071BFB0, 0x0069C442, 0x014A8694, 0x0071BFE4 e no 94. add: somado à cena (0x014D34B3).
export function grassOf(n) {
  if (blood(n) || chaos(n) || abyss(n) || span(n, 7, 30, 94)) return [];
  const w = `World${worldOf(n)}/`, add = n === 63 || doppel(n), f = ['Grass01', 'Grass02', ...n < 141 ? ['Grass03', 'Grass04', 'Grass05'] : ['Ground01', 'Ground02', 'Ground03', 'Water01', 'Wood01', 'Rock01', 'Rock02', 'Rock03', 'Rock04', 'Rock05', 'Rock06', 'Rock07']].map((x, i) => [i, `${w}Tile${x}.OZT`]);
  if (add) f[0][1] = w + 'TileGrass01_R.OZJ'; if (n === 37) f.splice(1, 1); if (n >= 141) f.push([14, w + 'AlphaTile01.OZT']); for (let i = 1; i <= 84; i++) f.push([14 + i, `${w}ExtTile${two(i)}.OZT`]); return f.map(([layer, file]) => ({ layer, file, add }));
}
// Pisos que se movem: [camada, u por segundo, v por segundo, vaivém em u, vaivém em v]. RenderTerrainFace, 0x014D236B a 0x014D3191; o vaivém é (seno + 1) x valor.
export function flowOf(n) {
  const S = .25, V = 1 / 20, W = 1 / 30, right = l => [l, V, 0, 0, S], left = l => [l, -V, 0, 0, S], up = l => [l, 0, V, S, 0], down = l => [l, 0, -V, S, 0];
  const r = [n === 30 ? left(5) : n === 94 ? [5, -V, V, 0, 0] : n === 122 ? [5, .02, 0, 0, .1] : right(5)];
  if (n === 141) r.length = 0; if (n === 63 || doppel(n)) r.push(right(11)); if (span(n, 100, 101, 110, 111)) r.push(right(6)); if (n === 122) r.push(right(16));
  if (n === 112) r.push([21, 0, W, S, 0], [22, W, 0, 0, S], [23, -W, 0, 0, S], [24, 0, -W, S, 0]); if (n === 138) r.push(left(32), up(33), down(34)); if (n === 140) r.push(down(20), left(21), up(22));
  if (n === 141) r.push(right(23), down(24), left(25), up(26), right(30), down(31), left(32), up(33)); return r;
}
