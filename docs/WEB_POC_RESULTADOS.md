# PoC C++/WebAssembly: resultados, arquitetura e migração

Data: 22/12/2026. Branch: `arch/web-client-wasm`. Código: `web-poc/`. Medições brutas: `web-poc/results/medicao.json`.

## 1. Conclusão

A arquitetura C++/WebAssembly/WebGL2 **funciona** e aproveita código C++ do repositório. O jogo completo ainda não existe nela: a PoC cobre três classes, um monstro, movimento e o mapa de Lorencia desenhado com os arquivos originais (`results/lorencia.png`).

O bloqueio dos **modelos cifrados foi resolvido**: `player.bmd` e 16.226 dos 16.234 modelos do cliente são lidos.

## 2. O que foi demonstrado

| Exigência | Estado | Como foi conferido |
| :--- | :--- | :--- |
| Inicialização no navegador | Feito | Chrome, sem erros no console |
| Renderização 3D | Feito | Dark Wizard, Dark Knight, Fairy Elf e Bull Fighter com as texturas originais (`results/personagem.png`) |
| Câmera | Feito | Giro, inclinação e distância |
| Animação esquelética | Feito | Porte de `ModelAnimation.cpp`; ossos na CPU, vértices na GPU |
| Carregamento de recursos | Feito | Web Worker e Cache Storage; na segunda carga, 254 de 254 arquivos do cache |
| Comunicação com servidor | Feito | WebSocket binário, só local. **Sem TLS e sem login** |
| Movimento sincronizado | Feito | Dois clientes receberam os mesmos passos; o servidor decide caminho e tempo |
| FPS e memória | Feito | Seção 3 |

O leitor foi testado com todos os BMD de `MuClient/Data` (seção 7). As cópias cortadas dos arquivos abertos foram recusadas.

## 3. Medição contra a versão anterior

Ryzen 5 5600G, Radeon RX 6750 XT, Chrome sem janela, 960x540, `Monster01.bmd`. Tempo de quadro com espera da GPU, mediana de 35 quadros. Os números variam um pouco entre execuções; os do último teste estão no JSON.

| Personagens | PoC WASM | Motor JS anterior |
| ---: | ---: | ---: |
| 1 | 0,6 ms | 0,6 ms |
| 50 | 0,9 ms | 3,2 ms |
| 200 | 1,7 ms | 8,4 ms |
| 500 | 2,4 ms | 17,6 ms |

| Só o cálculo de uma pose | Tempo |
| :--- | ---: |
| PoC WASM | 1,4 µs |
| Motor JS anterior | 10,8 µs |

- **Mesma animação:** a posição dos ossos difere em média 0,0009 e no máximo 0,21 unidade (uma casa tem 100).
- **Memória da PoC** (Lorencia e quatro personagens): 33,7 MB reservados pelo WASM, 13,8 MB em uso, cerca de 38 MB na GPU (estimativa).
- **Página da PoC:** 60 FPS em Lorencia de 1 a 901 personagens, com 1,3 milhão de triângulos no pior caso e 2,6 ms de CPU. Lorencia abre em 1,0 s na primeira vez e 0,4 s com cache, no servidor local.

**Como ler:** a comparação não isola a linguagem. A PoC desenha todos de uma vez (instancing), e o motor JS desenha um por vez e cria objetos a cada pose. Um motor JS otimizado reduziria a diferença. Com poucos personagens, não há ganho. As duas cenas têm iluminação e chão diferentes. Foi medido um computador, um modelo e uma execução; celular e GPU integrada não foram testados.

## 4. O que é estimado na PoC

- Ações do personagem sem arma (1 e 2 parado, 50 e 51 andando) e do monstro (0 e 2): conferidas só visualmente.
- Ritmo de 7 quadros por segundo na ação parada. O ritmo de andar é calculado pela passada medida no modelo, para o pé não deslizar.
- A luz dos modelos (base 0,4, fator 0,8, mínimo 0,2) deixou de ser estimada: foi lida no `main.exe` (seção 13).
- Conversão de ângulo em quaternion: fórmula padrão, porque a do `main.exe` não tem fonte.
- Distância da câmera. Os ângulos (-45 e -48,5 graus) e o campo de visão (39 graus) vêm de `CameraNew.cpp` e do `main.exe`.
- Direção da luz sobre o relevo, balanço da grama, velocidade da água e dos objetos animados (4 quadros por segundo).
- Quais malhas são de luz (fogo, janelas): pelo sufixo `_R` e pela imagem.
- Telhado que some: objetos 125 e 126 quando o herói está no piso 4.
- Escurecimento ao longe: escolha da PoC, não é do jogo.

**Falta em Lorencia:** sombras e música do mapa. NPCs, monstros e efeitos estão na seção 10; o combate, na 15. Algumas texturas de `Object1`, como as da fonte, parecem trocadas por um pack; foram usadas como estão neste cliente.

Vêm dos arquivos e do código: colisão (`00_Lorencia.att`), área de nascimento (`GateSettings.xml`, portão 17) e tempo do passo (`PathSystem.cpp`: `distância × 40 / velocidade`, velocidade 12 a pé; 333 ms reto e 471 ms na diagonal). Corrida, montarias, asas e efeitos ainda não entram.

## 5. Arquitetura recomendada

- **Cliente:** C++ para formatos, animação, mundo e desenho; JavaScript só para carregar arquivos e tratar entrada. WebGL2 agora. WebGPU só se uma medição mostrar limite do WebGL2; não foi testado.
- **Recursos:** Worker e Cache Storage, como na PoC. IndexedDB e Web Audio ainda não foram testados.
- **Servidor:** a decidir. O protocolo da PoC é próprio e mínimo, não o do jogo.
  - *Reusar o `GameServer` atrás de uma ponte WebSocket:* mantém as regras existentes, mas exige Windows, SQL Server e o protocolo S22 no cliente. A ponte não foi testada.
  - *Servidor novo:* mais simples de hospedar, mas todas as regras precisam ser refeitas.
- **Itens e economia:** transação única no banco, número de série único por item e registro de cada operação. Nada disso está na PoC.

## 6. Matriz de migração

| Módulo | Destino | Base |
| :--- | :--- | :--- |
| Animação de ossos, matemática | **Adaptado e testado** | `ModelAnimation.cpp`, `MathOptimizer.cpp` |
| Leitor BMD (todas as versões), OZJ, OZT | **Próprio e testado** | Formatos conferidos nos arquivos |
| Colisão, velocidade, portões | **Reutilizado direto** | Dados de `MuServer/Data` |
| Grama (modo original) | **Adaptado e testado** | `GrassRenderer.cpp` e `main.exe` |
| Terreno, objetos do mapa, câmera | **Próprio e testado** | Formatos e valores conferidos no `main.exe` |
| Luz e materiais, sombra, efeitos | Adaptar | `ModelTransform.cpp`, `Mesh*.cpp`, `ShadowRenderer.cpp` |
| Scripts Lua do cliente | Adaptar | Lua 5.1 puro no lugar do LuaJIT; `.usc`/`.gsc` são cifrados |
| Pugixml, Lua | Recompilar (não testado) | `zSources/Library` |
| `GameServer`, `DataServer`, `ConnectServer`, `ChatServer` | Manter nativos | Não foram compilados nesta etapa |
| Decifragem de BMD, `.map`, `.att`, `.obj` | **Adaptado e testado** | `MuCrypto::ModulusDecrypt` com a Crypto++ do repositório; LEA e XOR próprios |
| Ganchos, anti-hack, `MainPatch`, MinHook, GLee | Descartar | Só fazem sentido dentro do `main.exe` |
| Interface, áudio | Implementação própria | A fonte está no `main.exe` |

## 7. Formatos decifrados

| Versão do BMD | Cifra | Lidos | Falhas |
| :--- | :--- | ---: | ---: |
| `0x0F` | LEA-256, blocos independentes | 12.405 | 2 |
| `0x0C` | XOR encadeado de 16 bytes | 2.341 | 1 |
| `0x0A` | Nenhuma | 1.395 | 1 |
| `0x0E` | Dupla, com oito cifras possíveis (`ModulusDecrypt`) | 85 | 0 |
| `0x00` | Arquivos vazios de 42 bytes em `Object3` | 0 | 4 |

Outros 90 arquivos `.bmd` são tabelas de dados, não modelos. As 4 falhas reais têm índices inconsistentes: `Item/rockinghorsepet_evol`, `NPC/BloodCastle01`, `Object7/object90` e `Skill/CW_Bow_Skill`.

A LEA foi conferida com o vetor de teste oficial. A chave não aparece por extenso no `unpacked_main.exe`; ela é provada pelo resultado, porque 12.405 arquivos viram modelos válidos.

**Terreno de Lorencia** (`World1/EncTerrain1`): `.map` abre com duas camadas de piso e uma de mistura; `.obj` tem 2.833 objetos; a colisão do `.att` é **igual à do servidor nas 65.536 casas**.

## 8. Ordem definida pelo proprietário

1. Personagem (`player.bmd`): **feito** para as 16 classes, sem arma nem equipamento.
2. Lorencia: **feito** o cenário; NPCs, monstros e efeitos (seção 10).
3. Tela de login: **feita**, com contas de teste (seção 9).
4. Escolha, criação e exclusão de personagem: **feita**, com contas de teste (seção 9).
5. HUD.

Por pedido do proprietário, as pastas de `Data` são importadas uma a uma: ver `docs/WEB_IMPORTACAO.md`.

## 9. Login, escolha e criação de personagem

Fluxo: servidor, conta e senha, escolha ou criação do personagem, Lorencia. Fotos em `web-poc/results/`: `login.png`, `selecao.png`, `criacao.png` e `classes.png`.

**Arte da Season 22.** O navegador não executa Flash, então as telas foram refeitas com as imagens e as posições lidas dos arquivos do cliente:

| Tela | Arquivos |
| :--- | :--- |
| Cenário do login | `World95`, `Object95` e `World95/Camera_Angle_Position.bmd` |
| Cenário da seleção | `World94`, `Object94` e `World94/Camera_Angle_Position.bmd` |
| Janela de login | `ServerSelect.ozg` (posições) e `ServerSelect_I1.ozd` |
| Criação e lista | `CharacterSelect.ozg` (posições), `CharacterSelect_I1.ozd` e `CharacterSelect_IA1.ozd` |
| Botões de baixo e servidores | `winLoginSceneBottomUI_I1.ozd` e `server_b2_all.OZT` |
| Logotipo e música | `Logo/MU-logo.OZT`, `Logo/MU-logo_g.OZT` e `Music/login_theme.mp3` |

`login_back`, `login_me`, `cha_id` e `New_Character*` são de interfaces antigas e não foram usados.

**Regras lidas dos arquivos do servidor.** Atributos iniciais: `Database/08_Seed_DefaultData.sql`. Nível mínimo por classe, quatro criações por dia e exclusão até o nível 40: `MuServer/1. DataServer/config.ini`. Nomes: `ProhibitedSymbols.xml` e `ProhibitedWords.xml`. Servidores visíveis: `ServerList.xml`. Numa conta vazia só Dark Wizard, Dark Knight e Fairy Elf ficam abertas; é assim no DataServer (`DSprotocol.cpp`, `JGPGetCharList`).

**Segurança.** Senha com scrypt, cinco tentativas por minuto por conta, mesma resposta para conta inexistente e senha errada, sessão em cookie `HttpOnly` e `SameSite=Strict`, e entrada no mundo por bilhete de uso único válido por 30 segundos.

**Medição** (mesma máquina da seção 3): tela de login pronta em 1,3 s sem cache; 60 quadros por segundo com até 901 personagens das 16 classes; 45 MB de vídeo estimados em Lorencia.

**Diferenças e pontos não conferidos:**

- As contas são locais, em `web-poc/dados/`. O login ainda não consulta `MEMB_INFO`.
- Todas as classes entram em Lorencia, o único mapa simulado. No servidor, Fairy Elf, Rune Wizard e Lemuria Mage começam em Noria; Summoner, Gun Crusher e Alchemist, em Elbeland.
- Só a Fairy Elf usa a pose feminina. As demais usam a ação 1, até conferir no cliente.
- São escolhas da versão web: textos em português, disposição da lista de personagens e dos botões, lista de servidores dentro da moldura do login, aproximação da câmera na criação, luz cheia no personagem e nome com no mínimo 4 letras.
- A exclusão pede a senha da conta. No jogo é o código pessoal, que a conta de teste não tem.
- Faltam no cliente `Object95/Object01.bmd`, `Object95/Object16.bmd` e o piso `TileRock06` de `World94`.

## 10. Lorencia: NPCs, monstros, efeitos e telas de carregamento

Fotos em `web-poc/results/`: `moradores-1.png` a `moradores-3.png`, `praca.png`, `campo.png`, `efeitos.png` e `carregando.png`.

**NPCs e monstros.** O servidor lê `MonsterSpawn.xml`, `ShopList.xml` e `MonsterList.xml` e decide onde cada um nasce, para onde olha e quando anda, pelas regras de `gObjMonster.cpp` e `MonsterSetBase.cpp`. O mundo só se move quando há jogador. Cada jogador recebe apenas o que está a até 15 casas. São 24 modelos: 8 monstros e 16 NPCs, com escala, arma, asa e velocidade lidas do `main.exe`.

**Efeitos.** Fogo das tochas, fogueiras e pontes, fumaça, luz que oscila no chão, no capim, nos objetos e nos personagens, brilho das velas e janelas, água que desliza, folhas ao vento, até 5 pássaros e até 3 peixes.

**Telas de carregamento.** Há três cargas, com a arte e a barra do próprio cliente: login, personagens e entrada no mapa. A barra segue os arquivos que realmente terminaram. O login baixa só a cena dele; cada classe só é baixada quando aparece; os NPCs e monstros de Lorencia começam a vir em segundo plano na escolha do personagem. A mesma tela serve à troca de mapa, que ainda não existe no jogo.

**Medição** (servidor no mesmo computador, sem cache): login em 1,0 s; entrada em Lorencia em 1,0 s, ou 0,7 s se o jogador fica quatro segundos na escolha. Pela internet será mais lento, e isso **não foi medido**. 60 quadros por segundo com 900 figurantes e 3,4 ms de CPU; cerca de 60 MB de vídeo estimados.

**Estimado, não comprovado:**

- Base de 25 quadros por segundo do cliente original, usada em todas as velocidades.
- Ritmo do bater de asas, tempo parado que atrai os pássaros e distância em que somem.
- Giro inicial das folhas.
- Distância de 2.600 unidades em que fogos param de ser calculados, e limite de 24 luzes por vez.
- Pose do Shadow Phantom Soldier (ação 32, voando), escolhida pela altura de 70 unidades.

**Não feito:**

- Combate: monstros não atacam nem perseguem, e não morrem. Depende de vida, dano e HUD.
- Conversa e loja dos NPCs.
- Brilho de nível e aura do Shadow Phantom Soldier.
- A luz dos fogos ilumina cada objeto por igual, pelo centro dele; no chão ela é por ponto.
- O busto animado aparece na criação, como no `main.exe`; na escolha o personagem fica no pedestal.

## 11. HUD

Fotos em `web-poc/results/`: `hud-lorencia.png`, `hud-npc.png`, `hud-minimapa.png` e `hud-conversa.png`.

**Como funciona.** O HUD da S22 são telas Flash (Scaleform) em `MuClient/Data/Interface/GFx/*.ozg`. O navegador não executa Flash, então a versão web tem um executor próprio: `swf.js` lê o arquivo, `avm1.js` roda o código das telas, `gfxlib.js` e `gfx.js` cuidam de botões, textos e desenho. A arte, as posições e as animações são as do cliente; nenhuma imagem dos HUDs antigos é usada. As janelas que faltam (inventário, loja) são telas do mesmo tipo e podem usar o mesmo executor.

**O que mostra.** Vida, mana, AG, SD, experiência, mapa e posição, menus suspensos, minimapa com 22 marcas (Tab), conversa com balão (Enter) e nomes sobre os personagens. A conversa passa pelo servidor, chega só a quem enxerga quem falou e aceita até 60 letras.

**De onde vêm os números.** O servidor calcula AG, defesa, SD e experiência com as fórmulas lidas dos scripts e do `CalcCharacter.ini` de `MuServer/Data`, sem itens nem magias. As marcas do minimapa vêm de `MiniMap.xml`.

**Medição** (mesmo computador, Chrome sem janela, personagem em Lorencia): 0,5 a 0,6 ms por quadro em média e até 1,9 ms em 95% dos quadros, a 57 quadros por segundo. Conferido por foto em janelas de 820, 1280 e 1920 pontos de largura.

**Correção no servidor.** Monstros podiam atravessar uma casa com atributo 2 no meio do caminho. O original recusa (`zzzpath.h`, `CanWeMoveForward`); agora a versão web também.

**Estimado ou escolhido, não comprovado:**

- Balão de conversa por 5 segundos, distância entre o nome e a cabeça, e largura da área em que o ponteiro acha um personagem.
- Nome de jogador sempre visível; nome de NPC e monstro só sob o ponteiro.
- Textos dos menus em português, escritos para a versão web. Nomes de NPC seguem os arquivos do servidor.
- Letra Arial, a que o `fontconfig.txt` do cliente indica.

**Não feito:**

- As janelas dos menus, menos inventário (seção 12), loja (14), magias (17) e personagem (18): o clique avisa que ainda não existem.
- Magias e poções nos espaços Q, W, E, R e 1 a 5, efeitos ativos, grupo e montaria.
- Vida e experiência só mudam quando houver combate; a barra de vida do monstro aparece sempre cheia.
- Comparação lado a lado com o cliente original em execução.

## 12. Inventário e itens

Fotos em `web-poc/results/`: `itens-inventario.png`, `itens-dica.png`, `itens-levando.png`, `itens-nao-cabe.png`, `itens-sem-armadura.png`, `itens-selecao.png`, `itens-classes-cidade.jpg` e `itens-classes-campo.jpg`.

**Como funciona.** A tecla I, ou o menu, abre a janela original da S22 (`InventoryFrame.ozg`); a dica é a `InfoPopup.ozg`. Cada item é o modelo 3D do cliente, na posição e no giro do `itemtrsdata.txt`, e gira sob o ponteiro. Um clique pega e outro solta; arrastar também vale. O botão direito veste ou guarda.

**Quem decide.** O servidor. A página só pede a troca de uma casa para outra; o servidor confere tamanho, espaço, lugar, classe, atributos e uso das duas mãos, com as regras de `user.cpp` e `zzzitem.cpp` e as fichas do `ItemList.xml`. As duas pontas usam o mesmo arquivo (`web/rules.js`).

**No personagem.** Arma, escudo, armadura e asa aparecem no corpo, na tela de seleção e para quem estiver perto. Na cidade as armas ficam nas costas; fora dela, na mão, com a postura de cada arma.

**Conjunto de teste.** Cada personagem recebe, uma vez, o conjunto do `StarterInventory.xml` no corpo, mais poções e, quando a classe consegue usar, uma arma e um escudo das lojas de Lorencia. **No servidor de verdade o `StarterInventory.xml` está desligado**: isto existe só para testar a versão web. O conjunto é vestido sem conferir requisitos; uma arma forte demais para o nível 1 sai do corpo e não volta.

**Medição** (mesmo computador, janela aberta): cerca de 0,9 ms por quadro em média e até 2,7 ms em 95% dos quadros.

**Estimado ou escolhido, não comprovado:**

- Textos da dica em português; nomes dos itens em inglês, como no `ItemList.xml`.
- Item vestido centralizado na casa inteira do corpo.
- O botão direito: a tela avisa o clique, mas o que o `main.exe` faz com ele não foi lido.
- Manoplas do Rage Fighter presas às mãos como armas comuns; o original tem um desenho próprio (`0x00AAA816`).
- Livro da Summoner escondido na cidade e na mão esquerda fora dela.

**Não feito:**

- As armas que são inteiras de luz. (Brilho por nível, excelentes e de conjunto: seção 13.)
- Animal de estimação ao lado do personagem.
- Itens ainda não mudam vida, defesa ou ataque: isso entra com o combate.
- Usar poções, juntar pilhas, largar no chão, consertar, dividir, expandir, loja pessoal e artefatos. (Lojas dos NPCs: seção 14.) Os botões avisam.
- Comparação lado a lado com o cliente original em execução.

## 13. Luz, brilhos e auras

Fotos em `web-poc/results/`: `brilho-niveis.png`, `brilho-conjuntos.png`, `capas.png`, `excelente-conjunto.png`, `auras.png` e `teste-15-excelente.png`. Endereços em `wiki/Main_EXE.md`.

**Luz.** Fórmula lida no `main.exe`: base 0,4, fator 0,8, mínimo 0,2. Os objetos de Lorencia usam arquivo da versão 0, sem luz própria por objeto.

**Por nível.** De +3 a +6 o item só muda de tom; de +7 em diante ganha camadas de brilho que se somam (+7, +9, +11, +13).

**Cor por conjunto.** Vem da tabela `EnchantEffect` do `main.exe`: cada item tem a sua. As cores já calculadas ficam em `web-poc/web/shine.json`, gerado por `tools/shine.mjs`.

**Excelentes e de conjunto.** Excelentes trocam de cor o tempo todo; os de conjunto (Apollo e outros) têm uma onda própria, azulada e pulsante.

**Auras.** Dependem do nível de todo o conjunto: faíscas no +10 e +11, anéis a partir do +12, ondas a partir do +13 e, no +15, cristais no corpo e luz nos olhos.

**Capas.** Presas às costas com a matriz do `main.exe`.

**Para ver:** na conversa, `/teste 13`, `/teste 15 exc` ou `/teste 15 set` (0 a 15) mudam o que o personagem veste. Só existe na PoC.

**Estimado:** laranja como cor padrão dos conjuntos que não estão na tabela; terceira camada dos cristais do +15 somada em branco.

**Não feito:** as capas de pano ficaram para depois e estão na seção 67; raios nas armas +15; partículas nos pés das botas 11.29 a 11.33 e 11.43; onda própria de alguns conjuntos (284 a 299, 314, 349 e 403). Não comparado com o cliente original em execução.

## 14. Lojas de Lorencia

Fotos: `loja-npc.png`, `loja-pocoes.png`, `loja-dica.png` e `loja-ferreiro.png`.

**Como funciona.** Clicar no NPC faz o personagem ir até ele e abre a janela original da S22 (`NpcShop.ozg`) ao lado do inventário. Clicar num item compra; pegar um item da mochila e soltar na loja vende. Afastar-se mais de 5 casas fecha.

**Dados.** As 7 lojas de `ShopList.xml` no mapa 0 (Alex, Herald, Hanzo, Amy, Pasi, Gillard e Lumen), com os itens dos arquivos de `Shops/`, na ordem e no lugar de `CShop::InsertItem`: 231 itens.

**Preços.** `CItem::Value` (`zzzitem.cpp`) e `PriceSettings.ini`, em `web-poc/server/prices.mjs`. O `ItemPriceSystem.xml` está desligado no servidor e foi ignorado. O que não foi portado fica sem preço e o servidor recusa. Hoje, nas lojas, só o Muun Energy Converter está assim. Itens excelentes e de conjunto ainda não têm preço de venda.

**Quem decide.** O servidor confere distância, loja aberta, zen, espaço, pilha de poções e o teto de 2 bilhões. A página só pede.

**Mensagens novas.** Para o servidor: 5 conversar, 6 comprar, 7 vender, 8 fechar. Para a página: 11 mochila e zen, 12 loja, 13 aviso.

**Escolhido, não comprovado:** compra com um clique, sem confirmação; textos em português.

**Não feito:** recomprar, consertar, imposto do castelo e conversa com NPCs que não têm loja. Os botões e o NPC avisam.

## 15. Combate em Lorencia

**Resultado.** Clicar em um monstro leva o personagem até ele e repete os golpes até ele morrer. O monstro persegue e revida. Matar dá experiência e nível; morrer leva de volta à cidade. Valem as 16 classes, com a arma que estiver na mão.

**Quem decide.** Só o servidor: alcance, parede no caminho, tempo entre golpes, acerto, dano, vida, experiência e volta. A página pede o golpe e mostra a resposta.

| Regra | De onde vem | Onde está |
| :--- | :--- | :--- |
| Dano, velocidade, acerto e defesa por classe | `CalcCharacter.lua` e `ItemCalc.lua`, traduzidos na partida por `server/lua.mjs` | `server/combat.mjs` |
| Ordem das contas, sorte, opção, asa, dano mínimo | `ObjAttack.cpp` e `ObjCalCharacter.cpp` | `server/combat.mjs` |
| Experiência por monstro e por nível | `FormulaData.xml`, `ExpSystem.xml`, `ExpCalc.lua` | `server/combat.mjs` |
| Vida, mana e pontos por nível | `08_Seed_DefaultData.sql` e `CalcCharacter.ini` | `server/combat.mjs` |
| Perda ao morrer (nível 11 em diante) | `PlayerKillSystem.xml` | `server/combat.mjs` |
| Perseguir, bater, desistir e renascer | `gObjMonster.cpp` e `MonsterList.xml` | `server/mobs.mjs` |
| Movimento de cada arma, velocidade e cor dos números | `main.exe` (endereços em `wiki/Main_EXE.md`) | `src/main.cpp`, `src/fx.cpp`, `web/outfit.js` |

**Mensagens novas.** Para o servidor: 9 atacar. Para a página: 14 golpe, 15 morte, 16 vida, experiência e nível.

**Estimado ou escolhido:**

- o corpo some depois de 3 segundos;
- a que distância o personagem para antes de bater: casa vizinha, ou 6 com arco, besta e pistola;
- a caixa onde o clique acerta o monstro: vista no `main.exe` em uma família de personagens e usada em todos;
- a velocidade dos movimentos 163 e 164 (cajado de duas mãos) e a base de 25 quadros por segundo das velocidades;
- a barra de vida de quem está sendo atacado aparece mesmo sem o ponteiro em cima;
- os avisos de experiência, nível e morte, em português.

**Não feito:** magias, poções em combate, itens e zen no chão, distribuir pontos, efeito e som de subir de nível, sons de golpe, flecha voando, raio do Lich, guardas que lutam, jogador contra jogador, efeitos das opções excelentes e de conjunto no dano, desgaste dos itens.

**Armas iniciais.** Como no servidor, item com requisito não cumprido não soma no dano. As armas de teste que os personagens de nível 1 vestem pedem mais força do que eles têm. A mochila traz uma arma que já serve.

**Nível máximo.** O combate usa `MaxNormalLevel` do `Common.ini`, que é 400. Os níveis seguintes, até o total de 1800, são de outra árvore e ainda não existem aqui.

**Provas.** `npm test` confere as contas e uma luta completa pela rede. `node tests/combat.mjs` faz a mesma luta na tela e fotografa em `results/combate-*.png`. Nada foi comparado com o cliente original em execução.

## 16. Itens no chão e poções

Monstro morto pode largar um item, uma maçã ou zen. O jogador pega com clique (o personagem anda até lá) ou com a barra de espaço. Pode largar no chão o que está na mochila ou no corpo e beber poções pela mochila ou pelos atalhos Q, W, E e R.

| Regra | Origem | Onde está |
| :--- | :--- | :--- |
| Sorteio da queda (maçã até o nível 20, lista geral, lista por monstro, zen) | `ItemDropControl.cpp` e `Data/Items/Drop` | `server/drops.mjs` |
| Opções de um item excelente | `ExcellentOptions.xml` | `server/drops.mjs` |
| Prazo no chão (item 20 s, zen 15 s), dono por 10 s, alcance de 2 casas | `MapClass.cpp` e os arquivos de `Data/Items/Drop` | `server/server.mjs` |
| O que não pode ser largado | `CGItemDropRequest` e `ItemList.xml` | `server/drops.mjs` |
| Quanto cada poção recupera e em quantos segundos | `CGUseItemRecv` e `Common.ini` | `server/drops.mjs` |
| Queda, giro e escala no chão, moedas, cor do nome, sons, grupos dos atalhos | `main.exe` (endereços em `wiki/Main_EXE.md`) | `src/main.cpp`, `web/loot.js`, `web/ground.json`, `web/hotkeys.js` |

**Mensagens novas.** Para o servidor: 10 pegar, 11 largar, 12 usar, 13 registrar atalho. Para a página: 17 item no chão, 18 item some.

**Zen.** Como no servidor, só cai se o monstro já perseguia quem o matou. Monstro morto no primeiro golpe não larga zen.

**Diferença do cliente original.** Lá o atalho se registra com Ctrl + tecla. No navegador, Ctrl+W fecha a aba. Aqui basta apontar para o item na mochila aberta e apertar Q, W, E ou R. Sem item sob o ponteiro, a tecla usa o atalho.

**Estimado ou escolhido:**

