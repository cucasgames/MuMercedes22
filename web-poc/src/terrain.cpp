#include "terrain.h"
#include "decrypt.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace mu {
namespace {
int Clamp(int v) { return std::clamp(v, 0, MAP - 1); }
bool Tagged(const uint8_t* d, size_t n, const char* tag) { return n > 38 && !std::memcmp(d, tag, 3); }
// Interpola entre as quatro quinas da casa.
template <class F> float Blend(float x, float y, F at) {
    x = std::clamp(x / 100, 0.f, 254.999f); y = std::clamp(y / 100, 0.f, 254.999f);
    int i = (int)x, j = (int)y; float u = x - i, v = y - j;
    return (at(i, j) * (1 - u) + at(i + 1, j) * u) * (1 - v) + (at(i, j + 1) * (1 - u) + at(i + 1, j + 1) * u) * v;
}
} // namespace

bool Terrain::LoadMap(const uint8_t* d, size_t n, std::string& error) {
    std::vector<uint8_t> o; bool ok = Tagged(d, n, "MAP") ? DecryptModulus(d + 4, n - 4, o) : (o = DecryptXor(d, n), true);
    size_t head = 2; // versão e número do mapa
    if (!ok || o.size() < head + 3 * CELLS) { error = "pisos: formato desconhecido"; return false; }
    const uint8_t* p = o.data() + head;
    layer1.assign(p, p + CELLS); layer2.assign(p + CELLS, p + 2 * CELLS); alpha.assign(p + 2 * CELLS, p + 3 * CELLS); return true;
}

bool Terrain::LoadWall(const uint8_t* d, size_t n, std::string& error) {
    std::vector<uint8_t> o; bool ok = Tagged(d, n, "ATT") ? DecryptModulus(d + 4, n - 4, o) : (o = DecryptXor(d, n), true);
    if (ok) XorBux(o.data(), o.size());
    bool wide = o.size() == 4 + 2 * CELLS;
    if (!ok || (!wide && o.size() != 4 + CELLS) ) { error = "atributos: formato desconhecido"; return false; }
    wall.resize(CELLS); for (int i = 0; i < CELLS; i++) wall[i] = wide ? o[4 + i * 2] | o[5 + i * 2] << 8 : o[4 + i];
    return true;
}

bool Terrain::LoadObjects(const uint8_t* d, size_t n, std::string& error) {
    auto o = DecryptXor(d, n); if (o.size() < 4) { error = "objetos: arquivo curto"; return false; }
    objectVersion = o[0]; size_t count = o[2] | o[3] << 8; objects.clear(); if (!count) return true; // World6 traz a contagem zerada, e o cliente não cria nenhum
    size_t size = (o.size() - 4) / count;
    if (size < 30 || 4 + count * size != o.size()) { error = "objetos: tamanho nao fecha"; return false; }
    for (size_t i = 0; i < count; i++) {
        const uint8_t* p = &o[4 + i * size]; MapObject m; int16_t t; std::memcpy(&t, p, 2); m.type = t;
        std::memcpy(m.pos, p + 2, 12); std::memcpy(m.angle, p + 14, 12); std::memcpy(&m.scale, p + 26, 4);
        // World92, 94 e 95 começam com dois registros de lixo.
        bool ok = m.type >= 0; for (float f : {m.pos[0], m.pos[1], m.pos[2], m.angle[0], m.angle[1], m.angle[2], m.scale}) ok = ok && std::isfinite(f) && std::fabs(f) < 1e6f;
        if (size == 46 && p[45]) continue; // versão 4: o último byte manda esconder
        if (ok && m.scale > 0) objects.push_back(m); else skipped++;
    }
    return true;
}

