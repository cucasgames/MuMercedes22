// Números do HUD calculados com as fórmulas do servidor, lidas dos próprios arquivos dele: mudar lá muda aqui.
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, total } from '../web/rules.js';
import { lua } from './lua.mjs';
import { loadTree } from './tree.mjs';
const ORDER = ['WIZARD', 'KNIGHT', 'ELF', 'GLADIATOR', 'DARKLORD', 'SUMMONER', 'RAGEFIGHTER', 'GROWLANCER', 'RUNEWIZARD', 'SLAYER', 'GUNCRUSHER', 'LIGHTWIZARD', 'LEMURIAMAGE', 'ILLUSIONKNIGHT', 'ALCHEMIST', 'CRUSADER'];
const PREFIX = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'], VARS = ['Strength', 'Dexterity', 'Vitality', 'Energy', 'Leadership', 'Level'];

// Experiência que cada nível mestre pede: a diferença entre dois lugares da tabela (gObjNextMLExpCal). A conta do ExpCalc.lua é a mesma do FormulaData.xml.
export function masterTable(dataDir) {
  const f = lua(fs.readFileSync(path.join(dataDir, 'Scripts/Misc/ExpCalc.lua'), 'latin1'), ['SetExpTable_Master']).SetExpTable_Master, at = n => n < 1 ? 0 : Math.trunc(f(n, 400)); return ml => at(ml + 1) - at(ml);
}

export function loadStatus(dataDir) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1'), calc = read('Scripts/Character/CalcCharacter.lua'), ini = read('CalcCharacter.ini');
  // Só aceita contas com números e os atributos: nada além disso do arquivo Lua é executado.
  const formula = (text, where) => { if (!text || /[^\d\s.+*/()A-Za-z-]/.test(text) || (text.match(/[A-Za-z]+/g) ?? []).some(w => !VARS.includes(w))) throw new Error('Fórmula não entendida: ' + where); return new Function(...VARS, `return ${text};`); };
  // function Nome(...) com um ramo por classe; dentro de um ramo, o último valor é o caso sem magia de reforço.
  const perClass = (name, out) => {
    const body = new RegExp(`function ${name}\\([\\s\\S]*?\\nend`).exec(calc)?.[0] ?? '';
    return ORDER.map(c => { const part = body.split(new RegExp(`Class == CLASS_${c}\\)`))[1]?.split(/elseif\s*\(Class ==/)[0] ?? ''; return formula([...part.matchAll(new RegExp(`\\b${out} = (.+)`, 'g'))].at(-1)?.[1].replace(/--.*/, '').trim(), `${name} ${c}`); });
  };
  const ag = perClass('CalcAbilityGauge', 'AG'), defense = perClass('CalcDefense', 'Defense');
  const constant = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(ini); if (!m) throw new Error('Falta no CalcCharacter.ini: ' + k); return +m[1]; };
  const A = PREFIX.map(p => constant(p + 'ShieldGageConstA')), B = PREFIX.map(p => constant(p + 'ShieldGageConstB'));
  const table = /function SetExpTable_Normal\(Level\)([\s\S]*?)\nend/.exec(read('Scripts/Misc/ExpCalc.lua'))?.[1] ?? '', num = s => formula(s?.replace(/;/g, '').trim(), 'SetExpTable_Normal');
  const base = num(/local Exp = (.+)/.exec(table)?.[1]), high = num(/Exp = Exp \+ (.+)/.exec(table)?.[1]), limit = +/Level > (\d+)/.exec(table)[1];
  const exp = L => L < 1 ? 0 : base(0, 0, 0, 0, 0, L) + (L > limit ? high(0, 0, 0, 0, 0, L) : 0);

  const master = masterTable(dataDir), tree = loadTree(dataDir);
  const tags = [...read('Map/MiniMap.xml').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Tag ([^>]*)\/>/g)].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], a[2]])));
  // Os mesmos dois grupos de SendNPCInfo.cpp: portais (0) e NPCs (1). SyncType 2 só aparece com o NPC no mapa.
  const marks = (map, present) => tags.filter(t => +t.MapNumber === map && (!t.NPCIndex || t.SyncType === '1' || (t.SyncType === '2' && present(+t.NPCIndex)))).map(t => { const live = t.SyncType === '2' && present(+t.NPCIndex); return { type: t.NPCIndex ? 1 : 0, key: +t.Id, state: +(t.DisplayType ?? 1), text: t.Name, x: live ? live.x : +t.X, y: live ? live.y : +t.Y }; });

  // Sem item nem magia: AG e defesa cortam a fração e a defesa cai pela metade (ObjCalCharacter.cpp); o SD é CalcShieldPoint.
  const status = c => {
    const t = tree.sum(c) ?? {}, full = tree.top(c); c = tree.grown(c);
    const v = [c.str, c.agi, c.vit, c.ene, c.cmd, c.level], def = Math.trunc(Math.trunc(defense[c.cls](...v)) * 10 / 20), sum = c.str + c.agi + c.vit + c.ene + (c.cls === 4 ? c.cmd : 0);
    const sd = Math.trunc(sum * A[c.cls] / 10) + Math.trunc(total(c) ** 2 / B[c.cls]) + def + Math.trunc(t.sd ?? 0);
    return { name: c.name, cls: c.cls, level: total(c), evo: evoOf(c), life: full.life, hp: c.hp > 0 ? Math.min(c.hp, full.life) : full.life, points: c.points ?? 0, mana: full.mana, mp: c.hp === 0 ? full.mana : Math.min(c.mp ?? full.mana, full.mana), shield: c.hp === 0 ? sd : Math.min(c.shield ?? sd, sd), ag: (a => a + Math.trunc(a * (t.agPct ?? 0) / 100))(Math.trunc(ag[c.cls](...v))) + Math.trunc(t.ag ?? 0), sd, ...(evoOf(c) >= 3 && c.level >= 400 ? { exp: c.mexp ?? 0, prevExp: 0, nextExp: master(c.ml ?? 0) } : { exp: c.exp ?? 0, prevExp: exp(c.level - 1), nextExp: exp(c.level) }) };
  };
  // Topo de cada medidor.
  const tops = c => { const s = status(c); return { life: s.life, mana: s.mana, sd: s.sd }; };
  return { status, tops, marks, exp };
}
