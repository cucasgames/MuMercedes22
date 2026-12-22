// Usa as fórmulas dos scripts Lua do servidor sem copiá-las: traduz para JavaScript só as funções pedidas, e só o que elas usam
// (contas, comparações, se/senão e chamadas entre si). Qualquer outra palavra é recusada.
const WORDS = new Set(['local', 'if', 'then', 'else', 'elseif', 'end', 'return', 'and', 'or', 'not']);
const TOKEN = /\s*(?:(\d+(?:\.\d+)?)|([A-Za-z_]\w*)|(==|~=|<=|>=|[-+*/^<>=(),;.]))/y;

// env: tabelas que os scripts de magia usam (Stats, Formula), com os nossos equivalentes.
export function lua(source, names, env = {}) {
  const text = source.replace(/--.*/g, ''), consts = new Map([...text.matchAll(/^([A-Z][A-Z0-9_]*)\s*=\s*(\d+)\s*$/gm)].map(m => [m[1], +m[2]])), out = {}, parts = [];
  for (const name of names) {
    const f = new RegExp(`^function ${name}\\(([^)]*)\\)([\\s\\S]*?)^end`, 'm').exec(text); if (!f) throw new Error('Função ausente no Lua: ' + name);
    const params = f[1].split(',').map(s => s.trim()).filter(Boolean), known = new Set([...params, ...names, ...consts.keys(), ...Object.keys(env)]); let js = '', field = false, local = false, ret = false; TOKEN.lastIndex = 0; const body = f[2].trimEnd();
    while (TOKEN.lastIndex < body.length) {
      const at = TOKEN.lastIndex, m = TOKEN.exec(body); if (!m) throw new Error(`${name}: trecho não entendido: ${body.slice(at, at + 30)}`); const [all, num, word, op] = m;
      if (ret && (word === 'end' || word === 'else' || word === 'elseif' || op === ';')) { js += ']'; ret = false; }
      if (field) { if (!word) throw new Error(`${name}: campo não entendido no Lua`); js += word + ' '; field = false; continue; }
      if (op === '.') { js = js.trimEnd() + '.'; field = true; continue; }
      if (num) js += num + ' ';
      else if (op) js += { '~=': '!==', '==': '===', '^': '**' }[op] ?? op;
      else if (WORDS.has(word)) { js += { local: ';let ', if: ';if(', then: '){', else: '}else{', elseif: '}else if(', end: '}', return: ';return [', and: '&&', or: '||', not: '!' }[word]; local = word === 'local'; ret ||= word === 'return'; }
      else { if (local) { known.add(word); local = false; } else if (!known.has(word)) throw new Error(`${name}: nome desconhecido no Lua: ${word}`); js += (/\n/.test(/^\s*/.exec(all)[0]) && /^\s*=[^=]/.test(body.slice(TOKEN.lastIndex)) ? ';' : '') + word + ' '; }
    }
    parts.push(`function ${name}(${params}){${js}${ret ? ']' : ''}}`);
  }
  // Função com um só resultado devolve o número; com vários, a lista.
  const made = new Function(...consts.keys(), ...Object.keys(env), `${parts.join('\n').replace(/return \[([^,\]]*)\]/g, 'return ($1)')}\nreturn {${names}};`)(...consts.values(), ...Object.values(env));
  for (const n of names) out[n] = made[n]; return out;
}
