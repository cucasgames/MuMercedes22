// Efeitos das magias: modelos que se movem, partículas e fitas, a 25 passos por segundo como no main.exe.
#pragma once
#include <cstdint>
#include <vector>
namespace magic {
// Um modelo de efeito em cena. glow: brilho das malhas de luz; u: deslize da imagem delas; frame: quadro da animação.
struct Thing { int model, life, age = 0; float pos[3], angle[3] = {}, scale = 1, glow = 1, u = 0, frame = 0, was[3] = {}; };
struct Where { bool ok; float pos[3], angle; }; // lugar no chão e giro de um personagem
using Find = Where (*)(uint32_t id);
// Movimento do personagem para a magia: ação do Player.bmd, quadros por segundo e quanto a velocidade soma; ação -1 usa o golpe da arma.
struct Motion { int action; float keys, more; bool blade; };
Motion MotionOf(int skill, int cls);
constexpr float BIRTH = 5.5f; // quadro do movimento em que o efeito nasce: 0x01182597
void Cast(int skill, uint32_t from, uint32_t to, const float* at);
void Blade(uint32_t id, const float* inner, const float* outer); // rastro da arma neste quadro
void Step(float dt, Find find);
void Draw(const float* right, const float* up); // entrega as placas e fitas a fx::Paint; antes de fx::Draw
const std::vector<Thing>& Things(); int KindOf(int model); float Between(); // fração do passo em curso
void Clear();
}
