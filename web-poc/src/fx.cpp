// Regras lidas de unpacked_main.exe (Season 22). Endereços em wiki/Main_EXE.md, seção "Efeitos de Lorencia".
#include "fx.h"
#include "gl_util.h"
#include "mu_math.h"
#include <algorithm>
#include <array>
#include <map>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <emscripten/emscripten.h>
#define API extern "C" EMSCRIPTEN_KEEPALIVE
using namespace mu; using world::terrain;

namespace fx {
std::vector<Boid> boids;
namespace {
constexpr int MAX_LIGHTS = 24, LEAVES = 200; // 200 folhas: 0x0132A114
constexpr float REACH = 2600;                 // emissores mais longe que isso do herói ficam parados. ESTIMADO
enum { FIRE, SMOKE, THICK };
struct Source { float pos[3], m[3][4]; int kind, light; }; // kind -1: só luz (90 lampião, 150 vela)
struct Particle { int kind, sub, life, frame; float pos[3], vel[3], gravity, scale, turn, light[3]; };
struct Leaf { bool live = false; float pos[3], from[3], vel[3], angle[3], turn[3], light; };
std::vector<Source> sources; std::vector<Particle> parts; std::vector<Leaf> leaves;
std::vector<float> lightPlace, lightColor; GLuint prog = 0, vao = 0, vbo = 0, texFire = 0, texSmoke = 0, texLeaf = 0; bool on = false; float rest = 0;
// Aura dos conjuntos completos: faíscas que sobem em espiral e fitas (CreateParticle 0x013A94A2 e CreateJoint 0x0132CF10 com Effect/Flare.jpg).
struct Point { float at[3], half, light; };
struct Spark { uint32_t owner; int life = 60; float height = 0, phase, rise, scale; };
struct Ribbon { uint32_t owner; int kind, life, tails; float from[3], height = 0, radius, rise, half, phase, sign = 1, light = 1; std::vector<Point> path; }; // kind 0: espiral em volta de quem veste; 1: onda que sobe parada
struct Owner { float at[3]; int seen; }; struct Eye { std::vector<Point> path; int seen; };
struct Glint { int tex; float pos[3], w, h, turn, rgb[3]; }; struct Loose { bool soft; GLuint tex; Glint g; }; std::vector<Loose> loose;
constexpr int SIZE[GLARES][2] = {{64, 64}, {128, 128}, {64, 128}, {16, 128}, {64, 64}, {64, 64}, {64, 64}, {64, 16}}; // as placas têm o tamanho da imagem vezes a escala
std::vector<Spark> sparks; std::vector<Ribbon> ribbons; std::map<uint32_t, Owner> owners; std::map<uint64_t, Eye> eyes; std::vector<Glint> glints; GLuint glare[GLARES] = {}; int steps = 0, auraTick = 0; float auraRest = 0;
struct Damage { int value; float pos[3], rgb[3], scale, rise = 10; float gone = -1; }; std::vector<Damage> damages; GLuint digits[3] = {}; float damageRest = 0; // font_damage, FontSC (vírgula) e font_miss
float glow52 = 1, glowHouse = 1;
int R(int n) { return std::rand() % n; }

void Emit(int type, const MapObject& o, std::initializer_list<std::array<float, 3>> at, int kind) {
    for (auto& a : at) { Source s; s.kind = kind; s.light = type; AngleMatrix(o.angle, s.m); for (int i = 0; i < 3; i++) s.pos[i] = o.pos[i] + s.m[i][0] * a[0] + s.m[i][1] * a[1] + s.m[i][2] * a[2]; sources.push_back(s); }
}
void Light(float x, float y, float range, float r, float g, float b) { for (float f : {x / 100, y / 100, range, 0.f}) lightPlace.push_back(f); for (float f : {r, g, b}) lightColor.push_back(f); }

// CreateFire, 0x01413272, e os casos de criação das partículas 32572 e 32602.
void Fire(const Source& s) {
    float p[3]; for (int i = 0; i < 3; i++) p[i] = s.pos[i] + R(16) - 8;
    if (s.kind == FIRE) { float l = (R(6) + 6) * .1f; Light(p[0], p[1], 4, l, l * .6f, l * .4f);
        if (R(2)) return;
        Particle q{}; q.kind = FIRE; q.sub = R(4); q.life = 24; q.turn = (float)R(360); q.light[0] = l; q.light[1] = l * .6f; q.light[2] = l * .4f; std::memcpy(q.pos, p, 12); q.scale = 1;
        float v = q.sub < 2 ? -(R(16) + 32) * .1f : -(R(32) - 16) * .1f; for (int i = 0; i < 3; i++) q.vel[i] = s.m[i][1] * v;
        if (q.sub == 0) q.scale = (R(64) + 128) * .01f; else if (q.sub == 1) q.scale = (R(4) + 10) * .01f;
        parts.push_back(q); return; }
    if (R(2)) return;
    Particle q{}; q.kind = s.kind; q.turn = (float)R(360); std::memcpy(q.pos, p, 12); q.light[0] = q.light[1] = q.light[2] = 1;
    if (s.kind == SMOKE) { q.life = 16; q.scale = (R(32) + 48) * .01f; } else { q.life = 50; q.scale = (R(64) + 64) * .01f; q.gravity = (R(32) + 60) * .1f; }
    parts.push_back(q);
}
// MoveParticles, 0x01425058 (fogo), 0x0143026A e 0x01431EA9 (fumaça).
void Move(Particle& q) {
    for (int i = 0; i < 3; i++) q.pos[i] += q.vel[i];
    if (q.kind == FIRE) { q.gravity += .004f; q.frame = (23 - q.life) / 6; q.pos[2] += q.gravity * 10; if (q.sub == 0) q.scale -= .04f; else { q.scale += q.gravity; for (float& v : q.vel) v *= .98f; } }
    else if (q.kind == SMOKE) { float l = q.life / 8.f; for (float& c : q.light) c = l; q.gravity += .2f; q.pos[2] += q.gravity; q.scale += .05f; }
    else { float l = q.life / 50.f; for (float& c : q.light) c = l; q.gravity -= .1f; q.pos[0] -= q.gravity * .2f; q.pos[2] += q.gravity; q.scale -= .01f; }
    q.life--;
}

// MoveJoint, 0x0136E5B3 (espiral) e 0x013735BA (onda), e MoveParticles do tipo 32632.
void MoveAura() {
    for (auto& s : sparks) { s.life--; s.height += s.rise; s.scale -= .002f; }
    std::erase_if(sparks, [](auto& s) { return s.life <= 0; });
    for (auto& r : ribbons) {
        Point p; p.half = r.half; p.light = 1;
        if (r.kind == 0) { const Owner& o = owners[r.owner]; const float a = (r.life * (r.sign ? 2 : 1) + r.phase) * .1f * (r.sign ? r.sign : 1); p.at[0] = o.at[0] + std::cos(a) * r.radius; p.at[1] = o.at[1] - std::sin(a) * r.radius; p.at[2] = o.at[2] + (r.height += r.rise); if (r.sign) { r.radius += .1f; r.half += .1f; } }
        else { p.at[0] = r.from[0] + std::sin(r.life / 2.5f) * r.radius; p.at[1] = r.from[1]; p.at[2] = r.from[2] + (r.height += r.rise); r.rise -= .1f; r.radius -= .1f; if (r.life < 15) r.light /= 1.2f; }
        r.path.insert(r.path.begin(), p); if ((int)r.path.size() > r.tails) r.path.pop_back(); r.life--;
    }
    std::erase_if(ribbons, [](auto& r) { return r.life < 0; });
    for (auto i = owners.begin(); i != owners.end();) i = auraTick - i->second.seen > 120 ? owners.erase(i) : std::next(i);
    for (auto i = eyes.begin(); i != eyes.end();) i = auraTick - i->second.seen > 10 ? eyes.erase(i) : std::next(i);
}

// Folhas de Lorencia, 0x0132B3F1 (criação) e 0x0132C6CE (movimento).
void Leaves(const float* hero) {
    for (auto& f : leaves) {
        if (!f.live) {
            f.live = true; f.light = 1; const float at[] = {hero[0] + R(1600) - 800, hero[1] + R(1400) - 500, hero[2] + R(300) + 50};
            for (int i = 0; i < 3; i++) { f.pos[i] = f.from[i] = at[i]; f.angle[i] = 0; f.turn[i] = (R(16) - 8) * .1f; f.vel[i] = (R(32) - 16) * .1f; } f.vel[0] = -(R(64) + 64) * .1f; continue;
        }
        float ground = terrain.HeightAt(f.pos[0], f.pos[1]);
        if (f.pos[2] <= ground) { f.pos[2] = ground; f.light -= .05f; if (f.light <= 0) f.live = false; continue; }
        float d = 0; for (int i = 0; i < 3; i++) { f.vel[i] += (R(16) - 8) * .1f; f.pos[i] += f.vel[i]; f.turn[i] += (R(8) - 4) * .02f; f.angle[i] += f.turn[i]; d += (f.pos[i] - f.from[i]) * (f.pos[i] - f.from[i]); }
        if (d >= 200000) f.live = false;
    }
}

float Toward(float from, float to, float step) { float d = std::fmod(to - from + 540, 360.f) - 180; return from + std::clamp(d, -step, step); }
// MoveBoid, 0x0107E42A: cada um gira para onde o bando vai, e se afasta de quem está a menos de 80.
void Flock(Boid& b, const float* before, int bird, float step) {
    float tx = 0, ty = 0; int n = 0;
    for (size_t j = 0; j < boids.size(); j++) { Boid& o = boids[j]; if (&o == &b || !o.live || o.bird != bird) continue;
        float dx = o.pos[0] - b.pos[0], dy = o.pos[1] - b.pos[1], d = std::sqrt(dx * dx + dy * dy); if (d >= 400) continue;
        float fx = o.pos[0] - before[j * 2], fy = o.pos[1] - before[j * 2 + 1]; if (d < 80) { fx -= dx; fy -= dy; } else { fx += dx; fy += dy; }
        float l = std::sqrt(fx * fx + fy * fy); if (l > 0) { tx += fx / l; ty += fy / l; } n++; }
    if (n) b.angle = Toward(b.angle, std::atan2(ty / n, tx / n) * 57.2957795f + 90, step);
}
int Cell(const float* p) { return std::clamp((int)(p[1] / 100), 0, 255) * MAP + std::clamp((int)(p[0] / 100), 0, 255); }

// Pássaros 0x00A0A990 e 0x00A0E781; peixes 0x00A0BF80 e 0x00A0CF78.
// mode dos que voam: 0 pássaro ou corvo, 1 morcego (0x00A0E483), 2 borboleta (0x00A0E55D). Dos que andam: 0 peixe do mapa 0, 1 rato, 2 inseto do mapa 6, 3 peixe de Atlans.
bool Home(const Boid& b) { const int i = Cell(b.pos), a = terrain.wall[i]; return b.mode == 0 ? terrain.layer1[i] == 5 : b.mode == 3 ? a == 0 || a == 2 : a < 8; }
void Animals(const float* hero, int standing) {
    static float before[64]; for (size_t i = 0; i < boids.size(); i++) { before[i * 2] = boids[i].pos[0]; before[i * 2 + 1] = boids[i].pos[1]; }
    static float last[64]; // posição de dois passos atrás, para saber o rumo de cada um
    for (size_t i = 0; i < boids.size(); i++) { Boid& b = boids[i];
        if (!b.live) {
            b.pos[0] = hero[0] + R(1024) - 512; b.pos[1] = hero[1] + R(1024) - 512; b.angle = 0; b.ai = b.blocked = 0;
            if (b.bird) { b.live = true; b.scale = .8f; b.speed = 1; b.pos[2] = terrain.HeightAt(b.pos[0], b.pos[1]) + R(200) + 150; }
            else if (Home(b)) { b.live = true; b.scale = (R(4) + 4) * .1f; b.speed = .6f / b.scale; b.timer = R(128); b.pos[2] = terrain.HeightAt(b.pos[0], b.pos[1]);
                if (b.mode == 3) { const bool deep = hero[1] * .01f >= 128; b.kind = deep ? 6 + R(2) : 2 + R(4); b.scale = (R(2) + 8) * .1f; b.speed = (deep ? .5f : 1) / b.scale; b.pos[2] += R(150) + 50; } } // 0x00A0C81C
            last[i * 2] = b.pos[0]; last[i * 2 + 1] = b.pos[1]; continue;
        }
        b.anim += b.bird ? (b.ai == 2 ? .25f : 1) : b.speed * .5f; // ritmo do pássaro ESTIMADO; o do peixe é metade da velocidade
        const float dx = b.pos[0] - hero[0], dy = b.pos[1] - hero[1], range = std::sqrt(dx * dx + dy * dy);
        if (b.bird && b.mode) {
            const float h = terrain.HeightAt(b.pos[0], b.pos[1]);
            if (b.mode == 1) { b.pos[2] = h - std::sin(b.climb) * 150 + 350; b.climb += .2f; Flock(b, last, 1, 13); }
            else { if (!R(32)) { b.angle = (float)R(360); b.climb = (float)(R(15) - 7); } b.climb += (R(15) - 7) * .2f; if (b.pos[2] < h + 50) b.climb = b.climb * .8f + 1; if (b.pos[2] > h + 300) b.climb = b.climb * .8f - 1; b.pos[2] += b.climb; if (!R(4)) Flock(b, last, 1, 13); }
            const float a = (b.angle - 90) * .0174532925f, v = b.mode == 2 ? .3f : 1; b.pos[0] += std::cos(a) * 25 * v; b.pos[1] += std::sin(a) * 25 * v; if (range > 600 + 900) b.live = false;
        } else if (b.bird) {
            if (b.ai == 0) { b.speed = 1; if (standing >= 25 * 3 && range >= 200 && range <= 400) b.ai = 1; // o herói parado chama os pássaros para o chão; o tempo é ESTIMADO
                b.pos[2] += R(16) - 8; float h = terrain.HeightAt(b.pos[0], b.pos[1]); b.pos[2] = std::clamp(b.pos[2], h + 100, h + 600); }
            else if (b.ai == 1) { b.pos[2] -= 20; float h = terrain.HeightAt(b.pos[0], b.pos[1]); if (b.pos[2] < h) { b.pos[2] = h; b.ai = 2; } }
            else if (b.ai == 2 && (standing == 0 || !R(256))) { b.ai = 3; b.speed = 1.1f; b.pos[2] += 20; }
            else if (b.ai == 3) { b.pos[2] += 20 + R(16) - 8; b.speed -= .005f; if (b.speed <= 1) b.ai = 0; }
            if (b.ai == 2) continue;
            Flock(b, last, 1, 13); float a = (b.angle - 90) * .0174532925f; b.pos[0] += std::cos(a) * 25 * b.speed; b.pos[1] += std::sin(a) * 25 * b.speed;
            if (range > 600 + 900) b.live = false; // longe da tela
        } else {
            Flock(b, last, 0, 13); float a = (b.angle - 90) * .0174532925f, v = (R(4) + 6) * b.speed; const float z = b.pos[2]; b.pos[0] += std::cos(a) * v; b.pos[1] += std::sin(a) * v; b.pos[2] = b.mode == 3 ? z : terrain.HeightAt(b.pos[0], b.pos[1]);
            if (b.mode == 3 ? terrain.wall[Cell(b.pos)] == 1 || terrain.wall[Cell(b.pos)] >= 8 : b.mode != 2 && !Home(b)) { b.angle = std::fmod(b.angle + 180, 360.f); b.pos[0] -= std::cos(a) * 3 * v; b.pos[1] -= std::sin(a) * 3 * v; if (++b.blocked >= 2) b.live = false; } else if (b.blocked > 0) b.blocked--;
            if (range >= 1500) b.live = false;
        }
    }
    std::memcpy(last, before, sizeof last);
}
const char* VS = R"(#version 300 es
precision highp float; layout(location=0) in vec3 p; layout(location=1) in vec2 t; layout(location=2) in vec3 c; uniform mat4 pv; out vec2 uv; out vec3 col; void main(){ uv=t; col=c; gl_Position=pv*vec4(p,1.); })";
const char* FS = R"(#version 300 es
precision highp float; in vec2 uv; in vec3 col; uniform sampler2D tex; uniform float cut, alpha; out vec4 o; void main(){ vec4 c=texture(tex,uv); if(c.a<cut) discard; o=vec4(c.rgb*col,alpha*c.a); })";
std::vector<float> buf;
void Quad(const float (*c)[3], const float* uv, const float* rgb) { for (int k : {0, 1, 2, 0, 2, 3}) { for (int i = 0; i < 3; i++) buf.push_back(c[k][i]); buf.push_back(uv[(k == 1 || k == 2) ? 2 : 0]); buf.push_back(uv[k > 1 ? 1 : 3]); for (int i = 0; i < 3; i++) buf.push_back(rgb[i]); } }
std::map<GLuint, std::vector<float>> paints, softs; std::vector<std::array<float, 6>> lamps, sceneLamps;
void Flush(GLuint tex) { if (buf.empty()) return; glBufferData(GL_ARRAY_BUFFER, buf.size() * 4, buf.data(), GL_STREAM_DRAW); glBindTexture(GL_TEXTURE_2D, tex); glDrawArrays(GL_TRIANGLES, 0, (int)buf.size() / 8); statDraws++; statTris += (int)buf.size() / 24; buf.clear(); }
void Card(const Glint& g, const float* right, const float* up) {
    const float a = g.turn * .0174532925f, s = std::sin(a), k = std::cos(a), uv[] = {0, 0, 1, 1}, q[4][2] = {{-g.w, -g.h}, {g.w, -g.h}, {g.w, g.h}, {-g.w, g.h}}; float c[4][3];
    for (int n = 0; n < 4; n++) { const float x = q[n][0] * k - q[n][1] * s, y = q[n][0] * s + q[n][1] * k; for (int i = 0; i < 3; i++) c[n][i] = g.pos[i] + right[i] * x + up[i] * y; } Quad(c, uv, g.rgb);
}
// Fita: duas tiras cruzadas, uma deitada e outra em pé, 0x01380200.
void Strip(const std::vector<Point>& p, int tails, float r, float g, float b) {
    const int n = (int)p.size() - 1; for (int j = 0; j < n; j++) for (int side = 0; side < 2; side++) { const Point &o = p[j], &q = p[j + 1]; float c[4][3]; const float uv[] = {(n - j) / (tails - 1.f), 0, (n - j - 1) / (tails - 1.f), 1}, rgb[] = {r, g, b};
        for (int i = 0; i < 3; i++) { const float h = i == (side ? 2 : 0) ? o.half : 0, k = h ? q.half : 0; c[0][i] = o.at[i] - h; c[1][i] = q.at[i] - k; c[2][i] = q.at[i] + k; c[3][i] = o.at[i] + h; } Quad(c, uv, rgb); }
}
} // namespace

