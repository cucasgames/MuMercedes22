// Toca as gravações de web/magias: placas, fitas, placas no chão, modelos, luzes e sons, na ordem e no passo em que o main.exe os fez.
// Como foram gravadas e o que é adaptação nossa: docs/WEB_POC_RESULTADOS.md, seção 17.
#include "magic.h"
#include "fx.h"
#include "gl_util.h"
#include "mu_math.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <emscripten/emscripten.h>
#define API extern "C" EMSCRIPTEN_KEEPALIVE

namespace magic {
namespace {
struct Image { GLuint tex = 0; bool alpha = false; };
struct Take { int dist, hit; std::vector<uint32_t> at; }; // at: onde começa cada passo em bytes
struct Clip { int skill = 0; bool target = false, world = false; std::vector<Take> takes; std::vector<Image> images; std::vector<int> models; std::vector<uint8_t> bytes; };
// Convenção de TextureScript no fim do nome da imagem: _R luz, _H escondida, _S deslize, _N sem luz.
struct Skin { Image image; bool ready = false, bright = false, hidden = false, plain = false; };
struct Effigy { mu::Model model; std::vector<Skin> skins; };
struct Play { const Clip* clip; const Take* take; float t = 0, rate = 1, origin[3], yaw, dist; int step = -1; bool scene = false, air = false; float grow = 1, spread = 1; uint32_t with = 0; const float (*bones)[3][4] = nullptr; int joints = 0; }; // with: acompanha este personagem
struct Halo { uint32_t id; int number; Play play; }; std::vector<Halo> halos; // ajudas e males ativos, em laço sobre quem os tem
// O que o corpo de um monstro solta o tempo todo: a gravação do tipo dele e a pose deste quadro.
struct Live { Play play; std::vector<float> pose; }; std::vector<Live> lives; size_t alive = 0; std::map<int, int> bodies; double bodyClock = 0;
struct Edge { float a[3], b[3], age; };
struct Vert { float p[3], uv[2]; uint8_t rgba[4]; };
struct Batch { GLuint tex; int mix; std::vector<Vert> v; };
// Efeito de um objeto do mapa: a gravação dá a volta. phase espalha o começo, para dois fogos vizinhos não piscarem juntos.
struct Prop { int clip; Play play; float phase; int spot = 0; }; // spot: número do buraco da mina, posto e tirado pela página
std::vector<Prop> props; Play sky; int skyClip = 0; float skyBox[4], skyAt[2] = {0, 0}, skyShift[2] = {0, 0}; /* clima: uma gravação em volta do herói */ double sceneClock = 0; std::map<int, Clip> clips; std::map<int, Motion> motions; std::vector<Effigy> effigies; std::vector<Play> plays; std::map<uint32_t, std::vector<Edge>> blades;
std::vector<Batch> solid, over; std::map<GLuint, std::vector<Vert>> glow; GLuint prog = 0, vao = 0, vbo = 0, blur = 0; int drawn = 0; float side[2] = {1, 0}; /* direita da câmera, para o lado do som */ Find place = nullptr;
constexpr int SIZE[5] = {30, 62, 22, 82, 31}; // bytes de cada desenho: placa, fita, chão, modelo e placa presa a um osso

const uint8_t* U16(const uint8_t* p, int& v) { v = p[0] | p[1] << 8; return p + 2; }
float I16(const uint8_t* p) { int16_t v; std::memcpy(&v, p, 2); return v; }
float F32(const uint8_t* p) { float v; std::memcpy(&v, p, 4); return v; }
float Mix(float a, float b, float f) { return a + (b - a) * f; }
float Turn(float a, float b, float f) { return a + std::remainder(b - a, 360.f) * f; }
float Ground(float x, float y) { return world::terrain.HeightAt(x, y); }

// Um lugar da gravação (0,0,0 é quem lança, olhando para -Y) no mapa: ajusta a distância do alvo, gira e acompanha o relevo.
void Place(const Play& p, const float* in, float* out) {
    if (p.air) { out[0] = in[0] + skyShift[0]; out[1] = in[1] + skyShift[1]; out[2] = in[2] + Ground(out[0], out[1]); return; }
    float x = in[0] * p.spread, y = in[1] * p.spread; const float d = (float)p.take->dist;
    if (p.clip->world) y += d; else { if (p.clip->target) y -= (p.dist - d) * std::clamp(-y / d, 0.f, 1.f); const float r = p.yaw * .0174532925f, s = std::sin(r), c = std::cos(r), q = x; x = q * c - y * s; y = q * s + y * c; }
    out[0] = p.origin[0] + x; out[1] = p.origin[1] + y; out[2] = p.scene ? p.origin[2] + in[2] * p.spread : in[2] + Ground(out[0], out[1]);
}
std::vector<Vert>& Bin(GLuint tex, int mix) {
    if (mix == 3) return glow[tex]; auto& l = mix == 0 ? solid : over; if (l.empty() || l.back().tex != tex || l.back().mix != mix) l.push_back({tex, mix, {}}); return l.back().v;
}
void Quad(std::vector<Vert>& v, const Vert* q) { for (int k : {0, 1, 2, 0, 2, 3}) v.push_back(q[k]); }
uint8_t Byte(float x) { return (uint8_t)std::lround(std::clamp(x, 0.f, 1.f) * 255); }

void DrawModel(const Play& p, const Effigy& e, const uint8_t* a, const uint8_t* b, float f) {
    const mu::Model& m = e.model; const int mesh = (int)I16(a), mb = (int)I16(a + 2), hide = (int)I16(a + 4); int cover, act, lit; U16(a + 6, cover); U16(a + 8, act); U16(a + 10, lit); const uint32_t flags = (uint32_t)(int64_t)F32(a + 12);
    float v[15], w[15]; for (int i = 0; i < 15; i++) { v[i] = w[i] = F32(a + 16 + i * 4); if (b) w[i] = F32(b + 16 + i * 4); }
    if (b) for (int i = 0; i < 15; i++) { if (i >= 12) v[i] = Turn(v[i], w[i], f); else if (i == 4 && (w[i] < v[i] || w[i] - v[i] > 3)) continue; else if ((i == 2 || i == 3) && std::fabs(w[i] - v[i]) > .5f) continue; else v[i] = Mix(v[i], w[i], f); }
    const float alpha = v[0], ml = v[1], *rgb = v + 6; if (act >= (int)m.actions.size()) act = 0; if (m.actions.empty()) return;
    static float bones[mu::MAX_BONES][3][4]; mu::Body body; Place(p, v + 9, body.origin); for (int i = 0; i < 3; i++) body.angle[i] = v[12 + i]; if (!p.clip->world) body.angle[2] += p.yaw; body.scale = v[5];
    const int last = std::max(0, m.actions[act].keys - 1); const float key = std::clamp(v[4], 0.f, (float)last); const int i0 = (int)key; m.Animate(act, act, (float)std::min(i0 + 1, last) + (key - i0), (float)i0, body, bones);
    for (int i = 0; i < (int)m.meshes.size(); i++) { // RenderMesh, 0x01087FDE
        const Skin& s = e.skins[i]; if (s.hidden || i == hide || (mesh >= 0 && i != mesh)) continue; const Image& img = cover != 65535 ? p.clip->images[cover] : s.image; if (!img.tex) continue;
        const bool light = !s.plain && (mb <= -2 || i == mb || (s.bright && mesh < 0)); int mix; if (light) mix = flags & 0x80 ? 4 : 3; else if (!(flags & 2)) continue; else mix = flags & 0x40 ? 3 : flags & 0x80 ? 4 : alpha < .99f || img.alpha ? 2 : 0;
        const bool slide = i == mb || (s.bright && mesh < 0); const float u = slide ? v[2] : 0, vv = slide ? v[3] : 0; auto& bin = Bin(img.tex, mix); const auto& src = m.meshes[i].vertices; drawn++;
        for (const mu::Vertex& q : src) {
            const auto& t = bones[(int)q.bone]; Vert o; float n[3]; for (int k = 0; k < 3; k++) { o.p[k] = t[k][0] * q.pos[0] + t[k][1] * q.pos[1] + t[k][2] * q.pos[2] + t[k][3]; n[k] = t[k][0] * q.normal[0] + t[k][1] * q.normal[1] + t[k][2] * q.normal[2]; }
            const float len = std::max(1e-6f, std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2])), shade = light ? ml : lit ? std::max((n[0] * 1.3f + n[2] * 2) / len * .8f + .4f, .2f) : 1; // luz do BMD::Transform, 0x01084C62
            o.uv[0] = q.uv[0] + u; o.uv[1] = q.uv[1] + vv; for (int k = 0; k < 3; k++) o.rgba[k] = Byte(rgb[k] * shade); o.rgba[3] = Byte(alpha); bin.push_back(o);
        }
    }
}
void DrawStep(const Play& p, const float* right, const float* up) {
    const uint8_t* base = p.clip->bytes.data(); const int s = std::max(0, p.step); int n, n2 = 0; const uint8_t* a = U16(base + p.take->at[s], n); std::vector<const uint8_t*> next; const float f = std::clamp(p.t - s, 0.f, 1.f);
    if (const int z = (int)p.take->at.size(); s + 1 < z || p.scene || p.air) { const uint8_t* b = U16(base + p.take->at[(s + 1) % z], n2); next.reserve(n2); for (int i = 0; i < n2; i++) { next.push_back(b); b += SIZE[*b]; } }
    for (int i = 0; i < n; i++, a += SIZE[*a]) {
        int idx, link; U16(a + 2, idx); U16(a + 4, link); const int kind = a[0], mix = a[1]; const uint8_t *q = a + 6, *r = link < n2 ? next[link] + 6 : nullptr;
        if (p.air) for (int k = 0; k < 2; k++) { const float v = I16(q + k * 2) * .25f, lo = skyAt[k] + skyBox[k], w = std::fmod(v - lo, skyBox[2 + k]); skyShift[k] = lo + (w < 0 ? w + skyBox[2 + k] : w) - v; } // cada gota fica presa ao mapa e reaparece do outro lado da caixa do herói
        if (kind == 3) { const int m = p.clip->models[idx]; if (m >= 0) DrawModel(p, effigies[m], q, r, f); continue; }
        const GLuint tex = p.clip->images[idx].tex; if (!tex) continue; auto& bin = Bin(tex, mix); Vert c[4]; auto both = [&](int at, float k) { return r ? Mix(I16(q + at), I16(r + at), f) * k : I16(q + at) * k; }; drawn++;
        if (kind == 1) { // fita ou outra placa de quatro cantos
            for (int k = 0; k < 4; k++) { const int o = k * 14; const float at[] = {both(o, .25f), both(o + 2, .25f), both(o + 4, .25f)}; Place(p, at, c[k].p); c[k].uv[0] = I16(q + o + 6) / 4096; c[k].uv[1] = I16(q + o + 8) / 4096; for (int j = 0; j < 4; j++) c[k].rgba[j] = r ? (uint8_t)Mix(q[o + 10 + j], r[o + 10 + j], f) : q[o + 10 + j]; }
            Quad(bin, c); continue;
        }
        const float at[] = {both(0, .25f), both(2, .25f), both(4, .25f)}, w = both(6, .25f) * p.grow, h = both(8, .25f) * p.grow; int t0, t1; U16(q + 10, t0); t1 = t0; if (r) U16(r + 10, t1); const float turn = Turn(t0 / 64.f, t1 / 64.f, f) * .0174532925f, sn = std::sin(turn), cs = std::cos(turn); const uint8_t *col = q + (kind == 2 ? 12 : 20), *cor = r ? r + (kind == 2 ? 12 : 20) : col;
        for (auto& k : c) for (int j = 0; j < 4; j++) k.rgba[j] = (uint8_t)Mix(col[j], cor[j], f);
        if (kind == 0 || kind == 4) { // RenderSprite, 0x0165D50F: sempre de frente para a câmera
            float o[3]; if (kind == 0) Place(p, at, o); else { if (!p.bones || q[24] >= p.joints) continue; const auto& t = p.bones[q[24]]; for (int j = 0; j < 3; j++) o[j] = (t[j][0] * at[0] + t[j][1] * at[1] + t[j][2] * at[2]) * .25f + t[j][3]; } const float uv[] = {I16(q + 12) / 8192, I16(q + 14) / 8192, I16(q + 16) / 8192, I16(q + 18) / 8192};
            for (int k = 0; k < 4; k++) { const float x = (k == 1 || k == 2 ? w : -w) / 2, y = (k > 1 ? h : -h) / 2, X = x * cs - y * sn, Y = x * sn + y * cs; for (int j = 0; j < 3; j++) c[k].p[j] = o[j] + right[j] * X + up[j] * Y; c[k].uv[0] = uv[0] + (k == 1 || k == 2 ? uv[2] : 0); c[k].uv[1] = uv[1] + (k > 1 ? 0 : uv[3]); }
            Quad(bin, c);
        } else { // 0x014CFE13: placa que acompanha o chão, em pedaços de até meia casa
            float o[3]; Place(p, at, o); const int N = std::clamp((int)(std::max(w, h) / 50), 2, 20); const float r0 = p.clip->world ? 0 : p.yaw * .0174532925f, S = std::sin(r0), C = std::cos(r0);
            auto put = [&](Vert& e, float u, float v) { const float a = u - .5f, b = v - .5f, x = (cs * a + sn * b) * w, y = (cs * b - sn * a) * h; e.p[0] = o[0] + x * C - y * S; e.p[1] = o[1] + x * S + y * C; e.p[2] = Ground(e.p[0], e.p[1]) + at[2] + 2; e.uv[0] = u; e.uv[1] = v; };
            for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) { put(c[0], x / (float)N, y / (float)N); put(c[1], (x + 1) / (float)N, y / (float)N); put(c[2], (x + 1) / (float)N, (y + 1) / (float)N); put(c[3], x / (float)N, (y + 1) / (float)N); Quad(bin, c); }
        }
    }
}
// Luzes no chão e sons do passo que começa.
void Enter(const Play& p) {
    int n; const uint8_t* a = U16(p.clip->bytes.data() + p.take->at[p.step], n); while (n--) a += SIZE[*a];
    for (a = U16(a, n); n--; a += 24) { const float in[] = {F32(a), F32(a + 4), 0}; float at[3]; Place(p, in, at); fx::Lamp(at[0], at[1], F32(a + 20), F32(a + 8), F32(a + 12), F32(a + 16)); }
    for (a = U16(a, n); n--;) { int s; a = U16(a, s); if (s != 65535) EM_ASM({ if (Module.som) Module.som($0, $1, $2, $3, $4, $5); }, p.clip->skill, s, p.origin[0], p.origin[1], side[0], side[1]); }
}
// Luzes do passo atual de um objeto, por ordem de distância do herói; o passo é o mesmo que se desenha.
void Glow(const Play& p, std::vector<std::array<float, 6>>& out) {
    int n; const uint8_t* a = U16(p.clip->bytes.data() + p.take->at[p.step], n); while (n--) a += SIZE[*a];
    for (a = U16(a, n); n--; a += 24) { const float in[] = {F32(a), F32(a + 4), 0}; float at[3]; Place(p, in, at); out.push_back({at[0], at[1], F32(a + 20), F32(a + 8), F32(a + 12), F32(a + 16)}); }
}
void Flush(GLuint tex, const std::vector<Vert>& v) { if (v.empty()) return; glBindTexture(GL_TEXTURE_2D, tex); glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vert), v.data(), GL_STREAM_DRAW); glDrawArrays(GL_TRIANGLES, 0, (int)v.size()); statDraws++; statTris += (int)v.size() / 3; }
const char* VS = R"(#version 300 es
precision highp float; layout(location=0) in vec3 p; layout(location=1) in vec2 t; layout(location=2) in vec4 c; uniform mat4 pv; out vec2 uv; out vec4 col; void main(){ uv=t; col=c; gl_Position=pv*vec4(p,1.); })";
const char* FS = R"(#version 300 es
precision highp float; in vec2 uv; in vec4 col; uniform sampler2D tex; uniform float cut; out vec4 o; void main(){ o=texture(tex,uv)*col; if(o.a<cut) discard; })";
// Marca redonda no chão, colada ao terreno. A posição e o tempo vêm do servidor; as texturas são do cliente, o desenho é NOSSO: o original usa modelos próprios de cada chefe.
struct Mark { float x, y, r, life, t; int kind; }; std::vector<Mark> marks; GLuint rings[2] = {0, 0};
void DrawMark(const Mark& m) {
    static const float C[3][3] = {{1, .16f, .08f}, {.2f, .75f, 1}, {1, .55f, .2f}}; const GLuint tex = rings[m.kind == 2]; if (!tex) return; const float f = m.t / m.life, r = m.kind == 2 ? m.r * (.5f + .7f * f) : m.r, g = m.kind == 2 ? 1 - f : std::min(1.f, m.t * 5) * (.7f + .3f * std::sin(m.t * (4 + 10 * f)));
    const int N = 8; for (int j = 0; j < N; j++) for (int i = 0; i < N; i++) { Vert c[4]; for (int k = 0; k < 4; k++) { const float u = (i + (k == 1 || k == 2)) / (float)N, v = (j + (k >= 2)) / (float)N; c[k].p[0] = m.x + (u * 2 - 1) * r; c[k].p[1] = m.y + (v * 2 - 1) * r; c[k].p[2] = Ground(c[k].p[0], c[k].p[1]) + 6; c[k].uv[0] = u; c[k].uv[1] = v; for (int q = 0; q < 3; q++) c[k].rgba[q] = Byte(C[m.kind][q] * g); c[k].rgba[3] = 255; } Quad(glow[tex], c); }
}
} // namespace

