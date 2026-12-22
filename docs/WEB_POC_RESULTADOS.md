# PoC C++/WebAssembly: resultados, arquitetura e migração

Data: 22/12/2026. Branch: `arch/web-client-wasm`. Código: `web-poc/`. Medições brutas: `web-poc/results/medicao.json`.

## 1. Conclusão

A arquitetura C++/WebAssembly/WebGL2 **funciona** e aproveita código C++ do repositório. O jogo completo ainda não existe nela: a PoC cobre um modelo, um chão de teste e movimento.

O maior bloqueio não é desempenho. São os **modelos cifrados**: só 1.396 dos 16.324 `.bmd` abrem hoje, e `player.bmd` está entre os fechados.

## 2. O que foi demonstrado

| Exigência | Estado | Como foi conferido |
| :--- | :--- | :--- |
| Inicialização no navegador | Feito | Chrome, sem erros no console |
| Renderização 3D | Feito | `Monster01.bmd` com as texturas originais (`results/andando.png`) |
| Câmera | Feito | Giro, inclinação e distância |
| Animação esquelética | Feito | Porte de `ModelAnimation.cpp`; ossos na CPU, vértices na GPU |
| Carregamento de recursos | Feito | Web Worker e Cache Storage; na segunda carga, 15 de 15 arquivos do cache |
| Comunicação com servidor | Feito | WebSocket binário, só local. **Sem TLS e sem login** |
| Movimento sincronizado | Feito | Dois clientes receberam os mesmos passos; o servidor decide caminho e tempo |
| FPS e memória | Feito | Seção 3 |

O leitor de BMD foi testado com 953 arquivos abertos: 952 lidos, nenhuma pose inválida, cópias truncadas recusadas. Falha conhecida: `NPC/BloodCastle01.bmd`, em que dois ossos usam um pai definido depois deles.

## 3. Medição contra a versão anterior

Ryzen 5 5600G, Radeon RX 6750 XT, Chrome sem janela, 960x540, `Monster01.bmd`. Tempo de quadro com espera da GPU, mediana de 35 quadros.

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
- **Memória da PoC:** 16,1 MB reservados pelo WASM, 2,4 MB em uso, cerca de 2,6 MB na GPU (estimativa).
- **Página da PoC:** 54 a 60 FPS de 1 a 901 personagens. O limite foi a cadência do navegador, não o cálculo (1,9 ms de CPU com 901).

**Como ler:** a comparação não isola a linguagem. A PoC desenha todos de uma vez (instancing), e o motor JS desenha um por vez e cria objetos a cada pose. Um motor JS otimizado reduziria a diferença. Com poucos personagens, não há ganho. As duas cenas têm iluminação e chão diferentes. Foi medido um computador, um modelo e uma execução; celular e GPU integrada não foram testados.

## 4. O que é estimado na PoC

- Ações 0 e 2 como parado e andar, e o ritmo de 7 quadros por segundo.
- Luz base 0,4 e fator 0,8. A direção da luz e a fórmula vêm de `ModelTransform.cpp`; esses dois valores são passados pelo `main.exe`.
- Conversão de ângulo em quaternion: fórmula padrão, porque a do `main.exe` não tem fonte.
- O chão colorido só mostra a colisão. Não é o terreno do jogo.

Vêm dos arquivos: colisão (`00_Lorencia.att`), velocidade de 400 ms por casa (`MonsterList.xml`), área de nascimento (`GateSettings.xml`, portão 17) e passo diagonal de 1,3 vez (`TMonsterAI.cpp`).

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
| Leitor BMD `0x0A`, OZJ, OZT | **Próprio e testado** | Formatos conferidos nos arquivos |
| Colisão, velocidade, portões | **Reutilizado direto** | Dados de `MuServer/Data` |
| Luz e materiais, sombra, grama, efeitos | Adaptar | `ModelTransform.cpp`, `Mesh*.cpp`, `ShadowRenderer.cpp`, `GrassRenderer.cpp` |
| Scripts Lua do cliente | Adaptar | Lua 5.1 puro no lugar do LuaJIT; `.usc`/`.gsc` são cifrados |
| Pugixml, Lua | Recompilar (não testado) | `zSources/Library` |
| `GameServer`, `DataServer`, `ConnectServer`, `ChatServer` | Manter nativos | Não foram compilados nesta etapa |
| Decifragem de arquivos | Adaptar | `MuCrypto::ModulusDecrypt`; falta conferir quais formatos cobre |
| Ganchos, anti-hack, `MainPatch`, MinHook, GLee | Descartar | Só fazem sentido dentro do `main.exe` |
| Interface, terreno, áudio, entrada, câmera do jogo | Implementação própria | A fonte está no `main.exe` |
| BMD cifrado (inclui `player.bmd`) | **Bloqueado** até haver decodificador | Tabela abaixo |

| Versão do BMD | Arquivos |
| :--- | ---: |
| `0x0F` | 12.407 |
| `0x0C` | 2.342 |
| `0x0A` (aberto) | 1.396 |
| `0x0E` | 85 |
| Outros (parte são tabelas, não modelos) | 94 |

## 7. Próximo passo

Decodificar os BMD fechados, começando por `player.bmd`. Sem isso não há personagem jogável. Depois: terreno e objetos de Lorencia.
