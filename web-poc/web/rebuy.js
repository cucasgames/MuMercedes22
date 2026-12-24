// Recompra no NPC: a tela original RebuyList. Textos 4485 a 4490 do cliente, em português.
import { question, screen } from './screen.js';
const SOON = 3600; // abaixo de uma hora a linha muda de cor: ESTIMADO
export function rebuy({ cli, S, system, popup }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'rebuy', ...o })), (p, n) => cli.m._poc_send(p, n)); let data = null, last = 0;
  const w = screen({ S, file: 'RebuyList', id: 'g_mcRebuyList', z: 999.4, ready: w => w.send('InitText', 'Cancelar a venda', 'Tempo', 'Item', 'Qtd.') });
  const fill = () => { w.send('PopTileList'); for (const o of data.l) w.send('InputTileList', o.n, o.it.name + (o.it.lv ? ` +${o.it.lv}` : ''), o.q, o.secs, SOON); last = performance.now(); };
  function close() { if (!w.on) return false; w.show(false); ask({ op: 'close' }); return true; }
  return {
    w, get open() { return w.on; }, get data() { return data; }, close, hide() { if (w.on) w.show(false); data = null; }, toggle() { if (!close()) ask({ op: 'open' }); },
    pick(n) { const o = data?.l.find(o => o.n === Number(n)); if (o) question(popup(), 'Cancelar a venda', `Recomprar por ${o.price.toLocaleString('pt-BR')} de zen?`, yes => { if (yes) ask({ op: 'buy', n: o.n }); }); },
    packet(d) { if (d.k !== 'rebuy') return false; data = d; if (d.open) w.open().then(fill).catch(e => { console.error(e); system('A tela não abriu.'); }); else if (w.on) fill(); return true; },
    external(name, ...a) { if (name === 'UIInit') return w.born(a[0]); if (!w.on || !w.inside()) return false; if (name === 'requestSlotInfo') { this.pick(a[0]); return true; } if (name === 'CloseWindow') return close(); return false; },
    tick() { if (!w.on) return; w.fit(); if (performance.now() - last > 30000) { last = performance.now(); w.send('OnReBuyListCheck'); } },
  };
}
