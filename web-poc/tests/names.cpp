// Texturas das malhas e ossos a mais que os 60 do jogador, para vários modelos de uma vez. Uso: node dist/names.cjs lista.txt
#include "../src/bmd.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
int main(int, char** v) {
    std::ifstream list(v[1]); std::string p;
    while (std::getline(list, p)) {
        std::ifstream f(p, std::ios::binary); std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {}); mu::Model m; std::string e;
        if (!m.Load(b.data(), b.size(), e)) { printf("%s\t0\t\t%s\n", p.c_str(), e.c_str()); continue; }
        printf("%s\t%zu\t", p.c_str(), m.bones.size()); for (auto& x : m.meshes) printf("%s|", x.texture.c_str());
        std::map<int, int> n; for (auto& x : m.meshes) for (auto& w : x.vertices) n[(int)w.bone]++;
        printf("\t"); for (size_t i = 60; i < m.bones.size(); i++) printf("%zu:%s<%d:%d ", i, m.bones[i].name.c_str(), m.bones[i].parent, n[(int)i]); printf("\n");
    }
}
