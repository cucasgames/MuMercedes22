// Efeitos do mapa: fogo, fumaça, folhas, luzes que piscam, pássaros e peixes.
#pragma once
#include <array>
#include <vector>
#include "world.h"
#include <vector>
namespace fx {
struct Boid { bool live = false; int bird = 0, mode = 0, kind = 0, ai = 0, blocked = 0, timer = 0; float pos[3], angle = 0, scale = 1, speed = 1, anim = 0, climb = 0; };
extern std::vector<Boid> boids;
bool Init();
void Reset();
// Um passo por quadro do jogo original (25 por segundo). standing: há quantos passos o herói está parado, ou -1 sem herói.
void Step(float dt, const float* hero, int standing);
void Draw(const world::View& v, const float* right, const float* up);
// Soma a luz dos fogos e lampiões no ponto.
int Lights(const float** place, const float** color); // vec4 (x, y, alcance em casas) e vec3, para o chão
float Glow(int type);           // brilho da malha de luz de cada objeto de Lorencia
int Particles();
// Luzes soltas do quadro e aura dos conjuntos completos.
enum Glare { FLARE, MAGIC, SHINY4, PIN, SHINY5, FLARE1, RED, LASER, GLARES };
void Sprite(int tex, const float* pos, float scale, float r, float g, float b, float turn = 0);
void Aura(uint32_t owner, int level, const float* at);
// Partículas de cada MUUN: 15 jeitos de nascer (0x006E9FC5) e de se mover (0x006EB744), em passos de 1/25 s. box: caixa do corpo, com o pé na origem.
struct Mote { float pos[3], vel[3] = {}, rgb[3], scale, top, light = 0, turn = 0, spin = 0; int life, total; };
struct Motes { unsigned tex = 0; int type = 0, count = 0; float rgb[3], scale = 1, w = 0, h = 0; bool fixed = false, soft = false; std::vector<Mote> list; void Step(const float* at, float angle, const float (*box)[3]); void Draw(const float* at, float angle, const float (*box)[3]) const; private: void Make(const float* at, float angle, const float (*box)[3], const float* spot); };
// Luz que os MUUNs de montar deixam por onde passam.
struct Trail2 { bool on = false; unsigned tex[3] = {}; float size[3] = {}, rgb[2][3] = {}, rest = 1; struct Dot { float at[3], turn[2]; int age, side; }; std::vector<Dot> dots; void Draw(const float* root, float dt); };
// Número de dano sobre a cabeça: type é o do protocolo (0 normal, 1 ignora a defesa, 2 excelente, 3 crítico); -1 é MISS. mine: quem recebe é o próprio personagem.
void Number(const float* ground, int value, int type, bool mine);
void Jewels(const float* ground, int value);
void Elemental(const float* ground, int value, int type);
void Trail(uint32_t owner, int side, const float* at);
// Para as magias: placa de luz somada neste quadro (cantos, uv e cor) e luz no chão no próximo passo.
void Paint(unsigned tex, const float (*corners)[3], const float* uv, const float* rgb);
void SceneLights(std::vector<std::array<float, 6>> l); // luzes do cenário neste quadro, da mais perto à mais longe
void Lamp(float x, float y, float range, float r, float g, float b);
}
