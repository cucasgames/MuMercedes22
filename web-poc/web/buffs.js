// Barra de ajudas e males: a tela bufflist do cliente, com os números de BuffEffectManager.xml, que são os mesmos dos ícones.
import { get } from './avm1.js';
export function buffBar({ S, send }) {
  const tip = Object.assign(document.createElement('div'), { className: 'magia-dica', hidden: true }); document.body.append(tip); let list = new Map(), shown = null;
  const left = b => { if (b.until === null) return ''; const s = Math.max(0, Math.ceil((b.until - performance.now()) / 1000)); return `\nResta ${s >= 60 ? `${Math.floor(s / 60)} min ` : ''}${s % 60} s`; };
  const draw = () => { const b = shown && list.get(shown.n); tip.hidden = !b; if (!b) return; tip.textContent = `${b.name}\n${b.text}${left(b)}`; Object.assign(tip.style, { left: Math.min(shown.x, innerWidth - 200) + 'px', top: shown.y + 6 + 'px', bottom: 'auto' }); };
  const clock = setInterval(draw, 500);
  return {
    list: () => list,
    packet(o) {
      if (o.k !== 'buffs') return false; const now = new Map(o.l.map(([n, bad, secs, name, text]) => [n, { bad: !!bad, until: secs < 0 ? null : performance.now() + secs * 1000, name, text }]));
      for (const [n, b] of list) if (!now.has(n)) send('bufflist', 'removeBuff', { BuffType: n, isDebuff: b.bad }); for (const [n, b] of now) if (!list.has(n)) send('bufflist', 'addBuff', { BuffType: n, isDebuff: b.bad, isCashBuff: false, BuffDetailType: 0, Count: 1 }); list = now; draw(); return true;
    },
    external(key, cmd, arg) {
      if (key !== 'bufflist') return false; if (cmd === 'onTooltip') { shown = { n: get(arg, 'BuffType'), x: get(arg, 'x') * S.fit - S.pan[0], y: get(arg, 'y') * S.fit - S.pan[1] }; draw(); } else if (cmd === 'offTooltip') { shown = null; draw(); } else if (cmd === 'clickBuffBundle') send('bufflist', 'onoffBuffBundle'); else if (cmd === 'clickDeBuffBundle') send('bufflist', 'onoffDeBuffBundle'); return true;
    },
    close() { clearInterval(clock); tip.remove(); },
  };
}