- a caixa onde o clique acerta o item;
- a escala no chão dos itens sem escala própria (0,8, ou 0,7 nos grupos 3 e 4 e em parte do 5), lida da criação do objeto e não vista em execução;
- largar a até 3 casas do personagem; mais longe, o item cai nos pés dele (o servidor original não confere a distância);
- os nomes começam visíveis e a tecla Alt os esconde;
- a barra de espaço pega o item mais próximo; o cliente pega o primeiro da tabela dele, no mesmo alcance;
- o momento do som de beber e os avisos em português.

**Não feito:** efeito das opções excelentes no combate (só aparecem na dica), pergaminho de volta à cidade, Ale, caixas e fogos com efeito próprio, itens de evento, juntar pilhas ao pegar, divisão com o grupo. O antídoto é gasto, mas veneno ainda não existe. Nada gasta mana ou SD por enquanto.

**Provas.** `npm test` confere sorteio, dono, prazo, espaço, recusas, poções e atalhos pela rede. `node tests/drops.mjs` repete na tela, inclusive com um monstro morto de verdade, e fotografa em `results/chao-*.png`. Nada foi comparado com o cliente original em execução.

## 17. Magias

O jogador aprende magias com pergaminhos e orbes, escolhe uma na barra ou na lista e a lança com o botão direito. O servidor decide se pode, gasta mana e AG e calcula o dano. São 41 magias, e cada uma das 16 classes tem pelo menos uma.

| Regra | Origem | Onde está |
| :--- | :--- | :--- |
| Classe, dano, mana, AG, alcance, espera e requisitos | `SkillList.xml` | `server/skills.mjs` |
| Fórmulas de dano e de ajuda | `FormulaData.xml` e os scripts Lua do servidor | `server/skills.mjs`, `server/lua.mjs` |
| Dano mágico e poder do cajado | scripts Lua e `ItemList.xml` | `server/combat.mjs`, `server/items.mjs` |
| Barra, ícones, lista | interface do cliente e `Interface/newui_skill*` | `web/skills.js` |
| Movimentos, efeitos e sons | `main.exe` (endereços em `wiki/Main_EXE.md`) | `tools/magias/`, `web/magias/`, `src/magic.cpp` |

**Mensagens novas.** Para o servidor: 14 lançar, 15 pôr na barra. Para a página: 19 alguém lançou, 20 lista de magias e barra. O dano de magia vai na 14 com o bit 32 no tipo.

**Efeitos: como foram obtidos.** O código do `main.exe` que recebe, move e desenha cada magia roda fora do jogo, num emulador de x86 (`tools/emu.cjs`). O gravador (`tools/magias/gravar.cjs`) anota, a cada 1/25 de segundo, tudo o que esse código manda desenhar, iluminar e tocar: placas, fitas, modelos `.bmd`, cores, tamanhos, giros, transparência, luzes e sons. A página repete a gravação. As 41 magias foram gravadas; as que dependem do alvo, em três distâncias (2, 4 e 6 casas). São 3 MB em `web/magias`, e cada magia só é baixada quando é conhecida ou aparece na tela.

Isso é execução do código original num palco montado por nós, **não** é gravação do cliente em jogo.

**Adaptações nossas na reprodução:**

- a distância entre as gravações é esticada, e o efeito acompanha o relevo do terreno;
- entre dois passos de 1/25 s as posições são suavizadas;
- a espera antes do efeito encurta com a velocidade de ataque;
- os sorteios (faíscas, fumaça) são os mesmos toda vez que a magia é lançada;
- desenhos que somam luz saem depois dos demais.

**Efeitos ESTIMADOS ou incompletos:**

- 24 (flecha tripla): o caminho da arma na mão não foi reproduzido; as três flechas foram criadas à mão, com o modelo comum, e o resto (fogo, luz, som) é do executável;
- 271: o que o executável cria é só o rastro da arma; não há outro desenho;
- rastro da arma (19 a 23, 41, 56 e 271): largura, duração e cor são nossas;
- 19 a 23: as faíscas saem no chão do alvo, porque o alvo do palco não tem ossos;
- 240, 245, 271, 214, 24, 2004 e 2006: a ação do corpo vem da tabela `AttackSpeedDataTable.h` do servidor;
- volume e lado do som conforme a distância: a curva é nossa.

Nenhuma dessas magias usou os arquivos `Effect/*.ein` no código executado.

**Também estimado ou escolhido:**

- a área atingida das magias marcadas com `est` em `server/skills.mjs`;
- sete pergaminhos (grupo 15: 37, 47, 51, 54, 55, 56 e 64) foram ligados à magia pelo nome, porque o código do servidor não traz esses itens;
- a magia nova vai para a primeira casa vazia da barra.

**Diferença do cliente original.** O botão direito antes girava a câmera; agora lança a magia, e quem gira é o botão do meio.

**Não feito:** ícone de ajuda ativa, Soul Barrier, venenos e congelamento contínuos, magias contra jogadores e as demais magias da lista. As magias 292, 2004, 2006 e 2028 não têm item que as ensine; por enquanto só as contas de teste as possuem.

**Provas.** `npm test` confere aprendizado, recusas, gasto, dano e ajuda pela rede. `node tests/magic.mjs` repete na tela com barra, tecla, lista e botão direito, lança as 41 magias e fotografa em `results/magias-*.png`. Nada foi comparado com o cliente original em execução.

## 18. Janela do personagem

Tecla **C** abre e fecha a tela Scaleform original (`CharacterInfoFrame.ozg`), com aba Normal, aba Elemental e a lista "Efeitos e opções" (seta na borda direita).

**Uma fonte para cada coisa.**

| O quê | De onde vem |
| --- | --- |
| linhas de cada classe, ordem, cores, prefixos e botão "+" | `CharacterInfoSetup.txt` do cliente, dentro de `Lang.mpr` |
| que número vai em cada linha | `main.exe`, `0x00893CE3` e `0x00894419` |
| ganho de um ponto e limite de 62000 | `gObjLevelUpPointAdd` (`user.cpp`), `CalcCharacter.ini` e `DefaultClassType` |
| bônus da especialidade, "(S)" no original e "(E)" aqui | `StatSpecialize.xml` e `StatSpecialize.cpp` |
| poder de combate | `CalcCombatPower` (`ObjCalCharacter.cpp`), `CItem::Convert` e `FormulaData.xml` |

Quem soma o ponto é o servidor; a página só pede. Ele recusa sem pontos, no limite, com personagem morto e Comando fora do Dark Lord. A ficha é enviada só com a janela aberta e quando algum número muda. Os bônus da especialidade e o poder de combate agora também entram no combate, e não só na ficha.

**Itens iguais no cliente e no servidor.** `node tools/conferir-itens.mjs` compara `Data/Local/item.bmd` com `ItemList.xml`. Os 4713 itens do cliente existem no servidor (que tem 4974) e não há **nenhuma** diferença em ataque, defesa, velocidade, poder mágico, poder de combate, tamanho, nível e requisitos. Há 80 diferenças em outros campos: durabilidade de caixas, tamanho da pilha de poções (50 no servidor, 3 no cliente), tipo de alguns itens e classes da Jewel of Chaos. Nas magias do grupo 15 o cliente mostra um dano que o `ItemList.xml` não informa. Nada disso foi alterado. O `npm test` passa a falhar se um número de combate ficar diferente.

**Escolhido por nós:** tradução e abreviação dos nomes, e o lado esquerdo da tela, porque a posição original não foi confirmada.

**Não feito:** as linhas da lista de efeitos mostram "-" até o efeito existir na versão web (hoje só a chance de crítico tem conta). Também faltam elementos e pentagrama, guild, frutas e as árvores da 3ª, 4ª e 5ª classe, cujos botões avisam que ainda não existem. O aumento do dano de magia pelo poder da arma direita (`ObjAttack.cpp:4501`) não foi incluído.

**Correção no intérprete das telas.** `NaN` agora conta como igual a `NaN`: a lista original nasce sem dados e só para de chamar a si mesma nessa comparação.

**Provas.** `npm test` confere bônus, poder, pontos, recusas e mensagens. `node tests/character.mjs [classe]` compara a tela com a conta do servidor, soma pontos no botão e fotografa em `results/ficha*.png`; passou com Dark Wizard, Dark Knight e Dark Lord. Nada foi comparado com o cliente original em execução.

## 19. Todos os mapas, viagem e tela de espera

**O que entrou.** 129 mapas com colisão, portões, monstros, NPCs e armadilhas nos lugares do servidor (15.689 monstros, 183 NPCs, 271 armadilhas, 634 portões). A tecla **M** abre a janela de viagem original (`MoveCommand.ozg`), com 70 destinos e até cinco favoritos, guardados no navegador.

**Tela de espera.** Aparece em toda troca de mapa, com o nome do destino e a porcentagem. Média de 0,56 s nos 129 mapas neste computador, sem rede no meio; o pior levou 2,3 s. Memória máxima: 120 MB no WASM e 326 MB estimados na placa de vídeo.

**Uma fonte para cada coisa.**

| O quê | De onde vem |
| --- | --- |
| mapas, portões, destinos, nível e zen | arquivos do servidor, comparados com os do cliente |
| pasta, pisos, capim, luz e pisos que se movem em cada mapa | `main.exe` (endereços na wiki) |
| brilho, transparência e malhas escondidas de cada objeto | `main.exe` executado no emulador: `tools/objetos.cjs` gera `web/objetos.json` (8.843 objetos) |
| modelo, roupa, armas, tamanho e ritmo de cada monstro e NPC | `main.exe` executado no emulador: `tools/monstros.cjs` e `tools/monstros-pagina.mjs` geram `web/monstros.json` (481 fichas) |

**Cliente e servidor discordam** no nível mínimo de vários destinos (Arena 50 e 1; Devias 20 e 10; Dungeon 30 e 20; Tarkan 140 e 130, sempre cliente e servidor). Vale o servidor. `node tests/maps.test.mjs` lista todos. Em 451 portões os cantos vêm invertidos de um lado para o outro; a área é a mesma.

**Fora desta etapa**

- 20 mapas que só existem no servidor, sem cenário neste cliente: 35, 43, 44, 54, 55, 59, 60, 61, 75 a 78, 92, 96, 101, 107, 108, 109, 111 e 115;
- mapas de instância (147 em diante), que o servidor cria por grupo;
- **eventos**: feitos depois, na seção 20. No servidor original eles são divididos (`configread.cpp`): Regular (Blood Castle, Devil Square, Chaos Castle, Kanturu, Raklion, Doppelganger e outros), Siege (Castle Siege, Castle Deep, Crywolf), Market (Illusion Temple), Arca, Instance (Imperial Guardian, Labyrinth e missões da 4ª e 5ª classe) e BattleCore. A versão web tem um servidor só, equivalente ao Regular;
- entradas próprias de Kalima e Arena, e Vulcanus, que depende de Gens;
- magias próprias dos monstros: por enquanto só o golpe comum.

**Escolhido por nós ou estimado**

- mapas 65 a 68: o cliente não traz o código que esconde as caixas de marcação do Doppelganger; usamos a regra que ele aplica no 82. Ele também só registra essa regra no 82, embora ela diga valer de 82 a 90;
- onde falta o arquivo de luz (65 a 68, 73, 74 e outros) a luz é branca; o 65 fica claro demais;
- brilhos amostrados por 4 segundos; os sorteados, fora de Lorencia, ficam parados;
- fichas do NPC 257 e do ritmo do 891 conferidas à mão. O objeto 181 do mapa 136 usa a regra comum, porque a leitura dele não termina.

**Não reproduzido:** reflexos de cromo, sombras e ondas por cima das malhas, vento e ondulação próprios de cada mapa, e as variações dos mapas 30, 34 e 39 conforme o estado do evento.

**Arquivos ausentes no próprio cliente:** 76 mapas pedem ao menos um arquivo que não existe, quase sempre textura de arma ou piso. Nada foi inventado no lugar.

**Correções no intérprete das telas.** Classe que herda de `Array` agora nasce com tamanho zero. Sem isso, a lista de favoritos vazia se dizia cheia.

**Provas.** `npm test` confere mapas, portões, viagens e fichas. `node tests/travel.mjs` marca favorito, viaja pela janela e confere a espera. `node tests/worlds.mjs 0 3` (e 1 3, 2 3) entra nos 129 mapas e fotografa: 129 sem erro na página. As fotos foram olhadas em miniatura, num só ponto de cada mapa. Nada foi comparado com o cliente original em execução.

## 20. Eventos e instâncias

**Prontos:** Blood Castle, Devil Square, Chaos Castle, Fortaleza Imperial e Invasão Dourada. A janela original abre com CTRL+T e mostra horário, nível, item exigido, prêmios e entradas do dia. Cada entrada cria uma sala própria no servidor, com terreno e monstros separados.

**Missões do Blood Castle, em ordem.** Eliminar 40 monstros por pessoa; a ponte baixa; destruir o portão; eliminar 2 lacaios de Kundun por pessoa, no máximo 10; destruir a estátua de cristal; pegar a arma; entregá-la ao Arcanjo. Só a entrega vence o evento. O objetivo atual fica no centro da tela.

**Ponte e portão são peças diferentes.** A porta grande do cenário (objeto 36) é a ponte levadiça: tomba em 20 quadros, some e dá lugar às tábuas 9 e 10. O portão (monstro 131) fica atrás. O servidor ignora a direção do XML e usa 1 (`BloodCastle.cpp:1635`). Ao quebrar, portão e estátua somem na hora, com o som `eHitGate2`.

**Corrigidos no caminho**

- o Arcanjo não aparecia: dois ossos de `BloodCastle01.bmd` vêm antes do pai, e o leitor recusava o arquivo;
- a arma do Arcanjo no chão usa o modelo do cajado, da espada ou da besta, conforme o nível;
- os guardas do Chaos Castle usam as peles da pasta `NPC`;
- casa com atributo 8 não tem piso, em todos os mapas;
- o mapa 32 usa o cenário do 9; são 130 mapas agora;
- os nomes das salas vêm de `Langs/English.xml`.

**Escolhido por nós ou estimado**

- a vida do portão é a da estátua, como faz o servidor, e não o `GateHP`;
- os pontos do Blood Castle (1000, 600, 300 e −300) só aparecem no resultado; não há placar guardado;
- a Fortaleza Imperial é por pessoa, porque ainda não há grupo;
- os monstros dourados ficam até alguém os vencer ou até a próxima invasão;
- a ponte anda a 25 quadros por segundo, o mesmo ritmo estimado do resto do cenário;
- no servidor original esses eventos ficam em servidores separados; aqui é um só.

**Fora desta etapa:** grupo, combate entre jogadores no Chaos Castle, Doppelganger, Illusion Temple, Labirinto, Kalima, Kanturu, Raklion, chefes, guerras, as demais invasões, os pontos de evento e os pedaços que voam quando o portão quebra.

**Provas.** `node tests/events.test.mjs` joga os cinco eventos no servidor. `node tests/events.mjs bc` faz as missões na página até a entrega ao Arcanjo, com os golpes aplicados pelo teste e não por cliques. O mesmo comando aceita `janela`, `ds`, `cc` e `ig`. Para testar sem esperar o horário: `/evento bc 30` no chat. Nada foi comparado com o cliente original em execução.

## 21. Grupo, PvP, PK, duelo, guilda e máquina do Chaos

**Prontos:** grupo, combate entre jogadores, assassino e herói, duelo, guilda e o Goblin do Chaos, com as telas originais do cliente. As regras vêm dos arquivos e do código do servidor; as telas e cores, do `main.exe`.

**Máquina do Chaos.** O Goblin (238) fica em Noria (180,103). Há três usos:

- melhoria de +9 até +15, com talismã da sorte e Talisman of Chaos Assembly;
- armas do Chaos e asas, da 1ª à 5ª;
- combinação comum: ingressos do Blood Castle, Devil Square e Illusion Temple, fruta, poções de Bless e Soul e poções de SD.

Bless, Soul e Life também funcionam arrastadas sobre o item na mochila. O servidor calcula a chance, cobra o zen, sorteia e entrega. A página só mostra.

**Divergência entre os dois lados.** O `mix.bmd` do cliente mostra 900.000 de zen no ingresso do Devil Square; o servidor cobra 500.000. Vale o servidor.

**Corrigidos no caminho**

- um texto na frente de um botão da tela engolia o clique, e a lista de combinações não respondia ao mouse;
- a primeira casa do emblema da guilda na paleta é o vazio;
- três testes falhavam por sorte: o das magias lia a mana depois da recuperação natural; o do PvP e o do Chaos Castle deixavam a pessoa morrer. As regras do jogo estavam certas.

**Escolhido por nós ou estimado**

- matar o assassino diretamente também conta para virar herói; no código original uma verificação anterior (`user.cpp:8063`) sai antes disso;
- o convite para a guilda vale 30 s; o do grupo usa os 5 s do original;
- o placar do duelo fica no centro e a senha da guilda usa um formulário;
- os itens da combinação continuam na mochila, e o resultado vai direto para ela;
- os textos em português são resumos nossos;
- os sons `eMix` (sucesso) e `eBreak` (falha) foram escolhidos pelo nome.

**Fora desta etapa**

- Guilda: aliança, rival, guerra e a exigência de Gens. Duelo: plateia e o bônus do vencedor. Grupo: ícones de efeitos dos companheiros.
- Chaos: itens 380, harmonia, socket, pentagrama, brincos, Fenrir, cavalo, corvo, mastery, pedra mágica e lapidária, e as combinações de monstro e de evento.
- As opções especiais das asas ficam guardadas no item, mas ainda não mudam o combate nem aparecem na dica.
- As poções de Bless e Soul e a fruta são criadas, mas ainda não têm uso.

**Provas.** `tests/people.test.mjs` e `tests/chaos.test.mjs` conferem as regras no servidor. Em 3.000 tentativas, a melhoria para +10 deu cerca de 60%, igual ao configurado. `tests/people.mjs` e `tests/chaos.mjs` usam as telas no Chrome e tiram as fotos. `/teste chaos` dá os materiais e só existe na PoC. Nada foi comparado com o cliente original rodando.

## 22. Evoluções das classes

As 16 classes vão da 1ª à 5ª evolução, com corpo, pele, cabelo e nome próprios, pelas 15 missões do servidor.

| Parte | O que funciona | Fonte |
|---|---|---|
| Missões 0 a 14 | exigências, zen, itens, contagem de mortes e prêmios | `ClassQuest.xml`, `QuestInfo.cpp` |
| Conversa | falas e respostas de cada classe na tela original `NpcJobChangeQuest` | `quest.bmd`, `dialog(kor).txt` |
| Itens de missão | caem de monstros da faixa certa, só para quem precisa; em grupo, para cada pessoa no mapa | `QuestInfo.cpp` |
| Contagem | quem mais feriu o monstro, ou o grupo a até 25 casas | `QuestInfo.cpp` |
| Passagens | Barracas de Balgass (3.000.000 de zen) e Refúgio, com o grupo por perto | `NpcTalk.cpp` |
| Salas de Cent e Eunice | entrada, luta, tempo, fim e saída, para até 5 pessoas | `4thQuestArea.xml`, `5thQuestArea.xml`, `ClassQuestZone.cpp` |
| Nível mestre | da 3ª classe em diante; monstros de nível 95 (3ª) ou 160 (4ª) para cima; total máximo 1800; reset desligado (seção 112) | `MasterSkillSystem.cpp`, `Common.ini` |
| Corpos | 2ª, 3ª e 4ª de cada classe; a 5ª repete a 4ª, como no cliente | `main.exe` `0x0163AC05` a `0x0163BE25` |

O nível que vale para itens, viagem, eventos e magias passou a ser o comum mais o mestre. A guilda continua usando só o comum, como no servidor.

**Diferenças entre os dois lados**

- O servidor repete três vezes a tarefa da Rune Wizard na missão 1; o cliente mostra uma. Vale uma vez.
- O servidor dá à Rune Wizard a missão 3 (combo); o cliente não tem fala para ela. Ficou de fora.

**Escolhido por nós**

- o botão Concluir só acende quando tudo está pronto e faz o mesmo que a resposta de concluir;
- as passagens usam a janela de sim ou não, com textos nossos;
- as falas das missões ficam no inglês original do cliente.

**Fora desta etapa**

- as árvores de habilidade: os pontos mestre são guardados, mas ainda não há onde gastar (etapa 4);
- o combo do cavaleiro passou a funcionar no combate na seção 104; a magia Circle Shield e a forma Giant ficam só registradas;
- as três cartas da 5ª classe vão para a mochila sem uso;
- nas salas, os monstros usam só o golpe comum: faltam as magias e o salto de Cent e os bônus de dano de 60 s;
- o MUUN da Slayer e o efeito visual da evolução.

**Provas.** `tests/quests.test.mjs` leva as 16 classes da 1ª à 5ª e a 1800, faz o caminho do cavaleiro por conversa e luta na sala de Cent com duas pessoas. Lá os itens das missões são entregues pelo teste; a queda foi medida à parte: 40.000 sorteios ficaram dentro de 0,3 ponto do 1% configurado. A sala de Eunice (5ª classe) não foi jogada: o teste cumpre essas missões direto. `tests/quests.mjs` clica na tela original e fotografa os corpos. Nada foi comparado com o cliente original rodando.

**Só na PoC:** `/teste nivel N`, `/teste missao` (cumpre a missão aceita) e `/teste evoluir`.

## 23. Dia a dia: conserto, baú, troca, amigos, loja pessoal, Gremory e opções

| Parte | Como funciona | De onde veio |
| :--- | :--- | :--- |
| Conserto | no ferreiro ou pela mochila, um item ou todos | `GameServer/protocol.cpp`; quem conserta: `main.exe` `0x01497CF8` |
| Baú | 120 casas e zen, com senha opcional e taxa | `WarehouseUpdate`, telas `StorageInven` |
| Troca | duas confirmações; qualquer mudança derruba as duas | `Trade` dos dois lados |
| Amigos | lista, conversa e cartas de 1.000 zen, tecla F; sussurro | telas `FriendMenu` e `FriendWindow` |
| Loja pessoal | 20 ofertas de até 5 itens, preço em zen, Bless e Soul; tecla P mostra as lojas abertas e procura item | `PersonalStore.cpp`, `PersonalStoreDS.cpp`, `Common.ini` |
| Baú de Gremory | tecla K; recebe compras, pagamentos, retiradas e o prêmio da 4ª classe; 50 lugares para prêmios, 150 para a loja | `GremoryCase.cpp`, `GremoryCase.xml` |
| Opções | tecla O: ataque automático, nomes, som do sussurro, volume, limite de efeitos | tela `winOption`, `main.exe` `0x009DF82F` |

**Regras da loja pessoal.** O vendedor paga 1% do zen e 3% das joias. Só abre na área segura dos mapas com `AllowPShopOpen=1`. Só entra item com `PersonalStore=1`, sem prazo e sem as seis opções excelentes. O que fica no Gremory vence em 7 dias (prêmios da 4ª classe, no prazo do arquivo). A compra confere se a oferta mudou desde que foi vista.

**Limite de efeitos.** Os botões da tela dizem 5, 7, 9, 11 e 13: é o maior nível cujo brilho aparece. Vale para o que for desenhado depois da escolha.

**Escolhido por nós**

- afastar-se cancela a troca e fecha o baú; a loja fecha ao morrer, viajar ou sair;
- a senha do baú pede a senha da conta, no lugar do código pessoal;
- a caixa de cartas guarda 50 (ESTIMADO);
- as opções ficam no navegador, não na conta, e os valores iniciais são nossos;
- a procura de itens compara o nome no servidor; no original são códigos de item.

**Falta**

- segunda página do baú, juntar pilhas no baú, conversa com três pessoas, foto na carta;
- nas opções, "Dicas na tela" e "Trocar de modo" ficam guardadas sem efeito; "Música" passou a valer na etapa 10 (seção 32);
- as abas Conta e Celular do Gremory nunca recebem nada; os prêmios de eventos seguem indo à mochila ou ao chão.

**Provas.** `tests/daily.test.mjs` (conserto, bau, troca, amigos, loja) e `tests/daily.mjs` (as mesmas e opcoes). Nada foi comparado com o cliente original rodando.

## 24. As magias que faltavam: ajudas, males, invocações, campos e efeitos

Todas as magias com regra no GameServer S22 funcionam na web, menos as da lista "Falta". Os números vêm de `SkillList.xml`, `FormulaData.xml`, `BuffEffectManager.xml` e dos scripts Lua do servidor; o desenho vem do `main.exe`, executado magia por magia (`tools/magias/gravar.cjs`) e guardado em `web/magias`: 222 magias, 38 MB comprimidos, baixados só quando a magia é usada (as maiores são 2089, 5,6 MB, e 2065, 3,7 MB).

| Parte | De onde veio |
| :--- | :--- |
| Ajudas para si, para o alvo e para o grupo, com ícone e tempo | `BuffEffect.cpp`, `BuffEffectSlot.cpp`, `BuffEffectManager.xml` |
| Males: veneno, gelo, atordoar, sono, sangramento e outros | `ObjAttack.cpp`, `BuffEffectManager.xml`, `SkillSettings.ini` |
| Invocações, campos no chão, cargas e magias de grupo | `ObjUseSkill.cpp`, `FormulaData.xml` e scripts Lua |
| Efeitos, sons e gestos | código do `main.exe` executado em emulador |

**Magias só com o gesto.** 18, 62, 66, 215, 276, 284, 426, 642, 2001, 2012, 2036, 2090, 2093, 2095, 2096, 2107, 2108 e 2109 não criaram nenhum desenho em nenhum dos caminhos testados. Na página têm o gesto e o som gravados. O cliente original pode desenhar algo por um caminho que não achamos.

**Estimado ou escolhido por nós**

- forma do golpe de 2001, 284, 52, 78, 225, 731 e 732; a cegueira deixa o monstro parado;
- a invocação 2031 anda pelo menos no ritmo de quem a chamou.

**Falta**

- a resistência a males não entra na conta; 295, 396 e 397 não têm efeito visível até a etapa 5;
- 62, 76, 2098 e 2099 esperam montarias e pets; 275, 44, 45, 46, 57, 73, 74, 269 e 67 a 72 são ensinadas na etapa de guerras; 298 ficou de fora;
- os nomes das ajudas seguem em inglês, como nos arquivos;
- uma magia do Slayer pede `Monster/blade02.jpg` e `blade02_red.jpg`, que o cliente só tem em `Item/texture`; não sabemos se o original as acha lá.

**Provas.** `tests/arts.test.mjs` (todas, grupo, cargas, campos) e `LOTE=1/8` a `8/8 node tests/magic.mjs`. Nada foi comparado com o cliente original rodando.

## 25. Árvores de habilidade da 3ª, 4ª e 5ª classe

| Parte | Como funciona | De onde veio |
| :--- | :--- | :--- |
| 3ª e 4ª classe | botões "3ª" e "4ª" na janela do personagem; pontos, requisitos, melhorias de magias e passivas | `MasterLevelSkillTreeSystem.cpp`, `SkillTree4th.cpp`, `SkillTreeData_3rd.xml`, `SkillTreeData_4th.xml`, telas e textos do cliente |
| Tabuleiro da 5ª | botão "5ª" na janela do personagem; 41 casas, círculos que se completam por cor | `AbilityCard.cpp`, `AbilityTree5th/*.xml` e tela `SkillTree5th` |
| Livro de cartas | 305 cartas; o livro do cliente e o do servidor não têm nenhuma diferença | `particlebook.txt` e `AbilityCardBook.xml` |
| Subir, trocar e converter cartas | gasta cartas iguais, cristais e zen | `AbilityCardLevelUp.xml`, `AbilityCardReduction.xml`, tela `SkillTree5thLevelUpPopup` |
| Fazer cartas | pasta "Cartas da 5ª classe" no Goblin do Chaos | combinações 3001 a 3010 do servidor |
| 24 magias da 5ª classe | mais os golpes extras Nuke, Bolt e Área | servidor, com efeito gravado do `main.exe` |

**Escolhido por nós**

- clicar na casa abre a escolha, e o botão direito retira; o original também arrasta;
- o armazém de cartas em grade (`SkillTree5thInventory`) não é usado: o livro mostra as mesmas cartas;
- habilidades de custo 10 exigem os requisitos; no original essa conferência é pulada.

**Falta**

- 704, 707, 763, 792, 793 e 925 não têm campo de efeito nos arquivos do servidor;
- o texto do cliente diz que 766 e 769 reduzem a espera, mas o servidor não faz isso; seguimos o servidor;
- opções elementais das cartas esperam a etapa 5; zerar as árvores ainda não existe.

**Provas.** `tests/tree.test.mjs` (aprender, contas, circulo, todas, cartas, quinta), `tests/tree.mjs`, `tests/cards.mjs` e `tests/chaos.mjs`.

## 26. Itens avançados: harmonia, encaixes, 380, conjuntos, asas e pentagrama

