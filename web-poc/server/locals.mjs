// Conversas curtas de NpcTalk.cpp: Lahap e Raul (caixa elemental), Julia (Mercado de Loren), Titus (assistir a duelos) e o quadro de lojas.
import { page as sheet } from './desk.mjs';
const id = (g, i) => g * 512 + i, SYMBOLS = [346, 347, 348, 349, 350].map(i => id(14, i)), BOX = id(14, 351), SLOTS = 32, MARKET = 79, TO_MARKET = 44;
const LAHAP = 256, RAUL = 546, JULIA = 547, TITUS = 479, BOARD = 651;
export function loadLocals({ items, tell, send, save, purse, go, home, stores, pvp, busy }) {
  const name = i => items.defs.get(i).name, bye = p => { p.desk = null; send(p, { k: 'castle', shut: true }); };
  const page = (p, n, head, title, text, l) => sheet(send, p, n, head, title, text, l);
  // CGReqElementalBoxMix: um de cada símbolo por caixa, tantas quantas derem e couberem no inventário de evento. Vale a primeira pilha de cada símbolo.
  function symbols(p) { const l = p.char.pocket ?? {}, at = SYMBOLS.map(s => Object.keys(l).find(k => l[k].id === s)), free = SLOTS - Object.keys(l).length; return { l, at, free, n: Math.min(free, ...at.map(k => k === undefined ? 0 : l[k].dur)) }; }
  function lahap(p, n) {
    const { l, at } = symbols(p); page(p, n, 'Mistura', n.type - 256 === LAHAP ? 'Lahap' : 'Raul, o joalheiro', `Um símbolo de cada elemento vira uma ${name(BOX)}. Você tem: ${SYMBOLS.map((s, i) => `${name(s)} ${at[i] === undefined ? 0 : l[at[i]].dur}`).join(', ')}.`, [['Juntar os símbolos', () => { mix(p); lahap(p, n); }]]);
  }
  function mix(p) {
    const { l, at, free, n } = symbols(p); if (free <= 0) return tell(p, 'Não há espaço no inventário de evento.'); if (n < 1) return tell(p, 'Falta pelo menos um símbolo de algum elemento.');
    for (const k of at) if ((l[k].dur -= n) < 1) delete l[k]; for (let i = 0; i < n; i++) items.put(p.char, { id: BOX, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }); save(); purse(p); tell(p, `Você recebeu ${n} ${name(BOX)}. Está no Inventário de evento.`);
  }
  // NOSSO: na ida, o mesmo preço e nível da janela de viagem (MoveReq.xml, 44); a volta é grátis. A resposta à janela 0x25 não está no código que temos.
  const julia = (p, n) => p.zone.n === MARKET ? page(p, n, 'Viagem', 'Julia', 'Quer voltar para Lorencia?', [['Voltar para Lorencia', () => { bye(p); home(p); }]]) : page(p, n, 'Viagem', 'Julia', 'Quer ir ao Mercado de Loren? O preço é o da janela de viagem.', [['Ir ao Mercado de Loren', () => { bye(p); go(p, TO_MARKET); }]]);
  // CNewPVP::SendChannelList e JoinChannel.
  const titus = (p, n) => page(p, n, 'Arena', 'Titus', 'Escolha o duelo que você quer assistir.', pvp.arenas.map(a => [a.busy ? `Arena ${a.n + 1}: ${a.busy.who[0].name} contra ${a.busy.who[1].name}` : `Arena ${a.n + 1}: livre`, () => { const why = busy(p) ? 'Termine o que está fazendo primeiro.' : pvp.watch(p, a.n); if (why) return tell(p, why); bye(p); }]));
  const all = { [LAHAP]: lahap, [RAUL]: lahap, [JULIA]: julia, [TITUS]: titus, [BOARD]: stores };
  return { talk(p, n) { const f = all[n.type - 256]; if (!f) return false; f(p, n); return true; }, mix };
}
