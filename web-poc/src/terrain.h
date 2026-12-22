// Dados de um mapa: pisos, atributos, relevo, luz e objetos. Sem gráficos, para ser testado fora do navegador.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mu {

constexpr int MAP = 256, CELLS = MAP * MAP;

struct MapObject { int type; float pos[3], angle[3], scale; };

struct Terrain {
    std::vector<uint8_t> layer1, layer2, alpha; // dois pisos e a mistura entre eles
    std::vector<uint16_t> wall;                 // atributos: 1 segura, 4 bloqueio, 8 sem chão
    std::vector<float> height, light;           // light: três valores por casa, já com a inclinação
    std::vector<MapObject> objects;
    int objectVersion = 0, skipped = 0;

    bool LoadMap(const uint8_t* d, size_t n, std::string& error);
    bool LoadWall(const uint8_t* d, size_t n, std::string& error);
    bool LoadObjects(const uint8_t* d, size_t n, std::string& error);
    bool LoadHeight(const uint8_t* d, size_t n, std::string& error);
    bool BakeLight(const uint8_t* d, size_t n, std::string& error); // TerrainLight.OZB, BMP de 24 bits; depois de LoadHeight

    float HeightAt(float x, float y) const; // coordenadas do mundo
    void LightAt(float x, float y, float* rgb) const;
};

// Nome do arquivo de um objeto, sem extensão. Vazio quando o mapa não define esse número.
std::string ObjectModelName(int world, int type);

} // namespace mu
