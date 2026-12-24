// Uma janela GFx do cliente, buscada só na primeira vez. id é o nome que a tela dá a si mesma em UIInit; nulo quando ela não tem nome: vale então o clipe de dentro.
import { call, get, lift, path } from './avm1.js';
export function screen({ S, file, id, z, align = 9, ready }) {
  const taken = S.layers ??= new Set(); while (taken.has(z)) z += .01; taken.add(z); // duas janelas na mesma camada: a segunda apagaria a primeira
  const win = S.blank(S.root, 'janela-' + file, z); let wake; const born = new Promise(r => { wake = r; }); let loading = null, frame = null, on = false, size = '';
  const w = {
    id, get on() { return on; }, get frame() { return frame; }, win, get left() { return win.x; }, set left(v) { win.x = v; win.fit(); },
    send: (f, ...a) => frame && call(get(frame.o, f), frame.o, ...a.map(lift)), at: name => { const o = path(name, frame.o); return o && [...S.live].find(c => c.o === o); }, inside: () => on && S.inside(win, win.world(), ...S.mouse),
    load: () => loading ??= (async () => { await S.load(file, win, null); await born; id = w.id; const o = path(id, win.o); if (!o) throw new Error('tela sem ' + id); frame = [...S.live].find(c => c.o === o); S.root.o[id] = o; win.o._visible = false; w.send('SetAlign', align); w.send('SetVisible', false); ready?.(w); })().catch(e => { loading = null; throw e; }),
    show(v = true) { if (on === v || !frame) return; on = v; if (v) { size = ''; w.fit(); } win.o._visible = v; w.send('SetVisible', v); S.move(...S.mouse); },
    fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return false; size = k; w.send('SetScale', S.h < 768 ? 83 : 100); w.send('SetWindowSize', S.w, S.h); return true; },
    born: key => { if (w.id === null && loading && [...S.live].some(c => c.parent === win && String(c.o._name) === String(key))) w.id = key; return w.id !== null && key === w.id && (wake(), true); }, open: () => w.load().then(() => w.show()),
  }; return w;
}
// Pergunta de sim ou não na caixa original do cliente.
export const question = (popup, title, msg, done) => call(get(popup, 'addPopup'), popup, lift({ type: 'YesNo', datas: { title, msg: msg.replace(/ *<br> */gi, '\n') }, callbackFunName: 'answer', callbackMovie: { answer: d => done(get(d, 'result') === 'Yes') } }));
