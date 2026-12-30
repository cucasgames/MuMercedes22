// As chaves dos eventos no painel da administração. Desligado: nada começa pelo horário e ninguém entra; o que já começou vai até o fim. NOSSO: o original liga e desliga nos arquivos.
export const EVENTS = {
  bc: 'Blood Castle', ds: 'Devil Square', cc: 'Chaos Castle', dg: 'Doppelganger', it: 'Illusion Temple', ig: 'Fortaleza Imperial', grupo: 'Chefe em grupo', tormented: 'Tormented Square', torneio: 'Torneio do Tormented Square', survival: 'Chaos Castle Survival', labirinto: 'Labirinto das Dimensões',
  ouro: 'Invasão Dourada', dragao: 'Dragão Vermelho', rei: 'Rei Esqueleto', mago: 'Mago Branco', medusa: 'Medusa', loren: 'Ataque a Loren Deep', crywolf: 'Crywolf', acheron: 'Guardião de Acheron', arca: 'Arca Battle', cerco: 'Cerco ao castelo', soccer: 'Battle Soccer', palavras: 'Scramble Words', minigames: 'Minigames (cartas, bombas, bingo e bolas)',
  reset: 'Reset de personagem (comando /reset e botão no painel F1)',
  cereja: 'Festival das cerejeiras', bordo: 'Festival do bordo', natal: 'Vila do Papai Noel',
  cmdeventos: 'Comando /eventinfo (próximos eventos)', cmdpresente: 'Comando /xmasgift (presente para VIP, 100 WCoin)', cmdzen: 'Comando /buyzen (1 milhão de zen por 100 WCoin)', cmdruud: 'Comando /buyruud (1 milhão de Ruud por 100 Goblin Points)',
};
export const KEY = { 0: 'cc', 1: 'bc', 2: 'ds', 3: 'dg', 4: 'it' }; // número do evento na janela de entrada
// Escolha da pessoa dona do servidor: a maioria começa desligada e é ligada no painel quando for a hora. Quais ficam ligados de início: NOSSO.
export const STAY = ['bc', 'ds', 'cc', 'ouro', 'cmdeventos'], OFF = Object.keys(EVENTS).filter(k => !STAY.includes(k));

// off: os que ficam desligados enquanto ninguém mexeu na chave deles.
export function loadSwitches(site, off = []) {
  const live = k => site.set.events?.[k] ?? !off.includes(k);
  return { live, set(k, on) { site.save({ events: { ...site.set.events, [k]: on } }); }, all: () => Object.keys(EVENTS).map(k => ({ k, name: EVENTS[k], on: live(k) })) };
}
