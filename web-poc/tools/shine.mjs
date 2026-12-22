// Brilho dos itens por nível. Executa RenderPartObjectEffect (0x015791E8) do main.exe para cada item e nível e anota as camadas que ele manda desenhar.
// Uso: node tools/shine.mjs   → escreve web/shine.json
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { loadItems } from '../server/items.mjs';
import { openLang } from './lang.mjs';
const { Emu, F, I } = createRequire(import.meta.url)('./x86.cjs'), ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..'), CLIENT = path.resolve(ROOT, '../MuClient');
const items = loadItems(path.resolve(ROOT, '../MuServer/Data'), path.join(CLIENT, 'Data')), ench = new Map(); // cor de cada item: RenderingData\\EnchantEffect.txt
for (const l of openLang(CLIENT).read('renderingdata\\enchanteffect.txt').toString('latin1').split(/\r?\n/)) { const v = l.replace(/\/\/.*/, '').trim().split(/\s+/).map(Number); if (v.length < 6 || v.some(isNaN)) continue; const k = v[0] * 512 + v[1]; if (!ench.has(k)) ench.set(k, []); ench.get(k).push([v[5], v[2] / 255, v[3] / 255, v[4] / 255, (v[6] ?? 100) / 100]); }
// Item fora da tabela (Leather, Pad, Bronze...): a cor padrão só existe com o jogo aberto. Laranja é ESTIMADO, como nos clientes antigos.
const PLAIN = [1, .5, 0];
// Memória de mentira com o que a rotina consulta: o objeto, o modelo, a ficha do item, a luz e a cor.
const OBJ=0x30000000,MODEL=0x31000000,ATTR=0x32000000,LIGHT=0x33000000,VEC=0x34000000,ENT=0x35000000,DEF=0x36000000;
function layers(id,lv,meshes,set=0){const e=new Emu(),d=items.defs.get(id),out=[],type=id+0xaed,list=ench.get(id)??[];e.r[4]=0x20000000;
 for(let i=0;i<3;i++)e.w32(LIGHT+4*i,I(1));e.w8(MODEL+0x24,meshes);e.w8(ATTR+0x250,d.ka);e.w8(ATTR+0x251,d.kb);
 e.w32(OBJ+0x5c,type);e.w32(OBJ+0x74,-1);e.w32(OBJ+0xdc,I(1));e.w8(OBJ+0x44,1);e.w8(OBJ+6,1);
 list.forEach((v,i)=>{e.w32(ENT+i*20,v[0]);for(let k=1;k<5;k++)e.w32(ENT+i*20+k*4,I(v[k]))});PLAIN.forEach((v,i)=>e.w32(DEF+4*i,I(v)));
 const G=0x37000000;e.w32(0x20d23d4,G);e.w32(G+0x2c,5);const light=()=>[0,1,2].map(i=>+F(e.r32(MODEL+0x54+4*i)).toFixed(3)),fa=i=>+F(e.arg(i)).toFixed(3);const pop=(n,f)=>(E)=>{const v=f(E);E.r[4]+=4*n;return v};
 Object.assign(e.hooks,{0xa43509:()=>1,0xa446ad:pop(1,E=>{const t=E.arg(0);return t===id?ATTR:0}),0xa44965:pop(2,E=>E.arg(0)===id&&E.arg(1)===d.kb?1:0),0xaaa62d:pop(1,E=>E.arg(0)),0xaaa816:pop(1,()=>0),0xaaa9c6:pop(1,E=>E.arg(0)),0xaaa4f6:pop(1,E=>E.arg(0)),
  ...Object.fromEntries([0x69b993,0x69be6e,0xe56ee5,0x698da2,0xa44915,0x69b2c1,0x73d5c4,0xa6cba6,0xa6c84e,0x160464c,0x772811,0x7bb01a,0x6c80f8,0xa448c5].map(k=>[k,"run"])),0x14ced01:()=>1,0x6a4ebd:E=>{E.st.push(0);return 0},0x172e900:E=>{E.r[4]-=E.r[0]},0x172e1a6:()=>undefined,0x6d36be:()=>1,0x722348:pop(1,()=>set),0x6a39a3:()=>1,0xc425fd:()=>MODEL,0x1063585:pop(1,()=>0),0xa6c87e:'run',0xa6c8a6:'run',0xa6f3ca:'run',0xa6ce40:'run',0x7bafea:'run',0x7bafd0:'run',0xa7014d:'run',0xa57699:'run',0x737022:'run',0xa6cea2:'run',0x69b5dc:'run',
  0xeb2116:pop(1,E=>E.arg(0)===id?VEC:VEC+4),0x83619f:E=>E.r[1]===VEC&&list.length?0:1,0x836111:pop(1,E=>ENT+20*E.arg(0)),0xeb5276:()=>list.length,0xeb216b:pop(1,()=>list.length?ENT+4:DEF),0xeb21cc:pop(2,E=>{const i=list.findIndex(v=>v[0]===E.arg(1)||v[0]===-1);return i<0?DEF:ENT+20*i+4}),
  0x14deb30:'run',0x14e1611:'run',0x14ddfd3:'run',0x14de43c:'run',0x108b3eb:'run',0x1614998:'run',0x1087100:pop(1,()=>0),0x1087112:()=>0,
  0x14e2d7c:E=>{out.push(['base',light(),fa(3),(E.arg(4)>>>0).toString(16)]);return 0},
  0x6a3b34:pop(8,(E)=>{out.push(['mesh',E.arg(0),(E.arg(1)>>>0).toString(16),fa(2),light(),E.arg(7)]);return 0}),0x6a3ad9:pop(8,E=>{out.push(['body',(E.arg(0)>>>0).toString(16),fa(1),light(),E.arg(7)]);return 0})});
 const a=[OBJ,type,LIGHT,I(1),lv<<3,0,set,0,2,0,0,0,0,0,0,0];for(let i=a.length;i--;)e.push(a[i]);e.run(0x15791e8);
 return out}

const WAVE = { 44: 1, 48: 2, 240: 3, 1040: 4 }, TINT = { '1,1,1': 0, '0.6,0.36,0.36': 1, '0.3,0.42,0.6': 2, '0.8,0.8,0.8': 3, '0.9,0.9,0.9': 4 }, MESHES = 5;
const sets = [], index = new Map(), rows = {}, add = o => { const k = JSON.stringify(o); if (!index.has(k)) { index.set(k, sets.length); sets.push(o); } return index.get(k); };
for (const d of items.defs.values()) {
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
const ancient = {}; { let g = -1; for (const [, s, i] of fs.readFileSync(path.resolve(ROOT, '../MuServer/Data/Items/ItemSetType.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').replace(/<DropRate>[\s\S]*?<\/DropRate>/, '').matchAll(/<Section Index="(\d+)"|<Item Index="(\d+)" TierI="[1-9]/g)) { if (s) { g = +s; continue; } const d = items.defs.get(g * 512 + +i); if (!d?.model || g > 11) continue;
  const o = layers(d.id, 0, 1, 1).find(o => (o[0] === 'mesh' ? o[2] : o[1]) === '840'); if (o) { const [a, c] = o[0] === 'mesh' ? [o[3], o[4]] : [o[2], o[3]]; ancient[d.id] = c.map(v => +(v * a / .4).toFixed(3)); } } }
fs.writeFileSync(path.join(ROOT, 'web/shine.json'), JSON.stringify({ sets, items: rows, ancient })); console.log(Object.keys(rows).length + ' itens com brilho, ' + sets.length + ' combinações, ' + Object.keys(ancient).length + ' de conjunto');
