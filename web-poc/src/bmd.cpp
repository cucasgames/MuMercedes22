#include "bmd.h"
#include "decrypt.h"
#include "mu_math.h"
#include <cstring>

namespace mu {
namespace {
struct Reader {
    const uint8_t* p; size_t size, at = 0; bool ok = true;
    bool need(size_t n) { if (!ok || n > size - at) ok = false; return ok; }
    template <class T> T get() { T v{}; if (need(sizeof v)) { std::memcpy(&v, p + at, sizeof v); at += sizeof v; } return v; }
    void floats(std::vector<float>& v, size_t n) { if (need(n * 4)) { v.resize(n); std::memcpy(v.data(), p + at, n * 4); at += n * 4; } }
    std::string text(size_t n) {
        std::string s; if (!need(n)) return s;
        for (size_t i = 0; i < n && p[at + i]; i++) s += (char)p[at + i];
        at += n; return s;
    }
    const uint8_t* block(size_t n) { if (!need(n)) return nullptr; const uint8_t* r = p + at; at += n; return r; }
};
template <class T> T rd(const uint8_t* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
}

bool Model::Load(const uint8_t* data, size_t size, std::string& error) {
    *this = Model();
    auto fail = [&](const char* m) { error = m; *this = Model(); return false; };
    std::vector<uint8_t> plain;
    if (!DecryptBmd(data, size, plain, error)) return false;
    Reader r{plain.data(), plain.size()};
    name = r.text(32);
    int nMesh = r.get<int16_t>(), nBone = r.get<int16_t>(), nAct = r.get<int16_t>();
    if (nMesh < 0 || nBone < 0 || nBone > MAX_BONES || nAct < 0) return fail("contagens invalidas");
    for (int m = 0; m < nMesh; m++) {
        int nv = r.get<int16_t>(), nn = r.get<int16_t>(), nt = r.get<int16_t>(), nf = r.get<int16_t>();
        r.get<int16_t>(); // índice da textura
        if (nv < 0 || nn < 0 || nt < 0 || nf < 0) return fail("malha com contagem negativa");
        const uint8_t *V = r.block(nv * 16u), *N = r.block(nn * 20u), *T = r.block(nt * 8u), *F = r.block(nf * 64u);
        Mesh mesh; mesh.texture = r.text(32);
        if (!r.ok) return fail("arquivo truncado na malha");
        for (int f = 0; f < nf; f++) {
            const uint8_t* t = F + f * 64;
            static const int tri[] = {0, 2, 1}, quad[] = {0, 2, 1, 0, 3, 2};
            bool q = t[0] == 4;
            for (int c = 0; c < (q ? 6 : 3); c++) {
                int k = (q ? quad : tri)[c];
                int iv = rd<int16_t>(t + 2 + k * 2), in = rd<int16_t>(t + 10 + k * 2), it = rd<int16_t>(t + 18 + k * 2);
                if (iv < 0 || iv >= nv || in < 0 || in >= nn || it < 0 || it >= nt) return fail("indice fora da malha");
                Vertex o; int node = rd<int16_t>(V + iv * 16);
                if (node < 0 || node >= nBone) return fail("osso inexistente no vertice");
                std::memcpy(o.pos, V + iv * 16 + 4, 12);
                std::memcpy(o.normal, N + in * 20 + 4, 12);
                std::memcpy(o.uv, T + it * 8, 8);
                o.bone = (float)node; mesh.vertices.push_back(o);
            }
        }
        meshes.push_back(std::move(mesh));
    }
    for (int a = 0; a < nAct; a++) {
        Action x; x.keys = r.get<int16_t>(); x.lockPositions = r.get<uint8_t>() != 0;
        if (!r.ok || x.keys < 1) return fail("acao invalida");
        if (x.lockPositions && !r.block(x.keys * 12u)) return fail("arquivo truncado na acao");
        actions.push_back(x);
    }
    for (int b = 0; b < nBone; b++) {
        Bone o; o.dummy = r.get<uint8_t>() != 0;
        if (!o.dummy) {
            o.name = r.text(32); o.parent = r.get<int16_t>();
            if (o.parent < -1 || o.parent >= nBone || o.parent == b) return fail("hierarquia de ossos invalida");
            for (auto& a : actions) {
                BoneKeys k; r.floats(k.position, a.keys * 3u); r.floats(k.rotation, a.keys * 3u);
                if (!r.ok) return fail("arquivo truncado nos ossos");
                k.quaternion.resize(a.keys * 4u);
                for (int i = 0; i < a.keys; i++) AngleQuaternion(&k.rotation[i * 3], &k.quaternion[i * 4]);
                k.rotation = {}; // só o quaternion é usado depois daqui
                o.actions.push_back(std::move(k));
            }
        }
        if (!r.ok) return fail("arquivo truncado nos ossos");
        bones.push_back(std::move(o));
    }
    std::vector<char> done(bones.size());
    for (size_t left = bones.size(); left; ) {
        const size_t before = left;
        for (int b = 0; b < nBone; b++) if (!done[b] && (bones[b].dummy || bones[b].parent == -1 || done[bones[b].parent])) { done[b] = 1; order.push_back(b); left--; }
        if (left == before) return fail("hierarquia de ossos em circulo");
    }
    bytesRead = r.at; // alguns arquivos originais têm bytes extras no fim
    return true;
}

void Model::Animate(int action, int priorAction, float frame, float priorFrame, const Body& body, float (*out)[3][4]) const {
    if (actions.empty()) return;
    if (action < 0 || action >= (int)actions.size()) action = 0;
    if (priorAction < 0 || priorAction >= (int)actions.size()) priorAction = 0;
    int cur = (int)frame; float blend = frame - (float)cur, prior = 1.0f - blend;
    int old = (int)priorFrame;
    if (cur < 0 || cur >= actions[action].keys) cur = 0;
    if (old < 0 || old >= actions[priorAction].keys) old = 0;
    bool lock = actions[action].lockPositions || actions[priorAction].lockPositions;

    float root[3][4]; AngleMatrix(body.angle, root);
    for (int j = 0; j < 3; j++) { for (int k = 0; k < 3; k++) root[j][k] *= body.scale; root[j][3] = body.origin[j]; }

    for (int i : order) {
        const Bone& bone = bones[i];
        if (bone.dummy) { std::memcpy(out[i], root, sizeof root); continue; } // o original deixa a matriz anterior
        const BoneKeys &pk = bone.actions[priorAction], &ck = bone.actions[action];
        float P[4], Q[4], R[4]; std::memcpy(P, &pk.quaternion[old * 4], 16); std::memcpy(Q, &ck.quaternion[cur * 4], 16);
        bool equal = true;
        for (int j = 0; j < 4; j++) if ((double)std::fabs(P[j] - Q[j]) > 0.001) { equal = false; break; }
        if (equal) std::memcpy(R, P, 16); else QuaternionSlerp(P, Q, blend, R);
        float M[3][4]; QuaternionMatrix(R, M);
        const float *pp = &pk.position[old * 3], *cp = &ck.position[cur * 3];
        if (i == 0 && lock) {
            M[0][3] = ck.position[0]; M[1][3] = ck.position[1];
            M[2][3] = (prior * pp[2] + blend * cp[2]) + body.height;
        } else for (int j = 0; j < 3; j++) M[j][3] = prior * pp[j] + blend * cp[j];
        ConcatTransforms(bone.parent == -1 ? root : out[bone.parent], M, out[i]);
    }
}

} // namespace mu
