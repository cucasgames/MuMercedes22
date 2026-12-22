#include "decrypt.h"
#include <cstring>
#include <memory>
#include "3way.h"
#include "cast.h"
#include "gost.h"
#include "idea.h"
#include "mars.h"
#include "rc5.h"
#include "rc6.h"
#include "tea.h"

namespace mu {
namespace {
const uint8_t XOR_KEY[16] = {0xD1, 0x73, 0x52, 0xF6, 0xD2, 0x9A, 0xCB, 0x27, 0x3E, 0xAF, 0x59, 0x31, 0x37, 0xB3, 0xE7, 0xA2};
const uint8_t LEA_KEY[32] = {0xCC, 0x50, 0x45, 0x13, 0xC2, 0xA6, 0x57, 0x4E, 0xD6, 0x9A, 0x45, 0x89, 0xBF, 0x2F, 0xBC, 0xD9,
                             0x39, 0xB3, 0xB3, 0xBD, 0x50, 0xBD, 0xCC, 0xB6, 0x85, 0x46, 0xD1, 0xD6, 0x16, 0x54, 0xE0, 0x87};
const char MODULUS_KEY[33] = "webzen#@!01webzen#@!01webzen#@!0";

uint32_t rol(uint32_t x, int n) { n &= 31; return n ? (x << n) | (x >> (32 - n)) : x; }
uint32_t u32(const uint8_t* p) { uint32_t v; std::memcpy(&v, p, 4); return v; }

using Cipher = std::unique_ptr<CryptoPP::BlockCipher>;
template <class T> Cipher Make(const uint8_t* key) { auto c = std::make_unique<typename T::Decryption>(); c->SetKey(key, T::DEFAULT_KEYLENGTH); return c; }
// Mesma ordem de MuCrypto::InitModulusCrypto.
Cipher Select(uint8_t id, const uint8_t* key) {
    switch (id & 7) {
        case 0: return Make<CryptoPP::TEA>(key);   case 1: return Make<CryptoPP::ThreeWay>(key);
        case 2: return Make<CryptoPP::CAST128>(key); case 3: return Make<CryptoPP::RC5>(key);
        case 4: return Make<CryptoPP::RC6>(key);   case 5: return Make<CryptoPP::MARS>(key);
        case 6: return Make<CryptoPP::IDEA>(key);  default: return Make<CryptoPP::GOST>(key);
    }
}
void Blocks(CryptoPP::BlockCipher& c, uint8_t* p, size_t n) { size_t b = c.BlockSize(); for (size_t i = 0; i + b <= n; i += b) c.ProcessBlock(p + i); }
}

std::vector<uint8_t> DecryptXor(const uint8_t* d, size_t n) {
    std::vector<uint8_t> o(n); uint8_t w = 0x5E;
    for (size_t i = 0; i < n; i++) { o[i] = (uint8_t)((d[i] ^ XOR_KEY[i & 15]) - w); w = (uint8_t)(d[i] + 0x3D); }
    return o;
}

void XorBux(uint8_t* d, size_t n) { static const uint8_t k[3] = {0xFC, 0xCF, 0xAB}; for (size_t i = 0; i < n; i++) d[i] ^= k[i % 3]; }

bool DecryptLea(const uint8_t* d, size_t n, std::vector<uint8_t>& out) {
    if (n % 16) return false;
    static const uint32_t delta[8] = {0xC3EFE9DB, 0x44626B02, 0x79E27C8A, 0x78DF30EC, 0x715EA49E, 0xC785DA0A, 0xE04EF22A, 0xE5C40957};
    static const int rot[6] = {1, 3, 6, 11, 13, 17};
    uint32_t t[8], k[32][6]; std::memcpy(t, LEA_KEY, 32);
    for (int i = 0; i < 32; i++) for (int j = 0; j < 6; j++) { uint32_t& v = t[(6 * i + j) & 7]; v = rol(v + rol(delta[i & 7], i + j), rot[j]); k[i][j] = v; }
    out.resize(n);
    for (size_t p = 0; p < n; p += 16) {
        uint32_t a = u32(d + p), b = u32(d + p + 4), c = u32(d + p + 8), e = u32(d + p + 12);
        for (int i = 31; i >= 0; i--) {
            uint32_t x0 = e, x1 = (rol(a, 23) - (x0 ^ k[i][0])) ^ k[i][1], x2 = (rol(b, 5) - (x1 ^ k[i][2])) ^ k[i][3], x3 = (rol(c, 3) - (x2 ^ k[i][4])) ^ k[i][5];
            a = x0; b = x1; c = x2; e = x3;
        }
        uint32_t r[4] = {a, b, c, e}; std::memcpy(&out[p], r, 16);
    }
    return true;
}

// Porte de MuCrypto::ModulusDecrypt.
bool DecryptModulus(const uint8_t* d, size_t size, std::vector<uint8_t>& v) {
    if (size < 34) return false;
    v.assign(d, d + size); size_t data = size - 34;
    { auto c = Select(v[1], (const uint8_t*)MODULUS_KEY); size_t b = c->BlockSize(), w = 1024 / b * b;
      if (data > 4 * w) Blocks(*c, &v[2 + data / 2], w);
      if (data > w) { Blocks(*c, &v[size - w], w); Blocks(*c, &v[2], w); } }
    uint8_t key[32]; std::memcpy(key, &v[2], 32);
    auto c = Select(v[0], key); Blocks(*c, v.data() + 34, data);
    v.erase(v.begin(), v.begin() + 34); return true;
}

bool DecryptBmd(const uint8_t* f, size_t size, std::vector<uint8_t>& out, std::string& error) {
    auto fail = [&](const char* m) { error = m; return false; };
    if (size < 4 || std::memcmp(f, "BMD", 3)) return fail("assinatura BMD ausente");
    if (f[3] == 0x0A) { out.assign(f + 4, f + size); return true; }
    if (f[3] != 0x0C && f[3] != 0x0E && f[3] != 0x0F) return fail("versao BMD desconhecida");
    if (size < 8) return fail("arquivo truncado");
    size_t n = u32(f + 4); if (n > size - 8) return fail("tamanho cifrado maior que o arquivo");
    if (f[3] == 0x0C) { out = DecryptXor(f + 8, n); return true; }
    if (!(f[3] == 0x0F ? DecryptLea(f + 8, n, out) : DecryptModulus(f + 8, n, out))) return fail("bloco cifrado invalido");
    return true;
}
}
