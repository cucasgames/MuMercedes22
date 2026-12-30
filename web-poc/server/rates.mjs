// Taxas do servidor: começam com as do precos.json e, mexidas no painel da administração (ajustes.json: rates), valem na hora. Os arquivos do servidor original não mudam.
import fs from 'node:fs';
// chave: menor, maior e o nome que aparece na recusa.
export const LIMITS = { xp: [1, 1000, 'Experiência dos monstros'], zen: [1, 1000, 'Zen dos monstros'], itens: [1, 1000, 'Chance dos itens'], maximo: [1, 50, 'Itens por monstro'], missoes: [1, 1000, 'Prêmios das missões'], magias: [1, 100, 'Preço das magias'], chao: [5, 600, 'Segundos no chão'], dono: [0, 600, 'Segundos só para o dono'] };
export function checkRates(b) {
  const o = {}; for (const [k, [a, z, name]] of Object.entries(LIMITS)) { if (!Number.isInteger(b?.[k]) || b[k] < a || b[k] > z) return `${name}: número inteiro de ${a} a ${z}.`; o[k] = b[k]; }
  if (o.dono > o.chao) return 'O tempo só para o dono não pode passar do tempo no chão.'; if (!['infinitas', 'gastam'].includes(b.flechas)) return 'Escolha se as flechas gastam.'; o.flechas = b.flechas; return o;
}
export const FIRST = checkRates(JSON.parse(fs.readFileSync(new URL('./precos.json', import.meta.url), 'utf8'))); if (typeof FIRST === 'string') throw new Error('precos.json: ' + FIRST);
export const RATES = { ...FIRST }, setRates = o => Object.assign(RATES, FIRST, o);