void Sprite(int tex, const float* pos, float scale, float r, float g, float b, float turn) { if (glare[tex]) glints.push_back({tex, {pos[0], pos[1], pos[2]}, SIZE[tex][0] * scale / 2, SIZE[tex][1] * scale / 2, turn, {r, g, b}}); }
// Aura do conjunto completo de +10 a +15: 0x011553A0. Uma chamada por quadro; cria conforme os passos dados.
void Aura(uint32_t owner, int level, const float* at) {
    Owner& o = owners[owner]; std::memcpy(o.at, at, 12); o.seen = auraTick; if (!glare[FLARE] || ribbons.size() > 600) return;
    for (int s = 0; s < steps; s++) {
        const int t = auraTick - s; auto spark = [&] { Spark q; q.owner = owner; q.phase = (float)R(360); q.rise = (R(150) + 100) * .01f; q.scale = .19f + R(6) * .01f; sparks.push_back(q); };
        auto turn = [&](float sign) { Ribbon r; r.owner = owner; r.kind = 0; r.life = 50; r.tails = 20; r.radius = 40; r.rise = (R(250) + 200) * .011f; r.half = 10; r.phase = (float)(R(500) - 250); r.sign = sign; ribbons.push_back(r); };
        if (level < 12) { if (R(20)) continue; if (level == 11 && !R(8)) { turn(0); Ribbon& r = ribbons.back(); r.life = 100; r.half = 5; r.rise = R(150) * .01f; } else spark(); continue; }
        if (t % 6 == 0) { turn(1); turn(-1); } if (level == 12) { if (t % 6 && t % 3 == 0) spark(); continue; }
        if (t % 4 == 0) { spark(); Ribbon r; r.owner = owner; r.kind = 1; r.life = 40; r.tails = 16; r.radius = 15; r.rise = 10; r.half = 10; const float a = (float)R(360), b = (float)R(360); r.from[0] = at[0] + std::cos(a) * 40; r.from[1] = at[1] - std::sin(b) * 40; r.from[2] = at[2]; ribbons.push_back(r); }
    }
}
// Rastro azul dos olhos do conjunto +15: Effect/JointLaser01, 8 pontos, largura 6.
void Trail(uint32_t owner, int side, const float* at) { Eye& e = eyes[(uint64_t)owner << 1 | side]; e.seen = auraTick; if (!steps && !e.path.empty()) return; e.path.insert(e.path.begin(), Point{{at[0], at[1], at[2]}, 3, 1}); if (e.path.size() > 8) e.path.pop_back(); }

