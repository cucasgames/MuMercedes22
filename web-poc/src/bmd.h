#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mu {

constexpr int MAX_BONES = 256; // zSources/ClientDLL/MainModel.h

struct Vertex { float pos[3], normal[3], uv[2], bone; };
struct Mesh { std::string texture; std::vector<Vertex> vertices; };
struct Action { int keys = 0; bool lockPositions = false; };
struct BoneKeys { std::vector<float> position, rotation, quaternion; }; // 3, 3 e 4 floats por quadro
struct Bone { bool dummy = false; std::string name; int parent = -1; std::vector<BoneKeys> actions; };

struct Body { float angle[3] = {0, 0, 0}, origin[3] = {0, 0, 0}, scale = 1, height = 0; };

struct Model {
    std::string name;
    std::vector<Mesh> meshes;
    std::vector<Action> actions;
    std::vector<Bone> bones;
    std::vector<int> order; // pai antes do filho: em BloodCastle01.bmd (o Arcanjo) dois ossos vêm antes do pai
    size_t bytesRead = 0; // já decifrados

    // Lê as versões 0x0A, 0x0C, 0x0E e 0x0F. Devolve false e preenche error em arquivo inválido.
    bool Load(const uint8_t* data, size_t size, std::string& error);

    // Porte de CModelAnimation::Animation. Mistura o quadro inteiro de priorFrame com o de
    // frame, pela parte fracionária de frame.
    void Animate(int action, int priorAction, float frame, float priorFrame, const Body& body,
                 float (*out)[3][4]) const;
};

} // namespace mu
