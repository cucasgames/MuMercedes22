// Lê todos os BMD 0x0A das pastas recebidas, confere os limites e recusa arquivos corrompidos.
#include "../src/bmd.h"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
int main(int c, char** v) {
    int ok = 0, closed = 0, bad = 0, nan = 0, accepted = 0; size_t tris = 0;
    for (int i = 1; i < c; i++) for (auto& entry : std::filesystem::directory_iterator(v[i])) {
        std::string file = entry.path().string(), ext = entry.path().extension().string();
        if (ext != ".bmd" && ext != ".BMD") continue;
        std::ifstream f(file, std::ios::binary); std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {});
        mu::Model m; std::string e;
        if (b.size() > 3 && b[3] != 0x0A) { closed++; if (m.Load(b.data(), b.size(), e)) accepted++; continue; }
        if (!m.Load(b.data(), b.size(), e)) { bad++; printf("FALHA %s: %s\n", file.c_str(), e.c_str()); continue; }
        ok++; for (auto& x : m.meshes) tris += x.vertices.size() / 3;
        std::vector<float> o(m.bones.size() * 12 + 12);
        for (int a = 0; a < (int)m.actions.size(); a++) for (int k = 0; k + 1 < m.actions[a].keys; k++) {
            m.Animate(a, a, k + 1.5f, (float)k, mu::Body(), (float(*)[3][4])o.data());
            for (float x : o) if (!std::isfinite(x)) { nan++; break; }
        }
        for (size_t cut : {m.bytesRead - 1, m.bytesRead / 2, (size_t)50}) { mu::Model t; if (t.Load(b.data(), cut, e)) accepted++; }
    }
    printf("lidos=%d criptografados=%d falhas=%d poses_invalidas=%d corrompidos_aceitos=%d triangulos=%zu\n", ok, closed, bad, nan, accepted, tris);
    return bad || nan || accepted;
}