void Motes::Make(const float* at, float angle, const float (*box)[3], const float* spot) {
    Mote q; const float a = angle * .0174532925f, ahead[2] = {std::sin(a), -std::cos(a)}; for (int i = 0; i < 3; i++) { q.pos[i] = spot ? spot[i] : fixed ? 0 : at[i]; q.rgb[i] = rgb[i] == -1 ? R(101) / 100.f : rgb[i]; } if (!spot && !fixed) q.pos[2] += (box[0][2] + box[1][2]) / 2; q.scale = q.top = scale;
    auto live = [&](int n) { q.life = q.total = n; }; auto near_ = [&] { for (float& v : q.pos) v += R(70) - 35; }; auto within = [&](float x, float z) { for (int i = 0; i < 3; i++) if (const int n = (int)((box[1][i] - box[0][i]) * (i < 2 ? x : z))) q.pos[i] += R(std::abs(n)) - std::abs(n) / 2; };
    auto burst = [&](float k) { float d = 0; for (float& v : q.vel) { v = R(200) - 100.f; d += v * v; } d = d > 0 ? k / std::sqrt(d) : 0; for (float& v : q.vel) v *= d; q.scale = q.top = scale + R(5) / 20.f - .1f; q.light = 1; };
    const float tenth = scale / 10; switch (type) {
        case 0: case 2: case 3: live(R(15) + 15); q.turn = (float)R(180); q.top -= tenth * R(7); near_(); break;
        case 1: live(5); q.turn = (float)R(180); q.top -= tenth * R(9); within(.7f, .7f); break;
        case 4: if (!R(2)) return; live(25); q.turn = R(11) - 5.f; burst(2); break;
        case 5: if (!R(2)) return; live(45); q.turn = (float)R(180); burst(.8f); break;
        case 6: live(30); q.turn = (float)R(180); q.top -= tenth * R(9); within(.25f, .8f); break;
        case 7: live(40); q.turn = (float)R(180); q.top -= scale / 20 * R(19); within(.3f, .3f); break;
        case 8: case 9: case 12: live(R(20) + 20); q.top -= tenth * R(9); within(.5f, .5f); break;
        case 10: live(R(15) + 15); q.turn = (float)R(180); q.top -= tenth * R(7); near_(); q.spin = R(20) - 10.f; break;
        case 11: live(5); q.turn = (float)R(180); q.top -= tenth * R(9); within(1.2f, 1.2f); break;
        case 13: q.total = 100; q.life = 10; q.light = .5f; q.turn = (float)R(180); q.pos[0] += R(7) - 7.f; q.pos[1] += R(7) - 7.f; q.pos[2] += 0; break;
        case 14: live(14); q.turn = (float)R(360); q.scale = q.top = scale + R(10) * .015f; q.pos[0] += (R(101) - 50) * .1f + ahead[0] * 40; q.pos[1] += (R(101) - 50) * .1f + ahead[1] * 40; q.pos[2] += (R(101) - 50) * .05f - 40; q.vel[0] = (R(101) - 50) * .03f; q.vel[1] = R(101) * .01f + 7; break;
        default: return;
    }
    list.push_back(q);
}
void Motes::Step(const float* at, float angle, const float (*box)[3]) {
    if (!tex) return; const float a = angle * .0174532925f, s = std::sin(a), k = std::cos(a);
    for (auto& q : list) {
        // MovePosition, 0x0107DF8F: a velocidade vale no rumo do bicho, para todos os tipos.
        q.pos[0] += q.vel[0] * k - q.vel[1] * s; q.pos[1] += q.vel[0] * s + q.vel[1] * k; q.pos[2] += q.vel[2];
        const int half = q.total / 2; const float f = q.life > half ? (float)(q.total - q.life) / (q.total - half) : (float)q.life / (q.total - half); auto swell = [&] { q.light = f * .9f + .1f; q.scale = (f * .5f + .5f) * q.top; }; auto grow = [&](float low, float k) { q.light = f * k + low; };
        auto drift = [&](float xy, float z, int mid) { grow(.1f, 1); q.scale += (q.life > half ? .1f : -.1f) * q.top; q.vel[0] += (R(20) - 10) * xy; q.vel[1] += (R(20) - 10) * xy; q.vel[2] += (R(20) - mid) * z; for (int i = 0; i < 3; i++) q.pos[i] += q.vel[i]; q.turn += R(16); };
        switch (type) {
            case 0: case 1: case 11: swell(); break;
            case 2: swell(); q.pos[2] -= 1; break;
            case 3: swell(); q.pos[2] += 1; break;
            case 4: q.turn *= 1.15f; swell(); break;
            case 5: for (float& c : q.rgb) c /= 1.05f; q.scale += .025f; q.light -= .001f; break;
            case 6: grow(.1f, .9f); q.scale += .025f; q.pos[2] += 2; break;
            case 7: grow(.05f, .9f); q.scale += .025f; q.pos[2] += 2; break;
            case 8: drift(.04f, .015f, 5); break;
            case 9: drift(.03f, .03f, 10); break;
            case 10: swell(); q.turn += q.spin; break;
            case 12: drift(.02f, .018f, 5); q.pos[0] -= 2 * s; q.pos[1] += 2 * k; break;
            case 13: { const float left = 100.f * q.life / q.total; q.light -= left * .00001f + R(5) * .005f; q.pos[2] += 2; const float n = (R(7) - 3) * .01f; q.pos[0] += n; q.pos[1] += n; q.scale -= left > 70 ? R(5) * .002f + .01f : R(5) * .001f + .003f; break; }
            case 14: q.scale = (2 - (float)q.life / q.total) * q.top; q.light = std::sin((float)q.life / q.total * 3.141592f); break;
        }
        q.life--;
    }
    std::erase_if(list, [](auto& q) { return q.life <= 0 || q.light <= 0; });
    // Quem nasce: 0x006E8E4D. O tipo 7 só quando todas acabaram; o 13, em sete pontos do corpo com relógios próprios.
    if (type == 7) { if (list.empty() && count != 255) for (int i = 0; i < count; i++) Make(at, angle, box, nullptr); return; }
    if (type == 13) {
        const uint64_t now = (uint64_t)emscripten_get_now(); auto put = [&](float x, float y, float z) { const float p[3] = {x, y, z}; Make(at, angle, box, p); }; int t = (int)(now % 3100);
        if (t < 1300) put(13, 25, R(16) + 5.f); else if (t > 1400 && t < 2825) put(23, 18, R(16) - 5.f); t = (int)(now % 3250);
        if (t < 830) put(20, -30, R(15) - 5.f); else if (t > 1010 && t < 1840) put(-24, -27, R(13) + 5.f); else if (t > 2170 && t < 2860) put(24, -15, R(10) - 13.f); t = (int)(now % 2450);
        if (t < 1008) put(-15, 30, R(10) - 5.f); else if (t > 1210 && t < 2180) put(-24, 8, R(8) - 5.f); return;
    }
    if (count == 255 || (int)list.size() < count) Make(at, angle, box, nullptr);
}
void Motes::Draw(const float* at, float angle, const float (*box)[3]) const {
    const float a = angle * .0174532925f, s = std::sin(a), k = std::cos(a);
    for (auto& q : list) { Glint g{0, {q.pos[0], q.pos[1], q.pos[2]}, w * q.scale / 2, h * q.scale / 2, q.turn, {q.rgb[0] * q.light, q.rgb[1] * q.light, q.rgb[2] * q.light}};
        if (fixed) { float p[3]; for (int i = 0; i < 3; i++) p[i] = q.pos[i] + (box[0][i] + box[1][i]) / 2; g.pos[0] = at[0] + p[0] * k - p[1] * s; g.pos[1] = at[1] + p[0] * s + p[1] * k; g.pos[2] = at[2] + p[2]; }
        loose.push_back({soft, tex, g}); }
}
// Os dois brilhos por passo gravados do cliente (CreateParticle, 0x0148E133): 5 passos o raio, 7 o clarão; cor vezes força e largura vezes tamanho.
void Trail2::Draw(const float* root, float dt) {
    static const float LIGHT[2][7] = {{.1f, .4f, .7f, .7f, .4f}, {.1f, .325f, .55f, .775f, .775f, .55f, .325f}}, SIZE_[2][7] = {{.7f, .9333f, 1.1667f, 1.1667f, .9333f}, {1.225f, 1.53125f, 1.8375f, 2.14375f, 2.14375f, 1.8375f, 1.53125f}};
    rest = std::min(rest + dt * 25, 5.f); for (; rest >= 1; rest -= 1) { for (auto& d : dots) d.age++; std::erase_if(dots, [](auto& d) { return d.age > 6; }); dots.push_back({{root[0], root[1], root[2]}, {(float)R(360), (float)R(360)}, 0, R(2)}); }
    for (auto& d : dots) for (int n = 0; n < 2; n++) if (n || d.age < 5) { const int t = n ? 2 : d.side; const float l = LIGHT[n][d.age], h = size[t] * SIZE_[n][d.age] / 2; loose.push_back({false, tex[t], {0, {d.at[0], d.at[1], d.at[2]}, h, h, d.turn[n], {rgb[n][0] * l, rgb[n][1] * l, rgb[n][2] * l}}}); }
}
void Paint(unsigned tex, const float (*c)[3], const float* uv, const float* rgb) { auto& p = paints[tex]; std::swap(buf, p); Quad(c, uv, rgb); std::swap(buf, p); }
void SceneLights(std::vector<std::array<float, 6>> l) { sceneLamps = std::move(l); }
void Lamp(float x, float y, float range, float r, float g, float b) { if (lamps.size() < 12) lamps.push_back({x, y, range, r, g, b}); }

