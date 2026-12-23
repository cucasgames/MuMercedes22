// Campo do navegador sobre o jogo, para o que se digita: senha, zen, nome. No original cada um é uma tela própria.
// make: { title, label, type, digits, max, value, also: [outro campo] }; done recebe um texto por campo.
export function field(make, done) {
  shut(); const f = document.createElement('form'), t = document.createElement('p'), list = [make, ...make.also ?? []]; f.id = 'senha'; t.textContent = make.title; f.append(t);
  const inputs = list.map(o => { const i = Object.assign(document.createElement(o.rows ? 'textarea' : 'input'), { maxLength: o.max ?? 20, autocomplete: 'off', placeholder: o.label, value: o.value ?? '' }); if (o.rows) i.rows = o.rows; else i.type = o.type ?? 'text'; if (o.digits) { i.inputMode = 'numeric'; i.oninput = () => { i.value = i.value.replace(/\D/g, ''); }; } i.setAttribute('aria-label', o.label); f.append(i); return i; });
  const ok = Object.assign(document.createElement('button'), { textContent: 'Confirmar' }), no = Object.assign(document.createElement('button'), { type: 'button', textContent: 'Cancelar', onclick: () => f.remove() }); f.append(ok, no);
  f.onsubmit = e => { e.preventDefault(); const v = inputs.map(i => i.value); f.remove(); if (v[0]) done(...v); }; f.onkeydown = e => { e.stopPropagation(); if (e.key === 'Escape') f.remove(); }; f.onkeyup = e => e.stopPropagation(); document.body.append(f); inputs[0].focus();
}
export const shut = () => document.getElementById('senha')?.remove();
