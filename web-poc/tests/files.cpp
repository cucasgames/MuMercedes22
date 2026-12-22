// Conta, por pasta de Data, quantos arquivos de imagem e interface têm o conteúdo reconhecido.
// Uso: node dist/files_test.cjs ../MuClient/Data
#include "../src/decrypt.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
namespace fs = std::filesystem;
static std::string Magic(const uint8_t* p, size_t n) {
    if (n < 24) return "";
    if (!memcmp(p, "DDS ", 4)) return "DDS"; if (!memcmp(p, "\x89PNG", 4)) return "PNG"; if (!memcmp(p, "\xff\xd8\xff", 3)) return "JPEG";
    if (!memcmp(p, "GFX", 3) || !memcmp(p, "CFX", 3) || !memcmp(p, "FWS", 3) || !memcmp(p, "CWS", 3)) return "Flash/GFx"; if (!memcmp(p, "BM", 2)) return "BMP";
    if ((p[2] == 2 || p[2] == 10) && (p[16] == 24 || p[16] == 32) && p[1] == 0) return "TGA"; return "";
}
int main(int, char** v) {
    std::map<std::string, std::map<std::string, int>> sum; std::map<std::string, std::string> sample; int bad = 0;
    for (auto& e : fs::recursive_directory_iterator(v[1])) { if (!e.is_regular_file()) continue;
        std::string x = e.path().extension().string(); for (char& c : x) c = (char)tolower(c); if (x.size() != 4 || x.compare(0, 3, ".oz")) continue;
        std::ifstream f(e.path(), std::ios::binary); std::vector<uint8_t> b{std::istreambuf_iterator<char>(f), {}}, o; std::string r;
        for (size_t skip : {4, 24, 0}) if (r.empty() && b.size() > skip) { r = Magic(&b[skip], b.size() - skip); if (r.size()) r += " apos " + std::to_string(skip); }
        if (r.empty() && b.size() > 40 && mu::DecryptModulus(b.data(), b.size(), o)) { r = Magic(o.data(), o.size()); if (r.size()) r = "Modulus: " + r; else if (o.size() > 28) { r = Magic(&o[4], o.size() - 4); if (r.size()) r = "Modulus+4: " + r; } }
        if (r.empty()) { r = b.empty() ? "vazio" : "nao reconhecido"; bad++; sample[x] = e.path().string(); }
        sum[x][r]++; }
    for (auto& [x, m] : sum) { printf("%s", x.c_str()); for (auto& [k, n] : m) printf("  [%s]=%d", k.c_str(), n); if (sample.count(x)) printf("  ex: %s", sample[x].c_str()); puts(""); }
    printf("nao reconhecidos: %d\n", bad);
}
