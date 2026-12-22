// Lista os objetos de um mapa. Uso: node dist/objects.cjs EncTerrainN.obj [x y raio]
#include "../src/terrain.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
int main(int c, char** v) {
    std::ifstream f(v[1], std::ios::binary); std::vector<uint8_t> b{std::istreambuf_iterator<char>(f), {}}; mu::Terrain t; std::string e;
    if (!t.LoadObjects(b.data(), b.size(), e)) { printf("%s\n", e.c_str()); return 1; }
    for (auto& o : t.objects) if (c < 5 || std::hypot(o.pos[0] - atof(v[2]), o.pos[1] - atof(v[3])) < atof(v[4])) printf("%d %.0f %.0f %.0f ang %.0f %.0f %.0f esc %.2f\n", o.type, o.pos[0], o.pos[1], o.pos[2], o.angle[0], o.angle[1], o.angle[2], o.scale);
}
