// Decifra arquivos com ModulusDecrypt e grava o conteúdo. Uso: node dist/dump.cjs pasta_de_saida arquivo...
#include "../src/decrypt.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
int main(int c, char** v) {
    for (int i = 2; i < c; i++) {
        std::ifstream f(v[i], std::ios::binary); std::vector<uint8_t> b{std::istreambuf_iterator<char>(f), {}}, o; size_t skip = b.size() > 4 && !memcmp(b.data(), "MAP", 3) ? 4 : 0;
        if (b.size() < 40 || !mu::DecryptModulus(b.data() + skip, b.size() - skip, o)) { printf("falhou: %s\n", v[i]); continue; }
        auto p = std::filesystem::path(v[1]) / std::filesystem::path(v[i]).filename(); std::ofstream(p, std::ios::binary).write((char*)o.data(), o.size()); printf("%s %zu\n", p.string().c_str(), o.size());
    }
}
