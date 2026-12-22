// Confere se o terreno de Lorencia abre e se a colisão do cliente bate com a do servidor.
// Uso: node dist/terrain_test.cjs ../MuClient/Data ../MuServer/Data/Map/Terrains/00_Lorencia.att
#include "../src/decrypt.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
static std::vector<uint8_t> Read(const std::string& p) { std::ifstream f(p, std::ios::binary); return {std::istreambuf_iterator<char>(f), {}}; }
int main(int c, char** v) {
    if (c < 3) return 2;
    const std::string w = std::string(v[1]) + "/World1/EncTerrain1"; auto server = Read(v[2]);
    std::vector<uint8_t> map, att; auto fm = Read(w + ".map"), fa = Read(w + ".att"), fo = Read(w + ".obj");
    if (server.size() != 65539 || fm.size() < 38 || fa.size() < 38 || fo.size() < 4) return 2;
    bool mapOk = mu::DecryptModulus(fm.data() + 4, fm.size() - 4, map) && map.size() == 2 + 3 * 65536; // duas camadas de piso e a mistura
    int same = 0; bool attOk = mu::DecryptModulus(fa.data() + 4, fa.size() - 4, att) && att.size() == 4 + 2 * 65536;
    if (attOk) { mu::XorBux(att.data(), att.size()); for (int i = 0; i < 65536; i++) same += (att[4 + i * 2] & 12) == (server[3 + i] & 12); }
    auto obj = mu::DecryptXor(fo.data(), fo.size()); int count = obj[2] | obj[3] << 8; bool objOk = obj.size() == 4 + (size_t)count * 30;
    printf("map ok=%d  att ok=%d casas iguais ao servidor=%d de 65536  obj ok=%d objetos=%d\n", mapOk, attOk, same, objOk, count);
    return !(mapOk && attOk && objOk && same > 65000);
}
