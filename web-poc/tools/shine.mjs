// Brilho dos itens por nível. Executa RenderPartObjectEffect (0x015791E8) do main.exe para cada item e nível e anota as camadas que ele manda desenhar.
// Uso: node tools/shine.mjs   → escreve web/shine.json; com "desenho" refaz só as malhas de cada item, sem os níveis. Precisa de dist/names.cjs (build.sh).
import fs from 'node:fs';
import path from 'node:path'; import os from 'node:os'; import { execFile, execFileSync } from 'node:child_process';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { loadItems } from '../server/items.mjs';
import { openLang } from './lang.mjs'; import { bitmaps } from './imagens.mjs';
const { Emu, F, I } = createRequire(import.meta.url)('./x86.cjs'), ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..'), CLIENT = path.resolve(ROOT, '../MuClient');
const items = loadItems(path.resolve(ROOT, '../MuServer/Data'), path.join(CLIENT, 'Data')), ench = new Map(); // cor de cada item: RenderingData\\EnchantEffect.txt
for (const l of openLang(CLIENT).read('renderingdata\\enchanteffect.txt').toString('latin1').split(/\r?\n/)) { const v = l.replace(/\/\/.*/, '').trim().split(/\s+/).map(Number); if (v.length < 6 || v.some(isNaN)) continue; const k = v[0] * 512 + v[1]; if (!ench.has(k)) ench.set(k, []); ench.get(k).push([v[5], v[2] / 255, v[3] / 255, v[4] / 255, (v[6] ?? 100) / 100]); }
// Item fora da tabela (Leather, Pad, Bronze...): a cor padrão só existe com o jogo aberto. Laranja é ESTIMADO, como nos clientes antigos.
const PLAIN = [1, .5, 0];
// Memória de mentira com o que a rotina consulta: o objeto, o modelo, a ficha do item, a luz e a cor.
const OBJ=0x30000000,MODEL=0x31000000,ATTR=0x32000000,LIGHT=0x33000000,VEC=0x34000000,ENT=0x35000000,DEF=0x36000000;
const SWAP = [[59, 0xad5, 'Armor_inventory60'], [83, 0xad5, 'Armor_inventory60'], [60, 0xad6, 'ArmorMale61_inventory'], [136, 0xad6, 'ArmorMale61_inventory'], [61, 0xad7, 'ArmorMale62_inventory'], [73, 0xaec, 'ArmorMale74_inven']]; // modelo próprio da bolsa, na pasta Player: a troca está em 0x014C33B7. O tipo é o do modelo trocado
// Texturas das malhas de cada modelo: várias regras procuram a malha pelo nome, com maiúsculas e minúsculas exatas (0x0108CCDA).
const MESH = new Map(); function names() {
  const paths = new Map(); for (const d of items.defs.values()) if (d.model) paths.set(d.model.toLowerCase(), path.join(CLIENT, 'Data/Item', d.model)); for (const [, , n] of SWAP) paths.set((n + '.bmd').toLowerCase(), path.join(CLIENT, 'Data/Player', n + '.bmd'));
  const list = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'mu-malhas-')), 'lista.txt'); fs.writeFileSync(list, [...paths.values()].join('\n') + '\n'); const out = execFileSync(process.execPath, [path.join(ROOT, 'dist/names.cjs'), list], { maxBuffer: 1 << 26 }).toString('latin1'); fs.rmSync(path.dirname(list), { recursive: true });
  const back = new Map([...paths].map(([k, v]) => [v, k])); for (const l of out.split(/\r?\n/)) { const [p, , t] = l.split('\t'); if (t) MESH.set(back.get(p), t.split('|').slice(0, -1)); }
}
function layers(id,lv,meshes,set=0,whole=false,time=0,bag=0,type=id+0xaed){const e=new Emu(),d=items.defs.get(id),out=[],list=ench.get(id)??[];e.r[4]=0x20000000;e.w8(MODEL+0xa5,bag);
 for(let i=0;i<3;i++)e.w32(LIGHT+4*i,I(1));e.w8(MODEL+0x24,meshes);e.w8(ATTR+0x250,d.ka);e.w8(ATTR+0x251,d.kb);e.w8(ATTR+0x252,d.type);
 e.w32(OBJ+0x5c,type);e.w32(OBJ+0x74,-1);e.w32(OBJ+0xdc,I(1));e.w32(OBJ+0xa8,I(1));e.w8(OBJ+0x44,1);e.w8(OBJ+6,1);
 list.forEach((v,i)=>{e.w32(ENT+i*20,v[0]);for(let k=1;k<5;k++)e.w32(ENT+i*20+k*4,I(v[k]))});PLAIN.forEach((v,i)=>e.w32(DEF+4*i,I(v)));
 const G=0x37000000;e.w32(0x20d23d4,G);e.w32(G+0x2c,5);const fa2=(E,i)=>+F(E.arg(i)).toFixed(3),light=()=>[0,1,2].map(i=>+F(e.r32(MODEL+0x54+4*i)).toFixed(3)),fa=i=>+F(e.arg(i)).toFixed(3);const pop=(n,f)=>(E)=>{const v=f(E);E.r[4]+=4*n;return v};
 Object.assign(e.hooks,{0xa43509:()=>1,0xa446ad:pop(1,E=>{const t=E.arg(0);return t===id?ATTR:0}),0xa44965:pop(2,E=>E.arg(0)===id&&E.arg(1)===d.kb?1:0),0xaaa62d:pop(1,E=>E.arg(0)),0xaaa816:pop(1,()=>0),0xaaa9c6:pop(1,E=>E.arg(0)),0xaaa4f6:pop(1,E=>E.arg(0)),
  ...Object.fromEntries([0x69b993,0x69be6e,0xe56ee5,0x698da2,0xa44915,0x69b2c1,0x73d5c4,0xa6cba6,0xa6c84e,0x160464c,0x772811,0x7bb01a,0x6c80f8,0xa448c5].map(k=>[k,"run"])),0x14ced01:()=>1,0x6a4ebd:E=>{E.st.push(0);return 0},0x172e900:E=>{E.r[4]-=E.r[0]},0x172e1a6:()=>undefined,0x6d36be:()=>1,0x722348:pop(1,()=>set),0x6a39a3:()=>1,0xc425fd:()=>MODEL,0x1063585:pop(1,()=>0),0xa6c87e:'run',0xa6c8a6:'run',0xa6f3ca:'run',0xa6ce40:'run',0x7bafea:'run',0x7bafd0:'run',0xa7014d:'run',0xa57699:'run',0x737022:'run',0xa6cea2:'run',0x69b5dc:'run',
  0xeb2116:pop(1,E=>E.arg(0)===id?VEC:VEC+4),0x83619f:E=>E.r[1]===VEC&&list.length?0:1,0x836111:pop(1,E=>ENT+20*E.arg(0)),0xeb5276:()=>list.length,0xeb216b:pop(1,()=>list.length?ENT+4:DEF),0xeb21cc:pop(2,E=>{const i=list.findIndex(v=>v[0]===E.arg(1)||v[0]===-1);return i<0?DEF:ENT+20*i+4}),
  0x14deb30:'run',0x14e1611:'run',0x14ddfd3:'run',0x14de43c:'run',0x108b3eb:'run',0x1614998:'run',0x1087100:pop(1,()=>0),0x1087112:()=>0,
  0x14e2d7c:E=>{out.push(['base',light(),fa(3),(E.arg(4)>>>0).toString(16)]);return 0},
  0x6a3b34:pop(8,(E)=>{out.push(['mesh',E.arg(0),(E.arg(1)>>>0).toString(16),fa(2),light(),E.arg(7)]);return 0}),0x6a3ad9:pop(8,E=>{out.push(['body',(E.arg(0)>>>0).toString(16),fa(1),light(),E.arg(7)]);return 0})});
 const a=[OBJ,type,LIGHT,I(1),lv<<3,0,set,0,2,0,0,0,0,0,0,0];if(whole){a[9]=a[10]=-1;e.w32(0x7488a10,I(time));for(const k of [0x166dd9e,0xa44b5f/* variante do conjunto pela classe: 7,406 a 446 */,0xa6ce71,0xa6cce6,0xa6c9d0,0xa6ca34])e.hooks[k]='run';e.hooks[0x6f09dd]=E=>E.r32(E.r[1]);e.hooks[0x73d61c]=E=>{E.st.push(Math.sin(F(E.arg(0))));return 0};let word='';e.hooks[0x6854af]=pop(1,E=>{word='';for(let p=E.arg(0),c;c=E.r8(p);p++)word+=String.fromCharCode(c);return E.r[1]});e.hooks[0x108ccda]=pop(1,()=>MESH.get((SWAP.find(r=>r[1]===type)?.[2].concat('.bmd')??d.model).toLowerCase())?.indexOf(word)??-1);e.hooks[0x623430]=()=>0;e.hooks[0x14e2d7c]='run';const own=(E,o,k)=>{out.push([o,E.arg(k)>>>0,fa2(E,k+1),light(),E.arg(k+2),fa2(E,k+3),E.arg(k+6),k?-1:E.arg(7)]);return 0};e.hooks[0x6a3b34]=pop(8,E=>own(E,E.arg(0),1));e.hooks[0x6a3ad9]=pop(8,E=>own(E,-1,0))}if(whole){/* malha de luz (+0x74, -2 = todas), força (+0xA8) e malha escondida (+0x68): ItemObjectAttribute, 0x014DC9CB */const o=0x38000000;e.hooks[0x1bd9cc1]=()=>5;e.w32(o+0x5c,type);e.push(o);e.run(0x14dc9cb);delete e.hooks[0x1bd9cc1];for(const k of [0x74,0xa8,0x68])e.w32(OBJ+k,e.r32(o+k))}for(let i=a.length;i--;)e.push(a[i]);e.run(0x15791e8);
 return out}

