// Números da dica do item que o cliente mostra e saem de conta: caso a caso em 0x00CAA5EF (unpacked_main.exe). As contas são as mesmas do combate.
const id = (g, i) => g * 512 + i, int = Math.trunc;
const RESIST = { [id(13, 8)]: 'gelo', [id(13, 25)]: 'gelo', [id(13, 9)]: 'veneno', [id(13, 12)]: 'raio', [id(13, 13)]: 'fogo', [id(13, 21)]: 'fogo', [id(13, 22)]: 'terra', [id(13, 23)]: 'vento', [id(13, 26)]: 'vento', [id(13, 27)]: 'água' };
const GUARD = { [id(13, 171)]: 'Chance de resistir a ignorar defesa', [id(13, 172)]: 'Chance de resistir a ignorar SD', [id(13, 173)]: 'Chance de resistir a dano dobrado', [id(13, 175)]: 'Chance de resistir a dano excelente', [id(13, 176)]: 'Chance de resistir a dano crítico' };
const FRUITS = new Set([54, 55, 56, 57, 58].map(i => id(13, i)));
export const MAGE_ARMS = new Set([78, 84, 89, 90, 114, 115, 124]); // armas em que o dano da ficha é mágico: linha 1231 do itemtooltip.bmd
export function loadFacts({ items, formula, wings, wingPower, might, worldly = () => null }) {
  return (it, who) => {
    const d = items.defs.get(it.id), out = [], add = t => out.push(['w', t]); if (!d) return out; const b = items.base(it);
    if (b.rate > 0) add(`Taxa de acerto: ${b.rate}`);
    if (b.pow || b.curse) { const n = int((b.pow || b.curse) / 2) + (d.kb === 6 ? 0 : it.lv * 2); add(`${d.kb === 6 ? 'Dano do Dark Spirit' : b.curse ? 'Maldição' : 'Dano mágico'}: +${n}%`); } // o cetro não soma o nível: 0x00A3CFC8
    const m = might(it); if (m) add(`Poder de combate: ${m}%`);
    if (d.edef > 0 && [27, 48].includes(d.ka)) add(`Defesa elemental: ${d.edef + it.lv}`);
    if (d.ka === 6 || d.kb === 120) { const cls = who?.cls !== undefined && d.classes[who.cls] ? who.cls : Math.max(0, d.classes.findIndex(Boolean)), own = wingPower({ id: it.id, lv: it.lv, kb: d.kb }, cls), more = wings.Wings_CalcIncAttack(it.id, it.lv, d.kb), less = wings.Wings_CalcAbsorb(it.id, it.lv, d.kb, 0); if (own) add(`Dano, dano mágico e maldição: +${own}`); if (more) add(`Dano: +${more}%`); if (less) add(`Absorve ${less}% do dano recebido`); }
    if (RESIST[it.id]) add(`Resistência a ${RESIST[it.id]}: ${it.lv + 1}`); if (GUARD[it.id]) add(`${GUARD[it.id]}: ${it.lv + (it.exc ? 3 : 1)}%`); if (FRUITS.has(it.id)) add(`Pontos devolvidos: ${it.dur * 10}`);
    if ([18, 47].includes(d.ka) && d.kb === 15 && d.classes[1] && !d.classes[4]) add(`Dano recebido: -${formula('Character', 17, it.lv, it.lv).toFixed(1)} x defesa do escudo`); if ([18, 47].includes(d.ka) && d.kb === 15 && d.classes[4]) { add(`Defesa do Dark Horse: +${formula('Character', 52, it.lv, it.lv, d.drop).toFixed(1)}%`); add(`Defesa elemental do Dark Horse: +${formula('Character', 53, it.lv, it.lv, d.drop).toFixed(1)}%`); }
    const hit = worldly(it); if (hit) add(`Dano da magia: ${hit} ~ ${hit + int(hit * .5)}`); return out;
  };
}
