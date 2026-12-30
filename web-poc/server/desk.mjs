// Página de conversa com botões (a tela dos NPCs do castelo). own: quem responde é o próprio botão, e ela se fecha quando a pessoa se afasta (acheron.mjs).
export function page(send, p, m, head, title, text, l) { p.desk = { m, own: true, l: l.map(o => o[1]) }; send(p, { k: 'castle', head, title, text, l: l.map(o => o[0]) }); }