const WAVE = { 44: 1, 48: 2, 240: 3, 1040: 4 }, TINT = { '1,1,1': 0, '0.6,0.36,0.36': 1, '0.3,0.42,0.6': 2, '0.8,0.8,0.8': 3, '0.9,0.9,0.9': 4 }, MESHES = 5;
const full = process.argv[2] === undefined, FILE = path.join(ROOT, 'web/shine.json');
const sets = [], index = new Map(), rows = {}, add = o => { const k = JSON.stringify(o); if (!index.has(k)) { index.set(k, sets.length); sets.push(o); } return index.get(k); };
if (full) for (const d of items.defs.values()) {
  const g = d.id >> 9; if (g > 12 || (g === 12 && d.part !== 7) || !d.model) continue;
  const row = [3, 5, 7, 9, 11, 13].map(lv => {
    const out = layers(d.id, lv, MESHES), base = out.find(o => o[0] === 'base'), tint = base ? TINT[base[1].join()] : 0; if (tint === undefined) throw new Error(`${d.id}+${lv}: cor nova ${base[1]}`);
    const list = out.flatMap(o => { const [flags, mesh, alpha, rgb] = o[0] === 'mesh' ? [o[2], o[1], o[3], o[4]] : o[0] === 'body' ? [o[1], -1, o[2], o[3]] : []; return WAVE[flags] && alpha > 0 && rgb.some(v => v > 0) ? [[WAVE[flags], mesh, ...rgb.map(v => +(v * alpha).toFixed(3))]] : []; });
    // A mesma camada em todas as malhas vira uma só, com malha -1.
    const all = []; for (const l of list) { const same = list.filter(o => o[0] === l[0] && o[2] === l[2] && o[3] === l[3] && o[4] === l[4]); const o = same.length === MESHES ? [l[0], -1, ...l.slice(2)] : l; if (!all.some(a => a.join() === o.join())) all.push(o); }
    return add([tint, ...all]);
  });
  if (row.some(i => sets[i].length > 1 || sets[i][0])) rows[d.id] = row;
}
// Itens de conjunto (Apollo, Hyperion...): uma camada CHROME3 a mais. No instante zero a força é 0,4 da cor (0x015F2788).
const ancient = {}; if (full) { let g = -1; for (const [, s, i] of fs.readFileSync(path.resolve(ROOT, '../MuServer/Data/Items/ItemSetType.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').replace(/<DropRate>[\s\S]*?<\/DropRate>/, '').matchAll(/<Section Index="(\d+)"|<Item Index="(\d+)" TierI="[1-9]/g)) { if (s) { g = +s; continue; } const d = items.defs.get(g * 512 + +i); if (!d?.model || g > 11) continue;
  const o = layers(d.id, 0, 1, 1).find(o => (o[0] === 'mesh' ? o[2] : o[1]) === '840'); if (o) { const [a, c] = o[0] === 'mesh' ? [o[3], o[4]] : [o[2], o[3]]; ancient[d.id] = c.map(v => +(v * a / .4).toFixed(3)); } } }
// Como cada item desenha as próprias malhas (0x014E2D7C, sem nível): [malha ou -1, camada, r, g, b, textura]. Camada 0 é a normal; 10 soma sem luz (malha de luz), 9 soma com a luz do vértice; 1 a 5, os cromos.
// Cor e força pulsam com o relógio do jogo (0x07488A10): fica a média de oito instantes.
function steady(id, bag = 0, type) { const n = MESH.get((SWAP.find(r => r[1] === type)?.[2].concat('.bmd') ?? items.defs.get(id).model).toLowerCase())?.length; if (!n) return [[-1, 2, 1, [1, 1, 1], -1, 1, -1]]; const l = [0, 370, 910, 1330, 2170, 3010, 4550, 7130].map(t => layers(id, 0, n, 0, true, t, bag, type)), a = l[0], mean = f => +(l.reduce((n, o) => n + f(o), 0) / l.length).toFixed(3); return l.some(o => o.length !== a.length) ? a : a.map((r, i) => [r[0], r[1], mean(o => o[i][2]), r[3].map((_, k) => mean(o => o[i][3][k])), r[4], mean(o => o[i][5]), r[6], r[7]]); }
const bagType = id => id >> 9 === 8 ? SWAP.find(r => r[0] === (id & 511))?.[1] : undefined, worn = id => id >> 9 >= 7 && id >> 9 <= 11;
if (process.argv[2] === '_parte') { names(); const o = {}, [i, n] = process.argv.slice(3).map(Number); [...items.defs.values()].filter(d => d.model).forEach((d, k) => { if (k % n === i) o[d.id] = [steady(d.id), worn(d.id) ? steady(d.id, 1, bagType(d.id)) : null]; }); fs.writeFileSync(process.argv[5], JSON.stringify(o)); process.exit(0); }
names(); const meshes = m => MESH.get(m.toLowerCase()) ?? [''];
const raws = Object.assign({}, ...await Promise.all([0, 1, 2, 3, 4, 5, 6, 7].map(i => new Promise((ok, no) => { const f = path.join(os.tmpdir(), `mu-malhas-${process.pid}-${i}.json`); execFile(process.execPath, [fileURLToPath(import.meta.url), '_parte', i, 8, f], e => { if (e) return no(e); const j = JSON.parse(fs.readFileSync(f)); fs.rmSync(f); ok(j); }); }))));
const files = bitmaps(), textures = [''], body = {}, first = new Map(), KIND = { 44: 1, 48: 2, 240: 3, 1040: 4, 840: 5, 46: 1, 80040: 11 }; // 11: a normal vira direto a posição na imagem, que corre 0,3 por segundo (0x01089700 e 0x014F7ABF)
// Fora do corpo (bolsa, lojas, baú e chão) o cliente liga MODEL+0xA5: some a parte do corpo e entram imagens próprias, carregadas em 0x0163C6FB, 0x0163D61A e 0x0163C776.
for (let i = 0; i < 6; i++) { files.set(0x793f + i, `Player/InvenArmorMale${40 + i}.tga`); files.set(0x7948 + i, `Player/InvenPantsMale${40 + i}.tga`); }
for (const [n, f] of [[0x7945, 'LuckyItem/65/InvenArmorMale40_luck'], [0x794e, 'LuckyItem/65/InvenPantsMale40_luck'], [0x7946, 'LuckyItem/70/InvenArmorMale41_luck'], [0x794f, 'LuckyItem/70/InvenPantsMale41_luck']]) files.set(n, `Player/${f}.tga`);
files.set(0x7950, 'Item/Texture/succubus_armor.tga'); files.set(0x7951, 'Item/Texture/succubus_pants2.tga');
const plain = raw => raw.length === 1 && raw[0][0] === -1 && raw[0][1] === 2 && raw[0][4] === -1 && raw[0][6] === -1 && (raw[0][7] ?? -1) === -1 && raw[0][3].every(v => v === 1);
// O corpo inteiro pula as malhas ocultas (0x0108AB80): as de nome fixo e as com H na marca do nome (0x00F3D71F).
const secret = t => /^(master10_center|lightning_4sq|fire_sq)\.jpg$|^s195\.tga$/.test(t) || /_[RHSN]*H[RHSN]*\.[^.]*$/.test(t);
// Camada de cromo pula a pele e as malhas com N na marca (0x01088D9A e 0x01088DBA).
const matte = t => /^(skin_|level|hair_|HQskin|HQlevel|HQhair)/i.test(t) || /_[RHSN]*N[RHSN]*\.[^.]*$/.test(t);
function drawn(raw, id, names) {
  const count = names.length;
  const list = []; for (const [mesh, flags, alpha, rgb, blend, bright, bmp] of raw.flatMap(o => { if (o[0] !== -1) return KIND[(o[1] | 0).toString(16)] && matte(names[o[0]] ?? '') ? [] : [o]; const chrome = KIND[o[1].toString(16)], hide = o[6], own = [...o.slice(1, 6), o[7] ?? -1]; return hide >= 0 && hide < count || o[4] >= 0 && o[4] < count || chrome && names.some(matte) ? names.map((_, i) => [i, ...own]).filter(q => q[0] !== hide && !secret(names[q[0]]) && !(chrome && matte(names[q[0]]))) : [[-1, ...own]]; })) { // no corpo inteiro o quinto número é a malha de luz e o último, a escondida
    const hex = flags.toString(16), sum = flags & 0x40 || blend >= 0 && blend === mesh || blend === -2, wave = KIND[hex]; if (flags & 0x80 || hex.length > 5 && !wave || alpha <= 0 || !sum && flags & 4) continue; // escurecer e cromo por baixo da malha normal ficam de fora
    const file = bmp >= 0x793f ? files.get(bmp) : wave === 11 ? files.get(0x800b) : ''; if (file === undefined) { console.log('sem nome', id, bmp); continue; } if (file && !textures.includes(file)) textures.push(file);
    const kind = !sum ? 0 : wave ?? (flags & 0x40 ? 9 : 10), k = alpha * (kind === 10 ? bright : 1), color = rgb.map(v => +(v * k).toFixed(3)); if (kind && !color.some(v => v > 0)) continue; if (mesh < -1 || mesh >= count) continue; list.push([mesh, kind, ...(kind ? color : [1, 1, 1]), textures.indexOf(file)]);
  }
  return list.filter((o, i) => o[1] || !o[5] || !list.some((q, j) => j > i && !q[1] && (q[0] === o[0] || q[0] < 0))); // normal com imagem emprestada, coberta em seguida pela normal da própria peça
}
for (const d of items.defs.values()) {
  if (!d.model) continue; const [raw] = raws[d.id]; if (plain(raw)) continue; const list = drawn(raw, d.id, meshes(d.model));
  if (list.length && (list.length > 1 || list[0][0] !== -1 || list[0][1])) body[d.id] = list;
}
for (const d of items.defs.values()) if (body[d.id] && !first.has(d.model)) first.set(d.model, d.id); // mesmo modelo, mesma regra: o cliente troca o tipo pelo do item original (0x00AAA4F6)
for (const d of items.defs.values()) if (d.model && !body[d.id] && first.has(d.model)) body[d.id] = body[first.get(d.model)];
const out = full ? { sets, items: rows, ancient, body, textures } : JSON.parse(fs.readFileSync(FILE, 'utf8')); if (!full) Object.assign(out, { body, textures });
const bag = {}, swap = Object.fromEntries(SWAP.map(([i, , f]) => [8 * 512 + i, f + '.bmd']));
for (const d of items.defs.values()) { if (!d.model || !worn(d.id)) continue; const [on, raw] = raws[d.id]; if (!bagType(d.id) && JSON.stringify(raw) === JSON.stringify(on)) continue; bag[d.id] = plain(raw) ? [[-1, 0, 1, 1, 1, 0]] : drawn(raw, d.id, meshes(swap[d.id] ?? d.model)); }
for (const d of items.defs.values()) if (d.model && !bag[d.id] && !swap[d.id]) { const o = [...items.defs.values()].find(o => bag[o.id] && !swap[o.id] && o.model === d.model && o.id >> 9 === d.id >> 9); if (o) bag[d.id] = bag[o.id]; } // o mesmo modelo, a mesma regra (0x00AAA4F6)
Object.assign(out, { bag, swap, textures }); fs.writeFileSync(FILE, JSON.stringify(out)); console.log(Object.keys(bag).length + ' itens com desenho próprio fora do corpo'); console.log(Object.keys(body).length + ' itens com desenho próprio, ' + textures.length + ' texturas'); if (full) console.log(Object.keys(rows).length + ' itens com brilho, ' + sets.length + ' combinações, ' + Object.keys(ancient).length + ' de conjunto');