bool Init() {
    prog = Program(VS, FS); glGenVertexArrays(1, &vao); glBindVertexArray(vao); glGenBuffers(1, &vbo); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    const int n[] = {3, 2, 3}, at[] = {0, 12, 20}; for (int i = 0; i < 3; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, n[i], GL_FLOAT, 0, 32, (void*)(intptr_t)at[i]); } glBindVertexArray(0); return prog;
}
void Reset() { on = false; rest = 0; sources.clear(); parts.clear(); leaves.clear(); boids.clear(); lightPlace.clear(); lightColor.clear(); glow52 = glowHouse = 1; }
int Particles() { return (int)parts.size(); }
float Glow(int type) { return type == 52 ? glow52 : type == 117 || type == 122 ? glowHouse : 1; }
int Lights(const float** p, const float** c) { *p = lightPlace.data(); *c = lightColor.data(); return (int)lightPlace.size() / 4; }

// 0x00FE6481 (chamada), 0x00745277 e 0x0148F989 (criação, 140 acima), 0x0148FE1E (cor) e 0x014902A4 (tamanho).
void Number(const float* ground, int value, int type, bool mine) {
    static const float C[4][3] = {{1, .6f, 0}, {0, 1, 1}, {0, 1, .6f}, {0, .6f, 1}}; Damage d; d.value = type < 0 ? -1 : value; d.scale = type >= 1 && type <= 3 ? 50 : 15; for (int i = 0; i < 3; i++) d.pos[i] = ground[i]; d.pos[2] += 140;
    for (int i = 0; i < 3; i++) d.rgb[i] = type < 0 ? (mine ? 1 : .5f) : type == 0 && mine ? (i == 0) : C[std::min(type, 3)][i]; if (damages.size() < 1000) damages.push_back(d);
}
// Joias da mineração: laranja, sobe 80 começando em 15 por passo e dividindo por 1,15.
void Jewels(const float* ground, int value) { Damage d; d.value = value; d.scale = 15; for (int i = 0; i < 3; i++) d.pos[i] = ground[i]; d.pos[2] += 140; d.rgb[0] = 1; d.rgb[1] = .8f; d.rgb[2] = 0; d.rise = 15; d.gone = 0; damages.push_back(d); }
// Dano elemental: menor, 30 ao lado do comum e com a cor do elemento (1 a 5), do golpe excelente (6) ou do crítico (7). 0x01490326 e 0x00745CBD.
void Elemental(const float* ground, int value, int type) {
    static const float C[7][3] = {{1, 0, 0}, {0, 0, 1}, {1, 1, 0}, {.08f, .55f, .08f}, {.19f, .24f, .55f}, {1, 1, 1}, {.5f, .5f, .5f}}; if (value <= 0 || type < 1 || type > 7 || damages.size() >= 1000) return;
    Damage d; d.value = value; d.scale = 15; for (int i = 0; i < 3; i++) { d.pos[i] = ground[i] + (i < 2 ? 30 : 140); d.rgb[i] = C[type - 1][i]; } damages.push_back(d);
}
void Step(float dt, const float* hero, int standing) {
    // Sobe 10 por quadro, perdendo 0,3; some quando para. O número grande encolhe 5 por quadro até 15: 0x0148FB7B.
    damageRest = std::min(damageRest + dt * 25, 5.f); for (; damageRest >= 1; damageRest -= 1) { for (auto& d : damages) { if (d.gone >= 0) { d.pos[2] += d.rise; d.gone += d.rise; d.rise = d.gone >= 80 ? 0 : std::max(1.f, d.rise / 1.15f); continue; } d.pos[2] += d.rise; d.rise -= .3f; if (d.value >= 0) d.scale = std::max(15.f, d.scale - 5); } std::erase_if(damages, [](auto& d) { return d.rise <= 0; }); }
    glints.clear(); steps = 0; auraRest = std::min(auraRest + dt * 25, 5.f); for (; auraRest >= 1; auraRest -= 1) { steps++; auraTick++; MoveAura(); }
    rest = std::min(rest + dt * 25, 5.f);
    for (; rest >= 1; rest -= 1) {
        lightPlace.clear(); lightColor.clear(); glow52 = (R(6) + 4) * .1f; glowHouse = (R(4) + 4) * .1f;
        for (auto& l : lamps) Light(l[0], l[1], l[2], l[3], l[4], l[5]); lamps.clear();
        if (!on) { for (auto& l : sceneLamps) if (lightPlace.size() < MAX_LIGHTS * 4) Light(l[0], l[1], l[2], l[3], l[4], l[5]); if (standing >= 0 && !boids.empty()) Animals(hero, standing); continue; }
        for (auto& q : parts) Move(q); std::erase_if(parts, [](auto& q) { return q.life <= 0 || q.scale <= 0; });
        // Os mais próximos primeiro, para o limite de luzes nunca apagar um fogo ao lado do herói.
        auto far = [&](const Source& s) { return (s.pos[0] - hero[0]) * (s.pos[0] - hero[0]) + (s.pos[1] - hero[1]) * (s.pos[1] - hero[1]); };
        std::sort(sources.begin(), sources.end(), [&](auto& a, auto& b) { return far(a) < far(b); });
        for (auto& s : sources) { if (far(s) > REACH * REACH) break;
            if (s.kind >= 0) Fire(s); else if (s.light == 90) { float l = (R(4) + 6) * .1f; Light(s.pos[0], s.pos[1], 3, l, l * .8f, l * .6f); } else { float l = (R(4) + 3) * .1f; Light(s.pos[0], s.pos[1], 3, l, l * .6f, l * .2f); } }
        for (auto& l : sceneLamps) Light(l[0], l[1], l[2], l[3], l[4], l[5]);
        if (lightPlace.size() > MAX_LIGHTS * 4) { lightPlace.resize(MAX_LIGHTS * 4); lightColor.resize(MAX_LIGHTS * 3); }
        if (standing >= 0) { Leaves(hero); Animals(hero, standing); }
    }
}

