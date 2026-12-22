// Lê todos os mapas do cliente e confere a colisão de Lorencia com a do servidor.
// Uso: node dist/terrain_test.cjs ../MuClient/Data ../MuServer/Data/Map/Terrains/00_Lorencia.att
#include "../src/terrain.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
namespace fs = std::filesystem;
static std::vector<uint8_t> Read(const std::string& p) { std::ifstream f(p, std::ios::binary); return {std::istreambuf_iterator<char>(f), {}}; }
int main(int c, char** v) {
    if (c < 3) return 2;
    const std::string data = v[1]; std::map<std::string, std::map<std::string, int>> sum; int worlds = 0, full = 0, models = 0, absent = 0; bool lorencia = false; std::string list, far; int near = 0, skipped = 0;
    for (int w = 1; w < 400; w++) {
        std::string dir = data + "/World" + std::to_string(w), enc = dir + "/EncTerrain" + std::to_string(w); if (!fs::exists(dir)) continue;
        worlds++; mu::Terrain t; int good = 0; std::string bad;
        auto one = [&](const char* what, const std::string& file, auto load) {
            auto b = Read(file); std::string e = "ausente"; bool ok = b.size() && load(b.data(), b.size(), e); if (ok) e = "lido"; sum[what][e]++; good += ok; if (!ok) bad += std::string(" ") + what + "(" + e + " " + std::to_string(b.size()) + ")"; };
        one("map", enc + ".map", [&](auto d, auto n, auto& e) { return t.LoadMap(d, n, e); });
        one("att", enc + ".att", [&](auto d, auto n, auto& e) { return t.LoadWall(d, n, e); });
        one("obj", enc + ".obj", [&](auto d, auto n, auto& e) { return t.LoadObjects(d, n, e); });
        one("relevo", dir + "/TerrainHeight.OZB", [&](auto d, auto n, auto& e) { return t.LoadHeight(d, n, e); });
        std::set<int> types; for (auto& o : t.objects) types.insert(o.type);
        for (int k : types) { auto n = mu::ObjectModelName(w, k); if (n.empty()) { if (w == 1) printf("Lorencia: objeto %d sem modelo\n", k); continue; } fs::exists(data + "/Object" + std::to_string(w) + "/" + n + ".bmd") ? models++ : absent++; }
        // Altura dos objetos contra o relevo: mediana da diferença. Mapa certo fica perto de zero.
        std::vector<float> diff; for (auto& o : t.objects) if (o.pos[0] > 0 && o.pos[1] > 0 && o.pos[0] < 25500 && o.pos[1] < 25500) diff.push_back(std::fabs(o.pos[2] - t.HeightAt(o.pos[0], o.pos[1])));
        if (diff.size() > 20) { std::nth_element(diff.begin(), diff.begin() + diff.size() / 2, diff.end()); float m = diff[diff.size() / 2]; if (m > 60) far += " World" + std::to_string(w) + "=" + std::to_string((int)m); else near++; }
        skipped += t.skipped;
        if (good == 4) full++; else list += "  World" + std::to_string(w) + ":" + bad + "\n";
        if (w == 1) { auto s = Read(v[2]); int same = 0; for (int i = 0; i < mu::CELLS && s.size() == 65539 && t.wall.size(); i++) same += (t.wall[i] & 12) == (s[3 + i] & 12); lorencia = good == 4 && same == mu::CELLS; printf("Lorencia: %zu objetos, %d de %d casas de colisao iguais ao servidor\n", t.objects.size(), same, mu::CELLS); }
    }
    printf("%d pastas World, %d completas; modelos de objeto achados=%d ausentes=%d\n", worlds, full, models, absent);
    for (auto& [k, m] : sum) { printf("  %s:", k.c_str()); for (auto& [e, n] : m) printf("  %s=%d", e.c_str(), n); puts(""); }
    printf("%sRelevo confirmado pelos objetos em %d mapas (mediana ate 60). Acima disso:%s\nRegistros de objeto invalidos pulados: %d\n", list.c_str(), near, far.c_str(), skipped); return !lorencia;
}
