// Desenhos dos itens, feitos pelo mesmo programa do jogo. Carrega na primeira vez; sem ele, fica o nome no lugar.
export const CELL = 36, KINDS = [['', 'Tudo'], ['armaduras', 'Armaduras'], ['armas', 'Armas'], ['escudos', 'Escudos'], ['asas', 'Asas e capas'], ['joias', 'Anéis e colares'], ['magias', 'Magias'], ['montarias', 'Montarias e mascotes'], ['missao', 'Itens de missão'], ['entradas', 'Entradas de evento e materiais'], ['consumo', 'Poções e joias']];
let art = null; const drawn = new Map();
export function painter({ el, say }) {
  const maker = () => art ??= (() => { const pen = el('canvas', { id: 'desenhista', width: 64, height: 64 }); document.body.append(pen); return import('/client.js').then(m => m.boot(pen, [], 0)).catch(e => { console.error(e); say('Os desenhos dos itens não abriram; aparecem os nomes.', true); return null; }); })();
  return function picture(o, k = 1) {
    const w = o.w * CELL * k, h = o.h * CELL * k, c = el('canvas', { className: 'foto' }), name = el('span', { textContent: o.name }), box = el('div', { className: 'peca' }, name, c); box.style.width = w + 'px'; box.style.height = h + 'px';
    const key = [o.id, o.lv, w].join(), put = im => { c.width = im.width; c.height = im.height; c.getContext('2d').putImageData(im, 0, 0); name.hidden = true; }; if (drawn.has(key)) put(drawn.get(key));
    else maker().then(async cli => { if (!cli) return; const im = cli.icon(await cli.good(o, o.cls), o, w, h, 0, Math.min(2, devicePixelRatio || 1)); drawn.set(key, im); put(im); }).catch(() => {}); return box;
  };
}
