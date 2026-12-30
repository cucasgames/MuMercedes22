// Magias: reproduz o que o main.exe desenha em cada uma, gravado por tools/magias/gravar.cjs a 25 passos por segundo.
#pragma once
#include <cstdint>
namespace magic {
struct Where { bool ok; float pos[3], angle; }; // lugar no chão e giro de um personagem
using Find = Where (*)(uint32_t id);
// Movimento do personagem para a magia: ação do Player.bmd, quadros por segundo e quanto a velocidade soma; ação -1 usa o golpe da arma.
struct Motion { int action; float keys, more; bool blade; float base = 0; }; // base: quadros por segundo na gravação
Motion MotionOf(int skill);
// Começa junto com o movimento. keys: quadros por segundo do golpe, para a espera antes do efeito acompanhar a velocidade.
void Voice(int mob, int slot, float x, float y, uint32_t who = 0); // som de um monstro, ou grito de uma pessoa (-1 menos a classe), tocado pela página
void Cast(int skill, uint32_t from, uint32_t to, const float* at, float keys);
void Blade(uint32_t id, const float* inner, const float* outer); // rastro da arma neste quadro
void Leave(uint32_t id); // o personagem saiu da tela: somem as ajudas presas a ele; 0 vale para todos
void Bodies(double now); // começa a lista deste quadro
void Body(int kind, uint32_t id, const float (*bones)[3][4], int joints, const float* at, float angle); // monstro na tela, já com a pose
void Step(float dt, Find find);
void Scenery(float dt, const float* hero); // efeitos presos aos objetos do mapa, que se repetem
void Draw(const float* pv, const float* right, const float* up); // depois dos personagens
void Clear();
}
