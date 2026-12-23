// Matrizes dos ossos de um modelo num quadro. Uso: node dist/bones.cjs arquivo.bmd ação quadro giro [mais "ação quadro giro"...]. Uma linha por pedido.
#include "../src/bmd.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
int main(int c, char** v) {
    std::ifstream f(v[1], std::ios::binary); std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {}); mu::Model m; std::string e;
    if (!m.Load(b.data(), b.size(), e)) return 1;
    std::vector<float> out(m.bones.size() * 12);
    for (int i = 2; i + 2 < c; i += 3) { mu::Body body; body.angle[2] = (float)atof(v[i + 2]); const int a = atoi(v[i]); const float k = (float)atof(v[i + 1]); m.Animate(a, a, k, k, body, (float(*)[3][4])out.data()); for (float x : out) printf("%.2f ", x); printf("\n"); }
}
