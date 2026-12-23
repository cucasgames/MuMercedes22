# Importação das pastas de MuClient/Data

Data: 22/12/2026. "Lido" quer dizer que o arquivo abre e o conteúdo é reconhecido. "No jogo" quer dizer que aparece na PoC. Nada é copiado: a PoC lê a pasta original.

| Pasta | Arquivos | Lido | No jogo |
| :--- | ---: | :--- | :--- |
| `World*` (88 mapas) | | 87 mapas; `World116` só tem o arquivo de atributos | 130 mapas com servidor (vários dividem a mesma pasta) |
| `Object*` (85 pastas) | 18.650 | Modelos e texturas | Junto com cada mapa |
| `Player` | 1.318 | Sim | Corpo inicial das 16 classes |
| `Monster` | 2.243 | Sim | Todos os monstros dos 130 mapas |
| `NPC` | 444 | Sim | Todos os NPCs dos 130 mapas |
| `Item` | 15.434 | Sim, menos `rockinghorsepet_evol.bmd` | Armas, escudos, armaduras, asas e poções do conjunto de teste; os demais abrem pelo mesmo caminho, sem conferência um a um |
| `Skill` | 652 | Sim, menos `CW_Bow_Skill.bmd` | Não |
| `Effect` | 1.598 | Modelos e texturas; 415 `.ein` não | Não |
| `Interface` | 2.266 | Imagens `.ozd` (DDS) e telas `.ozg` (GFx) abrem | Não |
| `Logo` | 206 | Imagens e modelos | Não |
| `Sound`, `Music` | 1.461 | WAV, MP3 e OGG comuns | Em parte: música do login e seis sons de itens (WAV) |
| `Local` | 76 | Tabelas ainda não decodificadas | Não |
| `Custom` | 134 | Imagens; scripts cifrados não | Não |
| `InGameShop*`, `Facebook`, `launcher`, `Meta` | 25 | Não se aplica ou não avaliado | Não |

## Imagens

Teste em todas: `node web-poc/dist/files_test.cjs MuClient/Data`. 18 não foram reconhecidas.

| Extensão | Conteúdo | Quantidade |
| :--- | :--- | ---: |
| `.ozj` | 24 bytes extras e JPEG (12 são TGA e 1 é BMP) | 22.384 |
| `.ozt` | 4 bytes extras e TGA (1 é JPEG) | 4.340 |
| `.ozd` | `ModulusDecrypt` e DDS | 1.269 |
| `.ozb` | 4 bytes extras e BMP | 187 |
| `.ozg` | `ModulusDecrypt` e Flash/GFx | 182 |
| `.ozp` | 4 bytes extras e PNG | 91 |

As telas `.ozg` são Flash (Scaleform). O navegador não executa Flash, por isso a versão web tem um executor próprio (`web-poc/web/swf.js`, `avm1.js`, `gfxlib.js` e `gfx.js`), já em uso no HUD. `web-poc/tools/as2.mjs` mostra o código de uma tela já decifrada.

## Mapas

87 de 88 pastas abrem no navegador, 23 sem nenhum arquivo ausente. A lista de ausentes de cada mapa está em `web-poc/results/mapas.json`.

- **Relevo:** há dois formatos (8 e 24 bits). Em 74 mapas a altura bate com a dos objetos. Nos 13 restantes a diferença passa de 60 unidades (World11, 25, 34, 39, 40, 58, 64, 66, 92, 94, 133, 135 e 138); pode ser só objeto suspenso, falta olhar.
- **Nomes dos objetos:** a tabela de Lorencia veio do `main.exe`. Nos outros mapas foi usado `Object{número+1}.bmd`; 281 modelos não foram achados, o que pode indicar nomes próprios.
- **Mais incompletos:** World130, 6, 129 e 131. `World6` não tem pasta `Object6`.
- **Regras por mapa:** pastas, pisos, capim, brilhos e malhas escondidas agora vêm do `main.exe` (seção 19 de `WEB_POC_RESULTADOS.md`). Os números acima são da primeira importação. Partículas e bichos só existem em Lorencia.

## Ordem sugerida

1. `Logo`, `World95` e `World94` para login e seleção: **feito**.
2. `Interface` para o HUD: **feito**, com as janelas do inventário e da loja. Faltam outras.
3. `NPC` e `Monster` de Lorencia: **feito**, com os efeitos do mapa. Faltam os dos outros mapas.
4. `Item`: **feito** para o inventário e o corpo. Brilhos, auras e capas: **feito** (menos as de pano). Itens no chão: **feito**. Faltam animais de estimação.
5. `Skill` e `Effect`: **em parte**, com 41 magias, efeitos e sons gravados do código do `main.exe`. Faltam as outras magias. `Sound` e `Music`: em parte.
6. Demais mapas, com colisão, portões, monstros e NPCs no servidor: **feito** (130). Eventos: seção 20 dos resultados. Grupo, PvP, guilda e Chaos: seção 21.
