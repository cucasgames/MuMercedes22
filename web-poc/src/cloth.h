// Capas de pano: CPhysicsCloth do cliente (criação 0x00D722D6, passo 0x00D7383D, molas 0x00D73BD9, estiramento 0x00D73EE9, desenho 0x00D745DF).
#pragma once
#include <cstdint>
#include <vector>
namespace cloth {
struct Ball { float at[3], radius; int bone; };
struct Sheet { int bone, across, down, type; float at[3], w, h, rgb[3]; unsigned front, back; std::vector<Ball> balls; };
bool Init();
// Um quadro: bones são os ossos já posados de quem veste, angle o giro em graus.
void Pose(uint32_t id, const std::vector<Sheet>& sheets, const float (*bones)[3][4], float angle, const float* light, float dt);
// Desenha o que foi posado neste quadro e esquece quem saiu de vista.
void Draw(const float* pv, const float* eye, const float* fade);
int Count(); float Drop(uint32_t id); // para os testes: panos no quadro e quanto o pano desce do osso
}