// Há dois formatos: 8 bits com paleta e 24 bits, este com base em -500.
// OZB: quatro bytes extras, cabeçalho e paleta (1080) e um byte por casa. A escala 1,5 foi conferida com a altura dos objetos.
bool Terrain::LoadHeight(const uint8_t* d, size_t n, std::string& error) {
    if (n < 4 + 1080 + CELLS) { error = "relevo: arquivo curto"; return false; }
    height.resize(CELLS); const bool deep = n == 4 + 54 + 3 * CELLS;
    for (int i = 0; i < CELLS; i++) height[i] = deep ? (d[60 + i * 3] | d[59 + i * 3] << 8 | d[58 + i * 3] << 16) - 500.f : d[1084 + i] * 1.5f;
    return true;
}

// Luz gravada no mapa vezes a inclinação do chão. A direção (0,5; -0,5; 0,5) ainda não foi conferida no main.exe.
bool Terrain::BakeLight(const uint8_t* d, size_t n, std::string& error) {
    if (n < 58 + 3 * CELLS || height.empty()) { error = "luz: formato desconhecido"; return false; }
    light.resize(CELLS * 3); auto h = [&](int x, int y) { return height[Clamp(y) * MAP + Clamp(x)]; };
    for (int y = 0; y < MAP; y++) for (int x = 0; x < MAP; x++) {
        float nx = h(x - 1, y) - h(x + 1, y), ny = h(x, y - 1) - h(x, y + 1), nz = 200, l = std::sqrt(nx * nx + ny * ny + nz * nz);
        float k = std::clamp((nx * .5f - ny * .5f + nz * .5f) / l + .5f, 0.f, 1.f); int i = y * MAP + x;
        for (int c = 0; c < 3; c++) light[i * 3 + c] = d[58 + i * 3 + 2 - c] / 255.f * k;
    }
    return true;
}

float Terrain::HeightAt(float x, float y) const { return height.empty() ? 0 : Blend(x, y, [&](int i, int j) { return height[j * MAP + i]; }); }
void Terrain::LightAt(float x, float y, float* rgb) const {
    for (int c = 0; c < 3; c++) rgb[c] = light.empty() ? 1 : Blend(x, y, [&](int i, int j) { return light[(j * MAP + i) * 3 + c]; });
}

// Lorencia tem nomes próprios. Lista lida de unpacked_main.exe, 0x0165320F a 0x01653922 (número inicial, quantidade).
std::string ObjectModelName(int world, int type) {
    static const struct { const char* name; int first, count; } T[] = {
        {"Tree", 0, 13}, {"Grass", 20, 8}, {"Stone", 30, 5}, {"StoneStatue", 40, 3}, {"SteelStatue", 43, 1}, {"Tomb", 44, 3}, {"FireLight", 50, 2},
        {"Bonfire", 52, 1}, {"DoungeonGate", 55, 1}, {"MerchantAnimal", 56, 2}, {"TreasureDrum", 58, 1}, {"TreasureChest", 59, 1}, {"Ship", 60, 1},
        {"SteelWall", 65, 3}, {"SteelDoor", 68, 1}, {"StoneWall", 69, 6}, {"StoneMuWall", 75, 4}, {"Bridge", 80, 1}, {"Fence", 81, 4}, {"BridgeStone", 85, 1},
        {"StreetLight", 90, 1}, {"Cannon", 91, 3}, {"Curtain", 95, 1}, {"Sign", 96, 2}, {"Carriage", 98, 4}, {"Straw", 102, 2}, {"Waterspout", 105, 1},
        {"Well", 106, 4}, {"Hanging", 110, 1}, {"Stair", 111, 1}, {"House", 115, 5}, {"Tent", 120, 1}, {"HouseWall", 121, 6}, {"HouseEtc", 127, 3},
        {"Light", 130, 3}, {"PoseBox", 133, 1}, {"Furniture", 140, 7}, {"Candle", 150, 1}, {"Beer", 151, 3}};
    char s[48];
    if (world == 1) {
        for (auto& t : T) if (type >= t.first && type < t.first + t.count) { snprintf(s, sizeof s, "%s%02d", t.name, type - t.first + 1); return s; }
        return "";
    }
    snprintf(s, sizeof s, "Object%02d", type + 1); return s; // demais mapas: hipótese, conferida mapa a mapa
}

} // namespace mu