Motion MotionOf(int skill) { auto i = motions.find(skill); if (i == motions.end()) return {-1, 0, 0, false}; Motion m = i->second; if (m.action == 161 || m.action == 162) m.action = 161 + std::rand() % 2; return m; }

void Voice(int mob, int slot, float x, float y, uint32_t who) { EM_ASM({ if ($0 < 0) { if (Module.grito) Module.grito($6, -1 - $0, $1, $2, $3, $4, $5); } else if (Module.voz) Module.voz($0, $1, $2, $3, $4, $5); }, mob, slot, x, y, side[0], side[1], who); }
void Cast(int skill, uint32_t from, uint32_t to, const float* spot, float keys) {
    auto i = clips.find(skill); if (i == clips.end()) { EM_ASM({ if (Module.magia) Module.magia($0); }, skill); return; } if (!place || plays.size() > 60) return;
    const Where me = place(from), him = to ? place(to) : Where{}; if (!me.ok) return; const float* t = him.ok ? him.pos : spot; const Clip& c = i->second; Play p; p.clip = &c; { auto m = motions.find(skill); if (m != motions.end() && m->second.base > 0 && keys > 0) p.rate = keys / m->second.base; } p.yaw = me.angle; p.dist = std::hypot(t[0] - me.pos[0], t[1] - me.pos[1]); p.take = &c.takes[0];
    for (auto& k : c.takes) if (std::fabs(k.dist - p.dist) < std::fabs(p.take->dist - p.dist)) p.take = &k; std::memcpy(p.origin, c.world ? t : me.pos, 12); if (from == to) p.dist = 0; plays.push_back(p);
}
void Blade(uint32_t id, const float* a, const float* b) { auto& l = blades[id]; l.insert(l.begin(), Edge{{a[0], a[1], a[2]}, {b[0], b[1], b[2]}, 0}); if (l.size() > 40) l.pop_back(); }

