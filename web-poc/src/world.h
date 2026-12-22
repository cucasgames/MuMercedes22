// Desenho do mapa: chão, grama e objetos.
#pragma once
#include "terrain.h"
namespace world {
struct View { const float *pv, *eye; float fade[2]; double time; float hero[2]; bool grass = true; };
extern mu::Terrain terrain; extern int visibleObjects;
bool Init(); bool Ready();
void Draw(const View& v);
bool Ray(const float* eye, const float* dir, float* hit); // clique no relevo
void Target(int x, int y); 
}
