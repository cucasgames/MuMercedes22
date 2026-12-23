// Castle Siege na página: o porteiro da zona de caça (NpcGateKeeper), o relógio do cerco e o registro da coroa. As conversas do castelo usam a tela NpcQuestProgress, em journal.js: no cliente original elas são janelas antigas, sem arquivo de tela. As regras são todas do servidor.
import { get, set } from './avm1.js';
import { screen } from './screen.js';
export function siege({ cli, S, system, clock, diary }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), number = v => v.toLocaleString('pt-BR'); let now = null, gate = null, end = 0, crown = false, filling = false;
  const win = screen({ S, file: 'NpcGateKeeper', id: null, z: 957 });
  function fill() {
    const g = gate; if (!g || !win.on) return; filling = true; const boss = g.who === 3, fee = g.who === 1 ? g.fee : 0;
    win.send('InitText', 'Porteiro', 'Acesso', boss ? 'Marque para abrir a zona de caça a quem não é da aliança dona do castelo.' : g.who === 2 ? 'A sua guilda é da aliança dona do castelo: a entrada é livre.' : g.open ? 'A zona de caça está aberta.' : 'A zona de caça está fechada para quem não é da aliança dona do castelo.', 'Aberta a todos', 'Entrada', 'Preço', 'Definir', 'Entrar');
    win.send('SetEnterZenInfo', boss ? `De 0 a ${number(g.max)} de zen, em passos de ${number(g.step)}. O valor vai para o cofre do castelo.` : fee ? `A entrada custa ${number(fee)} de zen.` : 'A entrada não custa nada.', g.step); win.send('SetEnterFeeZen', 0, g.fee);
    const m = get(win.frame.o, 'mcGateKeeper'), box = get(m, 'cbEnterCheck'); if (box) { set(box, 'label', 'Aberta a todos'); set(box, 'selected', g.open); set(box, 'disabled', !boss); } for (const k of ['opZen', 'btnSetConfirm']) { const o = get(m, k); if (o) set(o, 'disabled', !boss); } filling = false;
  }
  const show = () => { const ms = end - performance.now(); if (now?.on && ms > 0) clock({ k: 'timer', title: now.side ? `Cerco: ${now.name}` : 'Cerco ao castelo', ms }); else clock({ k: 'over' }); };
  return {
    win, get now() { return now; }, get gate() { return gate; }, get crown() { return crown; },
    packet(d) {
      if (d.k === 'castle') { diary().castle(d); return true; }
      if (d.k === 'poses') { for (const o of d.l) cli.m._poc_rest(...o); return true; }
      if (d.k === 'gatekeeper') { if (d.shut) { win.show(false); return true; } gate = d; win.open().then(fill).catch(e => { console.error(e); system('A tela do porteiro não abriu.'); }); return true; }
      if (d.k === 'siege') { const was = now?.on; if (d.on !== undefined && !!d.on !== !!was) cli.siegeScene(!!d.on); if (d.on === undefined) { if (now) now.dead = d.dead; return true; } if (!d.on) { now = null; if (was) { crown = false; clock({ k: 'over' }); } return true; } now = d; end = performance.now() + d.ms; if (!crown) show(); return true; }
      if (d.k === 'crown') { crown = d.state === 0; if (crown) { clock({ k: 'timer', title: 'Registro da coroa', ms: d.ms }); system('Registrando a coroa. Não saia do lugar.'); } else { system(d.state === 1 ? 'Coroa registrada!' : 'O registro da coroa parou.'); show(); } return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return win.born(a[0]); if (filling) return true; if (!win.on || !win.inside()) return false;
      if (name === 'OnClickcbEnterCheck') { ask({ k: 'gatekeeper', set: true, open: !!a[0] }); return true; } if (name === 'OnClickbtnSetConfirm') { ask({ k: 'gatekeeper', set: true, fee: Number(a[0]) * gate.step }); return true; }
      if (/btnEnter$/i.test(name)) { ask({ k: 'gatekeeper', enter: true }); return true; } if (/btnClose$|^CloseWindow$/i.test(name) || a[0] === 'CloseWindow') { win.show(false); return true; } return false;
    },
    close() { if (!win.on) return false; win.show(false); return true; }, hide() { win.show(false); if (now) cli.siegeScene(false); now = null; crown = false; }, tick() { if (win.on) win.fit(); },
  };
}