void Step(float dt, Find find) {
    place = find; for (auto i = blades.begin(); i != blades.end();) { auto& l = i->second; for (auto& e : l) e.age += dt; std::erase_if(l, [](auto& e) { return e.age > .22f; }); i = l.empty() ? blades.erase(i) : std::next(i); }
    std::erase_if(marks, [&](Mark& m) { return (m.t += dt) >= m.life; });
    dt = std::min(dt, .2f); std::erase_if(plays, [&](Play& p) {
        if (p.with) if (const Where w = place(p.with); w.ok) { std::memcpy(p.origin, w.pos, 12); p.yaw = w.angle; }
        p.t += dt * 25 * (p.t < p.take->hit ? p.rate : 1); const int end = (int)p.take->at.size(); while (p.step < (int)p.t && p.step + 1 < end) { p.step++; Enter(p); } return p.t >= end; });
}
void Leave(uint32_t id) { std::erase_if(halos, [&](Halo& h) { return !id || h.id == id; }); }
void Bodies(double now) { alive = 0; bodyClock = now * .025; }
void Body(int kind, uint32_t id, const float (*bones)[3][4], int joints, const float* at, float angle) {
    auto b = bodies.find(kind); if (b == bodies.end()) return; auto c = clips.find(b->second); if (c == clips.end() || c->second.takes.empty() || c->second.takes[0].at.empty()) return;
    if (alive == lives.size()) lives.emplace_back(); Live& l = lives[alive++]; l.pose.assign(&bones[0][0][0], &bones[0][0][0] + joints * 12); Play& p = l.play; p = Play{}; p.clip = &c->second; p.take = &c->second.takes[0]; p.dist = 1; p.scene = true; p.yaw = angle; std::memcpy(p.origin, at, 12); p.joints = joints;
    const int n = (int)p.take->at.size(); p.t = (float)std::fmod(bodyClock + id * 17 % 97, n); p.step = std::min((int)p.t, n - 1); // cada um em um ponto da volta
}
constexpr float SCENE_REACH = 2800; // além disso o objeto já está fora da tela. ESTIMADO
void Scenery(float dt, const float* hero) {
    sceneClock += dt * 25; std::vector<std::pair<float, Prop*>> near;
    for (auto& q : props) { q.play.step = -1; const float x = q.play.origin[0] - hero[0], y = q.play.origin[1] - hero[1], d = x * x + y * y;
        if (d < SCENE_REACH * SCENE_REACH) near.push_back({d, &q}); }
    std::sort(near.begin(), near.end(), [](auto& a, auto& b) { return a.first < b.first; }); std::vector<std::array<float, 6>> lights;
    for (auto& [d, q] : near) { if (!q->play.clip) { auto c = clips.find(q->clip); if (c == clips.end()) continue; q->play.clip = &c->second; q->play.take = &c->second.takes[0]; } const int n = (int)q->play.take->at.size(); if (!n) continue; q->play.t = (float)std::fmod(sceneClock + q->phase, n); q->play.step = std::min((int)q->play.t, n - 1); if (lights.size() < 64) Glow(q->play, lights); }
    for (auto& h : halos) { Play& p = h.play; p.step = -1; const Where w = place ? place(h.id) : Where{}; if (!w.ok || std::hypot(w.pos[0] - hero[0], w.pos[1] - hero[1]) > SCENE_REACH) continue; const int n = (int)p.take->at.size(); if (!n) continue;
        std::memcpy(p.origin, w.pos, 12); p.yaw = w.angle; p.t = std::fmod(p.t + dt * 25, (float)n); p.step = (int)p.t; Glow(p, lights); }
    for (size_t i = 0; i < alive && lights.size() < 64; i++) Glow(lives[i].play, lights); // as poses do quadro anterior bastam para a luz do chão
    fx::SceneLights(std::move(lights));
    sky.step = -1; if (auto c = clips.find(skyClip); skyClip && c != clips.end()) { sky.clip = &c->second; sky.take = &c->second.takes[0]; sky.air = true; sky.dist = 1; skyAt[0] = hero[0]; skyAt[1] = hero[1]; const int n = (int)sky.take->at.size(); if (n) { sky.t = (float)std::fmod(sceneClock, n); sky.step = std::min((int)sky.t, n - 1); } }
}
void Draw(const float* pv, const float* right, const float* up) {
    side[0] = right[0]; side[1] = right[1]; drawn = 0; solid.clear(); over.clear(); for (auto& [t, v] : glow) v.clear();
    for (auto& q : props) if (q.play.step >= 0) { // só o que cai na tela, com folga
        const float* o = q.play.origin; const float w = pv[3] * o[0] + pv[7] * o[1] + pv[11] * o[2] + pv[15], x = pv[0] * o[0] + pv[4] * o[1] + pv[8] * o[2] + pv[12], y = pv[1] * o[0] + pv[5] * o[1] + pv[9] * o[2] + pv[13]; if (w > -400 && std::fabs(x) < std::fabs(w) + 700 && std::fabs(y) < std::fabs(w) + 900) DrawStep(q.play, right, up);
    }
    if (sky.step >= 0) DrawStep(sky, right, up);
    for (auto& p : plays) if (p.step >= 0) DrawStep(p, right, up);
    for (auto& h : halos) if (h.play.step >= 0) DrawStep(h.play, right, up);
    for (size_t i = 0; i < alive; i++) { Play& p = lives[i].play; p.bones = (const float(*)[3][4])lives[i].pose.data(); DrawStep(p, right, up); }
    for (auto& m : marks) DrawMark(m);
    // Rastro da arma: uma tira entre os dois pontos da lâmina. ESTIMADO: é nosso, não vem da gravação.
    if (blur) for (auto& [id, l] : blades) for (size_t j = 0; j + 1 < l.size(); j++) { const float f = 1 - l[j].age / .22f, g = 1 - l[j + 1].age / .22f; const Edge &a = l[j], &b = l[j + 1]; Vert c[4]; const float* at[] = {a.b, b.b, b.a, a.a};
        for (int k = 0; k < 4; k++) { std::memcpy(c[k].p, at[k], 12); c[k].uv[0] = k == 0 || k == 3 ? f : g; c[k].uv[1] = k < 2 ? 0 : 1; for (int q = 0; q < 3; q++) c[k].rgba[q] = Byte(f * .5f); c[k].rgba[3] = 255; } Quad(glow[blur], c); }
    bool any = !solid.empty() || !over.empty(); for (auto& [t, v] : glow) any |= !v.empty(); if (!any) return;
    if (!prog) { prog = Program(VS, FS); glGenVertexArrays(1, &vao); glGenBuffers(1, &vbo); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo); for (int i = 0; i < 3; i++) glEnableVertexAttribArray(i); glVertexAttribPointer(0, 3, GL_FLOAT, 0, sizeof(Vert), (void*)0); glVertexAttribPointer(1, 2, GL_FLOAT, 0, sizeof(Vert), (void*)12); glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, 1, sizeof(Vert), (void*)20); }
    glUseProgram(prog); glUniformMatrix4fv(glGetUniformLocation(prog, "pv"), 1, 0, pv); glUniform1i(glGetUniformLocation(prog, "tex"), 0); const GLint cut = glGetUniformLocation(prog, "cut"); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo); glDisable(GL_CULL_FACE); glActiveTexture(GL_TEXTURE0);
    // Sem mistura, o cliente corta as faces de trás: 0x0165B902 chama 0x0165B80C.
    glUniform1f(cut, 0); glEnable(GL_CULL_FACE); for (auto& b : solid) Flush(b.tex, b.v); glDisable(GL_CULL_FACE); glDepthMask(0); glEnable(GL_BLEND);
    // Misturas do cliente: 0x0165B981 a 0x0165BCE4.
    for (auto& b : over) { glUniform1f(cut, b.mix == 2 ? .25f : 0); switch (b.mix) { case 1: glBlendFunc(GL_ZERO, GL_SRC_COLOR); break; case 4: glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_COLOR); break; case 5: glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_COLOR); break; default: glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); } Flush(b.tex, b.v); }
    glUniform1f(cut, 0); glBlendFunc(GL_ONE, GL_ONE); for (auto& [t, v] : glow) Flush(t, v); glDisable(GL_BLEND); glDepthMask(1);
}
void Clear() { marks.clear(); plays.clear(); blades.clear(); }
} // namespace magic