| Parte | O que funciona | De onde veio |
| --- | --- | --- |
| Harmonia, encaixes, itens 380, conjuntos e opções das asas | efeitos nos números e telas `HarmonyMix` e `SocketMix` | arquivos de `MuServer/Data`, `zSources/GameServer` e telas do cliente |
| Pentagrama e errtels | nascer com elemento e casas, encaixar, tirar com a chance do servidor, opções ativas e conjuntos | `PentagramSystem.cpp`, `Pentagram*.xml`, `Errtel*.xml` |
| Dano elemental | segundo golpe com a cor do elemento, tabelas de relação PvE e PvP, crítico, males da Radiance e magias 720 a 722 | `PentagramSystem.cpp`, `Skills/Common.lua` e `main.exe` |
| Misturas do Adniel | 17 combinações: criar, subir nível e posto, casa de Radiance, asa, mestre, opções e trocar elemento | `PentagramMixSystem.cpp` e tela `ElementalMix` |
| Janela do pentagrama e aba Elemental | encaixes, postos, cinco elementos e linhas 80 a 116 da ficha | telas `Pentagram` e `CharacterInfoFrame`, `CharacterInfoSetup.txt`, `0x00956C6C` e `0x0089B4F5` |
| Elemento dos monstros | ícone ao lado do nome | `Monster*.xml`, Spawn e tela `hudPlayerName` |

**Escolhido por nós**

- botão direito num pentagrama da mochila abre a janela dele; para vestir, arraste;
- botão direito num errtel encaixado pede para tirá-lo;
- só se encaixa ou tira com o pentagrama na mochila: é o que diz o texto 3725 do cliente, embora o servidor original não confira;
- elementos diferentes nunca se encaixam, também na casa de Radiance: recusa do cliente aplicada a todas as casas;
- paralisia deixa a pessoa a um terço da velocidade (ESTIMADO); o servidor original só corta a cura e a recuperação.

**Falta no pentagrama**