void Draw(const world::View& v, const float* right, const float* up) {
    if (!on && glints.empty() && sparks.empty() && ribbons.empty() && eyes.empty() && damages.empty() && paints.empty() && loose.empty()) return; glUseProgram(prog); glUniformMatrix4fv(glGetUniformLocation(prog, "pv"), 1, 0, v.pv); GLint cut = glGetUniformLocation(prog, "cut"); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo); glDepthMask(0); glDisable(GL_CULL_FACE);
    // Folhas: placas de 3x3 no chão da própria folha, 0x0132AA4C.
    glUniform1f(cut, .25f); for (auto& f : leaves) if (f.live) { float m[3][4], c[4][3]; AngleMatrix(f.angle, m); const float q[4][2] = {{-3, -3}, {3, -3}, {3, 3}, {-3, 3}}, uv[] = {0, 0, 1, 1}, rgb[] = {f.light, f.light, f.light};
        for (int k = 0; k < 4; k++) for (int i = 0; i < 3; i++) c[k][i] = f.pos[i] + m[i][0] * q[k][0] + m[i][1] * q[k][1]; Quad(c, uv, rgb); }
    Flush(texLeaf);
    glUniform1f(cut, 0); glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE);
    for (int pass = 0; pass < 2; pass++) { for (auto& q : parts) { if ((q.kind == FIRE) != (pass == 0)) continue;
        // Fire01 tem quatro quadros de 64x64 lado a lado: 0x0138F3D5.
        const float h = 32 * q.scale, a = q.turn * .0174532925f, s = std::sin(a) * h, k = std::cos(a) * h, u = q.kind == FIRE ? (q.frame % 4) * .25f : 0, uv[] = {u, 0, u + (q.kind == FIRE ? .25f : 1), 1}; float c[4][3];
        const float at[4][2] = {{-k + s, -s - k}, {k + s, s - k}, {k - s, s + k}, {-k - s, -s + k}}; for (int n = 0; n < 4; n++) for (int i = 0; i < 3; i++) c[n][i] = q.pos[i] + right[i] * at[n][0] + up[i] * at[n][1];
        Quad(c, uv, q.light); }
        Flush(pass ? texSmoke : texFire); }
    for (auto& s : sparks) { const Owner& o = owners[s.owner]; const float a = (s.life + s.phase) * .1f, l = s.life < 20 ? std::pow(1.1f, (float)(s.life - 20)) : 1, h = 32 * s.scale; Card({FLARE, {o.at[0] + std::cos(a) * 40, o.at[1] - std::sin(a) * 40, o.at[2] + s.height}, h, h, 0, {l, l, l}}, right, up); }
    Flush(glare[FLARE]);
    for (int t = 0; t < GLARES; t++) { for (auto& g : glints) if (g.tex == t) Card(g, right, up); if (t == LASER) for (auto& [k, e] : eyes) Strip(e.path, 8, .09f, .09f, .8f); Flush(glare[t]); }
    for (auto& l : loose) { auto& p = (l.soft ? softs : paints)[l.tex]; std::swap(buf, p); Card(l.g, right, up); std::swap(buf, p); } loose.clear();
    for (auto& [t, p] : paints) { std::swap(buf, p); Flush(t); } paints.clear();
    if (!softs.empty()) { glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); for (auto& [t, p] : softs) { std::swap(buf, p); Flush(t); } softs.clear(); }
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_COLOR); for (auto& r : ribbons) Strip(r.path, r.tails, r.light, r.light, r.light); Flush(glare[FLARE]); // 0x0165BC55
    // Números de dano: RenderNumber, 0x0165DF28. Cada algarismo é uma placa de 1 x 1,5; o seguinte fica meio tamanho adiante em X e em Y, que na câmera do jogo é para a direita. Sem teste de profundidade.
    if (!damages.empty()) {
        glDisable(GL_DEPTH_TEST); GLint fade = glGetUniformLocation(prog, "alpha");
        for (auto& d : damages) {
            const float s = d.scale, a = std::min(1.f, d.rise * .4f); glUniform1f(fade, a); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            auto card = [&](const float* at, float w, float h, float u0, float u1) { const float q[4][2] = {{-w, -h}, {w, -h}, {w, h}, {-w, h}}, uv[] = {u0, 0, u1, 1}; float c[4][3]; for (int n = 0; n < 4; n++) for (int i = 0; i < 3; i++) c[n][i] = at[i] + right[i] * q[n][0] / 2 + up[i] * q[n][1] / 2; Quad(c, uv, d.rgb); };
            float at[3] = {d.pos[0], d.pos[1], d.pos[2]}; if (d.value < 0) { card(at, s * 3.4f, s * 1.7f, 0, 1); Flush(digits[2]); continue; }
            std::string t = std::to_string(d.value); for (int i = (int)t.size() - 3; i > 0; i -= 3) t.insert(i, ",");
            at[0] -= t.size() * 5 + t.size() * s * .125f; at[1] -= t.size() * s * .125f; std::vector<std::array<float, 3>> commas;
            for (char ch : t) if (ch == ',') { at[0] -= s * .025f; at[1] -= s * .025f; commas.push_back({at[0], at[1], at[2]}); at[0] += s * .35f; at[1] += s * .35f; } else { card(at, s, s * 1.5f, (ch - '0') / 11.f, (ch - '0' + 1) / 11.f); at[0] += s * .5f; at[1] += s * .5f; }
            Flush(digits[0]); for (auto& c : commas) card(c.data(), s * .375f, s * 1.5f, 0, 1); Flush(digits[1]);
        }
        glUniform1f(fade, 1); glEnable(GL_DEPTH_TEST);
    }
    glDisable(GL_BLEND); glDepthMask(1);
}
} // namespace fx