using namespace magic;
// 0: magias tocando; 1: desenhos do último quadro; 2: gravações carregadas; 3: rastros de arma.
API int magic_count(int i) { return i == 0 ? (int)plays.size() : i == 1 ? drawn : i == 2 ? (int)clips.size() : (int)blades.size(); }
API void magic_motion(int skill, int action, float pace, float more, int blade, float base) { motions[skill] = {action, pace * 25, more * 25, blade != 0, base * 25}; }
// Cenário: 0 esquece tudo; scene prende a gravação a todos os objetos do tipo. yaw: ângulo em que ela foi feita.
API void magic_sky(int clip, float x, float y, float w, float h) { skyClip = clip; skyBox[0] = x; skyBox[1] = y; skyBox[2] = std::max(w, 100.f); skyBox[3] = std::max(h, 100.f); }
API void magic_scenery() { props.clear(); skyClip = 0; sky.step = -1; fx::SceneLights({}); }
API int magic_scene(int type, int clip, float yaw, float scale, float grow, float spread) {
    int n = 0; for (auto& o : world::terrain.objects) if (o.type == type) { Prop p{clip, {}, (float)((n * 37 + type * 13) % 100)}; std::memcpy(p.play.origin, o.pos, 12); p.play.yaw = o.angle[2] - yaw; const float k = o.scale / scale - 1; p.play.grow = std::max(.05f, 1 + grow * k); p.play.spread = std::max(.05f, 1 + spread * k); p.play.dist = 1; p.play.scene = true; p.play.clip = nullptr; props.push_back(p); n++; } return n;
}
API int magic_air() { return sky.step >= 0 ? sky.clip->bytes[sky.take->at[sky.step]] | sky.clip->bytes[sky.take->at[sky.step] + 1] << 8 : 0; } // desenhos do clima neste passo
// Efeito em laço preso a um lugar, com número próprio: troca o desenho ou some com clip 0. burst toca uma gravação uma vez no lugar.
API void magic_spot(int spot, int clip, float x, float y, float yaw) {
    std::erase_if(props, [&](Prop& q) { return q.spot == spot; }); if (clip <= 0) return; Prop p{clip, {}, (float)(spot * 37 % 100), spot}; const float at[3] = {x, y, world::terrain.HeightAt(x, y)};
    std::memcpy(p.play.origin, at, 12); p.play.yaw = yaw; p.play.dist = 1; p.play.scene = true; p.play.clip = nullptr; props.push_back(p);
}
API void magic_burst(int clip, float x, float y, float yaw) {
    auto i = clips.find(clip); if (i == clips.end() || i->second.takes.empty() || plays.size() > 60) return; Play p; p.clip = &i->second; p.take = &i->second.takes[0]; const float at[3] = {x, y, world::terrain.HeightAt(x, y)}; std::memcpy(p.origin, at, 12); p.yaw = yaw; p.dist = 1; plays.push_back(p);
}
// Uma gravação que vai de um lugar a outro: a pedra das máquinas do cerco.
API void magic_throw(int clip, float x, float y, float tx, float ty) {
    auto i = clips.find(clip); if (i == clips.end() || i->second.takes.empty() || plays.size() > 60) return; Play p; p.clip = &i->second; p.take = &i->second.takes[0]; const float at[3] = {x, y, world::terrain.HeightAt(x, y)}; std::memcpy(p.origin, at, 12);
    p.yaw = std::atan2(tx - x, y - ty) * 57.29578f; p.dist = std::hypot(tx - x, ty - y); plays.push_back(p);
}
// Ajuda ou mal preso a um personagem: number 0 tira todos os dele. follow toca uma vez, acompanhando-o.
API void magic_halo(uint32_t id, int number) {
    if (!number) return Leave(id); auto i = clips.find(number); if (i == clips.end() || i->second.takes.empty() || halos.size() > 400) return;
    Halo h{id, number, {}}; h.play.clip = &i->second; h.play.take = &i->second.takes[0]; h.play.dist = 1; h.play.scene = true; h.play.yaw = 0; halos.push_back(h);
}
API void magic_body(int kind, int number) { bodies[kind] = number; } // a gravação do corpo deste tipo
API int magic_bodies() { return (int)alive; }
API int magic_halos(uint32_t id) { int n = 0; for (auto& h : halos) n += h.id == id; return n; }
API void magic_follow(uint32_t id, int number) {
    auto i = clips.find(number); const Where w = place ? place(id) : Where{}; if (!w.ok || i == clips.end() || i->second.takes.empty() || plays.size() > 60) return;
    Play p; p.clip = &i->second; p.take = &i->second.takes[0]; std::memcpy(p.origin, w.pos, 12); p.yaw = w.angle; p.dist = 1; p.with = id; plays.push_back(p);
}
API int magic_props() { int n = 0; for (auto& q : props) n += q.play.step >= 0; return n; }
API void magic_mark(float x, float y, float r, float ms, int kind) { if (marks.size() < 64) marks.push_back({x, y, r, std::max(ms, 100.f) / 1000, 0, std::clamp(kind, 0, 2)}); }
API void magic_rings(int a, int b) { rings[0] = textures[a]; rings[1] = textures[b]; }
API void magic_blur(int texture) { blur = textures[texture]; }
API int magic_bmd(const uint8_t* data, int size) {
    Effigy e; std::string error; if (!e.model.Load(data, size, error)) return -1; e.skins.resize(e.model.meshes.size());
    for (size_t i = 0; i < e.skins.size(); i++) { std::string n = e.model.meshes[i].texture; n = n.substr(0, n.rfind('.')); for (char& c : n) c = (char)std::toupper((uint8_t)c); if (n.rfind("HIDE", 0) == 0) e.skins[i].hidden = true;
        for (size_t k = n.find('_'); k != std::string::npos; k = n.find('_', k + 1)) { const std::string t = n.substr(k + 1, n.find('_', k + 1) - k - 1); if (t == "R") e.skins[i].bright = true; if (t == "H") e.skins[i].hidden = true; if (t == "N") e.skins[i].plain = true; } }
    effigies.push_back(std::move(e)); return (int)effigies.size() - 1;
}
API int magic_meshes(int model) { return (int)effigies[model].skins.size(); }
API const char* magic_mesh(int model, int i) { return effigies[model].skins[i].hidden ? "" : effigies[model].model.meshes[i].texture.c_str(); }
API void magic_skin(int model, int i, int texture, int alpha) { effigies[model].skins[i].image = {textures[texture], alpha != 0}; }
// meta: alvo, mundo, tomadas (distância, acerto, passos), imagens (textura, alfa) e modelos.
API void magic_clip(int skill, const uint8_t* data, int size, const int* q) {
    Clip c; c.skill = skill; c.target = *q++; c.world = *q++; c.bytes.assign(data, data + size); struct Row { int d, h, n; }; std::vector<Row> rows; for (int n = *q++; n--; q += 3) rows.push_back({q[0], q[1], q[2]}); for (int n = *q++; n--; q += 2) c.images.push_back({q[0] < 0 ? 0 : textures[q[0]], q[1] != 0}); for (int n = *q++; n--;) c.models.push_back(*q++);
    const uint8_t *b = c.bytes.data(), *p = b; for (auto& r : rows) { Take t{r.d, r.h, {}}; for (int s = 0; s < r.n; s++) { t.at.push_back((uint32_t)(p - b)); int n; p = U16(p, n); while (n--) p += SIZE[*p]; p = U16(p, n); p += n * 24; p = U16(p, n); p += n * 2; } c.takes.push_back(std::move(t)); }
    clips[skill] = std::move(c);
}
