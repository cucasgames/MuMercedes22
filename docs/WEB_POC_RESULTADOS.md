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
- Luz base 0,4 e fator 0,8. A direção da luz e a fórmula vêm de `ModelTransform.cpp`; esses dois valores são passados pelo `main.exe`.
- Conversão de ângulo em quaternion: fórmula padrão, porque a do `main.exe` não tem fonte.
- Distância da câmera. Os ângulos (-45 e -48,5 graus) e o campo de visão (39 graus) vêm de `CameraNew.cpp` e do `main.exe`.
- Direção da luz sobre o relevo, balanço da grama, velocidade da água e dos objetos animados (4 quadros por segundo).
- Quais malhas são de luz (fogo, janelas): pelo sufixo `_R` e pela imagem.
- Telhado que some: objetos 125 e 126 quando o herói está no piso 4.
- Escurecimento ao longe: escolha da PoC, não é do jogo.

**Falta em Lorencia:** partículas de fogo e fumaça, sombras, pássaros e peixes, música, NPCs e monstros. Algumas texturas de `Object1`, como as da fonte, parecem trocadas por um pack; foram usadas como estão neste cliente.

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

1. Personagem (`player.bmd`): **feito** para três classes, sem arma nem equipamento.
2. Lorencia: **feito** o cenário; faltam os itens listados na seção 4.
3. Tela de login.
4. Seleção de personagem.
5. HUD.

Por pedido do proprietário, as pastas de `Data` são importadas uma a uma: ver `docs/WEB_IMPORTACAO.md`.