using namespace fx;
// Liga os efeitos do mapa 1 com as texturas de fogo, fumaça e folha. Posições: 0x0160E265 a 0x0160E5AB.
API void fx_start(int fire, int smoke, int leaf) {
    Reset(); texFire = textures[fire]; texSmoke = textures[smoke]; texLeaf = textures[leaf]; leaves.resize(LEAVES); boids.resize(8); for (int i = 0; i < 5; i++) boids[i].bird = boids[i].kind = 1; // até 5 pássaros e 3 peixes: 0x00A0BF6C
    for (auto& o : terrain.objects) switch (o.type) {
        case 50: Emit(50, o, {{0, 0, 200}}, FIRE); break; case 51: Emit(51, o, {{0, -30, 60}}, FIRE); break; case 52: Emit(52, o, {{0, 0, 60}}, FIRE); break;
        case 55: Emit(55, o, {{-150, -150, 140}, {150, -150, 140}}, FIRE); break; case 80: Emit(80, o, {{90, -200, 30}, {90, 200, 30}}, FIRE); break;
        case 130: Emit(130, o, {{0, 0, 0}}, FIRE); break; case 131: Emit(131, o, {{0, 0, 0}}, SMOKE); break; case 132: Emit(132, o, {{0, 0, 0}}, THICK); break;
        case 90: case 150: Emit(o.type, o, {{0, 0, 0}}, -1); break;
    }
    on = true;
}
// Imagens das luzes e auras, na ordem de Glare.
API void fx_glare(int i, int tex) { glare[i] = textures[tex]; }
API void fx_digits(int number, int comma, int miss) { digits[0] = textures[number]; digits[1] = textures[comma]; digits[2] = textures[miss]; }
API int fx_damages() { return (int)damages.size(); }
API void fx_stop() { Reset(); }
// Bichos dos outros mapas: quantos voam, quantos andam e de que jeito.
API void fx_fauna(int birds, int birdMode, int walkers, int walkMode) { boids.assign(std::min(birds + walkers, 30), {}); for (int i = 0; i < (int)boids.size(); i++) { boids[i].bird = i < birds; boids[i].mode = i < birds ? birdMode : walkMode; boids[i].kind = i < birds; } }
API int fx_count(int i) { int n = 0; if (i == 0) return (int)parts.size(); if (i == 1) return (int)lightPlace.size() / 4; for (auto& b : boids) n += b.live && (i == 4 || b.bird == (i == 2)); return n; }