- opções estendidas: nenhum arquivo as entrega (a marca elemental foi feita na seção 66);
- Guardião e cavalo somam desde a seção das montarias;
- as magias 720 a 722 funcionam, mas o desenho delas não foi conferido;
- nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/gear.test.mjs`, `tests/element.test.mjs`, `tests/forge.mjs` e `tests/elemental.mjs`.

### 26.1. Núcleo de asa, maestria, lendários, brincos e o desenho próprio dos itens

| Parte | O que funciona | De onde veio |
| --- | --- | --- |
| Núcleo das asas da 5ª classe | criar, subir até +15, encaixar e tirar; soma em dano, magia, maldição e números elementais | `WingCoreOption.xml`, `WingCoreSystem.cpp` e tela `SlottedWingInfo` |
| Mapas 122 a 147 | penalidade de dano para quem não tem o equipamento pedido | `MapPenalty.xml` |
| Maestria | 2517 combinações de grau e a alma do herói antigo | `MasteryItemMixInventory.xml`, `EnchantItemMix.cpp` |
| Lendários | fases com pedras comuns ou de elite, conjunto, opções das armas e bônus | `ChaosBox.ini`, `Items/Legendary/*.xml` |
| Brincos | nove edições: opções, par, defesa elemental, nível até +15, edição seguinte e pedra lapidar | `EarringAttribute.xml`, `PentagramMixNeedSource.xml`, `MasteryItemMix.xml` e `ChaosBox.cpp` |
| Desenho próprio | 2249 itens com as camadas de luz e cromo que o cliente desenha, com 386 texturas | `0x014E2D7C` do `main.exe`, executado por `tools/shine.mjs` |

**Cliente e servidor comparados.** `item.bmd` com `ItemList.xml` (`tools/conferir-itens.mjs`): números de combate e requisitos iguais; só a durabilidade de alguns itens sem uso em combate difere. As tabelas do núcleo, dos graus, da maestria, dos lendários e dos brincos conferidas batem, com uma exceção: **do +7 ao +14 do brinco, o cliente guarda 60 % de chance e o servidor 80 %**. Vale o do servidor.

**Escolhido por nós**

- as combinações dos brincos ficam na tela do Goblin; a tela própria `winEarringUpgrade` ainda não é usada;
- dez Jewel of Soul na caixa seguem dando poção, não pedra lapidar; as outras cinco joias dão a pedra;
- clicar no resultado troca entre os resultados possíveis; o núcleo não se mexe com troca, loja ou baú aberto.

**Limites**

- a cor das camadas que pulsam é a média de oito instantes, sem animação; o deslize da textura e as malhas escurecidas ficaram fora;
- itens que usam o mesmo modelo herdam a regra de desenho; os itens 6787 e 6789 (Maple Charm) não têm modelo no próprio cliente: o `ItemList.xml` diz `Empty`. O 6624 desenha certo (seção 67);
- o imposto do castelo não é cobrado (etapa 9); o Guardião e o cavalo somam junto das montarias (etapa 6);
- nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/refine.test.mjs` e `tests/refine.mjs`.

## 27. Etapa 6 — montarias, ajudantes, corvo e Guardiões

**O que funciona.** Uniria, Dinorant, cavalo negro, Divine Horse, os quatro Fenrir e os 16 Guardiões carregam a pessoa na tela. Oito ajudantes acompanham a pessoa e o corvo pousa no ombro e luta em três modos. Montar e descer: botão direito no item da mochila, botão ao lado da barra ou Ctrl+Z.

- Bônus, desgaste, experiência dos bichos, velocidade, mapas proibidos e requisitos vêm de `PetSettings.ini`, `GuardianItemOption.xml`, `FormulaData.xml` e `PathSystem.cpp`.
- **Treinador** (NPC 226), na tela `GuardianMix` do cliente: reviver cavalo e corvo, criar, subir, evoluir e trocar o conjunto do Guardião, e evoluir para os bichos divinos. Receitas: `GuardianItemMix.xml`, comparado linha a linha com `GuardianMix.txt` do cliente.
- **Goblin do Chaos**: Dinorant (10 Unirias cheias) e as quatro etapas do Fenrir, com o preto (armas) e o azul (armaduras).
- **Conserto com Jewel of Bless**: enche o Guardião; no Fenrir tem 60 % de chance de recuperar de 50 a 199.
- Atacar montado faz a montaria sumir por 3 segundos e a pessoa lutar a pé, como no cliente (`0x01173ED0`).

**Estimado ou escolhido por nós.**
- Assento do Fenrir (o modelo não tem o osso que o cliente procura); ritmo da pessoa montada, 7,5 quadros por segundo; movimento e tamanho do anjo e do diabinho; voo do corvo até o alvo.
- Correr montado começa com velocidade acima de 15; toda magia de ataque faz descer (no original, só parte delas); entrar no Chaos Castle desmonta sozinho.
- Com cavalo e Guardião em uso ao mesmo tempo, aparece o Guardião. Item em uso não sai da mochila. O modo do corvo não fica gravado (as ordens dele estão na seção 66).
- O botão da montaria usa a última montaria usada; o original guarda essa escolha de outra forma.
- A tabela de experiência dos bichos divinos usa `FormulaData.xml`, porque a rotina original está protegida.

**Falta.** Poeira e brilhos das montarias, Dinorant voando com animação própria, ajudante que recolhe zen, resistências do conjunto elite (só aparecem na dica) e o imposto do castelo nas misturas (etapa 9). Nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/mounts.test.mjs`, `tests/trainer.test.mjs`, `tests/chaos.test.mjs`, `tests/mounts.mjs` e `tests/trainer.mjs`.

### 27.1 MUUN

**Conferido nos dois lados.** Os 388 MUUNs, as 78 opções e as opções do prazo são iguais em `Data/MuunSystem/*.xml` (servidor) e `Data/Local/muun*.bmd` (cliente): nenhuma diferença.

**O que funciona.**
- Inventário próprio, na tela original, tecla **Y**: duas casas em uso e cinco páginas de vinte. O botão direito põe em uso ou guarda. Não se usam dois iguais nem dois de posto 4 no prazo (a Aries é a exceção do servidor).
- As opções entram nas contas: ataque, magia, crítico, excelente, defesa, dano recebido, conserto, experiência, zen e elemental. As que são "só contra monstros" não valem contra pessoas. Valem conforme nível, hora, dia da semana ou tempo em uso, e o bônus extra acaba com o prazo.
- MUUNs que atacam batem no último alvo, a até 4 casas, com o intervalo de cada um.
- Subir de nível, evoluir com a pedra certa, encher o conversor até virar Wizardry Stone, consertar com Jewel of Life e desgastar com o dano recebido.
- A Monica troca Wizardry Stones por pedras de evolução na tela original. Ovos e caixas (`20,142` a `20,147`) e a compra do conversor nas lojas já entregam no inventário de MUUN.
- Os dois em uso aparecem ao lado da pessoa para todos, com modelo, tamanho, lugar e ritmo de `muunrenderinfo.bmd`: ficam parados, brincam, seguem e atacam.

**Escolhido por nós.** O conversor do código do servidor é o `13,239`, mas as lojas vendem o `16,239` e a Monica pede a pedra `16,240`: aceitamos os dois e devolvemos a pedra do mesmo grupo. Ao atacar, o bicho vira para o alvo. Juntar dois itens pede confirmação. Textos em português.

**Feito depois (seção 63).** Montar, casa do herói, escolher qual acompanha, ovos antigos e vender. **Falta.** O brilho próprio de cada um (`muunmeshinfo.bmd`) e os brilhos dos montáveis foram feitos na seção 64; as ordens do corvo, na 66.

**Mouse nas telas.** Um desenho sem função deixou de impedir o clique no botão que está atrás dele, na mesma janela, como no Flash. Uma janela continua cobrindo a de trás.

**Provas.** `tests/muun.test.mjs` e `tests/muun.mjs`.

## 28. Etapa 7 — missões e MU Helper

### 28.1 Missões

**Conferido nos dois lados.** O cliente e o servidor têm as mesmas 484 missões comuns e 186 missões guia. Só o teto de nível difere (1700 no servidor, 1800 no cliente): vale o servidor.

**O que funciona.**
- Conversa com o NPC, janela da tecla **T** com seis abas e resumo no canto, nas telas originais (`NpcQuestProgress`, `MyQuestInfo` e `winQuestSummary`).
- Aceitar, desistir, cumprir e receber o prêmio: derrotar monstros, levar itens, falar com alguém, chegar a um lugar, subir de nível e entrar em eventos.
- O botão "ir" leva ao mapa certo e a pessoa caminha até o ponto. A caminhada é feita pelo nosso servidor.

**Limites declarados.** As falas estão em inglês, como no cliente. As missões de Gens esperam a etapa 9. A missão 1 está desligada nos arquivos do servidor. O NPC 257 abre direto a lista de missões; o original mostra antes um diálogo com opções. O Chaos Castle conta também para quem perde.

### 28.2 MU Helper

**De onde vieram as regras.** Custo, nível e tempo: `MuHelper.xml` e `gObjMuBotPayForUse`. Comportamento: `OfflineLevelling.cpp`, o caçador do próprio servidor, que lê as mesmas opções. Opções e posições: as telas `MacroMain` e `MacroSub` do cliente.

**O que funciona.**
- Tecla **Z** abre as opções; **Home** ou o botão do alto liga e desliga. A tela guarda tudo no personagem.
- Exige nível 80 e campo aberto. Cobra zen a cada 5 minutos (nível × 7 × a taxa da faixa, de 1 a 5) e para com 1000 minutos de uso ou quando o zen não basta.
- Caça no alcance escolhido, contado do ponto de partida, com magia básica, duas magias com regra (por tempo ou por quantidade de monstros), combo do cavaleiro e golpe comum.
- Bebe poção de vida e de mana, cura, mantém ajudas, ajuda e cura o grupo, conserta itens, cuida do MUUN e do Guardião, volta ao ponto e aceita grupo de amigos e da guild.
- Recolhe tudo ou só o escolhido: joias, conjuntos, excelentes, zen, MUUN e até 12 nomes.
- As poções de elite `14,70` e `14,71` passaram a funcionar, com os valores de `Common.ini`.

**Escolhido por nós.**
- O ajudante roda **no servidor**; no jogo original ele roda no cliente e o servidor só cobra.
- Os valores de quem nunca abriu a janela; não os achamos nos arquivos.
- Andar por conta própria muda o centro da caça. "Alvo agrupado" escolhe quem tem mais vizinhos a até 2 casas.
- "Aproximar" leva a pessoa a uma casa do alvo antes da magia: seguimos o texto da tela ("Use skills closely"), pois o servidor não lê essa opção.
- Um monstro sem caminho é deixado de lado por 4 segundos, e um item que não coube, por 30.
- Morrer, trocar de mapa, duelar ou entrar na área segura desliga. Com troca, baú ou loja aberta, ele espera.

**Falta.** Itens de ajuda (as três casas da tela), o Helper Plus e o registro de caça (tecla End). O Drain Life e o Bat Flock seguem as regras lidas, mas não têm teste próprio. Nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/missions.test.mjs`, `tests/missions.mjs`, `tests/helper.test.mjs` e `tests/helper.mjs`.

## 29. Etapa 8 — invasões, chefes e mais eventos

**De onde vieram as regras.** Os arquivos `MuServer/Data/Events` e os processos do GameServer de cada evento. Magias, ações e ritmo dos monstros foram comparados com `Local/monsterskill.bmd` do cliente: 138 de 150 monstros são idênticos nos dois lados e 12 têm diferença pequena. Nesses casos vale o servidor.

**O que funciona.**
- **Invasões:** Dragão Vermelho, Rei Esqueleto, Mago Branco e Dourada, nos horários do servidor.
- **Kalima:** mapa perdido, portal e os sete andares.
- **Raklion (Selupan), Kanturu (Maya e Nightmare, Torre do Refino), Medusa e Loren Deep:** fases, portas, limites de pessoas e prêmios.
- **Magias dos monstros:** cada chefe usa a própria lista, com chance, alcance e ação do modelo.
- **Doppelganger:** até quatro grupos, um caminho para cada um, monstros em bandos, baús, expulsão com três passagens, batalha final e baú do vencedor.
- **Illusion Temple:** duas equipes, dez pedras, relíquias, rodadas, quatro magias do evento (teclas A, S, D e F, como na tela) e prêmios.
- **Telas originais:** `KanturuEvent`, `CursedTempleinfo`, `CursedTempleScore` e `CursedTempleResult`. A barra do Doppelganger não é uma tela GFx: foi desenhada com as imagens `Double_*` e as medidas lidas no `main.exe`.

**Escolhido por nós.**
- A janela de eventos substitui a conversa com o NPC na entrada do Doppelganger e do Illusion Temple.
- As magias de Restrição e de Queima-Escudo, sem alvo marcado, pegam o inimigo mais perto no alcance.
- Shift com a roda do mouse troca a magia do templo e Shift com o botão direito a usa. O texto do cliente fala no botão da roda, que aqui gira a câmera.
- A barra do Doppelganger fica presa à direita em telas largas.
- `/evento dg` e `/evento it` dispensam o mínimo de pessoas, só para teste.
- Os textos são tradução ou paráfrase.

**Falta.**
- Efeitos visuais das magias dos chefes: o dano e a ação existem, o desenho próprio não.
- Maya não tem corpo nos arquivos do cliente; as mãos têm comportamento simplificado.
- Resistência aos males só em parte; magias especiais de elemento 27 ou maior; invocação só na Selupan.
- Doppelganger: a contagem de golpes que empurram não foi confirmada, e o Ice Walker fora do caminho não conta como passagem.
- Illusion Temple: troca de aparência, moeda e ranking do evento, e o ajuste de pontos da Elfa de energia.
- Contribuição de Gens nos dois eventos: etapa 9.
- Ligados no servidor, mas ainda não portados: Crywolf, Acheron Guardian, Arca Battle, Labirinto, chefe em grupo, God of Darkness, Ferea, Nixies, Evolution Monster, Tormented Square, Chaos Castle Survival e os minijogos. (Situação da época: todos foram portados depois, menos os minijogos.)

Nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/invasions.test.mjs`, `tests/raids.test.mjs`, `tests/groups.test.mjs` e `tests/rooms.mjs`.

## 30. Etapa 9, primeira parte — Gens, alianças, rivais e guerras de guilda

**De onde vieram as regras.** `GensSystem.xml`, `GensSystem.cpp`, `GuildClass`, o tratamento de relações em `protocol.cpp` e os textos do cliente e do servidor. As telas são as originais (`GensRanking`, a janela da guilda e o nome sobre a cabeça, com os 28 brasões).

**O que funciona.**
- **Gens:** entrada com o Duprian (Lorencia) ou com o Vanert (Noria) a partir do nível 50, contribuição por vitória, postos, colocação, prêmio do mês, saída, janela na tecla B e brasão ao lado do nome.
- **Vulcanus como mapa de batalha:** só entra quem tem Gens; os do outro lado são inimigos, não aparecem pelo nome e não são ouvidos. A morte lá não derruba itens, não tira experiência e não faz ninguém fora da lei.
- **Alianças e rivais:** pedido pela tecla D, janela da guilda com as duas abas, saída, retirada e fim da rivalidade.
- **Guerra de guildas:** `/war Nome` pelo mestre, 20 pontos para vencer, morte de mestre vale mais, placar na tela.
- **Conversas:** `@@` para a aliança e `$` para o Gens.
- O vencedor do Doppelganger recebe a contribuição de Gens que faltava na etapa 8. No Illusion Temple o arquivo do servidor não traz esse valor, por isso fica zero.

**Mudança para quem já joga.** Criar guilda ou entrar em uma passou a exigir Gens, como no servidor. Grupo e guilda não misturam os dois lados.

**Corrigido no caminho.** O resumo de missões, à direita, podia aparecer com as linhas vazias; isso já acontecia na etapa 7. A lista da tela calculava uma posição inválida antes de receber os dados.

**Escolhido por nós.** O prazo de 30 segundos para responder aos pedidos, o placar da guerra no centro da tela (como o do duelo) e "Receber o prêmio" e "Sair do Gens" dentro da conversa de missões.

**Falta.** A guerra de futebol (BattleSoccer) não foi portada. Os bônus de experiência e de itens do mapa de batalha estão zerados no arquivo do servidor e não foram ligados. Nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/gens.test.mjs` (servidor) e `tests/gens.mjs` (página, com duas pessoas).

## 31. Etapa 9, segunda parte — Castle Siege

**De onde vieram as regras.** `CastleSiege.xml` e os demais XML do castelo, `CastleSiege.cpp`, `CastleSiegeSync.cpp`, `GateSettings.xml` e o `main.exe`, lido para os modelos, as poses e o cenário. O endereço de cada rotina está em `wiki/Main_EXE.md`.

**O que funciona.**
- **Ciclo de 14 dias:** inscrição, entrega das marcas do senhor, escolha das três guildas de maior pontuação, preparação, cerco de duas horas e fim. O estado fica em `castelo.json`, ao lado das contas.
- **Cerco:** cada lado na sua área, seis portões com alavanca, quatro estátuas, barreira, nove torres de canhão, máquinas de ataque e de defesa, os dois interruptores e o registro de 60 segundos na coroa. Quando a coroa é registrada, os lados trocam.
- **Portões e estátuas:** Potion of Bless e Potion of Soul funcionam como no servidor; sem poção o dano é de 5% e a arma gasta.
- **Dano entre pessoas:** 40% contra o outro lado e 20% contra o próprio. A morte no cerco não tira experiência nem faz fora da lei.
- **Pedra da vida e soldados contratados,** usados a partir da mochila.
- **Magias 67 a 72** (atordoar, soltar, mana, invisibilidade e as que as desfazem), por cargo na guilda e com as mortes que cada uma pede.
- **Administração do castelo:** consertar e melhorar portões e estátuas, impostos das lojas, do Chaos e da zona de caça, cofre e combinação do senhor.
- **Porteiro da zona de caça,** na tela original (`NpcGateKeeper`), com preço e acesso definidos pela dona.
- **Prêmios do cerco,** entregues no baú de Gremory. Marca do castelo ao lado do nome.

**Corrigido no caminho.**
- Portões, estátuas, torres, máquinas e alavancas não tinham modelo na página: a leitura do cliente só cobria os monstros fixos dos mapas.
- O vale de Loren não tinha regras de desenho. Caixas de marcação azuladas, que ninguém deve ver, apareciam pelo mapa. Agora ele tem os dois cenários do cliente: em paz e com os destroços do cerco.
- Portão aberto fica recolhido e não pode ser clicado. Portões e estátuas somem na hora em que quebram. As estátuas só aparecem durante o cerco.

**Escolhido por nós.**
- O ciclo começa à meia-noite do dia em que o arquivo do castelo é criado, porque o servidor não traz uma data.
- As conversas do castelo usam a tela de conversa com NPC. No cliente elas são janelas antigas, sem arquivo de tela.
- A pedra cai em 2,76 segundos, o tempo do desenho do cliente (seção 67). O de recarga da máquina (5 segundos) é **estimado**.
- As alianças só ficam congeladas durante o cerco.
- `/castelo dona|inscricao|marcas|cerco|fim [segundos]` existe só para teste.

**Falta.**
- O desenho da pedra no ar e o efeito dos portões e estátuas quebrando.
- As pedras das máquinas ferem pessoas, mas não portões nem monstros.
- Guardian (item 13,11 sem nível) não foi lido.
- Magias 44, 45, 46, 57, 73, 74, 269 e 275: nenhum item do servidor as ensina, por isso ninguém as aprende.

Nada foi comparado com o cliente original em funcionamento.

**Provas.** `tests/siege.test.mjs` (servidor, quatro partes) e `tests/siege.mjs` (página, com duas pessoas).

## 32. Etapa 10 — música, sons, efeitos, clima e bichos dos mapas

Tudo saiu do `unpacked_main.exe`, executado pedaço a pedaço num emulador: as rotinas do cliente rodam de verdade e nós gravamos o que elas criam. Nada foi desenhado por nós.

**Música e som de fundo** (`tools/sons.cjs` → `web/sons.json`, `web/sound.js`). 94 mapas com som de fundo e 90 com música, conforme o mapa, a área segura, o tipo de chão e o atributo da casa. Castelo, Kanturu, Illusion Temple, Raklion, Devil Square e Doppelganger trocam de música com o andamento do evento, avisado pelo servidor. Respeita o volume e a opção "Música".

**Vozes dos monstros.** 242 fichas têm sons de andar, golpear e morrer, nos mesmos momentos e com o mesmo sorteio do cliente.

**Efeitos presos aos objetos** (`tools/magias/cenario.cjs` → `web/cenario/`). Fogo, fumaça, cachoeiras, nuvens, vaga-lumes e luzes de 576 objetos, em 102 mapas. A rotina `0x01607C79`, que cria a maior parte deles, não tinha sido executada antes.

**Clima** (`tools/magias/clima.cjs` → `web/clima/`). Neve, chuva com respingo, folhas e bolhas em 41 mapas; nos mapas 100, 101, 110 e 111 o clima depende do trecho em que a pessoa está. Lorencia segue com as folhas que já tinha.

**Bichos.** Morcegos e ratos na Masmorra e nos mapas 116 a 120, morcegos na Torre Perdida, borboletas em Noria, corvos no Blood Castle, insetos no mapa 6 e seis tipos de peixe em Atlans. A velocidade dos peixes de Lorencia estava baixa demais (sorteava de 0 a 3; o cliente usa de 6 a 9) e foi corrigida.

**Imagens com o mesmo número.** Nuvem, areia, fumaça e queda d'água têm arquivos diferentes conforme o mapa. `tools/magias/imagens.cjs` pergunta ao carregador do cliente qual vale em cada um.

**Armadilha 106 de Kanturu.** Só aparece no mapa 39: o cliente não traz o modelo dela no 38.

**Escolhas nossas e estimativas:**
- altura da música (0,6) e do som de fundo (0,5);
- os efeitos de objeto tocam até 2.800 unidades do herói, com no máximo 24 luzes ao mesmo tempo;
- cada efeito é uma volta de cerca de 4 segundos, gravada em chão plano, no ângulo mais comum do objeto, e depois girada; o tamanho acompanha a escala do objeto na proporção medida;
- o clima é uma volta de 5 segundos em volta do herói; a mudança lenta do vento não é reproduzida;
- ritmo das asas e tempo até o pássaro pousar; o brilho das águas-vivas fica fixo, no cliente ele pulsa.

**Não reproduzido:** sons sorteados do castelo; dragões de Icarus, baleias e cardumes pequenos de Atlans, águia do mapa 51 e bichos dos mapas 8, 33, 34, 54, 128 a 130, 133 e 134; ondulação do chão e reflexos de cromo.

**Mapas sem cenário.** Os 20 mapas da seção de mapas continuam sem cenário: conferido outra vez, o cliente não traz as pastas nem aponta para outras. Do 115 só existem o relevo de passagem e a luz.

**Prova:** `node tests/sound.mjs` e `node tests/scenery.mjs [mapa:tipo | mapa:c | mapa:b ...]`. Magias regravadas depois da mudança nas ferramentas saíram idênticas, byte a byte. Nada foi comparado com o cliente original em funcionamento.

## 33. Loja do jogo (tecla X)

**O catálogo é o do servidor** (`MuServer/Data/CashShop/512.2014.124`, regras de `CashShop.cpp`). As figuras e medidas da janela são as do cliente (`Interface/InGameShop`, classe `CNewUIInGameShop`).

- **Os catálogos do cliente e do servidor não combinam.** Nenhuma categoria é igual, e só 2 dos 394 produtos do cliente têm o mesmo código no servidor. Na loja original deste pacote, quase toda compra daria erro. Os arquivos de `MuServer` e `MuClient` não foram alterados.
- **Os nomes das abas são escolha nossa**, porque as categorias do servidor não têm nome em arquivo nenhum.
- Das 237 ofertas, 169 funcionam na versão web. As outras aparecem apagadas e **não são vendidas**: Chaos Cards, Lucky Tickets, Rare Tickets, chaves, Magic Backpack, Vault Expansion, anéis de transformação, Contratos, bênção da Eunice, passes de temporada, ingressos de Varka e do Illusion Temple, pacotes que trazem algum desses itens e os ingressos de canal pago sem nível de VIP.
- **VIP:** no servidor original, `VIPSystem.xml` está com todos os bônus em zero. Na versão web ele tem bônus próprios (seção 35).
- Funciona: comprar, baú da loja, presentes com recado, selos e pergaminhos (somam o tempo que resta, até 50 dias, e continuam depois da morte), itens com prazo, amuletos ligados na mochila, anéis e colares, frutas de reinício, talismãs, caixas da sorte, poção de SD e cartas que liberam Summoner e Rage Fighter.
- **Moedas:** a configuração do servidor não dá nenhuma a quem joga. `node tools/moedas.mjs <conta> <wcoin|goblin> <valor>` credita. Não há pagamento de verdade.
- Escolhas nossas: item com prazo não se vende, não se troca, não se larga e não se conserta; linhas da lista do baú e lugar dos textos nas caixas de compra seguem os quadros das figuras (não conferidos no `main.exe`).
- Corrigido de passagem: o ovo de MUUN que sorteia zen (1 em 5) agora entrega o 1 milhão de zen.

Testes: `cash.test.mjs` (servidor) e `cashshop.mjs` (tela, com fotos `loja-x*.png`). Nada foi comparado com o cliente original em funcionamento.

## 34. Administração, contas, segurança e carga

### Página de administração

Endereço e porta próprios (`http://localhost:8091`), com senha própria; o endereço do jogo não a entrega. Só atende no próprio computador do servidor; de longe, chega-se por túnel SSH.

- Mostra quem está jogando, memória e atraso do servidor. Envia avisos e mensagens e desconecta pessoas.
- Contas: busca, criação, crédito de moedas, troca de senha, bloqueio com prazo e motivo. Bloquear não apaga nada.
- Antecipa eventos e chama invasões. Liga a manutenção, abre ou fecha o cadastro e faz cópia de segurança.
- Tudo que é feito fica em `administracao.log`, sem senhas.
- Ainda não edita itens nem níveis de personagens.

### Contas

- O cadastro fica na tela de entrada, com a janela original do login. O botão é nosso: não há cadastro no cliente original.
- As contas passaram de um arquivo único para um banco SQLite (`contas.db`). O `contas.json` antigo é lido uma vez e fica intacto. O banco do servidor original não é lido nem alterado.
- A gravação sai em até um segundo e só com as contas que mudaram. Numa queda de energia perde-se no máximo esse segundo.

### Segurança

- **Corrigido:** o servidor entregava qualquer arquivo da pasta do cliente, inclusive uma chave `.pem`, scripts `.lua` e programas. Agora saem só os 12 tipos que o jogo usa.
- Publicado (`MU_SITE`): só o endereço certo é aceito, o cookie exige HTTPS, não há comando nem conta de teste, e o personagem novo recebe só o que o arquivo do servidor dá.
- Limites por conta e por endereço de rede para login e cadastro, e no máximo quatro conferências de senha ao mesmo tempo.
- O protocolo não passou por auditoria de terceiros.

### Muita gente

Robôs em conexões de verdade, andando, lutando e conversando, com tudo neste computador (`node tests/load.mjs`). Não mede a internet, nem a placa de vídeo de quem joga, nem o processador da futura VPS.

| Pessoas | Onde | Ida e volta (99%) | Uso de um núcleo |
| :--- | :--- | :--- | :--- |
| 300 | espalhadas em 10 mapas | 25 ms | 47% |
| 300 | juntas em Lorencia | 66 ms | 47% |
| 500 | espalhadas | 79 ms | 71% |
| 500 | juntas (antes do último ajuste) | 440 ms | 93% |
| 1000 | espalhadas (antes do último ajuste) | 1,1 s | 100% |

O limite padrão ficou em 300. A busca de caminho dos monstros gastava quase todo o tempo: reaproveitando a memória, 100 pessoas caíram de 93% para 22% de um núcleo, com caminhos iguais em 18.000 comparações.

### Publicação

`node tools/pacote.mjs <pasta>` monta só o que o jogo lê (184 MB, mais uns 4 GB dos recursos do cliente com `--com-cliente`) e confere que não vai senha. Oito testes de servidor passaram dentro do pacote; dois não valeram ali: `server` usa uma ferramenta que compara com arquivos que não vão junto, e `siege` estourou o tempo com cinco testes simultâneos (os dois passam no projeto). O roteiro está em `web-poc/publicar/LEIA-ME.md`. **Nada foi publicado.** Linux, Caddy e HTTPS não foram testados.

## 35. VIP com bônus de experiência e de itens

| VIP | Preço por 30 dias | Experiência | Itens dos monstros |
| :--- | :--- | :--- | :--- |
| Bronze | 5.000 WCoin | +50% | +50% |
| Silver | 7.500 WCoin | +100% | +100% |
| Gold | 10.000 WCoin | +150% | +150% |
| Platinum | 12.500 WCoin | +200% | +200% |

Preços e prazo são do servidor; os bônus foram escolhidos pelo dono em 23/12/2026 e ficam em `web-poc/server/vip.json`. **`MuServer/Data/VIPSystem.xml` não foi alterado:** no servidor original o VIP continua sem bônus.

- Vale para a conta toda, a qualquer hora do dia. Os selos de experiência multiplicam por cima, como em `user.cpp:11363`.
- **O sorteio de itens é nosso.** Em `ItemDropControl.cpp:1107` o total do sorteio cresce junto com o bônus, e +200% só levaria a chance da lista geral de 7,5% para 8%. Aqui cada 100% é mais um sorteio de item, sem zen a mais; em 40.000 mortes, o +200% deu três vezes mais itens.
- Não vale para o zen, para os itens de missão nem para os mapas de batalha dos Gens, onde o servidor também não dá bônus de itens.
- Comprar de novo o mesmo nível soma o prazo. Subir de nível **converte o que resta em proporção** (Bronze 1, Silver 2, Gold 3, Platinum 4): quatro semanas de Bronze viram uma de Platinum. Foi pedido do dono; no servidor original (`IGC_VipAdd`) a troca é de um dia por um dia. Nível menor que o atual é recusado, como lá.
- Selos e bichos com bônus de itens continuam na conta original, com o mesmo ganho pequeno.

## 36. Bônus de experiência e itens por horário

A administração tem a aba **Bônus**: liga e desliga, e define até 20 horários com dias da semana, começo, fim, XP a mais e itens a mais. Vale na hora e fica em `dados/ajustes.json`.

- **Origem:** `BonusEvent.cpp` e `BonusEvent.xml`. O arquivo do servidor tem quatro horários por dia (2h, 8h, 14h e 20h, duas horas cada). O painel começa com eles na lista, **desligado**.
- **Conta:** pela fórmula 0 do `ExpCalc.lua`, o `ExpMultiplier="1.5"` **soma** à taxa: são +150%, ou 2,5 vezes, e não 1,5 vez. O bônus soma com o do VIP; os selos multiplicam por cima.
- **Itens (nosso):** usa os sorteios extras do VIP (seção 35), para o valor do painel ser o ganho real.
- **Horários (nosso):** um horário pode passar da meia-noite e acaba no começo do minuto final; o servidor inclui esse minuto. Há aviso no começo, no fim e a quem entra.
- **Hora:** é a do computador do servidor, mostrada no painel. `publicar/mu-web.service` fixa `America/Sao_Paulo`; não foi testado em Linux.

**Provas.** `tests/admin.test.mjs` e `tests/admin.mjs` (`results/admin-bonus.png`).

## 37. Loja de Ruud e caixas de prêmio

**Loja do Priest James** (NPC 725). Dados de `RuudShop.xml` (204 ofertas: a lista de cada classe e 58 comuns, `Class="-1"`), regras de `RuudStore.cpp`, tela `RuudShopFrame` do cliente.

- O item é sorteado na compra. Armas de maestria (`Exc="-10"`) usam os jogos de opções de `MasteryWeaponExcellentOption.xml`, com as chances de sorte, magia e bônus de lá.
- **Fechados por enquanto:** os cinco conversores de alma de monstro (14,460 a 14,464), que dependem do sistema Monster Soul.
- O original fecha a loja depois de 60 segundos; aqui ela fecha ao se afastar do NPC (nosso).
- O nome comprido ocupa as duas linhas da oferta (nosso; o cliente tem ali o nome da temporada, em coreano).

**Caixas.** `ItemBagScript.lua` lista todas: 102 se abrem com o botão direito e 60 se largam no chão. O tipo do item (`KindB` 72 ou 71) confirma a divisão, e as duas formas usam o saco de prêmios do servidor. Para abrir na mão valem as regras de `CGReqUseInventoryItemBag`: menos de 1,9 bilhão de zen e um espaço de 4 por 4 livre. Antes, só a Luck Box abria.

- As caixas de maestria são a fonte de Ruud: `RuudPerLevel` e `RuudPerML` não estão configurados no servidor.
- **Fora do alcance no original também:** a caixa 20,85 está na lista de abrir na mão com o tipo 71 e o servidor a recusa.

**Provas.** `tests/ruud.test.mjs` (as 204 ofertas e as 162 caixas, nas 16 classes) e `tests/ruud.mjs` (`results/ruud.png`).

## 38. Chefes que faltavam

Arquivos: `server/bosses.mjs` (Lord of Ferea, Nix, God of Darkness), `server/together.mjs` (Chefe em grupo, evento 7), `server/evomon.mjs` (Evolution Monster) e `web/bosses.js` (telas `BossHPUI` e `MonsterCompensation`).

| Chefe | Como funciona | Fonte |
| :--- | :--- | :--- |
| Lord of Ferea (mapa 112) | esfera de cristal, quatro bandos em 90/70/50/30% da vida, porta fechada, minas (95% da vida atual), redemoinho (80%), rugido com cura enquanto o Ferea General vive; volta em 18 a 23 h, ou 5 min se vencer | `Ferea.cpp`, `FereaBossZone.xml` |
| Nix (113) | custa 1 Fragmento, uma pessoa ou grupo de até 5, 15 min; cristais em 90/30/10%, gelo do diabo com três abrigos em 80/50/5%, sopro e bombas; saco de prêmio para cada pessoa | `NixiesLake.cpp`, `NixiesBossZone.xml` |
| God of Darkness (122) | portões 588 e 589 com pergunta, até 10 pessoas; Water e Swamp Monster, depois o chefe, 10 min cada; morte em área a menos de 6 casas | `GodOfDarkness.cpp/.xml` |
| Chefe em grupo (139) | todo dia às 20:00, ingresso 20,109, 4ª evolução; dois chefes sorteados de 700 milhões de vida, 5 min; prêmio com 1 milhão de dano, mais um para maior dano e último golpe, no baú de Gremory | `BossBattleEvent.cpp`, `BossBattleTogether.xml` |
| Evolution Monster | o primeiro a bater vira dono; vencido, volta 15 s depois mais forte; a partir do nível 2 dá uma carta entre cinco; pode virar dourado; pergaminho 14,244 chama um | `EvoMon.cpp`, `EvolutionMonsterEvent.xml` |

**NOSSO / ESTIMADO:** o ponto (70,218) onde se pede a entrada do Nix, pois o ponto do cliente não foi achado; a largura (30°) e a volta do sopro, que no original o cliente informa; o desenho das marcas de perigo no chão, com texturas do cliente; a caixa do Evolution Monster vai para a mochila, porque o inventário de evento ainda não existe. O arquivo do God of Darkness traz cura -1 para o Water Monster: ele volta ao canto, mas não se cura. O nível 124 do Evolution Monster pediria quatro magias; o 681 só tem três.

Os corpos de 15 chefes e ajudantes foram extraídos do cliente (`tools/monstros.cjs novos`); sem ação própria nas magias, por falta do dado: 791 a 794 e 924.

Testes: `node tests/bosses.test.mjs [ferea|nix|trevas|grupo|evo]` e `node tests/bosses.mjs` (tela). Atalhos: `/evento ferea|nix|trevas` e `/evento chefes <segundos>`.

## 39. Crywolf, Acheron Guardian e Arca Battle

### Crywolf (mapa 34)

Arquivos: `server/crywolf.mjs` (o evento), `server/tactics.mjs` (tropas com tática) e `web/crywolf.js` (telas `CrywolfTimer`, `CrywolfExplain` e `CrywolfResult`). Fontes: `Crywolf.cpp`, `CrywolfAltar.cpp`, `CrywolfStatue.cpp`, `TMonsterAI*.cpp`, `Events/CryWolf.xml` e `Monsters/AI/*.xml`.

- **Quando:** toda segunda, às 9h30. Aviso de 10 min, preparo de 5 min, contratos por 2 min 30 s, batalha de 15 min e resultado.
- **Mapa:** na guerra e na ocupação o chão muda (`34_Crywolf_War.att` e `_Occupied.att`), a área segura acaba e os moradores somem.
- **Altares:** só elfas de nível 260 (`MIN_ELF_LEVEL_ALTAR`; o texto do cliente diz 350, vale o servidor), em cima do altar, sem montaria. O contrato vale depois de 5 s; cada altar aceita dois. Quem guarda não ataca. Sem altar guardado, a batalha está perdida.
- **Tropas:** 12 grupos com líder, autômatos e rotas do servidor. O Dark Elf cura e chama de volta os mortos; os Tankers não voltam. Balgass chega aos 400 s, com o elemento da semana.
- **Prêmios:** pontos, classe de D a S com até 1,8 milhão de experiência (10% na derrota) e uma Bless para cada elfa no altar e para os cinco melhores, só na vitória.
- **Depois:** com vitória, os monstros do mundo nascem com 90% da vida; com derrota, os moradores de Crywolf somem até a próxima batalha. Fica em `dados/crywolf.json`. Como no original, o estado inicial é o de vitória. O corte de vida não vale nas instâncias nem para o Evolution Monster.

**NOSSO / ESTIMADO:** o lugar do relógio na tela; as mensagens em português; a marca do ataque em área do Tanker. O brilho do altar contratado não muda, só a luz do relógio. `PlusChaosRate` só é mostrado no original: nenhuma mistura o usa.

Testes: `node tests/crywolf.test.mjs` e `node tests/crywolf.mjs` (`results/crywolf-*.png`). Atalhos: `/evento crywolf`, `/evento crywolf seguinte`, `/evento balgass`.

### Mapas 92 e 96

São cópias de Acheron (91) e Debenter (95) que só existem nos dois eventos. O cliente repassa cenário, objetos e efeitos ao mapa anterior (`0x00B07DB3`, `0x00B089D1`). Quem aparecer neles fora de um evento volta para Noria.

### Acheron Guardian

Arquivo: `server/acheron.mjs`. Fontes: `AcheronGuardianEvent.cpp`, `gObjMonster.cpp`, `Events/AcheronGuardian.xml`.

- **Quando:** todos os dias às 23h, menos quarta. Dura até 30 minutos.
- **O que é:** um obelisco amaldiçoado de 10 milhões de vida, em um de três lugares e com um de cinco elementos; dez monstros do elemento e mais um por minuto, até 50.
- **Prêmio:** quem mais feriu o obelisco recebe a bolsa `Event_AcheronGuardian_Reward`. Um minuto depois, todos voltam para Noria.
- **Entrada:** Captain Slough, em Noria (196,113). Com ele também se vai a Acheron comum, gastando 1 Mapa Espiritual.
- **Pedaços que se juntam:** ao pegar o quinto, viram o item inteiro: mapa de Acheron, ordem de Gaion e espelho das dimensões, além do símbolo de Kundun que já havia (`ItemGetCombineStack`).

### Arca Battle

Arquivos: `server/acheron.mjs` e `web/arca.js` (telas `ArkaBattleNotice`, `ArkaBattleProgress`, `ArkaBattleRegister` e `ArkaResultInfo`). Fontes: `ArcaBattle.cpp`, `protocol.cpp`, `Events/ArcaBattle/*.xml`.

- **Quando:** quarta, às 22h: 10 min para quem lidera se inscrever, 10 min para a guilda, 3 min de espera, 5 min de entrada, 30 min de batalha e 10 min de encerramento.
- **Quem entra:** guildas com 10 membros e mais de 10 Sinais do Lorde registrados com Sir Lesnar; até 20 pessoas por guilda e pelo menos 10 inscritas, senão a participação é cancelada. As guildas ficam travadas durante o evento.
- **Obeliscos:** dois dos três lugares, com elementos sorteados. Três pessoas da mesma guilda, uma em cada aura, liberam o ataque só para a guilda delas. Quem destrói fica dono; ele volta em 20 s com 300 mil de vida.
- **Pontos:** abates e contribuição como no original; a contribuição vai ao Gens. Troféu de Batalha por monstro e na primeira morte de cada pessoa.
- **Fim:** 300 mil a 3 milhões de experiência; bolsa de vencedor ou perdedor para quem lidera; e a bênção do obelisco por sete dias para quem é da guilda dona: fogo ataque +25, água defesa +50, terra crítico +5, vento ataque +30, trevas dano recebido −10%, todas com +20% de experiência e +5% no dano elemental do mesmo elemento. Volta depois da morte e acaba na inscrição seguinte. Fica em `dados/acheron.json`.
- **Troféus:** até 100 por troca com Sir Lesnar; a chance vai de 55% a 100% e a falha consome tudo.

**NOSSO / ESTIMADO:** limite de dez guildas, as de mais sinais (a consulta ao banco veio vazia); quem morre volta à entrada; a troca de troféus é por conversa, com quantidades prontas, em vez da caixa do Chaos, e pede lugar para o prêmio em vez de um espaço 4 × 4; o preço de loja triplicado do servidor da Arca não foi usado. A bênção do vento segue o texto do servidor, porque o efeito 85 não é tratado nas fontes. O brilho das auras liberadas não foi feito: só aviso e painel.

**Defeito corrigido:** duas telas na mesma camada se apagavam (soquetes e Illusion Temple contra as do Crywolf). Agora cada tela recebe uma camada só dela.

Testes: `node tests/arca.test.mjs` e `node tests/arca.mjs` (`results/arca-*.png`, `results/acheron-horda.png`). Atalhos: `/evento acheron`, `/evento arca`, `/evento arca seguinte`.

## 40. Labirinto das Dimensões

Arquivos: `server/labyrinth.mjs` e `web/labyrinth.js` (telas `winLabyrinthReboot`, `LabyrinthInfo`, `LabyrinthMinimap` e `LabyrinthZoneName`). O recorte das salas fica em `src/world.cpp` (`world_clip`) e `web/client.js`. Fontes: `Labyrinth.cpp`, `Labyrinth.h`, `Events/LabyrinthOfDimension/LabyrinthOfDimension.xml` e `unpacked_main.exe` (veja `wiki/Main_EXE.md`).

- **Entrada:** pelo Portal das Dimensões (NPC 758), no mapa 114 (Labyrinth Entrance). Exige nível + nível mestre a partir de 400, a 3ª evolução e a Carta de Elena (14,430). Cada entrada gasta um uso da carta. A janela mostra a liga da semana, os cinco primeiros, os seus pontos, o tempo que falta e a escolha entre os 41 andares.
- **Salas:** cada andar sorteia um dos 30 percursos (10×10 áreas). Cada área é um pedaço de outro mapa, sorteado entre as 38 salas do arquivo. Como no cliente, o terreno é recortado da fonte com 14 casas de margem nos lados e 7 em cima e embaixo, os objetos são recortados pela mesma caixa, e as paredes e a luz são as do `World116`.
- **Áreas:** entrada, normal, armadilha e principal. Na armadilha, os portões só abrem depois da missão. A principal tem cinco das seis missões do andar. Missões: abates, abates dentro do tempo (60 s), dano acumulado, tempo de Ajudante, caça sem poção de vida, caça sem poção de mana e experiência. Falhar a missão leva de volta à entrada.
- **Monstros:** 754 a 756, rebalanceados pela força de quem entra (`ReBalanceMonster`, `CheckLabyrinthUserAbility`). O Duende do Labirinto (757) aparece com chance de 20% se a saída for achada em até `MaxZoneOpen` áreas. Os modelos vêm do próprio cliente: `Monster304` a `Monster306` e `Monster273` (`0x00BAEB0F`).
- **Fim do andar:** pontos do andar, bônus da primeira vez (1.000), bônus de rapidez proporcional ao tempo e bônus do duende, como em `Labyrinth.cpp`. A caixa do andar (14,403 a 14,405, conforme as chances de `FloorClear`) vai para o baú de Gremory. A liga de cada mês fica em `labirinto.json`.
- **Na tela:** nome da área, missões com o andamento, relógio nas missões com tempo, anéis azuis nos portões abertos, mapa pequeno no Tab (só as áreas visitadas e a saída, como no cliente) e quadro de resultado.

**NOSSO / ESTIMADO:**
- a posição dos portões dentro da sala e o tamanho dos anéis;
- o nome da área fica três segundos na tela;
- o quadro do ícone de classe na liga e o texto do título da liga;
- a altura do painel da missão da sala (acima da barra de baixo);
- a experiência ganha é a de sempre: o `ExpLevel` do arquivo não é aplicado;
- não há limite diário, porque o tipo 9 de `EventMapPoint` não está no XML; também não foi feita a contagem de VIP desse limite;
- como no fonte, o tempo das missões da área principal nunca causa falha;
- sair do Labirinto por teleporte encerra a tentativa;
- os quadros de entrada e prêmio da janela do portal mostram os itens desde a seção 67.

**Defeitos corrigidos:**
- um comentário no meio de uma linha de `server/mobs.mjs` desligava parte da lista de NPCs; as lojas tinham parado de responder;
- a janela do portal se fecha sozinha ao carregar e só aparece com `openWindow`. Os quadros internos ficam prontos um quadro depois, por isso os textos são preenchidos depois do `onLoad`.

Testes: `node tests/labyrinth.test.mjs` (também em `npm test`) e `node tests/labyrinth.mjs` (`results/labirinto-*.png`). Atalho: `/evento labirinto` cumpre a missão da sala atual.

### Correção: relógios que travavam quando a hora voltava

Os relógios do cerco, dos chefes, dos eventos, das invasões, do Kanturu/Selupan, do Double Goer e dos monstros de evolução guardavam a última batida e ignoravam qualquer outra até passar o intervalo. Se a hora voltasse (acerto do relógio do sistema, ou um teste que adianta o tempo para chegar a uma etapa), a conta dava negativo e o relógio ficava parado até a hora real alcançar a guardada. No cerco, o interruptor da coroa nunca era solto. Agora uma hora anterior à última batida também conta, e o relógio se acerta sozinho.

O teste do cerco falhava só em alguns dias da semana, conforme quanto precisava adiantar. O do Kanturu falhava por outro motivo, só do teste: dois segundos depois de cada abate o servidor repõe a vida e a limita ao máximo (`gObjMonsterDieLifePlus`, `user.cpp`). A vida de teste caía para 160 e as crias da Selupan matavam a personagem antes de ela entrar no Kanturu. Agora o teste repõe a vida o tempo todo.

## 41. Tormented Square (Batalha)

Arquivos: `server/tormented.mjs` e `web/tormented.js`. Telas: `OrdealSquareBattleEnter`, `OrdealSquareBattleCnt`, `OrdealSquareScore` e `OrdealSquareResult`. Fonte: `DevilSquareNormal.cpp`. Números: `Events/Tormented Square Battle/TormentedSquare_Battle.xml`, `TormentedSquare_Battle_Monsters.xml` e `BattleCore.xml`. Este é o Tormented Square de quatro praças por faixa de nível (mapas 103 a 106). O torneio de duplas por dia do mês (`DevilSquareFinal.cpp`, mapa 102) está na seção 54.

- **Entrada:** por Levine (NPC 695), no Mercado de Loren. No servidor, Levine abre a janela 0x34; no cliente, a janela 0x34 é `OrdealSquareBattleEnter` (`0x0104D74A`). Há quatro praças: 220–400, 401–500, 501–650 e de 651 até o nível máximo.
  - A entrada abre `StartIn` (5) minutos antes de cada horário (6:14 e 22:30) e fecha 5 segundos antes.
  - Os avisos 660, 661 e 662 saem como no fonte. O 660 sai `TownSpawn` (10) minutos antes.
- **Pedido:**
  - Em grupo, só quem lidera pede a entrada; sozinho também se pode.
  - O servidor confere de todos: a faixa de nível, se é fora da lei, se está em duelo e se tem janela aberta.
  - Cada pessoa no Mercado de Loren recebe a confirmação (`OrdealSquareBattleCnt`). A equipe só vai para a praça, pelos portões 483 a 486, quando todos aceitam. Um "cancelar" desfaz a equipe.
  - Cada praça comporta 20 pessoas em até 20 equipes.
- **Começo:**
  - Na hora marcada, fica só quem está na praça. Com menos de `MinPlayers` (3), todos voltam ao Mercado de Loren com a resposta 26.
  - Com gente suficiente vem a espera (`WaitingArea`), com os nomes das equipes e a contagem dos últimos 20 segundos.
  - Depois vêm seis rodadas de `Round` (2) minutos. Entre elas há um intervalo de `AfterRound` (10) segundos, que limpa a praça. O fonte usa esse mesmo intervalo depois das rodadas de chefe.
- **Monstros:**
  - Cada linha de `RegularMonsters` é uma rodada, com 100 monstros que renascem.
  - `EventMonsters`: dez monstros dourados por rodada, que não renascem.
  - O Goblin do Caos (709 a 712, um por praça) pode aparecer uma vez por batalha, com 30% nas rodadas 3 e 6. Ele leva 1 de dano por golpe e salta pelas regras `ChaosGoblinTeleportSettings`. O saco dele (`ItemBags/Monster_(709..712)`) cai onde está quem mais o feriu.
  - Nas praças não há experiência nem outros itens (`gObjMonster_NoDropControl` e `gObjLifeCheck`).
- **Pontos:**
  - Cada abate vale `Point / 10 × (10 − membros) + Point / membros` para a equipe de quem matou.
  - Uma equipe sem ninguém nas praças fica com zero pontos.
  - Classificação: mais pontos, depois maior nível somado, depois a equipe que entrou antes.
  - Quem morre sai da batalha e volta ao Mercado de Loren. Se quem lidera um grupo sai da praça, a equipe inteira sai.
- **Fim e prêmios:**
  - O resultado sai 3 segundos depois do fim da rodada 6.
  - O tipo de prêmio vem de `GiveRewardItem`: a praça, a colocação e quantos começaram a rodada 1. Ele indica as poções de experiência 14,269 a 14,280, que vão para o baú de Gremory (tipo 11).
  - As caixas do Goblin (14,265 a 14,268) saem da mochila e vão para o baú quando a pessoa deixa a praça.
- **Na tela:** a janela de Levine, a confirmação com contagem, o placar com rodada e tempo, e o resultado com todas as equipes.

**NOSSO / ESTIMADO:**
- o original só corre no servidor BattleCore e entrega os prêmios no servidor normal; aqui um servidor faz as duas coisas, e os prêmios vão direto para o baú de Gremory;
- os textos das respostas de erro são nossos, em português;
- na janela de Levine, só a praça da faixa do personagem fica ativa;
- a confirmação conta 20 segundos;
- o nome da equipe é o de quem a lidera;
- no placar, os quadros 1 e 3 mostram a equipe logo acima e a logo abaixo da sua;
- o relógio de espera antes do começo, como nos outros eventos da versão web;
- o título da janela de Levine ficou "Tormented Square", porque o do texto 4473 não cabe;
- o Goblin do Caos foge de quem o ataca (`Emotion` 2) desde a seção 66;
- o atalho `/evento tormented` abre a entrada já (só na PoC).

Testes: `node tests/tormented.test.mjs` (também em `npm test`) e `node tests/tormented.mjs` (`results/tormented-*.png`).

Observação: `tests/helper.test.mjs` falha às vezes no passo do Soul Barrier, também sem esta mudança (1 em 6 execuções na versão anterior). Rodado sozinho, passa na maioria das vezes. A causa ainda não foi achada.

## 42. Expansões, dividir, juntar e desmontar

Arquivos: `server/satchel.mjs`, `web/rules.js` (`rowsOf`, `bagEnd`, `band`), `web/inventory.js` (telas `ExtensionBagFrame` e `DivideWindow`) e `web/storage.js` (segunda cópia de `StorageInven`). Fontes: `protocol.cpp` (uso de 14,162 e 14,163; `CGOverlapItemSplitRequest`; `CGBundleItemInventory` e `GetBundleItem`), `user.cpp` (`gObjOnlyInventoryRectCheck` e `CheckOutOfInventory`) e `ItemDecomposition.cpp`. Números: `Items/ItemDecomposition.xml`.

- **Expansão do inventário (14,162, Magic Backpack):**
  - Cada uso soma 4 linhas, até 2 usos (`m_InventoryExpansion`). As casas continuam as da mochila, linha a linha: 76 a 107 e 108 a 139.
  - Um item não passa da mochila para a expansão, nem de uma expansão para a outra (faixas 0–7, 8–11 e 12–15).
  - O botão "Expandir" abre a janela original do inventário expandido, à esquerda do inventário, com as expansões compradas. As outras casas pegam, soltam, mostram a dica e recebem o que entra na mochila, como as da mochila.
- **Expansão do baú (14,163, Vault Expansion Certificate):** um uso abre a segunda página, nas casas 120 a 239. Um item não fica entre as duas páginas. O botão "Ampliar" do baú abre a segunda página: outra cópia da tela do baú, sem os campos de zen (`SetExtend`).
- **Dividir:**
  - O botão "Dividir" liga o modo de dividir (`SetRepairMode` 3). Um clique numa pilha abre a janela original de dividir, que vai de 1 até a quantidade menos 1.
  - A pilha nova vai para a primeira área livre. A pilha velha fica com ao menos 1.
  - Itens com prazo não se dividem.
- **Juntar:**
  - Cada pilha recebe as outras iguais que não estão cheias: mesmo item, nível e elemento.
  - Quando o total passa do limite, os itens da lista de `GetBundleItem` viram o pacote. Por exemplo, 50 Pós Elementais (14,290) viram uma Cápsula Elemental (14,293), e o Fragmento de Mithril vira Mithril guardando o elemento.
  - Com o total exato no limite, fica uma pilha cheia.
  - O botão espera 700 ms entre cliques (`SetBtnBundleIntervalDisable`).
- **Desmontar:**
  - O botão "Desmontar" liga o modo (`SetRepairMode` 2). Um clique num item pergunta antes. A desmontagem custa 300 de zen (`ReqMoneyManual`).
  - Pelo arquivo, desmontam itens de conjunto, errtels, montarias guardiãs, artefatos e itens com prazo vencido. Excelentes e pentagramas estão comentados no XML, então ficam de fora.
  - A montaria guardiã dá um dos três prêmios com 70%, 28% e 2%.
  - Nunca desmontam itens com prazo ainda valendo, os 12,222, 232, 242 e 252, nem os de `ItemKindA` 2, 4, 5, 6, 11, 12, 13, 16 e 17.

**NOSSO / ESTIMADO:**
- os textos das recusas e dos avisos são nossos, em português;
- a posição das janelas do inventário expandido, da segunda página do baú e de dividir;
- a janela do inventário expandido só abre pelo botão (o atalho K do cliente ainda não);
- não há conferência da lista de itens da loja de cash (`IsCashItem`) nem dos itens da sorte ao dividir, juntar e desmontar. O `AllowSplitCashShopItems` do Common.ini também não foi lido;
- só a desmontagem manual existe (300 de zen). A automática (`ReqMoneyAuto`) não existe neste cliente (seção 66);
- se os prêmios da desmontagem não couberem, nada acontece (no original eles seriam criados mesmo assim).

Testes: `node tests/satchel.test.mjs` (também em `npm test`) e `node tests/satchel.mjs` (`results/mochila-*.png` e `results/bau-expandido.png`).

Observação: em `tests/daily.mjs`, rodar `conserto` e depois `bau` falha porque a pergunta de "Consertar tudo" fica aberta. Isso já acontecia antes desta mudança; rodados separados, os dois passam.

## 43. Artefatos (Spider Artifact)

Arquivos: `server/artifacts.mjs`, `web/artifacts.js` (tela original `ArtifactFrame`), as receitas em `server/chaos.mjs` e `web/chaos.js`, e um campo novo em `server/element.mjs`. Fontes: `ArtifactSystem.cpp` / `.h`, `ChaosBox.cpp` (`ArtifactItemMix`) e `DSProtocol.cpp` (artefato novo sorteia as opções). Dados: `Items/Artifacts/ArtifactSystem.xml`, `ArtifactOption.xml`, `Maps/Spider_Slot.mab`, `Maps/Spider_Artifact.mapack`, `FormulaData.xml` (`ArtifactOption`) e `ChaosBox.ini` (`[Artifact]`).

- **Tabuleiro:**
  - Os dois mapas são lidos como o servidor lê: XOR com a chave de 3 bytes, linhas de baixo para cima e conferência de cada bloco (chaves 59338 e 46845). As conferências batem.
  - São 22 casas no desenho da aranha, e os sete tipos (20,96 a 20,102) cobrem de 1 a 7 casas.
  - A casa do servidor (`pos`: linha `pos % 10`, coluna `pos / 10`) é o mesmo índice `y * 10 + x` da tela do cliente, de 10 × 11 casas com as linhas ímpares deslocadas.
  - O tabuleiro cheio exige os tipos 1, 2, 3, 4, 5 e 7, cada um numa só posição. Pela busca em todas as combinações, nenhuma outra soma de 22 casas encaixa.
- **Peças:**
  - O artefato sai da mochila para a casa escolhida (`CGReqPlace`). O formato se ancora na casa mais à direita e anda na grade hexagonal (`PlaceShape`).
  - Recusas: casa fora do tabuleiro, casa ocupada, tipo repetido ou nível total abaixo de 800.
  - Mover (`CGReqMove`) e devolver à mochila (`CGReqMoveToInventory`) mantêm o nível e as opções.
- **Opções:**
  - Um artefato novo sorteia o conjunto do seu tipo no `OptionSelect` e o valor pelo `Rate` do conjunto (de 1 em 1.000.000).
  - No tabuleiro, cada opção soma o valor; com nível, passa pela fórmula `ArtifactOption` do conjunto, nesta ordem de argumentos: valor, nível, valor, nível.
  - Tabuleiro cheio: soma a opção 28, todos os atributos +100 (e comando no Dark Lord).
  - As 28 opções caem nas somas que o combate e a ficha já usam: defesa, defesa bem-sucedida, redução de dano, os cinco atributos, vida, mana, AG, SD, dano excelente e crítico, velocidade, dano de habilidade, ataque e defesa elementais, ataques mínimo e máximo, maldição.
  - Para as taxas de acerto e de defesa elementais, ganharam os campos `elementRate` e `elementBlock` em `element.mjs`.
- **Goblin do Chaos:**
  - **Criar:** na caixa comum, 1 Spider Artifact Fragment e 50 Jewels of Creation, 70%, 10.000.000 de zen mais o imposto. Os valores vêm do `ChaosBox.ini`, e o artefato é sorteado pelo `Rate` do `ArtifactItem`.
  - **Subir o nível:** pasta "Artefatos". Gasta Artifact Enchantment Stone (20,94) conforme o nível, de 1 a 29, com a taxa e o zen do `EnhancementMix`. Na falha cai um nível; o máximo é +15.
  - **Subir o grau:** precisa de outro artefato igual, com as mesmas opções, e das pedras do `GradeUpgradeMix`. No sucesso, as opções sobem para o grau seguinte; o segundo artefato e as pedras são gastos mesmo na falha.
- **Tela:**
  - O botão Artefato do inventário abre a tela original ao lado do inventário. Só as 22 casas aparecem (`SetSlotData`), com o efeito de tabuleiro cheio (`SetFullsetEffect`), o texto das opções (`SetOptionText`) e, ao abrir a lista, os artefatos da mochila por tipo (`SetOptionListData`).
  - Com o artefato na mão, as casas do formato acendem: cabe (`ENABLED`) ou não cabe (`DISABLED`).
  - Clicar numa peça a escolhe para mudar de lugar. O botão direito a devolve à mochila.

**NOSSO / ESTIMADO:**
- O desenho de cada peça no tabuleiro (o modelo do item no meio das casas que ela cobre) e a cor das casas cobertas (`ENABLED`) são nossos. O cliente desenha isso no `main.exe`, que ainda não foi lido nesse ponto.
- O botão direito chega à página como um clique comum. A página guarda qual botão foi solto (como o inventário faz) e trata como `OnClickRSlotBoard`.
- O nível e o grau sobem na tela do Goblin (pasta "Artefatos"), na página de asa da tela `MUMix`. O cliente tem páginas próprias (`MUArtifactEnchantPage` e `MUArtifactRankUpgradePage`), ainda não abertas.
- As pedras são gastas pela quantidade. O original toma pilhas inteiras na ordem da mochila e devolve a sobra numa pilha nova de 20,94; no fim, o total gasto é o mesmo.
- Ainda não estão feitos:
  - a restrição de itens (`ItemRestriction.ini`, `RI`);
  - o pedido de conferência do tabuleiro cheio (83:05);
  - os artefatos criados por lojas e sacolas com o sorteio `-2` (`MakeScriptOption`): por enquanto, só o Goblin cria artefatos com opções.

Testes: `node tests/artifacts.test.mjs` (também no `npm test`) e `node tests/artifacts.mjs` (`results/artefato-vazio.png`, `artefato-cheio.png` e `artefato-lista.png`).

## 44. Mineração

Fontes: `MineSystem.cpp`, arquivos de mineração do servidor e o `main.exe` (ação 416, efeitos `0x5B2` a `0x5B4`, `0x5B8` e `0x7FCA`).

- Os buracos aparecem nos mapas do servidor, em três cores. Com a picareta (0,41) na mão, um clique leva o personagem até o buraco e começa o golpe, com cinco batidas e os sons do cliente.
- Cada acerto sobe um estágio e a tela pergunta se continua. Quem falha perde tudo; o quinto estágio paga na hora e solta fogos.
- Servidor: `server/mining.mjs`. Página: `web/mining.js`. Desenhos gravados do cliente: `tools/magias/minas.cjs` (`web/minas/`).

**NOSSO:** andar mais de 3 casas encerra a mineração com o prêmio; o que não couber na mochila fica guardado até a próxima entrada; o quinto estágio é pago sem pergunta. **ESTIMADO:** na área segura, a picareta sai das costas para a mão durante o golpe.

Testes: `tests/mining.test.mjs` e `node tests/mining.mjs` (`results/mina-*.png`).

## 45. Casamento

Fontes: `Marry.cpp`, `GMMng.cpp` e `MarriageSystem.xml`. O cliente não tem tela: tudo é pela conversa, na igreja de Devias.

- `/prop <nome>` pede, `/accept` aceita em até 60 segundos, `/teleport` leva até o par e `/divorce` separa.
- Exige nível 50, 2.000 de zen e classes de lados diferentes, como no arquivo do servidor. O par recebe os presentes do arquivo e os fogos.
- O `/teleport` é recusado nos mapas de evento, para quem está fora da lei e abaixo do nível do mapa.
- Diferença: no original, a conferência do zen de quem aceita não faz nada; aqui ela vale. Apagar um personagem casado também libera o par (**NOSSO**).

Teste: `tests/marriage.test.mjs`. Na página, `tests/marriage.mjs` e a foto `casamento.png`.

## 46. Cartas do caos

Fontes: `CashLotterySystem.cpp`, `ChaosBox.cpp` (`LotteryItemMix`), `ChaosCardManager.xml` e `ChaosCards/*.xml`.

- O Chaos Card Master (NPC 375, Lorencia 132,161) abre a caixa comum. Uma carta por vez, sem custo e sem falha, vira um item sorteado.
- Os quatro arquivos de carta deste servidor são iguais: Gold, Rare e Mini sorteiam da mesma lista.
- As cartas 14,92, 14,93 e 14,95 passaram a ser vendidas na loja do jogo.

Testes: `tests/lottery.test.mjs` e `node tests/season.mjs` (`results/cartas-caixa.png`, `cartas-saiu.png`).

## 47. Passe da temporada (Season Pass)

Fontes: `SeasonPass.cpp`, `Events/SeasonPass.xml`, arquivos `mupass*.txt` do `Lang.mpr` do cliente e a tela `SeasonPass.ozg`.

- **Calendário:** o do servidor acaba em 3/12/2026. Daí em diante vale o do cliente, tirado por `tools/passe.mjs`, até 3/2/2028. Como os números se repetem, a temporada é reconhecida pela data de início.
- **Missões:** as 25 do servidor, com os mesmos pedidos, valores e repetições. Zeram à meia-noite, e o excesso de cada etapa se perde.
- **Níveis:** 20, com 6.000 de experiência no total.
- **Passes:** MU para todos, Gold para quem é VIP ou usa o item 20,123, e Premium com o item 20,124, que exige o Gold. São vendidos na loja do jogo, junto com os bilhetes (20,122).
- **Prêmios:** recebidos até o nível escolhido. Os itens vão para o baú de Gremory; os bônus valem até o fim da temporada:
  - vida máxima (411);
  - experiência (412);
  - opção dos MUUN Tempest (413);
  - chance de Cristal do Chifre da Maestria (414 e 415), nos mapas do arquivo e com limite de 100 de cada por dia.
- **Bilhetes:** cada um vale 300 de experiência ou 2 pontos da loja do Passe Especial, que tem os 15 itens do servidor. Bilhetes e pontos passam para a temporada seguinte.
- **Tela:** a original, com as abas Desafio, Missão e Passe Especial.

**NOSSO:**
- A tecla L e a entrada no menu Missões; a tecla original não foi achada.
- "Causar 1 milhão de dano no Chefe em grupo": o servidor soma 1 a cada vitória, e o pedido de 1.000.000 nunca se cumpriria. Aqui a missão se cumpre com a vitória que já exige esse dano, como diz o texto do cliente.
- O passe Gold do VIP vale enquanto a conta for VIP.
- A amizade conta no pedido enviado, e a mana conta quando é gasta.
- A posição dos itens na loja de pontos e as mensagens de missão cumprida.

**Ainda não conferido em jogo:** cada missão foi ligada ao seu sistema, mas os testes exercitam a contagem, e não as 25 ações uma a uma.

Testes: `tests/season.test.mjs`, `tests/cash.test.mjs` e `node tests/season.mjs` (`results/passe-*.png`).

### Defeitos encontrados na conferência das telas

- **Desenhos ausentes no Goblin do Chaos, às vezes:** cada tela do cliente traz a sua cópia de `MUDefines`, de tamanhos diferentes (311 a 424 constantes), e só a primeira a chegar valia. Quando chegava uma antiga, as casas ficavam sem tipo. Agora a cópia com mais constantes prevalece e as outras só completam (`web/gfx.js`).
- **Janela das evoluções não abria, desde a etapa 7 (seção 42):** a segunda página do baú ocupava a mesma camada (985) e a apagava. O motor agora recusa duas janelas na mesma camada da raiz.
- **Pergunta para entrar na sala:** o passe usava uma mensagem com o mesmo nome (`pass`) e a escondia. A do passe passou a ser `passview`. Este defeito não chegou a ser enviado.

Nesta conferência foram rodados 33 testes de página. Dois testes estavam errados, e não o jogo: o do dia a dia deixava uma pergunta aberta por cima do baú, e o dos Gens pedia aliança entre pessoas de lados opostos.

## 48. Registro de caça (Hunting Record)

Fontes: `HuntingRecord.cpp`, `HuntingRecord.xml`, `huntingrecord.txt` do `Lang.mpr` e a tela `HuntRecord.ozg`.

- Só anota com o MU Helper ligado: uma linha por dia e por mapa da lista do servidor, até 200 linhas. Guarda tempo, nível, dano, dano elemental, cura, monstros e experiência (base, bônus e total).
- A tela é a original: tabela, gráfico, total ou por segundo, e a janela pequena com o que rende por segundo.
- "Deixar à vista" libera o registro para outra pessoa. Para ver o de alguém: `/registro Nome` no chat (**NOSSO**; no cliente é uma opção sobre a pessoa, que a tela de comandos não tem).
- Abre pelo botão do MU Helper ou pela tecla End, a do cliente.

## 49. Pontos de caça (Hunt Point)

Fontes: `HuntPointSystem.cpp` e `Plugins/HuntPointSystem.xml`.

- Dez abates valem um ponto nos mapas de caça, do nível 400 em diante. Pontos inativos voltam em dobro. A semana com menos de 5.000 abates deixa 5% dos pontos inativos.
- Os 15 bônus usam a fórmula do servidor. Cada mapa de caça sorteia um bônus para crescer, e ele toma décimos dos outros.
- Batalha: `/huntbattle [nome]` leva à arena; `/hunt` mostra os pontos. Num mapa de caça, atacar quem também pode lutar leva os dois à arena.

**Do jeito do servidor original, e estranho:**
- O limite diário é 5.000 sem VIP, 10.000 no Bronze, 15.000 no Silver e **1.000 no Gold e no Platinum**. Parece erro de digitação de `MaxDayMonsterPerVip`, mas foi mantido.
- `/huntquest` pede 75 resets e não foi feita (seção 112).
- Os bônus "Dano" e "Redução de dano" multiplicam um valor que é sempre zero. A janela avisa.

**NOSSO:** a janela dos pontos (no cliente é só uma dica) e a tecla H.

## 50. Banco de itens

Fontes: `ItemBankMng.cpp`, `Plugins/ItemBank.xml` e a janela em script do cliente, com a figura `cut-off-item-bank.ozt`.

- Seis bancos por personagem, com 10 a 60 casas, as moedas e as comissões do servidor. Não abre durante troca, baú, loja, duelo ou mineração.
- Saque: ou cabe tudo na mochila, ou nada sai.

**NOSSO:** a tecla J e a entrada no menu Inventário. No original a janela abre pela janela de comandos, que não existe aqui.

## 51. Recompra no NPC

Fontes: `Shop.cpp` e `[CancelItemSale]` do `Common.ini`. Tela original `RebuyList`.

- Guarda os 5 últimos itens de valor vendidos, por 24 horas: nível 7 ou mais, excelente, de conjunto, pentagrama +2 ou marcado como caro na lista de itens.
- Preço: o da venda mais 110%, até 2 bilhões. Com a lista aberta não se vende.
- O botão só existe nas lojas que não consertam: é assim na tela original.

**ESTIMADO:** a linha muda de cor abaixo de uma hora.

## 52. Treino offline

Fontes: `OfflineLevelling.cpp` e `Plugins/OffLevelling.xml`.

- `/offlevel` fecha a página e deixa o personagem caçando com as opções do MU Helper. Custa 100 de zen na entrada e a cada hora. Dura até 24 horas, ou 48 com VIP.
- Quem está em treino não leva dano, volta ao começo se passar de 12 casas e sai se faltar zen. Entrar de novo na conta recolhe o personagem.
- Recusas do servidor: mapas proibidos, área segura, defesa há menos de um minuto, janela aberta e magia básica ausente ou não aceita.

**Limite:** o treino vive na memória do servidor. Se o servidor reinicia, quem estava em treino sai do jogo, com o progresso salvo.

## 53. Helper Plus

Fontes: `MuHelperPlus.cpp`, `HuntAreas` do `MuHelper.xml` e a tela `AutomaticMacro.ozg`.

- 33 lugares e 350 campos. Reserva um campo livre, viaja, anda até a entrada e o ponto de caça e liga o MU Helper. Os 350 campos têm caminho, conferido um a um.
- Depois de uma morte volta ao campo; no limite de mortes, vai para a área segura. Só quem lidera o grupo pode usar.
- Quem está no grupo com o MU Helper ligado é chamado, por 50.000 de zen se estiver em outro mapa.

**NOSSO:** como os companheiros andam da entrada até o ponto de caça. "Esperar grupo" espera quem entrar pelo grupo comum; não há a fila automática do original.

O convite digitado foi conferido na tela, com duas pessoas (seção 82).

Testes das seções 48 a 53: `tests/hunt.test.mjs` e `node tests/hunt.mjs` (aceita o nome da parte; fotos `registro-*`, `pontos-de-caca`, `banco-*`, `recompra` e `helper-plus`).

**Corrigido no motor:** `attachMovie` não diferencia mais maiúsculas nos nomes das peças, como o Flash. Sem isso as linhas da recompra não apareciam.

## 54. Torneio do Tormented Square

Arquivos: `server/cups.mjs`, `server/tourney.mjs` e `web/cups.js`. Fontes: `DevilSquareFinal.cpp`, `protocol.cpp`, `Events/Tormented Square` e `BattleCore.xml`. Quem atende é Mait (643), no Mercado de Loren.

- Duplas, no mapa 102. Eliminatória nos dias 17 a 20, semifinal em 21 e 22, final em 23. Horários: 17:30, 19:00, 20:30, 22:00 e 23:30; a final é só às 22:00.
- Quem lidera o grupo pede a entrada e as duas pessoas confirmam em 30 segundos. São precisas duas duplas.
- 15 rodadas de 2 minutos. No fim de cada uma, cada pessoa ainda na praça rende 3.000 × o número da rodada.
- Passam 4 duplas da eliminatória e 2 da semifinal. Quem passou não troca de dupla.
- Caixas 14,258, 14,259 e 14,260 por fase e a Badge of Hardships (13,277) para a dupla campeã. O que ficou na mochila vai ao baú de Gremory.

## 55. Chaos Castle: Survival

Arquivo: `server/survival.mjs`. Fontes: `ChaosCastleFinal.cpp`, `protocol.cpp` e `Events/ChaosCastle_Survival`. O chão que cai e a explosão dos monstros são os mesmos do Chaos Castle comum (`floor`, em `server/events.mjs`).

- Todos contra todos, no mapa 97, a partir do nível 280 e sem ingresso. Eliminatória nos dias 16 a 18 e semifinal em 19 e 20, de hora em hora; final no dia 21, às 8:00.
- Até 70 pessoas; o castelo é completado com monstros até 100. A batalha dura 10 minutos.
- Um ponto por monstro e dois por pessoa vencida. Quem vence soma mais 3. A pontuação acumula na fase.
- Passam os 20 primeiros da eliminatória e os 10 primeiros da semifinal.
- Seis monstros levam a caixa da fase (14,254, 14,256 e 14,257). A vitória dá outra caixa; na final, a Conqueror's Badge (13,276).
- Não se entra com montaria, anel de transformação, duelo, guerra de guildas ou fora da lei. Quem está em grupo sai dele.

**NOSSO, nas seções 54 e 55:** as procedures do banco que guardam as listas vieram vazias. As listas ficam em `torneios.json`, ao lado das contas, e as vagas seguem os textos do cliente. Também são nossos o relógio de espera e o resumo dos 24 horários.

**Falta:** o Hall da Fama do cliente é uma página de internet e só mostra um aviso. O campeonato do Illusion Temple (`Events/IllusionTemple_League`), segundo botão de Mait, não foi portado.

**Ainda não conferido:** partida com muitas pessoas de verdade. Os testes usam até quatro.

Testes: `node tests/cups.test.mjs` e `node tests/cups.mjs [torneio|survival]` (fotos `torneio*` e `survival-*`). Atalhos: `/evento torneio 1`, `2` ou `3` e `/evento survival 1`, `2` ou `3` (a fase).

## 56. Movimento, efeitos no corpo, botão apertado e números da ficha

**Movimento.** A página ligava uma casa à outra em linha reta e virava de uma vez. Agora faz o que o cliente faz, conforme a reconstrução em `PathSystem.cpp`: passos de 40 ms, curva de quatro pontos entre casas e virada pela metade do que falta (acima de 45° vira de uma vez). A mensagem de passo leva a casa seguinte e se a pessoa corre. Ao trocar de ação, a pose antiga se mistura à nova. O servidor só dá a velocidade de corrida depois de 40 passos de 40 ms.
As ações de parado, andando, correndo, nadando e voando com cada arma vêm de SetPlayerWalk e SetPlayerStop, com a velocidade de cada uma lida do programa. São NOSSOS: a folga de 60 ms para o aviso seguinte chegar, o acerto de velocidade para chegar junto com o servidor, o deslize até o centro da casa quando um golpe interrompe o passo, e embalar por casa em vez de por passo de 40 ms.

**Efeitos no corpo.** `tools/magias/ajudas.cjs` executa o programa original e grava o desenho de cada ajuda ou mal: 87 números têm desenho e 22 mudam a cor do corpo. Todos que veem a pessoa ou o monstro recebem o aviso. Subir de nível tem dois efeitos, um até a segunda classe e outro da terceira em diante, com o som original. As magias foram regravadas com os círculos no chão, que faltavam.
APROXIMAÇÕES: a gravação foi feita com a pessoa parada; ao correr, o efeito segue o lugar e a direção dela, não cada osso. Não entraram quatro efeitos que o nosso servidor não dá (227, 228, 315 e 377).

**Botão apertado.** Segurar o botão esquerdo no chão repete o pedido de andar para onde está o ponteiro, a cada 240 ms (ritmo ESTIMADO), até soltar.

**Números da ficha.** Vestir ou tirar um item pela mochila só trocava a aparência. Agora o servidor recalcula tudo e manda vida, mana, SD, AG e a ficha; vida, mana e SD não passam do novo máximo.

Teste: `node tests/moving.mjs` (quadro a quadro: sem saltos nem paradas no caminho; ações de andar e correr; botão apertado; ficha; efeitos em si e num monstro; os dois de nível).

**A elfa das entradas da cidade (NPC 257, Shadow Phantom Soldier).** Estava com a pose de espera do lutador e sem brilho. No cliente, `0x0117D571` a monta com a classe elfa, o conjunto 24 inteiro em +13 (daí o brilho e a aura dourada), a asa 12,3 e 70 acima do chão; SetPlayerStop (`0x01173397`) a deixa sempre voando (ação 25). Ela não carrega buff: o de ataque e defesa (buff 3, `NpcShadowPhantom`) vai para quem fala com ela, até o nível 220 e antes da 3ª classe, e aparece como duas luzes girando em volta da pessoa.

Teste: `node tests/elfa.mjs` (fotos `elfa.png` e `elfa-buff.png`). `refine.test.mjs` abria o arquivo de contas real por um nome de opção errado; agora usa uma pasta temporária, como os outros.

**Janela C, peça por peça.** `node tests/sheet.mjs` abre a janela, tira e veste cada peça do conjunto mais fraco (couro) e compara os textos desenhados: todas mudam os números e voltam ao que eram. Uma varredura das 570 combinações de peça de armadura e classe (nível 1800, atributos altos) mudou a defesa em todas. Peça sem durabilidade ou sem o requisito cumprido vale zero, como em `ObjCalCharacter.cpp` (`m_IsValidItem`). O conjunto de teste do personagem novo traz escudo, asa, anjo, pingente e anéis que um nível 4 ainda não pode usar: eles aparecem no corpo, mas não somam nada até o requisito ser cumprido.

## 57. Minigames: MU Rummy, Caça às Bombas, Jewel Bingo e Bolas e Números

Os quatro estão ligados no servidor. As regras vêm dos fontes e dos arquivos dele; a página usa as telas originais (MiniGameRummy, MiniGameHelpWindow, BombHunt, JewelBingo, NumberBaseball e EventInventoryFrame), com textos em português. Abrem pelos avisos do canto esquerdo.

- **Inventário de evento:** 32 casas próprias. Todo item da classe 11 vai para lá, não para a mochila. 24 pedaços (14,215) viram um baralho (14,216). O jogo especial do Rummy pede também cartas 14,445.
- **Cada partida gasta um baralho;** o Rummy X3 gasta três. A partida do Rummy fica gravada no personagem; as outras três acabam ao sair.
- **Prêmios:** os do Rummy vão para a mochila; os outros, para o baú da Gremory.
- **O servidor decide tudo.** A página não recebe cartas, bombas nem o número secreto antes da hora.

**Os pedaços são muito raros.** Com os arquivos originais, a conta dá cerca de 1 pedaço a cada 48.000 monstros, e são precisos 24 por baralho. Ficou como está. As Card Box (14,392 e 14,393) também dão pedaços e baralhos.

**Correção no leitor de telas:** `Math.min` e `Math.max` agora decidem como o motor do cliente quando um dos valores não é número. Sem isso, a lista de avisos ficava vazia.

ESTIMADO: dois segundos vendo o campo de bombas antes do resultado e a cor da carta especial na combinação. NOSSO: a janela de Bolas e Números fica à esquerda, para não cobrir o inventário de evento.

Testes: `node tests/minigames.test.mjs` (regras) e `node tests/minigames.mjs` (página, fotos `mini-*`). Na PoC, `/teste minigames` dá 8 baralhos e 9 cartas especiais.

## 58. Battle Soccer

Ligado no servidor (`Events/BattleSoccer.ini`). É uma guerra de guildas do tipo 1, com regras em `server/soccer.mjs` e pontos em `server/union.mjs`.

- **Desafio:** `/battlesoccer <guilda>`, só para quem lidera, com as mesmas exigências da guerra. Há um campo só, na Arena.
- **Quem joga:** quem lidera cada guilda e os membros que estão no grupo de quem lidera. A guilda que aceita é a vermelha; a que desafiou, a azul. A partida começa 10 segundos depois; antes disso, ninguém bate em nada.
- **Bola:** cada golpe ou magia a empurra duas casas para longe de quem bateu. Na parede ela inverte a direção.
- **Pontos:** gol vale 20, matar um rival vale 1 e matar quem lidera vale 2. Vence quem chega a 100. A guilda vencedora ganha 1 ponto, 2 se passar de 100 tomando até 10, e 3 se passar de 100 sem tomar ponto.
- **Campo:** quem joga renasce nele e não viaja. Quem não é de uma guilda em guerra vai para Lorencia. Se quem lidera sai do jogo, a outra guilda vence.
- **Placar:** aparece para todos no servidor, com as cores do cliente. Quem joga vê a própria guilda em cima.

**Falta:** no cliente cada time usa uma capa de pano vermelha ou azul. A página também, desde a seção 67. A cor no nome da guilda, sobre a cabeça, é NOSSA. O placar não usa a moldura antiga.

NOSSO: a bola leva 0,3 segundo rolando; quem renasce cai sempre numa casa livre do campo; quem está em duelo não é levado para a partida; o aviso final mostra os pontos.

**Correções que vieram junto:**
- Durante uma guerra de guildas comum, os membros não ferem monstros, como no original.
- Avisos que chegavam antes de a tela abrir se perdiam. Por isso, a janela da guilda podia dizer que a pessoa não tinha guilda. Agora eles esperam.
- O placar de guerra e de duelo sumia depois de 5 segundos ou ao trocar de mapa.

Testes: `node tests/soccer.test.mjs` (regras) e `node tests/soccer.mjs` (página com duas pessoas, fotos `futebol-*`). Na PoC, `/socstart` e `/socstop` apitam e param a partida.

## 59. Scramble Words

Ligado no servidor (`Events/ScrambleWords.xml`): todo dia às 10h, 12h, 15h, 18h e 23h, no relógio do computador do servidor. Regras em `server/scramble.mjs`.

- Um aviso no centro da tela mostra uma palavra embaralhada, a mesma para todos. Responde-se com `/scramble <palavra>`; a resposta aparece na conversa de todos.
- São oito rodadas. Nas quatro primeiras a palavra vem de trás para a frente; nas outras, com as letras misturadas. Há um minuto entre as rodadas.
- A palavra se repete a cada minuto. Se ninguém acerta em 15 minutos, o evento acaba.
- **Prêmio:** o saco original do nível. Os itens vão para o baú de Gremory; o zen cai no chão.

As palavras do arquivo original são em inglês (*camera*, *forest*) e continuam assim.

NOSSO: a cor da resposta na conversa é a do arquivo, clareada para se ler no fundo escuro; o aviso lembra o comando.

Testes: `node tests/scramble.test.mjs` (regras) e `node tests/scramble.mjs` (página, foto `palavras-rodada`). Na PoC, `/evento palavras` começa na hora.

## 60. Chaves dos eventos no painel

A aba **Eventos** da administração liga e desliga 24 eventos (28 chaves com os comandos da seção 61), um a um. A mudança vale na hora e fica em `dados/ajustes.json`. Código: `server/switches.mjs`.

- **Desligado:** o evento não começa pelo horário e ninguém entra. O que já começou vai até o fim. A pessoa lê que o evento está desligado.
- **Antecipar / Chamar agora:** funciona mesmo com a chave desligada e vale só para aquela vez. Existe para Blood Castle, Devil Square, Chaos Castle, Doppelganger, Illusion Temple, Invasão Dourada, Dragão Vermelho, Rei Esqueleto, Mago Branco e Scramble Words.
- **Início:** a dona ou o dono do servidor pediu que a maioria comece desligada. NOSSO: ligados de início só Blood Castle, Devil Square, Chaos Castle e Invasão Dourada.
- **Cerco:** desligado, fica na etapa "encerrado". Quem é dona do castelo continua. Religado, volta à etapa que o calendário marca; se a hora da batalha já chegou, espera a semana seguinte.
- **Sem chave:** os chefes que dependem de alguém ir até eles (Selupan, Kanturu, Ferea, Nix e God of Darkness). São parte dos mapas.

Corrigido junto: um cerco sem atacantes recomeçava sem parar durante a hora da batalha, repetindo o aviso para todos.

Os testes ligam tudo; só o servidor de verdade usa a lista de desligados. Testes: `node tests/switches.test.mjs` (horários adiantados), `node tests/admin.test.mjs` e `node tests/admin.mjs`.

**Adiado:** Jewel Upgrade, Extended Option e Consume Item. As regras originais foram lidas, mas nenhum saco de itens do servidor entrega as joias, e as regras do Jewel Upgrade parecem de exemplo: qualquer item de +10 a +15 vira o item 13,9.

## 61. Selo de VIP e comandos especiais

**Selo sobre a cabeça.** Regras de `CustomRankSystem.cpp` e `Plugins/CustomRank.xml`; desenho de `CustomRank.cpp` e `RankBar.cpp` da `IGC.dll`. Código: `web/rank.js` e `poc_heads` em `src/main.cpp`.

- Vem primeiro a guilda dona do castelo (`LuoLan`) e depois o VIP da conta (`Rank1` a `Rank4`). O selo do senhor do Ice Wind Valley fica de fora: o evento está desligado no servidor.
- São 12 quadros de 180 × 60, trocados a cada 100 ms. Todos ao redor veem o selo. Ele some no Chaos Castle e no mapa 97.
- Altura: 210 acima do chão, mais 25 na tela, ou 55 com montaria.
- ESTIMADO: a escala da tela larga e a altura única para todos os elmos (no original, alguns elmos sobem o selo para 45 ou 75).
- Não feito: os comandos do original que escondem os selos.

**Comandos.** Regras de `LimitedUseCommand.cpp` e `Plugins/LimitedUseCommand.xml`. Código: `server/commands.mjs`. A linha inteira da conversa tem de ser o comando.

| Comando | O que faz | Preço | De início |
| :--- | :--- | :--- | :--- |
| `/eventinfo` | Diz quanto falta para cada evento ligado | grátis | ligado |
| `/xmasgift` | Item 14,221 por 7 dias e meio e o selo 13,93 por 1 hora. Só VIP, do nível 1 ao 999, até 100 vezes | 100 WCoin | desligado |
| `/buyzen` | 1.000.000 de zen | 100 WCoin | desligado |
| `/buyruud` | 1.000.000 de Ruud | 100 Goblin Points | desligado |

- Cada um tem a sua chave na aba **Eventos**.
- NOSSO: as recusas que no original são mudas (sem VIP, nível, saldo) dizem o motivo; a compra que passaria do limite de zen é recusada sem cobrar.
- Corrigido em relação ao original: Dragão Vermelho e Mago Branco mostram o próprio horário; lá, os três repetiam o da Invasão Dourada.
- Não feito: os fogos que o original solta quando o comando dá certo.

Testes: `node tests/commands.test.mjs` (regras e selo) e `node tests/rank.mjs` (página, foto `selo-vip`).

## 62. Painel de comandos (F1), pontos e ranking

Janelas `UICommandWindow`, `UIAddStats` e `UIRankingPanelV2` da `IGC.dll`, com as figuras e medidas originais de `Data/Custom/Interface/UI`. Código: `web/panel.js` e `server/ladder.mjs`. Abre com F1 ou pelo menu Sistema.

| Botão | O que faz |
| :--- | :--- |
| Limpar a mochila | Apaga as bolsas, depois de confirmar. Ficam o que está vestido, a montaria em uso e os itens com prazo correndo. Grátis, como em `Common.ini` |
| Próximos eventos | O mesmo que `/eventinfo` |
| Distribuir pontos | Põe ou devolve vários pontos de uma vez, sem passar do máximo nem baixar do início da classe. Devolver é grátis, como em `Common.ini` |
| Ranking | Personagens (100 primeiros, por classe) e Arca Battle, Blood Castle, Devil Square, Chaos Castle, Illusion Temple e cerco (50 primeiros, por nível) |
| Banco de itens | A janela que já existia |

- O ranking dos eventos começa vazio e soma cada participação, como nos procedimentos de `Database/07_RankingDB_Schema.sql`. Fica em `ranking.json`, ao lado das contas.
- **Sem botão:** reset (regra do servidor: nível 1800, sem reset); treino offline, loja offline, pontos automáticos e prêmio diário (desligados nos arquivos do servidor). A aba do Last Man Standing também não aparece: o evento está desligado.
- NOSSO: a moldura do painel é mais curta que a original, por ter menos botões; o tempo da coroa e o do interruptor aparecem os dois em segundos (o original mistura unidades); larguras de algumas colunas.

Testes: `node tests/ladder.test.mjs` (regras) e `node tests/panel.mjs` (página, fotos `painel-comandos`, `painel-pontos` e `painel-ranking`).

## 63. MUUN de montar, casa do herói e árvore zerada

**Correção.** A seção 27.1 trocava os tipos: os montáveis são **8** (`16,231`, `232` e `326` a `331`, Type 4) e os de herói são **19** (Type 5).

### MUUN

| Assunto | Como ficou |
| :--- | :--- |
| Montar | O botão de montaria passa pela ordem do cliente: Guardião, montaria comum, MUUN principal, MUUN secundário e a pé. Modelos, tamanho, assento e ritmo lidos da classe `CMuunRide`. Não dá velocidade extra e não funciona no Chaos Castle |
| Qual acompanha | Só um MUUN segue a pessoa: o Principal ou o Herói, escolhido no alto da janela. Os outros aparecem só quando atacam. Antes apareciam os dois |
| Casa do herói | Só aparece para quem tem um MUUN de herói, e só ele entra nela |
| Vender | Pegar o MUUN e soltar na loja: MUUN 500.000, pedra de evolução 200.000 (`protocol.cpp:24642`). O conversor e as Wizardry Stones do grupo 16 não se vendem |
| Ovos antigos | `13,210`, `13,220` a `13,222` e `13,350` abrem com os prêmios de `Data/ItemBags` |
| Prazo | O tipo 3 conta em minutos, não em segundos (`MuunSystem.cpp`). A pedra `16,510` não tem prazo no servidor |

- Largar um MUUN no chão não existe no original.
- NOSSO: a pergunta antes de vender. ESTIMADO: o MUUN montado deixa de acompanhar a pé.
- Os heróis só saem do `LevelUpCompensation.xml`, que está desligado.

### Árvore zerada

- Os nove pergaminhos Oblivion funcionam: `13,152` a `13,159` zeram uma parte ou toda a árvore de mestre; `13,509`, a da 4ª classe. Regras de `protocol.cpp:15915` e `ResetMasterSkill`: não vale com menos de um minuto do ataque de outra pessoa, e a 4ª classe precisa ser zerada antes da 3ª. Recusado, o pergaminho fica.
- **Nenhum arquivo do servidor entrega esses pergaminhos.** O outro caminho do original é o comando de GM `/mlsreset`; no lugar dele há um botão por personagem no painel do administrador. Decisão do dono: os pergaminhos não são vendidos; a árvore só se zera pelo painel.
- NOSSO: a árvore se refaz na hora, sem voltar à escolha de personagem.

Testes: `node tests/muun.test.mjs`, `node tests/tree.test.mjs zerar`, `node tests/admin.test.mjs` e `node tests/muun.mjs` (fotos `muun-montado-0`, `muun-montado-1`, `muun-heroi` e `muun-vender`).

## 64. Brilhos dos MUUNs

Os brilhos vêm de `Data/Local/muunmeshinfo.bmd` e `muunrenderinfo.bmd`, lidos como o `main.exe` lê.

| Assunto | Como ficou |
| :--- | :--- |
| Partes que brilham | Cada parte do corpo tem textura, transparência, cor e ondulação próprias: `(1 + sen(tempo · ritmo)) / 2` entre o mínimo e o máximo do arquivo |
| Partículas | Os 15 tipos do arquivo, com os pontos do corpo, a quantidade, o tempo de vida, a subida e o giro do cliente |
| Rastros | Fitas presas aos ossos nos MUUNs que as têm |
| Montáveis | Luzes próprias da classe de montaria, só enquanto alguém está montado |

- **Não feito:** as partes que só emitem luz de `16,226` e uma de `16,164`; o sumiço das asas de `16,148` e `16,149` conforme a ação; fitas, faíscas e clarões a mais de `16,167`, `16,168` e `16,170`.
- ESTIMADO: a caixa em volta do corpo, usada para espalhar partículas, não acompanha o giro no instante em que elas nascem.
- As regras foram lidas do executável. Não houve comparação lado a lado com o jogo original aberto.

Testes: `node tests/muun.test.mjs` (dados e imagens de todos) e `node tests/muun.mjs` (página).

## 65. Ofertas da loja, artefatos de caixa, Kundun e bolsas de prêmio

### Ofertas que passaram a funcionar

A loja tem 237 ofertas do servidor: **213 funcionam** e 24 continuam desligadas.

| Oferta | Como ficou |
| :--- | :--- |
| Bilhetes da sorte (`13,135` a `13,144`) | Trocam-se pela peça da classe, com nível, sorte, adicional e conjunto sorteados pelos arquivos de `Items/Lucky`. Pedem 4 por 4 casas livres |
| Itens da sorte | Não se consertam, não aceitam joias e não se largam no chão. Perdem 1 de durabilidade a cada 2.400 segundos vestidos. A Jewel of Extension devolve a durabilidade |
| Fundição | Uma peça da sorte vira Jewel of Extension: 60% com a durabilidade cheia, 10% gasta |
| Mochila mágica (`14,162`) | Abre mais uma página, até o limite de duas |
| Anéis do Panda e do Esqueleto (`13,76` a `13,78` e `13,122`) | Trocam o corpo e somam dano, zen e, com o ajudante do par, experiência (`PetSettings.ini`) |
| Contratos e selo da 5ª classe (`20,383` a `20,387` e `19,17`) | Dano, velocidade, vida, mana, AG e experiência conforme `ItemOptionManager.xml` |

### Ofertas que continuam desligadas

| Oferta | Motivo |
| :--- | :--- |
| Canal pago (378 a 381 e 546 a 549) | Não existe canal pago |
| Pacotes 192 a 197 | Trazem `12,30` e `12,31`, que não estão no `ItemList.xml` |
| Caixas `14,146` e `14,149` (163, 164, 181 e 339) | Não há arquivo de prêmios |
| Chaves de prata e ouro (204 e 205) | As caixas seladas não caem: `SealedBoxDrop = 0` |
| Illusion Temple (389 e 390) e Varka (395 e 396) | Nenhum código do servidor usa o ingresso |

### Artefatos

- Artefato saído de caixa nasce com as opções que o arquivo pede (`MakeScriptOption`): sorteio com `-2`, ou conjuntos e graus fixos. Antes nascia vazio.
- A pergunta "o tabuleiro está cheio?" (`83:05`) já é respondida junto com o tabuleiro.
- `ItemRestriction` está desligado: o arquivo não existe no servidor e o padrão é desligado.

### Kundun e bolsas de prêmio

| Assunto | Antes | Agora |
| :--- | :--- | :--- |
| Volta do Kundun, do Lord Silvester e do Core Magriffy | Tempo comum do monstro (o Kundun, 12 horas) | Sorteio de 18 a 24 horas (`MonsterRegenSpanTime.xml`) |
| Vida do Kundun (275 e 657) | Não recuperava | 500 por segundo e, a cada 600 segundos, mais 500 a 15.499 (`Common.ini`, `[Kundun]`) |
| Prêmio do Kundun | Para quem mais feriu | Para quem dá o último golpe (`gObjMonster.cpp:4443`) |
| Pentagram Box (`14,286`) | Vazia | Pentagrama de iniciante e quatro errtels, do mesmo elemento |

- Das 348 bolsas de `ItemBags`, só `Event_LastManStanding_Looser_Reward` sai vazia, porque o arquivo manda zero itens. O evento está desligado.
- As cinco Box of Kundun dão uma peça por abertura. Elas vêm dos monstros dourados.
- **Bolsas de temporada, sem uso na web:** Cherry Blossom, Maple Leaf, Lucky Coin, Santa Claus e os anéis do guerreiro de nível 40 e 80. As quedas de Cherry Blossom, Lucky Coin e Natal estão em 0 no `EventItemDrop.ini`.
- As bolsas dos eventos desligados (IceWindValley, HideAndSeek, Raffle, PlayTime, DailyReward, BlessingBox, LastManStanding e a liga do Illusion Temple) também não têm uso.

- NOSSO: a fundição é feita no Goblin, porque o David (NPC 579) não aparece em nenhum mapa. As peças da Pentagram Box saem como as das outras caixas.
- ESTIMADO: as asas continuam visíveis com os anéis do Panda e do Esqueleto.
- Não feito: Jewel of Rise (`14,161`), que nenhum arquivo entrega.

Testes: `node tests/lucky.test.mjs`, `node tests/kundun.test.mjs`, `node tests/cash.test.mjs`, `node tests/ring.mjs` (fotos `anel-antes`, `anel-panda`, `anel-esqueleto` e `anel-depois`).

## 66. Monster Soul, Moss, marca elemental, corvo, quedas por mapa e bolsas de temporada

**Monster Soul** (`server/souls.mjs`, `web/souls.js`). Cinco conversores na loja de Ruud, um por nível e três por semana. Cada semana sorteia os monstros; com as almas completas, o botão direito abre a escolha do prêmio. A semana vira na quinta às 10:30.

**Moss, o apostador** (`server/moss.mjs`, `web/moss.js`). As 11 caixas do `MiracleBoxShop.xml`, pagas em zen ou itens, na tela original.

**Marca elemental.** A linha 85 da ficha funciona. As opções estendidas do pentagrama ficaram de fora porque nenhum arquivo as entrega.

**Desmontagem automática.** Não existe neste cliente: o único envio (`0x008F0CB5`) usa sempre o modo manual.

**Comando Seguir** (`server/tail.mjs`). O personagem acompanha a pessoa escolhida e para com qualquer ação própria. ESTIMADO: começa a andar a mais de 2 casas.

**Goblin do Caos.** Foge por dez decisões de 0,8 s, 3 casas de cada vez, e depois ataca.

**Ordens do corvo.** São quatro ícones na lista de magias (150 a 153), como no cliente, e podem ir para a barra.

**Quedas por mapa** (`server/drops.mjs`). Antes só a lista de Lorencia era lida. Agora cada mapa usa a sua: 96.576 linhas em 75 mapas, lidas quando o primeiro monstro de lá cai (até 159 ms).

**Peças de conjunto** (`SetItemMonsterBag.xml`). Land of Trials para a guilda dona do castelo e a aliança; Acheron para quem venceu a Arca Battle. NOSSO: em Acheron vale a bênção da Arca, porque nada entrega a ajuda 187 que o código confere; o comentário do arquivo fala nos vencedores da Arca.

**Raridades com limite** (`server/limits.mjs`). `ItemDrop_Realm.xml`: 100 por semana no servidor. `ItemDrop_Character.xml`: por dia e por personagem.

**Bolsas de temporada** (`server/festive.mjs`). Três chaves novas no painel, todas desligadas:

| Chave | O que faz ligada |
| --- | --- |
| Festival das cerejeiras | Monstros dão a Cherry Blossom Play-Box (`EventItemMonsterBag.xml`, tipo 8) |
| Festival do bordo | Monstros dão a Maple Play Box (tipo 21) |
| Vila do Papai Noel | O Papai Noel fica na vila (234, 38, lugar do `MiniMap.xml`) e o convite do dia é entregue |

- As caixas se largam no chão. Ramos (10 brancos, 50 vermelhos ou 255 dourados), 50 folhas ou 10 moedas viram um prêmio com o espírito das cerejeiras, em Devias (179, 126), mesmo com a chave desligada, para ninguém perder o que juntou.
- Papai Noel: 1ª visita da conta, bolsa 1; 2ª e 3ª, bolsa 2; depois, bolsa 3. As renas dão vida, mana, ataque, defesa, velocidade e AG por 30 minutos (`Common.ini`). O boneco de neve leva de volta a Devias.
- Anéis do guerreiro (`13,20` +1 e +2): largar no chão a partir do nível 40 e do 80.

Limites conhecidos:

- NOSSO: uma lista de trocas no lugar da caixa de combinar, que soma as pilhas do inventário de evento. O original pede a quantia exata na caixa.
- NOSSO: as moedas são trocadas com o espírito, porque o Delgado (NPC 478) não aparece em nenhum mapa.
- NOSSO: um convite por dia para cada personagem de nível 15 ou mais, porque nenhum arquivo entrega o convite; e um presente por chegada, porque o texto do cliente diz que só se pode clicar uma vez.
- As moedas da sorte têm chance 0 no `EventItemMonsterBag.xml`, e nenhum arquivo entrega os anéis +1 e +2. As regras existem, mas hoje ninguém recebe esses itens.

Testes: `node tests/souls.test.mjs`, `node tests/rare.test.mjs`, `node tests/festive.test.mjs`, `node tests/element.test.mjs`, `node tests/people.test.mjs`, `node tests/mounts.test.mjs`, `node tests/tormented.test.mjs`; na página, `node tests/souls.mjs`, `node tests/festive.mjs` e `node tests/mounts.mjs corvo`.

## 67. Parte visual: capas de pano, magias dos chefes, Cerco, Labirinto e casamento

**Capas de pano.** A simulação do cliente (`CPhysicsCloth`) foi portada para o C++ em `src/cloth.cpp`: grade de pontos presa nas costas, molas, limite de estiramento, vento e bolas que afastam o pano do corpo. Vestem assim as capas 12.49, 12.50, 12.135, 12.426, 12.428, 12.436 e 13.30. No Battle Soccer cada time usa a capa vermelha ou azul. Fotos: `capas.png` e `futebol-campo.png`.

**Magias dos chefes.** `tools/magias/chefes.cjs` executa no emulador as rotinas de mapa do próprio cliente e grava o que elas desenham: 112 magias de 47 monstros, em `web/magias/m<monstro>-<magia>.bin.gz` (32 MB no total, baixados só quando o monstro aparece). Foto: `magias-chefes.png`.

- Outros 30 monstros com magias foram executados e não desenharam nada nessas rotinas; ficam só com o movimento. O Evolution Monster (681) usa outra classe, em que nenhum desenho foi encontrado.
- Cada magia foi gravada uma vez, com o alvo a 4 casas. As partes sorteadas saem sempre iguais, e o desenho não se ajusta à distância.
- Se a gravação demora mais de 1 segundo para baixar, a primeira magia não é desenhada.

**Castle Siege.** A pedra das máquinas voa do lançador ao alvo e estoura no chão; o portão e a estátua quebram em pedaços. Tudo gravado do cliente por `tools/magias/cerco.cjs`. O dano agora cai no mesmo instante da pedra: 69 passos de 1/25 de segundo. Fotos: `cerco-maquina.png` e `cerco-portao-caido.png`. ESTIMADO: o lançador faz o movimento 1 do modelo no disparo, a 6,25 quadros por segundo.

**Labirinto.** A janela do portal mostra os itens de entrada (Carta de Elena, 14,430) e de prêmio (14,403), como em `0x009D6240`. Foto: `labirinto-portal.png`.

**Casamento.** Prova na página com duas pessoas: pedido, aceite, aviso e fogos na igreja de Devias. Foto: `casamento.png`.

**Imagens dadas como ausentes.** O item 6624 (Wings of Power) desenha com todos os brilhos. Os 6787 e 6789 não têm modelo no cliente.

Nada foi comparado com o cliente original em execução.

Testes: `node tests/colors.mjs`, `node tests/feats.mjs 1/2` e `2/2`, `node tests/siege.mjs`, `node tests/soccer.mjs`, `node tests/labyrinth.mjs` e `node tests/marriage.mjs`.

## 68. Celular e tablet

Tudo nesta seção é NOSSO: o cliente original só conhece mouse e teclado. O código está em `web/touch.js` e `web/index.html`, e só aparece em aparelho de toque ou depois do primeiro toque na tela.

**Controles.** Direcional à esquerda. À direita ficam Atacar (vai no monstro vivo mais perto, até 12 casas), cinco magias por vez das dez da barra, poções Q, W, E e R com a quantidade, e Pegar. O Menu abre as janelas, a conversa, o MU Helper, a montaria e a tela cheia. Casa de magia vazia abre a lista para escolher.

**Dedos no mundo.** Um toque faz o que o botão esquerdo faz; segurar continua andando. Só o primeiro dedo vale: a câmera é fixa no toque.

**Dedos nas janelas.** Um toque é o clique, arrastar move o item, dedo parado mostra a descrição, e dois toques na mochila fazem o que o botão direito faz (vestir, usar ou guardar).

**Leitura.** O tamanho do HUD e das janelas é fixo. A primeira versão aumentava as janelas e girava a câmera com dois dedos; no tablet do dono isso acontecia sem querer, o HUD sumia e a câmera ficava torta, e os gestos foram retirados. O zoom do navegador também é barrado. Em pé, no celular, o jogo pede para virar o aparelho e deixa continuar assim.

**Teclado.** Os campos usam um campo de texto de verdade, que chama o teclado do aparelho; o HUD sobe para o campo não ficar coberto.

**Gráficos leves.** Em aparelho de toque a imagem 3D começa com até 1,5 ponto por pixel e sem suavização de bordas. Abaixo de 27 quadros por segundo durante 2 segundos ela perde nitidez aos poucos, até a metade, e recupera quando sobra velocidade. As janelas não perdem nitidez. Em Lorencia, com um personagem, a estimativa foi de 41 MB na placa e 53 MB no WebAssembly.

Fotos: `celular-jogo.png`, `celular-menu.png` e `celular-tablet.png`.

Limites conhecidos:

- **Quase tudo foi provado só no Chrome do computador**, com toque e tamanho de tela emulados (844x390, 390x844 e 1180x820); o teclado também foi simulado. O dono abriu a primeira versão num tablet, e foi daí que saiu a retirada dos gestos. Velocidade, aquecimento, bateria e Safari do iPhone não foram medidos.
- No celular as letras das janelas ficam pequenas (65% do tamanho original em 844x390), e não há como aumentá-las.
- O iPhone não abre páginas em tela cheia; o caminho é Adicionar à Tela de Início.
- O botão Atacar mira só em monstros. Contra jogadores é preciso tocar neles, com as mesmas regras do clique.

Teste: `node tests/phone.mjs`.

**Rede da casa.** `MU_LAN=<endereço deste computador> node server/server.mjs` abre o jogo, na porta 8090, para os aparelhos da mesma rede: os três primeiros números do endereço precisam ser iguais. Conexões de fora são cortadas e o painel do administrador continua só neste computador. Sem `MU_LAN` nada muda. Como nesse modo não há HTTPS, a senha viaja sem criptografia dentro da rede, e os comandos `/teste` ficam liberados para quem entrar: não serve para publicar. Sem HTTPS o navegador também não oferece o Cache Storage; `web/decoder.js` usa então o cache comum. Testes: `node tests/lan.test.mjs` e `MU_LAN=<endereço> node tests/phone.mjs`.

## 69. Luz das asas, ponteiros da mochila e item retirado da loja

Quatro reclamações do dono jogando.

**Asa escura de costas.** Wings of Heaven +9 aparecia preta por trás. Todos os modelos usavam a mesma luz; no `main.exe` são três casos:

| O que é desenhado | Conta | Onde |
|---|---|---|
| Asa, arma, escudo e cristais do +15 (presos a um osso) | só a cor do lugar, sem luz por direção | `RenderLinkObject`, `0x0108D34A` desliga LightEnable; cristais em `0x014D95BA` |
| Corpo de jogador e de NPC (tipo 1 ou 4) | cor x (0,4 + 0,8 x N·(1,3; -0,5; 1,8), mínimo 0,2) + 0,2 | `0x010854D7` e `0x0108897D` |
| Monstros e o resto | cor x (0,4 + 0,8 x N·(1,3; 0; 2), mínimo 0,2) | `0x01085439` e `0x01088B38` |

Quais números são NPC saiu da própria rotina do cliente (`0x0119BC33`), executada para cada número de 0 a 1099. Montarias, ajudantes e MUUNs usam a luz por direção dos monstros, conferida na seção 82. Foto: `asa-luz.png`.

**Ponteiros.** Consertar, Desmontar e Dividir trocam o ponteiro do mouse pelos desenhos do cliente: `CursorRepair`, `CursorDisassemble` e `CursorDivide`. Em cima de um item que não se desmonta aparece `CursorNoDisassemble` (`0x014B1634`). Quem diz se o item se desmonta é o servidor, com as mesmas regras da desmontagem. Em tela de toque não há ponteiro; vale o botão aceso e o aviso no chat.

**Item retirado da loja pessoal.** Vai para o Baú de Gremory por 7 dias, como no servidor original. O aviso agora diz a tecla (K) e o prazo.

**Preço das magias.** Conferido, sem mudança: é o `Money` do `ItemList.xml`, que o `zzzitem.cpp` usa como preço de compra. O cliente original traz os mesmos números: `item.bmd`, deslocamento 652, igual nos 40 pergaminhos conferidos (índices 0 a 40 do grupo 15).

Teste: `node tests/satchel.mjs`.

## 70. Magias 90% mais baratas nas lojas

**NOSSO, escolhido pelo dono em 24/12/2026.** Todo item que ensina magia (147, de todas as classes) custa 10% do preço original. A venda ao NPC cai na mesma proporção; sem isso, daria para comprar por 10% e revender por 33%. O valor fica em `web-poc/server/precos.json` (`magias`, em % do original; 100 volta ao original). `ItemList.xml` e os arquivos do servidor original não mudaram.

Exemplos: Fire Ball 10 mil, Lightning 30 mil, Poison 150 mil, Flame 400 mil, Teleport 700 mil, Evil Spirit 800 mil. `tests/server.test.mjs` confere os preços e que nenhuma magia dá lucro na revenda.

## 71. Zen dos monstros 10 vezes maior

**NOSSO, escolhido pelo dono em 24/12/2026.** A regra do servidor original (`MoneyZenDrop`) segue igual: metade da experiência-base, em cerca de 1 a cada 11 mortes. Só o multiplicador mudou, de 1 para 10. O valor fica em `web-poc/server/precos.json` (`zen`); o `ZenDropMultipler` de `MuServer` continua em 1.0. O zen fixo das caixas e sacos de prêmio não mudou.

| Nível / monstro | Cada queda | Média por morte (60 mil sorteios) |
|---|---|---|
| 4 / 4 | 300 | 26 |
| 20 / 20 | 1.530 | 135 |
| 40 / 35 | 10.620 | 928 |
| 100 / 75 | 23.100 | 2.099 |

`tests/tormented.test.mjs` falha se rodar entre 22:25 e 22:30 ou entre 6:09 e 6:14, porque o evento está mesmo aberto nesses minutos.

## 72. Publicação na VPS

Feita em 28/12/2026, com autorização do dono, em um endereço grátis do sslip.io. A VPS é dividida com outro site, que não foi alterado: só ganhou um bloco a mais no Caddy, com cópia da configuração anterior.

- **Pacote:** 48.218 arquivos, 3,9 GB, contados dos dois lados. A trava achou senha em `CustomRank.xml` e `ItemBank.xml`; `tools/pacote.mjs` agora envia o campo em branco.
- **Serviço:** `mu-web`, com usuário próprio, Node 26.15 próprio, até 2,2 GB de memória e início automático. Em repouso usa cerca de 380 MB.
- **Contas:** foram levadas as do dono e as duas de personagens de magia. A conta de teste vazia ficou de fora. O cadastro começa fechado.
- **Conferido pela internet:** certificado, página em Chrome sem erros, cadastro recusado, arquivos do servidor fora de alcance, portas 8090 e 8091 fechadas, entrada falsa no mundo recusada, os outros endereços da VPS iguais antes e depois.
- **Conferido em uma cópia temporária na VPS, já apagada:** criar conta e personagem, entrar, conversar, andar, abrir a mochila.
- **Não conferido:** entrar com uma conta no endereço publicado, comprar e lutar na VPS, e muitas pessoas ao mesmo tempo.

### Queda do servidor no primeiro dia (28/12/2026, 02:32)

O servidor publicado caiu quando o dono matou o primeiro monstro e voltou sozinho em 3 segundos. **Causa:** `tools/pacote.mjs` só levava os arquivos abertos ao ligar, e as listas de queda de cada mapa (`EachMonsterMapDrop`) são lidas na primeira morte. O teste de publicação não tinha matado monstros.

- As pastas de regras de `MuServer/Data` agora vão inteiras. A VPS foi comparada com o pacote corrigido: 842 arquivos iguais (SHA-256).
- Testes de regras rodados na própria VPS, em pasta temporária: 48 de 50 passam. `admin` espera arquivos do cliente que não são publicados de propósito; `bosses` falha igual fora da VPS.
- O cadastro foi aberto a pedido do dono.

## 73. "Ir agora" das missões (28/12/2026)

O dono avisou que o botão teletransportava em vez de andar. O nosso passava sempre pelo portão da missão.

**Cliente original (observado em `unpacked_main.exe`, `0xACCBE5` e `0xAD13ED`):** se a missão é no mapa atual, procura caminho e anda de onde a pessoa está. Só pede o portão ao servidor (F6:54 na guia, F6:7A na comum) se a missão é em outro mapa ou se não há caminho. Se o MU Helper está ligado, desliga antes.

- `server/missions.mjs` (`go`) faz o mesmo. No mesmo mapa não se exige o nível do portão, como no cliente. Com a missão comum já cumprida, a volta ao NPC continua sendo um salto, como no original (F6:7D).
- **Outra falha corrigida:** a busca de caminho parava em 20 mil casas; nos lugares longe do portão, a pessoa chegava ao mapa e ficava parada. Agora usa o mapa inteiro (média de 1,4 ms, pior caso medido 7,4 ms).
- **NOSSO:** a frase "Você já está no lugar da missão.". O cliente original, em cima do ponto, envia BF:51 com valor 0 fora de certas condições (parece ligar o MU Helper); não foi copiado, porque a condição não foi confirmada.
- Medido com 152 lugares de missão, a partir do portão e da cidade: nenhum caminho cruza um portal.

## 74. Gritos do personagem e conta do dano (28/12/2026)

**Gritos (observado em `unpacked_main.exe`).** Só os monstros tinham voz. Agora, como no cliente:

| Quando | Som |
|---|---|
| Apanhar (`0x01170FFF`) | homens `pMaleScream1` a `3`; mulheres `pFemaleScream1` e `2`; Dark Lord `pDarkPain`, menos em 1 a cada 5 |
| Morrer (`0x011757C8`) | homens `pMaleDie`; mulheres `pFemaleScream2`; Dark Lord `pDarkDeath` |
| No Fenrir | apanhar: `pWpain1` ou `2`, 1 a cada 3; morrer: o da pessoa e `pWdeath` |
| Morrer no Chaos Castle | `eMonsterBoom1` ou `2` |

Classes que o cliente trata como mulher (`0x008F432F`): 2, 5, 7, 8, 9, 12 e 14. Teste: `tests/combat.mjs`.

**Dano.** O dono achou baixo. O personagem tem nível 4, 45 de energia e está sem cajado: a Energy Ball dá de 8 a 15, menos a defesa do monstro. A conta foi comparada de novo com `GetAttackDamageWizard` (`ObjAttack.cpp`) e `WizardMagicDamageCalc` (energia/9 a energia/4), e é igual. O Legendary Staff +9 pede 137 de força e, com 18, não soma nada. Nada foi mudado.

## 75. As 25 missões do passe, uma a uma (28/12/2026)

**Defeito corrigido:** Varca (Fortaleza Imperial), Chaos Castle, Blood Castle e Devil Square nunca contavam. Em `server/events.mjs`, a conta de entradas do dia tinha o mesmo nome (`tally`) da função do passe e era chamada no lugar dela.

- `tests/season-missions.test.mjs` faz onze missões pela ação do jogo: MU Helper, matar, Mago Branco, nível, poção, Three Vacancy Box, desmontar, Guardião, MUUN, Poção de Soul e picareta.
- `tests/events.test.mjs` prova as quatro corrigidas. As outras dez foram vistas contando nos testes de helper, cash, daily, bosses e crywolf, sem conferência própria ali.
- **Diferença conhecida:** na Fortaleza Imperial, o original credita só uma pessoa por zona (`ImperialGuardian.cpp:607`); aqui contam todas as presentes (NOSSO).
- `tests/bosses.test.mjs` procurava a caixa do Evolution Monster na mochila; ela vai para a bolsa de eventos. O teste estava velho, e não o jogo.

## 76. Experiência dos monstros 50 vezes maior

**NOSSO, escolhido pelo dono em 28/12/2026.** As fórmulas do original seguem iguais; só a taxa mudou, de 1 para 50. O valor fica em `web-poc/server/precos.json` (`xp`) e multiplica o `StaticExp` do `ExpSystem.xml`, que continua em 1.0 em `MuServer`.

- Vale em todos os níveis, também no mestre, sozinho ou em grupo, e para os monstros dos eventos. Os prêmios fixos de missões e do fim dos eventos não mudaram.
- VIP, bônus por horário e selos continuam proporcionais à taxa.
- A montaria e o corvo do Dark Lord crescem com a mesma experiência e também aceleram.
- Como no original (`gObjLevelUp`), cada morte sobe no máximo um nível, e o que sobra se perde. No começo, então, é um nível por monstro.

ESTIMADO: monstros do nível do personagem até o 150, sozinho, sem bônus.

| Do nível 1 até o | 1 vez | 50 vezes |
|---|---|---|
| 20 | 555 | 19 |
| 50 | 2.838 | 80 |
| 100 | 10.141 | 253 |
| 200 | 26.645 | 632 |
| 300 | 57.719 | 1.301 |
| 400 | 419.902 | 8.591 |

## 77. Botão direito nos itens da mochila (28/12/2026)

**Defeito corrigido:** com o botão direito, a página só pedia ao servidor o uso de poções e caixas. Pergaminhos e orbes de magia, montarias, estatuetas, bilhetes da sorte, convites, frutas, pergaminhos de Oblivion, itens das cerejeiras e a expansão do inventário não respondiam. O servidor já atendia todos.

A lista está em `usable` (`web/hotkeys.js`). Ela saiu de um teste com os 1.741 itens que o clique não enviava: foi incluído o que o servidor não recusa como "ainda não pode ser usado". Joias continuam sendo arrastadas. Teste: `node tests/use.mjs`, com cliques de verdade.

## 78. O que está equipado sempre vale

**NOSSO, escolhido pelo dono em 28/12/2026.** Todo item que já está no corpo dá seus atributos, mesmo sem o nível, a força, a agilidade, a vitalidade, a energia ou o comando pedidos. É o caso das asas com que o personagem novo começa. No original (`m_IsValidItem`) o item sem requisito fica no corpo sem somar nada.

- Para **vestir**, valem todos os requisitos do original. Quem tira um item sem ter os requisitos só o veste de novo quando os alcançar.
- Trocar de mão ou de dedo, sem passar pela mochila, não conta como tirar.
- A classe do item e a durabilidade continuam contando, e pergaminhos e montarias usados da mochila seguem o original.
- A dica do item mostra em vermelho o que falta, também no item equipado.
- A chave é `WORN_COUNTS`, em `web/rules.js`; com `false`, volta a regra original. `MuServer` não foi alterado.

Medido com uma cópia do Cucas (nível 14, 80 de energia, Legendary Staff +9 na mão): a Lightning passa de 27 a 48 para 62 a 96, antes da defesa do monstro.

Os personagens novos das 16 classes começam com asas +9, que pedem mais 185 níveis e passam a valer desde o nível 1. No Dark Wizard a defesa vai de 146 para 178; no Dark Knight, de 150 para 187, com mais 12 de ataque. Em 1.000 golpes simulados por monstro, os quatro medidos em Lorencia (níveis 2, 6, 12 e 17, ataque até 62) não feriram nenhum dos dois; a armadura inicial sozinha já passava desse ataque.

## 79. Zen dos monstros 50 vezes maior

**NOSSO, escolhido pelo dono em 28/12/2026.** O multiplicador da seção 71 passou de 10 para 50 vezes o valor original (`zen`, em `web-poc/server/precos.json`). A chance de cair e o resto da regra não mudaram: cada queda e a média por morte são 5 vezes as da tabela da seção 71.

## 80. Zen e experiência das missões 50 vezes maiores

**NOSSO, escolhido pelo dono em 28/12/2026.** O zen e a experiência dados de prêmio pelas 484 missões (`MuQuest.xml`) e pelas 186 do guia (`GuideQuest.xml`) valem 50 vezes o original. O número fica em `missoes`, no `web-poc/server/precos.json`; os textos da tela já mostram o valor novo.

- Os itens, a contribuição da Gens e o zen cobrado para aceitar uma missão não mudaram.
- O maior prêmio de zen passou de 2 para 100 milhões. O limite do personagem segue em 2 bilhões: quem não tem espaço precisa gastar antes de receber.
- Um prêmio pode subir vários níveis de uma vez (seção 81).

## 81. Vários níveis de uma vez

**NOSSO, escolhido pelo dono em 28/12/2026.** A experiência que sobra ao passar de nível conta para os próximos, vinda de monstro, missão ou evento, no nível normal e no mestre. No original (`gObjLevelUp`) sobe um nível por vez e o excesso se perde, o que ficou muito visível com a experiência 50 vezes maior: a tabela de mortes da seção 76 deixa de valer.

- Cada nível dá os pontos, a vida e a mana de sempre, e conta uma vez na missão de nível do Passe.
- O nível 400 continua sendo a parada antes do mestre: o que passa dele não vira experiência de mestre. A 3ª classe segue parando no mestre 400 e o máximo total segue em 1800.
- O registro de caça anota a experiência inteira, não só a que faltava para o nível.
- Prêmio de missão pode levar a pessoa além da faixa de nível de uma missão repetível. Dando o prêmio no nível mínimo, isso acontece em 17 das 134 missões principais com experiência e nível mínimo abaixo de 400, e em nenhuma das 185 do guia. O maior salto medido foi de 34 níveis.

## 82. Convite do Helper Plus, luz das montarias e muita gente na tela

**Convite digitado.** `node tests/helperplus.mjs`, com duas pessoas em duas abas, cliques e teclas de verdade: escolher "Convidar", escrever o nome, conferir, começar, aceitar na outra tela e viajar para o campo. Nome que não está no jogo limpa o campo e deixa escrever de novo. Nada precisou de conserto. Fotos `convite-*`.

**Luz de montarias, ajudantes, MUUNs e corvo.** O tipo deles é 0 (o do corvo é `0x40`), então a luz por direção dos monstros estava certa. O que faltava era a cor própria de cada objeto, somada à luz do chão. Antes usávamos 0,3, a do personagem, para todos:

| Quem | Cor própria | Onde |
| :--- | :--- | :--- |
| Montaria comum | 0 | construtor; `0x00DDBCFB` não muda |
| Montaria de MUUN | 1 | `0x006FF7A0` |
| MUUN | 1 | `0x006E7D6D` |
| Ajudante | 3 (sempre claro) | `0x0106018A` |
| Demon | vai de 0 a 1 e volta em 10 s | `0x010756A5` |
| Corvo | 0,5 | `0x0072E9F9` |

Lido do `unpacked_main.exe`; não comparado com o cliente original rodando. A cor própria dos itens caídos no chão não foi conferida.

**Muita gente.** Servidor (`node tests/load.mjs`, 10 s, neste computador), sem quedas nem erros:

| Pessoas | Onde | Ida e volta (99%) | Uso de um núcleo |
| :--- | :--- | :--- | :--- |
| 300 | juntas em Lorencia | 162 ms | 67% |
| 300 | espalhadas em 10 mapas | 65 ms | 59% |

Os números são maiores que os da seção 34; a causa não foi investigada. Na VPS, com outro processador, não foi medido.

Tela de quem joga (`node tests/many.mjs <quantos>`), com robôs de todas as classes e o equipamento inicial em volta da pessoa: 57 quadros por segundo sozinho, com 100 e com 250 pessoas, paradas ou andando (pior quadro: 20,2 ms). Medido em uma placa dedicada (Radeon RX 6750 XT), que chega ao limite da tela; placas fracas e celulares não foram medidos. Ninguém lutava nem usava magia nessa medição. Foto `muita-gente.png`.

## 83. Relatos de quem jogou: chat, comandos, unicórnio, casa e armas sem transparência

| Relato | Causa | Correção |
| :--- | :--- | :--- |
| Depois de uma mensagem, Enter não abria o chat de novo | Clicar no mundo com o chat aberto tirava o cursor do campo, mas a tela do chat continuava achando que havia escrita | O clique fecha o campo na tela do chat também |
| Tecla D: escolher troca, grupo etc. e clicar na pessoa | O pedido saía, mas sem o ponteiro, sem o nome e sem aviso de distância | Ponteiro e placa com o nome, como no original: branco até 2 casas, vermelho além disso. Qualquer clique encerra a escolha |
| Unicórnio corria sem parar | O modelo dele só tem o galope. No original, o movimento dele não é registrado e ele nem anda | NOSSO: segue a pessoa e fica parado na primeira pose quando chega |
| Panda, cervo e esqueleto davam voltas sem fim | Nós só virávamos o ajudante enquanto ele andava | Na ronda ele se vira sempre, como no original |
| Casa do telescópio com a textura correndo | O deslize valia para o objeto inteiro | Só desliza a malha de luz, a marcada pelo cliente e a que tem `_R` no nome da imagem. Vale para 86 regras de objetos em vários mapas |
| Arma da elfa opaca e preta (Bluewing Crossbow) | O original a desenha inteira como luz | Sete armas e 155 outros itens corrigidos |
| Chaos Machine com um anel preto e azul | Ela tem desenho próprio (`0x00753640`), numa tabela que `tools/objetos.cjs` não consultava | O anel e as pedras são somados como luz, e o preto some. As esteiras deslizam em sentidos opostos. Outros 10 objetos mudaram: um em Lorencia, um em Tarkan e oito no Illusion Temple |

**Itens.** `tools/shine.mjs` agora executa antes o `ItemObjectAttribute` de cada item. Dele saem a malha de luz (-2 quando é o item inteiro) e a malha que o corpo não desenha. Inteiros como luz: 4:6, 4:13, 4:14, 4:16, 5:6, 5:8 e 5:48. Entre os 155 com malha escondida estão Sword Dancer, Elemental Mace, Dragon Spear, Albatross Bow, Platina Staff, Salamander Shield, as Seed Spheres e os pergaminhos de Oblivion.

Na casa, a cúpula com o telescópio gira: é a animação do próprio modelo.

Conferido em `node tests/relatos.mjs` (duas páginas, só teclas e cliques de verdade) e por fotos da casa, da besta e da Chaos Machine. As cachoeiras foram conferidas pelo valor de deslize que chega ao desenho nos mapas 37, 51 e 91, não por foto. Não comparado com o cliente original rodando. Fotos: `comando-pessoa.png`, `comando-pedido.png`, `comando-troca.png`, `comando-longe.png`, `unicornio-parado.png`, `casa-telescopio.png`, `besta-elfa.png` e `maquina-chaos.png`.

## 84. Desenho próprio de monstros e NPCs

Relato: a espada da NPC Cent (764, Lorencia 131,147) aparecia com fundo preto. No original essa parte é somada como luz.

**Causa.** O cliente tem uma rotina de desenho própria para 216 modelos de monstro e NPC (tabela `0x020CD768`). A página desenhava todas as malhas do mesmo jeito.

**Correção.** `tools/corpos.mjs` executa `RenderObject` (`0x015FB0AA`) do `unpacked_main.exe` com cada modelo, em 16 instantes, e grava em `web/corpos.json` o que ele manda desenhar: malha, camada, cor, imagem trocada, pulso, deslize e opacidade. A página segue essa lista. São 343 números com desenho diferente do comum.

**Fora da lista, desenhados como antes (22).** 49 e 716 usam imagem cujo número não foi achado. 132, 133, 134, 205 a 209, 275, 278, 283, 285, 507, 533, 821, 822, 890, 919, 962 e 982 não desenham nada no estado executado.

**Limites.**
- CHROME6, CHROME7 e as marcas 0x4 e 0x1000 sem soma não são reproduzidas: falta uma camada em 367, 368, 412, 450, 455, 456, 511, 542, 562, 563, 748, 863, 983, 984, 986 e 987.
- A onda (0x400) é desenhada sem o movimento.
- Só o estado parado foi lido. Algumas rotinas mudam o desenho na morte (exemplo: 991, ação 6).
- Cor e luz que variam entram pela média dos 16 instantes; só o pulso de `0x0166DD9E` é animado.
- Em 942 a 947, 991 e 994 a rotina do original não manda desenhar algumas malhas do corpo. A página faz igual.

**Conferência.** Cent fotografada no lugar do relato. Folhas de antes e depois dos 343 números, olhadas a olho. Não comparado com o cliente original rodando.

## 85. Itens dos monstros 50 vezes

Pedido do dono em 29/12/2026, primeiro para Bless, Soul e Chaos e depois para tudo. NOSSO: a chave `itens` de `server/precos.json` diz quantas vezes a chance original de um monstro largar cada item. Os arquivos do servidor original não mudaram.

O que falta para as 50 vezes é sorteado à parte, nas mesmas listas: a geral (`AllMonsterBag.xml`), a do mapa, a de conjuntos e a de itens de evento ligados. Onde o item não cai no original, continua sem cair.

**Teto.** Nos primeiros mapas a lista do mapa já dá cerca de 1 item a cada 2 monstros. Com 50 vezes seriam uns 25 por monstro, e o chão do servidor inteiro guarda 1000 (tabela do cliente, `0x0B932840`). Por isso cada monstro larga no máximo 5 (chave `maximo`), e o teto cresce com o bônus de itens do VIP. Joias entram primeiro, depois conjuntos, lista geral e lista do mapa. Com o teto, itens comuns do mapa ficam abaixo das 50 vezes.

**Fora dos 50.** Maçã de nível baixo, itens de missão, bolsas de chefes e de eventos, caixas e o sorteio dos símbolos elementais.

**Kundun Box.** Abrir dá sempre um item, como no original. Os dourados largam o mesmo que no original, sem as 50 vezes: uma caixa, ou cinco no Golden Dragon (79) e no Golden Great Dragon (501).

Conferido em `tests/rare.test.mjs`: 50 vezes a lista de Devias, item por item, sem o teto; o teto; o Chaos no nível 48; e as cinco Kundun Box.

## 86. MU Helper: atacar com as magias escolhidas

Relato: um mago escolheu as magias e o Helper só batia com o cajado. Três causas, todas corrigidas com regra NOSSA:

- **Casas de ativação.** No original, a segunda e a terceira casas só lançam com tempo ou condição marcados. Sem nada marcado, agora elas revezam com a básica. Com tempo ou condição, continuam como antes.
- **Escolha perdida.** A magia escolhida só era guardada no botão Salvar. Agora vale na hora.
- **Golpe comum.** Ele vem marcado e entrava sempre que a magia não podia sair, inclusive no tempo de espera, e impedia de beber a poção de mana. Agora o Helper espera a magia e bebe a poção. O golpe comum só entra quando não há como lançar, por exemplo sem mana e sem poção. Desmarcado, não entra nunca.

Conferido em `tests/helper.test.mjs` (nenhum golpe de cajado com as magias nas casas 2 e 3) e `tests/helper.mjs` (página).

O teste do Labirinto falhava nos dias em que a liga fecha (22 e de 29 em diante). O relógio dele agora fica no dia 10; o jogo não mudou.

## 87. Caixa do Evolution Monster e Inventário de evento

- Relato de quem está jogando: o prêmio das cinco cartas sumia. Ele ia para o Inventário de evento, sem aviso, e a caixa (14,248 a 14,253) só se abre no chão; a tela não tinha como largar itens desse inventário.
- NOSSO: o botão direito no Inventário de evento abre também as caixas que o original abre no chão.
- NOSSO: ao ganhar a caixa ou pegar um item de evento, a mensagem diz onde ele está.
- NOSSO: o ícone Event fica à vista mesmo com os minigames desligados; nesse caso, abre só o inventário.
- Testes: `node tests/bosses.test.mjs evo` e `node tests/minigames.test.mjs`.

## 88. Administração em um endereço próprio

- A pedido de quem é dono: a página de administração pode ficar na internet, em um endereço separado do jogo, atrás do Caddy (`publicar/Caddyfile`). O programa continua atendendo só dentro da máquina.
- Passam a página e os pedidos feitos por ela mesma; outra origem recebe 403. O cookie só viaja por HTTPS.
- As cinco tentativas por minuto agora são contadas por endereço de internet: quem erra de fora não tranca a entrada de quem administra.
- Ensaiado na VPS em uma porta interna, sem mexer no que estava no ar. Testes: `node tests/admin.test.mjs`, `node tests/admin.mjs`, `node tests/minigames.test.mjs` e `node tests/minigames.mjs`.

## 89. NPCs de todos os mapas e flechas infinitas

- **Erro nosso:** só as lojas de Lorencia eram carregadas. Agora as 28 lojas do `ShopList.xml` abrem, em todos os mapas. As marcadas `BattleCore` não valem no servidor comum, e os NPCs delas saíram do Mercado de Loren.
- As esferas de magia da Elfa são vendidas por Pasi (118,113) e Gillard (119,111), em Lorencia. A Elf Lala, de Noria, vende asas, conjunto e arcos: é o que está no arquivo do servidor.
- **Entradas de evento:** Charon (720), Rugard (723), Jerint (522) e Mirage (385 e 722, ESTIMADO).
- **Lahap e Raul:** juntam os cinco símbolos em uma Element Box (`CGReqElementalBoxMix`).
- **Julia:** leva ao Mercado de Loren pelo preço da janela de viagem e traz de volta de graça (NOSSO). **Quadro de lojas:** abre a lista de lojas.
- **Titus:** assistir a duelos, invisível, até dez pessoas por arena (`CNewPVP::JoinChannel`).
- **Sem conversa em `NpcTalk.cpp`:** guardas (224 fora do castelo, 247 e 249), Messenger of Archangel (233, só na missão), árvore (451) e Spirit Nixie (748). Respondem que não há nada para tratar.
- **Flechas:** `"flechas": "infinitas"` em `server/precos.json`, não gastam, mas é preciso ter a flecha, o virote ou a aljava na mão (escolha do dono).
- Teste: `node tests/npcs.test.mjs 0/3`, `1/3` e `2/3` conversam com todos os NPCs. Não alcançados a pé: Elpis (mapa 39) e uma Lumen (mapa 114); e a loja do mapa 92, que é da Arca Battle.

## 90. Cada monstro larga 1 item, o mais raro, e dinheiro

Pedido do dono em 29/12/2026. As chances continuam 50 vezes, mas do que cairia fica só um item (`"maximo": 1` em `server/precos.json`), o VIP incluído. A ordem: joias e itens excelentes, de conjunto ou com soquete; depois, a menor chance na lista original daquele monstro. O zen cai junto, sempre que a morte vale experiência; no original, em cerca de 8% das mortes. Bolsas, caixas e prêmios de evento não mudam.

Tempo no chão: 30 segundos para itens e zen (`"chao"`), os 15 primeiros só para quem tem direito (`"dono"`). O original usa 20, 15 e 10 (`ItemDropRateControl.ini`). Com 1000 coisas no chão, sai a mais antiga, zen primeiro; antes, a nova é que não caía.

## 91. Duas espadas nas costas

Na cidade, a segunda arma ficava solta ao lado do ombro. No `main.exe` (`0x0108FAC3`), a conta que gira a segunda arma grava por cima da matriz que ainda está lendo, e a posição final depende disso; nós fazíamos o produto comum. Agora a conta é a mesma. As espadas Temple Guard e Imperial (0,128 a 0,141) ganharam as posições próprias de cada mão. Foto: `web-poc/results/duas-espadas.jpg`, com 20 pares. Aljava e besta usam o produto comum e não mudaram.

## 92. Bônus dos artefatos em português

Os 28 nomes do `ArtifactOption.xml` aparecem traduzidos na dica, na lista e no tabuleiro cheio. Só existe um tabuleiro: o `ArtifactSystem.xml` traz apenas o `Map ID="0"` e o cliente só tem os arquivos `Spider_*`. O fragmento (20,95) só sai da Fortaleza Imperial.

## 93. Descrição dos itens: classe e toque

- As classes que podem usar o item só apareciam nos itens de vestir. Agora aparecem também em pergaminhos, orbes e livros.
- No toque, um toque num item da mochila mostra a descrição, que fica até o próximo toque. Antes ele já pegava o item e a descrição sumia. Dois toques vestem, usam ou guardam; para mudar de lugar, arrasta.

## 94. Missões em português

- Títulos, falas, capítulos e conversas das missões comuns, das missões guia e das evoluções aparecem em português. A tradução é NOSSA: o cliente só traz esses textos em inglês.
- `server/missions-pt.json` guarda a tradução pelo resumo do texto original. Texto que mudar no cliente volta a aparecer em inglês, e `tests/missions-pt.test.mjs` acusa.
- Nomes de monstros, itens, mapas e NPCs seguem em inglês, como no resto do jogo.
- Títulos longos foram encurtados para caber na lista ao lado da tela.
- As falas citam os prêmios em 1x e horários de eventos do texto original, que podem não bater com os do servidor (os prêmios estão em 50x). O que vale é o quadro Condição e Prêmio.

## 95. Kit inicial desligado, com configuração no painel

- Escolha do dono em 30/12/2026. O personagem novo começa sem itens e sem zen, como no servidor original: `StarterInventory.xml` tem `Enable="0"` e o `DefaultClassType` traz a mochila vazia.
- Aba **Kit inicial** no painel da administração (NOSSO): liga e desliga, zen inicial, uma lista para todas as classes e uma por classe, até 20 itens em cada. Fica em `ajustes.json` e vale na hora, para os próximos personagens.
- Com o kit ligado, o personagem nasce vestindo o que a classe pode usar; o resto vai para a mochila. O que não cabe não entra.
- Ficam de fora itens de evento, pentagramas, muuns e núcleos, que precisam de dados próprios.
- Personagens que já existem ficam com o que têm. As armaduras do kit antigo são versões próprias no `ItemList.xml`, com venda, baú, troca e chão bloqueados pelo original; no painel aparecem como “preso”. NOSSO, pedido do dono em 30/12/2026: a venda ao NPC foi liberada para essas 64 peças, pelo preço normal; baú, troca e chão seguem bloqueados.
- Neste computador, o modo de teste continua dando o conjunto de teste enquanto o kit do painel estiver desligado.
- Regras em `server/starter.mjs`; teste em `tests/starter.test.mjs`.

## 96. Editor das lojas dos NPCs no painel

- Aba **Lojas dos NPCs** (NOSSO), pedida pelo dono em 30/12/2026: escolhe-se um dos 28 NPCs com loja e a grade de 8 x 15 aparece com os itens desenhados pelo mesmo programa do jogo.
- Arrasta-se da busca para a grade, dentro dela, entre as cinco abas e para fora da loja; com mouse ou dedo. A busca filtra por nome, classe e tipo, do mais simples para o mais forte, e **Conjunto** põe as peças todas de uma vez.
- Dá para mudar nível, opção, sorte, magia e quantidade. O preço é o que o jogo calcula; item sem preço portado ou de graça é recusado, a não ser que já esteja na loja original.
- **Salvar a loja** vale na hora, sem reiniciar. Quem está com aquela loja aberta tem a janela fechada, para não comprar outra coisa no mesmo lugar.
- Os arquivos do servidor não mudam: as lojas mexidas ficam em `ajustes.json`, e **Voltar à original** relê a do `ShopList.xml`.
- Fora do editor: opção excelente, conjunto antigo e encaixe (as lojas originais também não têm) e pôr loja em NPC que não tem.
- O painel passou a servir os arquivos públicos do jogo que o desenhista usa (`/client.js`, `/dist/cliente.*`, `/assets/`).
- Levantamento das lojas originais: só o Grow Lancer e o Crusader acham o primeiro conjunto completo à venda.
- Regras em `server/vendors.mjs` e tela em `admin/lojas.js`; testes `tests/vendors.test.mjs` e `tests/vendors.mjs`.

## 97. Abas do baú

- Pedido do dono em 30/12/2026: 3 abas para todos e até 10 conforme o VIP. O servidor original tem o recurso desligado (`MultiWarehouse = 0`, `MultiWarehouseCount = 10` no `Common.ini`), com o comando `/ware`.
- Bronze 4, Silver 6, Gold 8 e Platinum 10: os valores do meio são NOSSOS, em `bau` no `server/vip.json`.
- Como no original (`DSprotocol.cpp`), cada aba guarda só os itens dela: zen e senha são os mesmos para todas. A expansão do baú vale em todas.
- Botões de 1 a 10 ao lado da grade (NOSSO, no lugar do comando). Com um item na mão, troca-se de aba e ele é solto lá.
- Quando o VIP acaba, nada se perde: as abas a mais que têm itens continuam abrindo, mas delas só se tira.
- Teste: `abas` em `tests/daily.test.mjs` e a parte do baú em `tests/satchel.mjs`.

## 98. Textura da Wind Armor

- O peito da Wind Armor saía preto e as outras peças, azuis. O cliente tem dois `upper_09`: o de `Item/texture` é preto e o de `Player` é azul.
- No executável, elmo, armadura, calça, luva e bota de 0 a 83 buscam a textura em `Player\` (`0x0163BF65` e vizinhos). Se não acham, a carga (`0x0162FC32`) tenta `Item\` e depois `Item\Texture\`. Nós usávamos `Item/texture` para todos.
- Os 2.841 modelos de vestir foram comparados: entre os itens que existem no servidor, mudam a Wind Armor e o conjunto Storm Jahad (60). A Leather Armor do Crusader também passou a achar `upper_07b`, que só existe em `Player`.
- A carga das armaduras acima de 83 não foi localizada no executável; elas seguem como estavam.
- Teste: `tests/wear.mjs`; foto `results/wind.png`.

## 99. Rosto sob o elmo

- Com Bronze, Pad, Vine, Silk, Wind e Spirit Helm, entre outros, o personagem ficava sem cabeça: esses modelos só têm o capacete.
- O cliente desenha a cabeça da classe por baixo de 17 elmos (`0x011766A0`): 0, 2, 10 a 13, 63, 65, 68, 70, 87 a 89, 186, 187, 335 e 377. A lista está em `FACE`, em `web/outfit.js`.
- Conferido por foto nos 14 que existem no servidor e na Elf evoluída (`results/elmos-rosto.png`); não comparado com o cliente original aberto. Teste em `tests/wear.mjs`.

## 100. Nome do item e nome da magia

- Em 65 dos 147 itens que ensinam magia, o nome do item no `ItemList.xml` não é o da magia no `SkillList.xml` ("Healing Orb" ensina "Heal"; "Softness: Ignition Bomber Law Book" ensina "Alchemy: Ignition Bomber"). São os nomes originais, e ficaram como estão.
- O editor de lojas, a busca do kit inicial e a descrição do item no jogo agora dizem qual magia ele ensina, e as buscas do painel acham pelos dois nomes (NOSSO).
- O Orb of Summoning muda de magia conforme o nível; a descrição acompanha.
- Testes em `tests/vendors.test.mjs` e `tests/vendors.mjs`; foto `results/lojas-magias.png`.

## 101. Botões do editor de lojas

- Pedido do dono em 30/12/2026 (NOSSO). Os três só mexem na tela; valem no jogo ao salvar, e **Desfazer mudanças** volta ao que estava salvo.
- **Limpar a loja** esvazia as cinco abas, depois de confirmar.
- **Tirar repetidos** olha todas as abas e deixa um de cada. Só conta como repetido o item igual em tudo: nível, opção, sorte, magia e quantidade.
- **Colocar todas as magias** usa a classe escolhida no filtro, pula as que a loja já tem e passa para a próxima aba com espaço.
- O Orb of Summoning entra uma vez por nível, de 0 a 6: cada nível ensina uma invocação da Elf.
- O Orb of Impale saiu da busca por engano meu; voltou na seção 102.
- Testes em `tests/vendors.test.mjs` e `tests/vendors.mjs`; foto `results/lojas-todas-magias.png`.

## 102. Impale (30/12/2026)

- O dono avisou e estava certo: o Orb of Impale (12:13) ensina a Impale (47) ao Cavaleiro e ao Gladiador Mágico. Ela falta no `SkillList.xml`, mas está no cliente (`skill.bmd` e `skilltooltiptext.bmd`) e no servidor (`Common.lua:143`, `MagicDamage.cpp:264`).
- Números do `skill.bmd`: nível 28, dano 15, mana 8, alcance 3. Só sai de cima de uma montaria em uso e com lança na mão, como diz a descrição do cliente.
- O cliente atual não tem gesto nem efeito próprio para ela: usa o golpe comum da lança e o som do acerto.
- O orbe voltou à busca do editor de lojas e a **Colocar todas as magias**.
- `skill.bmd` inteiro comparado com o jogo: a Impale era a única magia de lançar que faltava. O arquivo é antigo (para no 749); os números das outras seguem o `SkillList.xml`. Ficam de fora as que só têm texto no cliente, sem código no servidor nem item que as ensine (275, 298, 728, 735, 736, 738, 2033 a 2035).
- Testes em `tests/arts.test.mjs impale` e `tests/strikes.mjs`; foto `results/impale-golpe.png`.

## 103. Velocidade de ataque e agilidade (30/12/2026)

- A conta antiga era ESTIMADA e chegava ao limite com 112 de velocidade: dali em diante, mais agilidade não mudava nada. Ela também usava a velocidade física nas magias e o mesmo tempo para todo movimento.
- Agora vale a do servidor (`AttackSpeedData.cpp` e `AttackSpeedDataTable.h`): quadros = teto(tamanho do movimento ÷ (base + velocidade × ganho)), 40 ms cada. `tools/magias/ritmo.mjs` copia as tabelas para `server/attack-speed.json`; `server/pace.mjs` faz a conta.
- Cada movimento diz se usa a velocidade física ou a de magia. Exemplo, golpe comum do Cavaleiro com espada, antes → agora: velocidade 0, 800 → 1120 ms; 50, 533 → 640; 112, 203 → 440; 200, 200 → 280; 280, 200 → 240.
- Alguns golpes têm tempo fixo no original: a Rageful Blow leva 1160 ms com qualquer agilidade.
- As ajudas que dão velocidade sobem a física e a de magia, até o limite da classe. A opção do Dinorant só sobe a de magia (`ObjCalCharacter.cpp:2039`).
- A janela do personagem mostra a velocidade e o limite da classe (texto 4286); nos magos (classes 0, 5 e 8), a de magia (`0x00894102`).
- 58 magias usavam um gesto genérico, porque a gravação não pegou o movimento; agora usam o da tabela do servidor.
- Teste: `tests/pace.test.mjs`.

## 104. Combo do Blade Knight (30/12/2026)

- A missão liberava o combo, mas o golpe extra nunca saía. Agora sai: `server/combo.mjs`, de `ComboAttack.cpp`.
- Regra: uma magia de abertura (Falling Slash, Lunge, Uppercut, Cyclone, Slash ou Rush) e depois duas diferentes entre Twisting Slash, Anger Strike, Death Stab, Strike of Destruction, Fire Blow, Sword Blow, Blood Storm e as duas da 5ª classe. Cada uma até 3 s depois da anterior. Golpe comum ou outra magia desfaz.
- Dano somado: Força × 1,5 + Agilidade + Energia (`Common.lua`), mais o Combo Strengthener da árvore. Vale em cada alvo atingido, e não passa pela defesa.
- Quem libera é a missão da Dark Stone, do Marlon: só Cavaleiro, a partir do nível 220 e depois da missão anterior dele.
- Entre jogadores, a parte do SD segue a mesma conta do golpe. O corte da defesa perfeita sobre o combo não foi portado.
- Efeito gravado do cliente (magia 59: modelo `Skill/combo`, 60 fitas e `eCombo.wav`), em cima do alvo.
- Testes em `tests/arts.test.mjs combo`, `tests/people.test.mjs` e `tests/strikes.mjs`; foto `results/combo-a.png`. Não comparado com o cliente original aberto.

## 105. Montarias, itens de missão e preço próprio no editor de lojas

- Pedido do dono em 30/12/2026. Os itens de missão não apareciam na busca; as montarias não tinham tipo próprio, e as sem preço no jogo (Dinorant, Fenrir e outras) ficavam de fora.
- Tipos novos no editor (NOSSO): **Montarias e mascotes**, **Itens de missão**, **Entradas de evento e materiais** e **Poções e joias**.
- Itens de missão saem do `ClassQuest.xml`: são 10, contando o nível (+0 ou +1), e o painel diz de qual missão é cada um. Só compra quem aceitou a missão e ainda não tem o item, a mesma regra de pegar do chão (GetQuestItem). Aplicar essa regra à compra é NOSSO.
- **Preço** de cada item (NOSSO): 0 usa o do jogo; item sem preço no jogo pede um. O preço não pode ser menor que o valor de revenda ao NPC, para não dar lucro infinito.
- Dinorant e Fenrir vêm com a magia deles, como na Chaos Machine. O Guardião sorteia as opções na compra, como ao criar no treinador.
- Fora do editor: montarias e espíritos divinos (saem do treinador com opções próprias), frutas de atributo (sem uso ainda na versão web) e caixas.
- Regras em `server/vendors.mjs`; testes `tests/vendors.test.mjs` e `tests/vendors.mjs`. Fotos `lojas-missao` e `lojas-montarias`.

## 106. Itens fora do corpo, materiais e NPCs do Natal (30/12/2026)

- Pedido do dono: na bolsa, nas lojas, no baú e no chão, a peça vem **sem a cabeça e sem a pele**; elas só existem na peça vestida. O cliente original faz assim, e agora a versão web também.
- Quatro armaduras (Sacred Fire, Storm Jahad, Piercing Groove e Phoenix Soul) usam outro modelo fora do corpo; Violent Wind, Red Wing e outras calças e armaduras trocam só a imagem.

| Erro | Causa | Correção |
|---|---|---|
| Malhas de brilho opacas, com fundo preto (Imperial, Dominion, Blade, Chaos Dragon Axe e outras) | A leitura das regras aceitava qualquer nome de malha e o mesmo conjunto para todas as classes | As regras saem com os nomes reais das malhas e a variante certa de cada classe |
| Lightning e outras com placas pretas | Malhas que o cliente nunca desenha | `master10_center`, `lightning_4sq`, `fire_sq`, `s195` e as com `H` na marca ficam ocultas |
| Conjuntos da sorte e reeditados (Violent Wind, Crusader...) claros demais | O reflexo dourado era desenhado como cópia da peça | Reflexo próprio, com `Effect/2.jpg` |
| 24 armaduras não abriam (Manticore, Silver Heart, Lightning) | Ossos a mais no arquivo, sem uso | Só recusa a peça se algum ponto usa o osso que falta |
| 4 elmos não abriam (7,291; 7,325; 7,362; 7,417) | Ponto sobrando no nome do modelo, no `ItemList.xml` | O servidor web tira o ponto; o arquivo original não mudou |
| Papais Noéis do mapa 62, os dos buffs, só com o nome | A imagem muda pelo número do NPC (`xmassanta1` a `8`) | Troca pelo número; e a busca por imagem repetida em outra pasta, como no cliente |

- Dos 767 tipos de monstro e NPC, 12 tinham imagem faltando; agora nenhum.
- Cores e forças que pulsam usam a média de oito instantes.
- `node tools/shine.mjs desenho` refaz só estas regras (precisa de `dist/names.cjs`, feito pelo `build.sh`).
- Teste: `tests/loose.mjs`; fotos `itens-soltos`, `vestido-406`, `vestido-428` e `natal`. Não comparado lado a lado com o cliente original aberto.

## 107. Bless of Light (30/12/2026)

- Dá mais experiência por 30 minutos: Low +50%, Middle +100%, Greater +200% (`ItemOptionManager.xml`, efeito 88). Vale em qualquer nível. Os `[Bound]` são iguais, mas presos ao personagem.
- Não tinha efeito na versão web; agora tem. Soma com os selos de experiência, como no original (`BuffEffectSlot.cpp:1352`).
- Um troca o outro e o tempo não acumula. Acaba ao morrer ou sair do jogo (`BlessOfLightBuffMode = 0` do `Common.ini`).
- Teste: `tests/cash.test.mjs`.

## 108. Descrição completa dos itens e item na mão no baú (30/12/2026)

**Descrições.** O cliente guarda quais linhas cada item mostra em `Data/Local/itemtooltip.bmd` e os textos, em coreano, em `itemtooltiptext.bmd`. Os textos foram traduzidos em `web-poc/tools/descricao.txt`; `node tools/descricao.mjs` gera `web/descricao.json` (1.425 itens, 657 textos).

| Agora aparece | De onde vem o número |
|---|---|
| Cajados e afins: dano mágico em %; livros: maldição; cetros: dano do Dark Spirit | metade do poder + 2 por nível (o cetro não soma o nível), `0x00A3CCA2` a `0x00A3CFD9` |
| Poder de combate, taxa de acerto, defesa elemental do escudo | as contas do combate |
| Asas: dano a mais, quanto absorvem, ataque da 4ª e da 5ª geração | `Wings_CalcIncAttack` e `Wings_CalcAbsorb` |
| Escudos Bloodangel em diante | fórmulas 17, 52 e 53 do `FormulaData.xml` |
| Pergaminhos: dano da magia; anéis e colares: resistência | `SkillList.xml`; nível + 1 |
| Poções, selos e pergaminhos de ajuda: o que dão | `ItemOptionManager.xml` |
| Para que serve cada joia, ingrediente, bilhete e caixa; o que não pode ser vendido, trocado, guardado ou largado | texto do cliente; regras do servidor |

- Fora, de propósito: avisos de datas antigas, salas de jogos da Coreia, chances publicadas no site, contagem de cristais, velocidade das botas.
- Regras em `server/facts.mjs`; teste `tests/dicas.mjs`; foto `dica-cajado`.

**Baú.** Clicar no item o tira do lugar e a imagem segue o ponteiro. Ficam marcadas as casas em que ele cairia, no baú, na segunda página e na mochila: verde cabe, outra cor não cabe. O caminho contrário, da mochila para o baú e para a troca, também marca. O botão direito devolve. Trocar de aba com o item na mão continua valendo. Teste: `tests/satchel.mjs`; fotos `bau-levantar` e `bau-para-mochila`.

## 109. Efeitos no corpo e vozes dos monstros

**O que faltava.** No original, muitos monstros e NPCs soltam algo o tempo todo: névoa, olhos acesos, faíscas, chamas. Nós só desenhávamos o modelo. No Poison e no Shadow de Lost Tower (39 e 36) a névoa é o próprio corpo, por isso apareciam só os espinhos.

**Como foi feito.** `tools/magias/corpo.cjs` põe cada um dos 767 modelos parado no palco, roda as rotinas do `main.exe` e grava o que elas desenham. Ganharam efeito 225 deles, em 141 arquivos (2,9 MB no total; cada um só é baixado quando o monstro aparece). O brilho preso a um osso acompanha a animação; o que voa solto repete em laço de 2 a 5 segundos. O laço é adaptação nossa: o original sorteia sem parar. A gravação é do monstro parado.

**Opacidade corrigida.** Quando a imagem tem canal alfa, `RenderSprite` usa o vermelho da cor também como opacidade (`0x0165DAE7`), menos no sangue e no Hit. Nossas gravações usavam sempre 1. Foram corrigidas 34, entre magias, chuva, fumaça e cenários, e o gravador passou a fazer certo.

**Vozes.** `tools/vozes.cjs` acha todas as rotinas de mapa que tocam som e as executa com cada monstro, ação e quadro.

- A tabela geral de sons, que já usávamos, só cobre os monstros antigos. Os de Aida, Crywolf, Barracks, Kanturu, Raklion e mapas seguintes têm rotinas próprias.
- Quem tem corpo de personagem, como o Cursed Wizard (34), grita como gente ao apanhar e ao morrer; homem ou mulher conforme a classe que o cliente dá a ele.
- No Chaos Castle o som da morte é a explosão, para monstros e pessoas.
- Resultado em `web/vozes.json`. Teste: `tests/vivos.mjs`; foto `monstros-vivos`.

**Pilha de poções.** A pedido do dono, as 14 poções que empilhavam 50 (maçã, vida, mana, antídoto, compostas e Elite) empilham 255. A regra fica em `server/items.mjs`, marcada como NOSSO; o `ItemList.xml` original não mudou. Siege Potion (250) e as SD comuns, que no original não empilham, ficaram como estavam.

**Joias que sumiam ao juntar.** Defeito nosso, relatado em 30/12/2026: a queda gravava Bless, Soul e outras pilhas com quantidade 0, o Juntar somava 0 e apagava tudo. Agora a queda, a entrada na mochila e a criação de itens valem ao menos 1; o Juntar conta 0 como 1 e, se algo não couber, devolve a mochila como estava. Ao ligar, o jogo acerta as pilhas com 0 que já existem em mochilas e baús. Teste: `tests/satchel.test.mjs`.

## 110. Volta automática depois de atualizar e troca de item na mão (NOSSO)

**Volta automática.** Quando o servidor reinicia (código 1001) ou a conexão cai (1006), a página mostra o aviso, espera o servidor responder, recarrega (já com os arquivos novos) e entra no mesmo personagem (`web/volta.js`). Em `/api/site`, `boot` muda a cada partida do servidor: a página só recarrega quando ele é outro. As sessões ficam em `sessoes.json`, ao lado das contas, só com o resumo SHA-256 do código do cookie. Quem estava com o MU Helper ligado ao desligar volta com ele ligado, se voltar em 10 minutos. Conexão antiga sem sinal há mais de 5 segundos dá lugar a quem volta. Não voltam sozinhos: quem foi desconectado pela administração, quem ligou o treino offline e quem caiu quatro vezes seguidas. O grupo se desfaz e o treino offline para no reinício, como antes. Teste: `tests/volta.mjs`.

**Troca na mão.** O original recusa a casa ocupada. Aqui, soltar o item da mão em cima de um único outro troca os dois: o levado ocupa o lugar dele e o outro vem para a mão, com `pGetItem.wav`, o som do cliente. No servidor o segundo item já está guardado numa casa (a de onde saiu o primeiro ou a primeira livre), então fechar a tela não o perde; se não couber, nada muda. Vale na mochila, no corpo e dentro do baú; entre o baú e a mochila a casa precisa estar livre. Joia sobre item e pilha sobre pilha continuam como eram. Testes: `tests/satchel.test.mjs`, `tests/satchel.mjs`.

## 111. Chance de sucesso à vista e aviso certo nas magias (NOSSO)

**O número mostrado é o sorteado.** As taxas saem de `ChaosBox.ini`, `Common.ini` e dos XML do servidor; nenhuma foi alterada. A tela e o sorteio usam o mesmo valor. `tests/chances.test.mjs` pergunta a chance, combina 4.000 vezes por caso e compara (+10 a +15, sorte, talismãs, asas, caixa comum, Bless, Soul e Life).

**Chaos Machine.** A página de cada combinação lista as chances antes de pôr o item (`ODDS`, em `server/chaos.mjs`). Com o item posto, a chance aparece em destaque, e a faixa de baixo, que é a do próprio cliente (`SetChanceInfo` de `MUMix.ozg`), mostra de onde ela vem e o que se perde se falhar. A caixa comum mostra o mesmo.

**Joias.** Bless (100%), Soul (50%; 75% em item com sorte) e Life (50%) trazem a chance escrita na dica. Com a joia na mão em cima de um item, aparece a chance naquele item, o resultado e o que acontece se falhar (pedido `odds`, que não gasta nada). O texto é NOSSO; as regras são as de `polish`.

**Magia recusada.** O aviso "Sua classe não pode aprender" não dizia o motivo. Agora diz a classe pedida e que falta a missão de evolução, ou de quais classes a magia é. `tests/aprender.test.mjs` confere que toda classe na 5ª evolução aprende todas as magias dela.

## 112. Reset de personagem, desligado e com chave no painel

**Origem.** Regras de `ResetSystem.xml`, `VIPSystem.xml` e `CResetSystem` (`ResetSystem.cpp`), sem alterar os arquivos. No servidor original o sistema também está desligado (`Enable="0"`). Aqui ele nasce desligado; liga-se em "Reset de personagem", na aba Eventos do painel da administração, e vale na hora. Código: `server/resets.mjs`.

**O que pede.** Nível 400; zen (5 milhões vezes o número do reset, no máximo 200 milhões); nenhum item no corpo; não estar em evento, guerra, área de chefe ou Kalima; um minuto sem ser atacado por outra pessoa. Limites: 10 por dia e 100 no total.

**O que muda.** Volta ao nível 1, sem experiência, no lugar inicial da classe; sai do grupo e perde os efeitos ativos. Ficam classe, magias, itens guardados e nível master. O master só volta a subir quando o personagem chega de novo ao nível 400. Vida e mana são refeitas: classe + nível + master + pontos postos em Vitalidade e Energia.

**Atributos: a escolha é do painel** (pedido do dono em 30/12/2026).

- **Por pontos** (o de início, com 100): atributos e pontos livres zeram, e a pessoa recebe o número do painel vezes o número do reset: 100, 200, 300… Não soma com os do reset anterior. Os pontos ganhos em missões voltam, como em `GetQuestStatPoints`. É o `ResetStats="1"` com `MultiplyPointByReset="1"` do original.
- **Acumulativo:** atributos e pontos livres ficam, e o reset não dá pontos.

NOSSO: o número vale para todos. No arquivo ele cresce de 100 a 300 por faixa e soma pontos de VIP (200) e de marco; aqui não.

**O que dá, nos dois modos.** WCoin, Goblin Points, zen, Ruud, contribuição no Gens e uma bolsa de item (`ResetSystem_Regular`), que vai para o baú de Gremory. No fim de cada faixa (10, 20, 30… 100) há um prêmio maior (`ResetSystem_Milestone`).

**NOSSO.** O comando `/reset` e o botão no painel F1 mostram o custo e perguntam antes; no original o comando reseta na hora. Com o baú de Gremory cheio, o item vai para a mochila ou para o chão.

**Fora.** Reset automático (desligado no arquivo) e as missões `/huntquest`, que pedem 75 resets.

Testes: `tests/resets.test.mjs`, `tests/admin.test.mjs` e `tests/panel.mjs`; foto `painel-reset`.

## 113. Painel da administração: edição de personagem, VIP, taxas e página nova (NOSSO)

Pedido do dono em 30/12/2026.

**Edição de personagem.** Em "Contas e personagens", botão "Editar" ao lado de cada personagem (também na lista de quem está jogando). Código: `server/editor.mjs` e `admin/pessoa.js`.

- **Números:** nível, nível master, pontos livres, atributos, zen, Ruud e resets, dentro dos limites do servidor. Vida e mana são refeitas pela classe. O nível master dá os pontos de árvore dele e não baixa se eles já foram gastos.
- **Itens:** corpo, mochila e as dez abas do baú, com os desenhos do jogo. Procura-se o item, escolhem-se nível, opção, sorte, magia, quantidade, opções excelentes ou conjunto antigo, e ele vai por botão ou arrastado. Também muda, move e tira. "Conjunto inteiro" põe as cinco peças iguais.
- **Outros:** ensinar todas as magias da evolução atual, concluir a missão da próxima classe (só com a pessoa jogando), levar para Lorencia e zerar as árvores.
- **Na hora:** cada mudança é gravada e aparece para quem está jogando. É recusada enquanto a pessoa tem loja, baú, troca ou janela parecida aberta. Se o item mudou de lugar desde que a tela abriu, a mudança também é recusada. Tudo vai para o registro; ao tirar, o registro guarda o item inteiro.
- **Classe e requisitos:** o corpo só aceita item da classe, mas não confere nível nem atributos; no jogo, item vestido funciona mesmo sem eles.
- **Não se cria aqui:** pentagramas, errtels, brincos, muuns, artefatos, cartas e núcleos de asa, porque nascem com dados próprios. Eles aparecem, mudam de lugar e saem. As opções de encaixe, de harmonia e do Refúgio também não se editam; o item que já as tem não as perde.

**VIP.** O bônus vinha de `server/vip.json` e o preço e o prazo, da loja original (`CashShop`). Continuam sendo o ponto de partida; o que for salvo no painel fica em `ajustes.json` (`vip`) e vale por cima. Mudam-se, por plano, experiência, itens, abas do baú, preço, dias, valor do dia na troca e se está à venda, além das abas de quem não é VIP. Bônus e abas valem na hora, também para quem já é VIP. O bilhete já comprado guarda o prazo que tinha. O painel também dá, troca e tira o VIP de uma conta. Código: `server/plans.mjs` e `server/cash.mjs`.

**Taxas.** As de `server/precos.json` (experiência, zen, itens, máximo por monstro, missões, magias, tempo no chão e flechas) agora se mudam no painel, sem reiniciar. Salvas, ficam em `ajustes.json` (`rates`) e valem por cima do arquivo: mudar o `precos.json` depois não tem efeito enquanto elas existirem. Código: `server/rates.mjs`.

**Página.** Menu ao lado em três grupos (Servidor, Pessoas e Jogo), que vira uma faixa no celular. As funções que já existiam ficaram.

Testes: `tests/editor.test.mjs`, `tests/admin.mjs` e `tests/vendors.mjs`; fotos `admin-personagem`, `admin-vip`, `admin-taxas` e `admin-celular-itens`.

## 114. Menu do sistema na tecla Esc

O Esc só fechava janelas; sem nenhuma aberta, não fazia nada útil. Agora abre a tela original `winSystemMenu`, com Sair do jogo, Escolher servidor, Trocar personagem e Fechar. Com uma janela aberta, continua fechando a janela primeiro. O botão Sistema do menu de baixo e o do menu do celular abrem a mesma tela. O botão Opções existe na tela, mas o próprio original o esconde dentro do jogo (`SceneChange` com a cena 6); as opções seguem na tecla O.

**Saída.** Como no original (`CGClientCloseMsg` e `gObjCloseSet`), quem conta é o servidor: 6 segundos (`CloseGameDelayTime`, que o `Common.ini` não traz e o código lê com esse padrão). A saída é recusada até um minuto depois do ataque de outra pessoa e com troca, baú ou outra janela de item aberta. O personagem sai do mundo ao fim da conta e o treino offline não o segura.

- **Trocar personagem:** volta à lista sem pedir a senha.
- **Escolher servidor:** encerra a sessão e mostra os servidores.
- **Sair do jogo (NOSSO):** a página não pode fechar a si mesma; encerra a sessão, volta ao início e avisa que já pode ser fechada.

A volta automática (seção 110) não age nessas saídas: a conexão fecha com os códigos 4000 a 4002. Os textos em português são nossos. Código: `web/system.js` e `quit` em `server/server.mjs`. Teste: `tests/sistema.mjs`; fotos `menu-sistema`, `menu-sistema-contagem` e `menu-sistema-personagens`.

## 115. Kit inicial editado como um personagem (NOSSO)

O kit inicial era uma lista de itens por classe. Agora cada classe tem um personagem modelo, montado na mesma tela do editor de personagem (seção 113): nível, pontos livres, atributos, zen, ruud, resets, magias, corpo e mochila. Com o kit ligado, quem cria um personagem recebe uma cópia do modelo da classe. Desligado, nasce sem itens e sem zen, como no servidor original. Quem já foi criado não muda.

- Cada mudança no modelo é salva na hora, em `ajustes.json` (`kit`: `on` e `models`). A lista antiga por classe e a de "todas as classes" deixaram de existir; nenhuma tinha sido usada.
- **Pôr em todas as classes** copia um item do modelo para a mochila das outras; a classe que já tem um igual não recebe outro.
- **Limpar este kit** volta a classe ao começo.
- O modelo não tem baú, porque o baú é da conta, e fica na primeira evolução da classe; por isso o nível master não se muda.
- Subir o nível no modelo não dá os pontos dele: eles são escritos em Pontos livres.

Código: `server/starter.mjs`, `server/editor.mjs` e `admin/pessoa.js`. Testes: `tests/starter.test.mjs`, `tests/admin.mjs` e `tests/vendors.test.mjs`; foto `admin-kit`.

## 116. Experiência que parava de subir

Um Soul Master ficou preso no nível 249. A experiência dele estava gravada como vazia (um valor que não é número), e nada somado a ela fazia o nível subir.

- **Causa:** o `SkillList.xml` chama a magia 233 de "Expansion of Wizardry" e o script original se chama `ExpansionOfWizardry`. O nosso carregador diferenciava maiúsculas, não achava o script e a ajuda somava um valor inválido ao dano mágico. Cada golpe matava o monstro na hora e estragava a experiência.
- **Mesmo erro na 232 (Strike of Destruction)**, do Dark Knight e do Crusader: sem o script, faltava o aumento de dano pelos atributos (fórmula 65 e 60 de `Character`, no `FormulaData.xml`).
- **Party Healing (426)**, sem a melhoria da árvore, também ficava sem script. O original usa `PartyHealingStrengthener` para as duas (`MLS_SkillPartyHealing`).
- **Proteção (NOSSO):** dano ou experiência que não seja número é recusado e anotado no registro do servidor. Ao entrar, quem tem a experiência vazia ou menor que a do próprio nível volta ao começo desse nível.

Testes: `tests/exp.test.mjs`; `tests/arts.test.mjs` agora confere, em todas as magias de todas as classes, se algum número ficou inválido.

## 117. Tela do celular com mais espaço (NOSSO)

A foto do celular do dono (890x304 com a barra do navegador) mostrou a conversa debaixo do direcional, o Menu no centro do topo, por cima dos buffs, e as poções por cima da lista de missões.

- **Tela cheia:** o primeiro toque no jogo abre em tela cheia, e a altura vai de cerca de 304 para 412 pontos nesse aparelho (ESTIMADO pela foto). Como o HUD acompanha a altura, tudo cresce cerca de um terço. Quem sai não é puxado de volta; um botão ao lado do Menu reabre. O iPhone não permite: segue valendo Adicionar à Tela de Início.
- **Conversa** acima do direcional, que ficou mais transparente quando parado.
- **Menu** ao lado do aviso de eventos, longe dos buffs.
- **Botões** de toque acompanham a altura da tela, de 85% a 110%.

Código: `web/touch.js`. Teste: `tests/phone.mjs`, que confere em 890x304, 890x412, 1180x820 e 844x390 se as peças se cobrem. Só no Chrome do computador com toque emulado; em aparelho de verdade falta conferir.
