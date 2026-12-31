// Kit do personagem novo, montado no painel da administração. Cada classe tem um personagem modelo, e quem nasce com o kit ligado é uma cópia dele. Desligado, começa sem itens e sem zen, como no servidor original (StarterInventory.xml com Enable="0"; mochila vazia no DefaultClassType). O painel e os modelos são NOSSOS.
// ajustes.json: kit = { on, models: { 0..15: o que o modelo tem de diferente do personagem recém-criado } }. Quem edita o modelo é o editor.mjs.
const id = (g, i) => g * 512 + i;
const KEPT = ['level', 'exp', 'points', 'str', 'agi', 'vit', 'ene', 'cmd', 'life', 'mana', 'zen', 'ruud', 'resets', 'items', 'skills'];
// O que as lojas oferecem sem outra regra: equipamentos, asas, acessórios, poções, joias, orbes e pergaminhos. Itens de evento, pentagramas, muuns e núcleos ficam de fora, porque precisam de dados próprios.
const GOODS = new Set([...Array.from({ length: 11 }, (_, i) => id(14, i)), ...[13, 14, 16, 22, 31, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44].map(i => id(14, i)), id(12, 15)]), MOUNTS = new Set([0, 1, 2, 3].map(i => id(13, i)));
export function loadStarter(site, items, classes) {
  const { defs } = items, offered = d => !!d && (d.id < id(12, 0) ? d.part >= 0 && d.part <= 6 : d.part === 7 && d.id >> 9 === 12 || d.id >> 9 === 13 && [9, 10].includes(d.part) || MOUNTS.has(d.id) || GOODS.has(d.id) || !!items.teaches?.(d.id));
  const conf = () => ({ on: false, models: {}, ...site.set.kit });
  // O modelo da classe, solto do que está salvo: só vale depois de keep().
  function model(cls) { const { name, str, agi, vit, ene, cmd, life, mana } = classes[cls]; return { name, cls, level: 1, str, agi, vit, ene, cmd, life, mana, zen: 0, ruud: 0, items: {}, ...structuredClone(conf().models[cls] ?? {}) }; }
  const pick = c => Object.fromEntries(KEPT.filter(k => c[k] !== undefined).map(k => [k, c[k]])), write = o => site.save({ kit: { on: conf().on, models: conf().models, ...o } });
  const keep = c => write({ models: { ...conf().models, [c.cls]: structuredClone(pick(c)) } }), clear = cls => { const { [cls]: _, ...models } = conf().models; write({ models }); }, turn = on => write({ on });
  // Quem já subiu de nível antes de existir mochila ganha só os itens e o zen: os números dele não mudam.
  function dress(c) { c.items = {}; c.zen = 0; c.ruud = 0; const { on, models } = conf(); if (!on || !models[c.cls]) return; const m = pick(model(c.cls)); if (c.level > 1) for (const k of KEPT) if (!['items', 'zen', 'ruud'].includes(k)) delete m[k]; Object.assign(c, m); }
  return { offered, conf, model, keep, clear, turn, dress };
}
