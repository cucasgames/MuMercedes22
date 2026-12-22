// Lê todos os BMD das pastas recebidas, por versão, e confere poses e recusa de arquivos cortados.
#include "../src/bmd.h"
#include "../src/decrypt.h"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
int main(int c, char** v) {
    struct Count { int ok = 0, empty = 0, bad = 0, nan = 0; }; std::map<int, Count> by; int other = 0, accepted = 0;
    for (int i = 1; i < c; i++) for (auto& entry : std::filesystem::recursive_directory_iterator(v[i])) {
        std::string ext = entry.path().extension().string(); if (ext != ".bmd" && ext != ".BMD" && ext != ".Bmd") continue;
        std::ifstream f(entry.path(), std::ios::binary); std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {});
        if (b.size() < 4 || b[0] != 'B' || b[1] != 'M' || b[2] != 'D') { other++; continue; } // tabelas de dados
        Count& n = by[b[3]]; mu::Model m; std::string e;
        if (!m.Load(b.data(), b.size(), e)) { n.bad++; printf("FALHA 0x%02X %s: %s\n", b[3], entry.path().string().c_str(), e.c_str()); continue; }
        if (m.bones.empty()) n.empty++; else n.ok++;
        std::vector<float> o(m.bones.size() * 12 + 12);
        for (int a = 0; a < (int)m.actions.size(); a++) {
            m.Animate(a, a, .5f, 0, mu::Body(), (float(*)[3][4])o.data());
            for (float x : o) if (!std::isfinite(x)) { n.nan++; a = 1 << 20; break; }
        }
        if (b[3] == 0x0A && m.bytesRead > 60) for (size_t cut : {m.bytesRead + 3, m.bytesRead / 2}) { mu::Model t; if (t.Load(b.data(), cut, e)) accepted++; }
    }
    int bad = 0;
    for (auto& [k, n] : by) { printf("0x%02X: lidos=%d vazios=%d falhas=%d poses_invalidas=%d\n", k, n.ok, n.empty, n.bad, n.nan); bad += n.bad + n.nan; }
    printf("nao_modelos=%d cortados_aceitos=%d\n", other, accepted);
    return bad || accepted;
}
