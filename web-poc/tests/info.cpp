// Mostra malhas, texturas, ossos e ações de um modelo. Uso: node dist/info.cjs arquivo.bmd [ações]
#include "../src/bmd.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
int main(int c, char** v) {
    for (int i = 1; i < c; i++) {
        std::ifstream f(v[i], std::ios::binary); std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {}); mu::Model m; std::string e;
        if (!m.Load(b.data(), b.size(), e)) { printf("%s: %s\n", v[i], e.c_str()); continue; }
        printf("%s: %s ossos=%zu acoes=%zu\n", v[i], m.name.c_str(), m.bones.size(), m.actions.size());
        for (auto& x : m.meshes) printf("  malha %s tri=%zu\n", x.texture.c_str(), x.vertices.size() / 3);
        for (size_t a = 0; a < m.actions.size(); a++) printf("  quadros %d trava=%d\n", m.actions[a].keys, m.actions[a].lockPositions);
        if (m.bones.size() && m.actions.size() > 60) for (int a : {0, 1, 2, 3, 50, 51, 52, 53, 77, 78, 79, 80}) printf("  acao %d: quadros=%d trava=%d\n", a, m.actions[a].keys, m.actions[a].lockPositions);
    }
}
