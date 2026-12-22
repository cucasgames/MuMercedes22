// Decifragem dos arquivos do cliente. Só leitura: nada aqui cifra ou grava arquivos.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mu {
std::vector<uint8_t> DecryptXor(const uint8_t* data, size_t size);                       // BMD 0x0C, .att e .map antigos
void XorBux(uint8_t* data, size_t size); // camada extra do .att: XOR de 3 bytes, desfaz a si mesmo
bool DecryptLea(const uint8_t* data, size_t size, std::vector<uint8_t>& out);            // BMD 0x0F: LEA-256
bool DecryptModulus(const uint8_t* data, size_t size, std::vector<uint8_t>& out);        // BMD 0x0E, ATT, MAP
bool DecryptBmd(const uint8_t* file, size_t size, std::vector<uint8_t>& out, std::string& error); // conteúdo após a versão
}
