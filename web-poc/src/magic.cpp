// O que cada magia cria foi lido executando o main.exe (0x01182597 e 0x011A46C8); ver docs/WEB_POC_RESULTADOS.md, seção 17.
// As marcadas com ESTIMADO usam arquivos originais do cliente, mas o arranjo é nosso.
#include "magic.h"
#include "fx.h"
#include "gl_util.h"
#include "mu_math.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <emscripten/emscripten.h>
#define API extern "C" EMSCRIPTEN_KEEPALIVE

namespace magic {
namespace {
// Na mesma ordem das listas de web/skills.js.
enum Model { POISON, FIRE, ICE, SHARD, STORM, RING1, RING2, WAVE, BLAST, INFERNO, STONE1, STONE2, WAVES, PIERCE, ARROW, FORCE, BIRD, BREW, FALL, SHOCK, SWORD, ICEBERG, CHIP, CROSS, PIN, BURST, MODELS };
enum Tex { T_FIRE, T_SMOKE, T_FLAME, T_THUNDER, T_SPARK, T_BOOM, J_THUNDER, J_SPIRIT, J_LASER, J_ENERGY, T_GROUND, T_BLUR, T_WAVE, TEXTURES };
int kinds[MODELS]; GLuint tex[TEXTURES] = {}; bool ready = false;
struct V { float x, y, z; };
struct Live { Thing t{}; std::function<void(Live&)> tick; };
// fade: a luz multiplica a cada passo; lift: soma à subida; cols e rows: quadros da imagem, tocados em ordem; size: lado da imagem.
struct Puff { Tex tex; int life; V p, v{}; float scale = 1, turn = 0, rgb[3] = {1, 1, 1}, grow = 0, lift = 0, spin = 0, fade = 1; int cols = 1, rows = 1, col = 0; bool flat = false; int size = 64; };
struct Rope { Tex tex; int life, tails; float half; float rgb[3]; std::vector<V> path; std::function<void(Rope&)> tick; };
struct Later { int wait; std::function<void()> run; };
struct Edge { V a, b; float age; };
std::vector<Live> live; std::vector<Thing> shown; std::vector<Puff> puffs; std::vector<Rope> ropes; std::vector<Later> soon; std::map<uint32_t, std::vector<Edge>> blades; float rest = 0; Find place;
int R(int n) { return std::rand() % n; }
float Rf(float a, float b) { return a + (b - a) * (float)(std::rand() % 1001) / 1000; }
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(V a, float k) { return {a.x * k, a.y * k, a.z * k}; }
float Len(V a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
V Ahead(float angle, float n = 1) { const float r = angle * .0174532925f; return {std::sin(r) * n, -std::cos(r) * n, 0}; }
V Up(V p, float z) { return {p.x, p.y, p.z + z}; }
float Ground(V p) { return world::terrain.HeightAt(p.x, p.y); }
V Pos(const Live& l) { return {l.t.pos[0], l.t.pos[1], l.t.pos[2]}; }
void Put(Live& l, V p) { l.t.pos[0] = p.x; l.t.pos[1] = p.y; l.t.pos[2] = p.z; }

void Add(int model, int life, V p, float angle, std::function<void(Live&)> tick) {
    if (live.size() > 300 || kinds[model] < 0) return;
    Live l; l.t.model = model; l.t.life = life; l.t.angle[2] = angle; Put(l, p); std::memcpy(l.t.was, l.t.pos, 12); l.tick = std::move(tick); live.push_back(std::move(l));
}
void Puffs(const Puff& q) { if (puffs.size() < 2500) puffs.push_back(q); }
void Line(Rope r) { if (ropes.size() < 300) ropes.push_back(std::move(r)); }
void After(int wait, std::function<void()> f) { soon.push_back({wait, std::move(f)}); }
void Lamp(V p, float range, float r, float g, float b) { fx::Lamp(p.x, p.y, range, r, g, b); }
Puff Make(Tex t, int life, V p, V v, float scale) { Puff q{}; q.tex = t; q.life = life; q.p = p; q.v = v; q.scale = scale; q.turn = (float)R(360); return q; }
void Dye(Puff& q, float r, float g, float b) { q.rgb[0] = r; q.rgb[1] = g; q.rgb[2] = b; }

// ---- partículas lidas da criação (0x013A94A2) e do movimento (0x01422A50)
void Ember(V p, float angle) { Puff q = Make(T_FIRE, 24, p, Ahead(angle, -3.2f), 1.5f); q.grow = -.04f; q.lift = .04f; q.cols = 4; q.col = R(4); Puffs(q); } // fogo, subtipo 5
void Smoke3(V p) { Puff q = Make(T_SMOKE, 10, p, {}, .96f); q.grow = .1f; q.fade = .8f; Puffs(q); }
void Smoke1(V p, float r, float g, float b) { Puff q = Make(T_SMOKE, 50, p + V{Rf(-20, 20), Rf(-20, 20), Rf(0, 40)}, {Rf(-1.8f, 1.8f), Rf(-1.8f, 1.8f), Rf(0, 1)}, .96f); q.grow = .05f; q.fade = .95f; Dye(q, r * .5f, g * .5f, b * .5f); Puffs(q); }
void Smoke0(V p) { Puff q = Make(T_SMOKE, 16, p, {}, .64f); q.grow = .05f; q.lift = .2f; q.fade = .88f; Puffs(q); }
void Flame(V p, float scale) { Puff q = Make(T_FLAME, 20, p, {0, 0, 2.6f}, scale); q.fade = .9f; Puffs(q); }
void Spark(V p, float r, float g, float b, float scale = .6f) { Puff q = Make(T_SPARK, 10 + R(8), p, {Rf(-7, 7), Rf(-7, 7), Rf(3, 10)}, scale); q.lift = -.8f; q.fade = .92f; Dye(q, r, g, b); Puffs(q); }
void Boom(V p, float scale) { Puff q = Make(T_BOOM, 10, p, {}, scale); q.turn = 0; q.cols = q.rows = 4; /* dez quadros numa folha de 4 x 4 */ Puffs(q); }
void Disc(Tex t, V p, float from, float grow, int life, float r, float g, float b) { Puff q = Make(t, life, Up(p, 6), {}, from); q.flat = true; q.grow = grow; q.fade = .93f; q.spin = 6; Dye(q, r, g, b); q.size = 128; Puffs(q); }
void Stones(V at, int n) {
    for (int i = 0; i < n; i++) Add(R(2) ? STONE1 : STONE2, 24, Up(at, 20), (float)R(360), [v = V{Rf(-9, 9), Rf(-9, 9), Rf(8, 18)}](Live& l) mutable {
        V p = Pos(l) + v; v.z -= 2; if (p.z < Ground(p)) { p.z = Ground(p); v = v * .4f; v.z = -v.z; } Put(l, p); l.t.angle[0] += 25; l.t.scale = .6f; l.t.glow = l.t.life * .05f; });
}
// Raio: linha quebrada que muda a cada passo. JointThunder01.
void Bolt(V a, V b, float half, int life, float r = 1, float g = 1, float bl = 1) {
    Line({J_THUNDER, life, 12, half, {r, g, bl}, {}, [a, b](Rope& q) {
        q.path.clear(); const float wild = Len(b - a) * .05f; for (int i = 0; i <= 11; i++) { const float w = i && i < 11 ? wild : 0; q.path.push_back(a + (b - a) * (i / 11.f) + V{Rf(-w, w), Rf(-w, w), Rf(-w, w)}); } }});
}
// Fita que corre de um ponto a outro deixando rastro.
void Dart(Tex t, V a, V b, float speed, float half, int tails, float r, float g, float bl, std::function<void(V)> end = {}) {
    Line({t, 60, tails, half, {r, g, bl}, {a}, [b, speed, end, done = false](Rope& q) mutable {
        if (done) { q.path.pop_back(); if (q.path.size() < 2) q.life = 0; return; }
        const V p = q.path.front(), d = b - p; const float n = Len(d); done = n <= speed; q.path.insert(q.path.begin(), done ? b : p + d * (speed / n)); if (done && end) end(b); if ((int)q.path.size() > q.tails) q.path.pop_back(); }});
}
// Espíritos: JointSpirit01, vida 49, 70 por passo, seis pontos. Vagam perto do chão, virando aos poucos.
void Spirit(V p, float yaw, float half) {
    Line({J_SPIRIT, 49, 6, half, {1, 1, 1}, {Up(p, 100)}, [yaw, turn = 0.f, pitch = 0.f](Rope& q) mutable {
        turn = std::clamp(turn + Rf(-8, 8), -16.f, 16.f); yaw += turn; pitch = std::clamp(pitch + Rf(-4, 4), -12.f, 12.f); V n = q.path.front() + Ahead(yaw, 70) + V{0, 0, pitch}; const float g = Ground(n); n.z = std::clamp(n.z, g + 50, g + 200);
        q.path.insert(q.path.begin(), n); if ((int)q.path.size() > q.tails) q.path.pop_back(); if (q.life < 10) for (float& c : q.rgb) c *= .8f; }});
}
// Modelo que avança em linha reta.
void Fly(int model, int life, V p, float angle, float speed, std::function<void(Live&)> more = {}) { Add(model, life, p, angle, [angle, speed, more](Live& l) { Put(l, Pos(l) + Ahead(angle, speed)); if (more) more(l); }); }

void Fireball(V p, float angle, V to, bool hit) {
    Fly(FIRE, 60, Up(p, 120), angle, 50, [angle, to, hit](Live& l) {
        l.t.glow = Rf(.4f, .7f); l.t.frame += .5f; const V p = Pos(l); Ember(p, angle); Lamp(p, 2, 1, .5f, .2f); if (hit && std::hypot(p.x - to.x, p.y - to.y) < 60) { l.t.life = 0; Boom(Up(to, 90), 2.2f); } });
}
void Meteor(V at, float away, float scale) {
    Add(FIRE, 40, at + V{away, 0, 400}, 0, [scale, down = true](Live& l) mutable {
        l.t.scale = scale; l.t.angle[1] = 20; l.t.frame += .5f; l.t.glow = Rf(.4f, .7f); V p = Pos(l);
        if (down) { p = p + V{-17.1f, 0, -47}; if (p.z <= Ground(p)) { p.z = Ground(p); down = false; Stones(p, 3); Boom(Up(p, 40), 2.4f); } Put(l, p); } Ember(p, 0); Lamp(p, 3, 1, .5f, .2f); });
}
void IceBlock(int model, int chip, V p, int n) {
    Add(model, 50, p, (float)R(360), [](Live& l) { if (l.t.frame < 5) l.t.frame += 1; else l.t.scale = std::max(0.f, l.t.scale - .05f); if (l.t.scale <= 0) l.t.life = 0; if (!R(6)) Smoke0(Up(Pos(l), Rf(0, 80))); });
    for (int i = 0; i < n; i++) Add(chip, 30 + R(10), Up(p, 50), (float)R(360), [v = V{Rf(-10, 10), Rf(-10, 10), Rf(8, 18)}](Live& l) mutable {
        V p = Pos(l) + v; v.z -= 1.5f; v.x *= .9f; v.y *= .9f; if (p.z < Ground(p)) { p.z = Ground(p); v.z = -v.z * .5f; } Put(l, p); l.t.angle[0] += 35; });
}
// Energy Ball, 0x7F2B: Thunder01 e Spark03 a cada passo, 60 adiante.
void Shot(V a, V b, float r, float g, float bl) {
    const V d = b - a; const float n = std::max(1.f, Len(d)); const int steps = std::clamp((int)(n / 60), 1, 20);
    for (int i = 0; i <= steps; i++) After(i, [=] {
        const V p = a + d * std::min(1.f, i * 60 / n); Puff q = Make(T_THUNDER, 2, p, {}, .6f); q.spin = 20; Dye(q, r, g, bl); Puffs(q);
        Puff s = Make(T_SPARK, 2, p, {}, 4); s.grow = -.5f; s.size = 32; Dye(s, r, g, bl); Puffs(s); Lamp(p, 2, r * .5f, g * .5f, bl * .5f); });
}
// Arma girando em volta de quem lança. O tipo 0x453 do cliente não foi reproduzido: ESTIMADO.
void Twist(uint32_t from, float r, float g, float b) {
    for (int side = 0; side < 2; side++) Line({T_BLUR, 14, 12, 34, {r, g, b}, {}, [from, a = side * 180.f](Rope& q) mutable {
        const Where w = place(from); if (!w.ok) return; const V c{w.pos[0], w.pos[1], w.pos[2] + 90}; for (int i = 0; i < 2; i++) { a += 26; q.path.insert(q.path.begin(), c + Ahead(a, 150)); } while ((int)q.path.size() > q.tails) q.path.pop_back(); if (q.life < 5) for (float& v : q.rgb) v *= .7f; }});
}
void Fan(int model, V p, float angle, int n, float spread, float speed, int life, float glow) { for (int i = 0; i < n; i++) Fly(model, life, Up(p, 100), angle + (i - (n - 1) / 2.f) * spread, speed, [glow, life](Live& l) { l.t.glow = glow * std::min(1.f, l.t.life / (life * .5f)); }); }
void Hit(V p, float r, float g, float b, int n = 10) { for (int i = 0; i < n; i++) Spark(Up(p, 90), r, g, b); }
// Magic_Ground2 nos três auxílios da elfa: tipo 0x7F84, subtipos 1, 2 e 3; o segundo leva também cinco fitas.
void Rise(V p, float r, float g, float b, bool lines) {
    Disc(T_GROUND, p, .4f, .09f, 24, r, g, b); After(5, [=] { Disc(T_GROUND, p, .4f, .09f, 24, r, g, b); }); Lamp(p, 3, r, g, b);
    if (lines) for (int i = 0; i < 5; i++) Line({J_SPIRIT, 26, 9, 10, {r, g, b}, {}, [p, a = i * 72.f, h = 0.f](Rope& q) mutable { a += 14; h += 9; q.path.insert(q.path.begin(), Up(p, h) + Ahead(a, 55)); if ((int)q.path.size() > q.tails) q.path.pop_back(); if (q.life < 8) for (float& v : q.rgb) v *= .75f; }});
    for (int i = 0; i < 12; i++) After(R(14), [=] { Puff q = Make(T_SPARK, 18, p + V{Rf(-45, 45), Rf(-45, 45), Rf(0, 40)}, {0, 0, Rf(3, 7)}, .5f); Dye(q, r, g, b); q.fade = .9f; Puffs(q); });
}
} // namespace

// Ações: 19 a 23 e 60 em 0x0101BA54; velocidades executando SetAttackSpeed, 0x0116E98B.
// As das magias 10, 12, 14, 24, 41, 56 e da elfa são deduzidas pela ordem e pela velocidade de cada ação. ESTIMADO
Motion MotionOf(int skill, int cls) {
    const float T = 25; const bool mage = cls == 0 || cls == 3 || cls == 5 || cls == 8 || cls == 11 || cls == 12 || cls == 14;
    switch (skill) {
        case 19: return {137, .3f * T, .004f * T, true}; case 20: return {138, .3f * T, .004f * T, true}; case 21: return {139, .27f * T, .004f * T, true}; case 22: return {140, .3f * T, .004f * T, true}; case 23: return {141, .24f * T, .004f * T, true};
        case 41: case 56: return {142, .24f * T, .004f * T, true}; case 60: return {144, .18f * T, .003f * T, true}; case 24: return {126, .3f * T, .002f * T, false};
        case 10: return {169, .5f * T, .002f * T, false}; case 12: return {167, .4f * T, .002f * T, false}; case 14: return {168, .6f * T, .002f * T, false}; case 26: case 27: case 28: return {165, .25f * T, .004f * T, false};
    }
    if (mage) return {161 + R(2), .29f * T, .002f * T, false}; return {-1, 0, 0, cls != 10};
}

void Cast(int skill, uint32_t from, uint32_t to, const float* spot) {
    if (!ready || !place) return; const Where me = place(from), him = to ? place(to) : Where{}; if (!me.ok) return;
    const V o{me.pos[0], me.pos[1], me.pos[2]}, t = him.ok ? V{him.pos[0], him.pos[1], him.pos[2]} : V{spot[0], spot[1], spot[2]}; const float a = me.angle; const bool hit = him.ok; const V chest = Up(o, 110), front = o + Ahead(a, 60);
    switch (skill) {
        case 1: Add(POISON, 40, t, 0, [](Live& l) { l.t.scale = std::min(1.f, l.t.life * .1f); l.t.glow = l.t.life * .1f; l.t.frame += .3f; }); for (int i = 0; i < 10; i++) Smoke1(Up(t, 40), .4f, .6f, 1); break;
        case 2: Meteor(t, (float)(130 + R(16)), Rf(.9f, 1.5f)); break;
        // O emulador não registrou o raio: ESTIMADO.
        case 3: for (int i = 0; i < 4; i++) After(i * 2, [=] { Bolt(Up(o, 150) + Ahead(a, 40), Up(t, 90), 12, 3); Bolt(Up(o, 150) + Ahead(a, 40), Up(t, 90), 5, 3); Lamp(t, 2, .4f, .6f, 1); }); After(1, [=] { Hit(t, .6f, .8f, 1, 8); }); break;
        case 4: Fireball(o, a, t, hit); break;
        case 5: for (int i = 0; i < 40; i++) After(i, [=] { for (int k = 0; k < 6; k++) Flame(t + V{Rf(-25, 25), Rf(-25, 25), 20}, .86f); Lamp(t, 3, 1, .5f, .2f); }); break;
        case 7: IceBlock(ICE, SHARD, t, 5); break;
        case 8: Fly(STORM, 69, o, a, 10, [](Live& l) { V p = Pos(l); p.z = Ground(p); Put(l, p); l.t.frame += .3f; l.t.glow = l.t.life * .1f; l.t.u -= l.t.glow * .05f; Smoke3(p); if (!R(4)) for (float s : {-200.f, 200.f}) Bolt(p + V{s, 0, 700}, p, 10, 3); if (!R(8)) Stones(p, 1); }); break;
        case 9: for (int i = 0; i < 4; i++) { Spirit(o, a + i * 90, 40); Spirit(o, a + i * 90, 10); } break;
        case 10: Add(RING1, 45, Up(o, 5), 0, [](Live& l) { l.t.glow = l.t.life * .1f; });
            Add(RING2, 40, Up(o, 5), 0, [o](Live& l) { l.t.glow = std::min(l.t.age, l.t.life) * .12f; l.t.u -= l.t.life * .01f; if (!R(3)) Stones(o + V{Rf(-250, 250), Rf(-250, 250), 0}, 1); Lamp(o, 4, .8f, .5f, .4f); }); break;
        case 11: Fly(WAVE, 20, o, a, 60, [](Live& l) { V p = Pos(l); p.z = Ground(p); Put(l, p); l.t.glow = l.t.life * .1f; l.t.u -= l.t.glow * 2; for (int i = 0; i < 4; i++) Smoke3(p + V{Rf(-20, 20), Rf(-20, 20), Rf(0, 40)}); }); break;
        // Tipo 0x7F4E, sem arquivo no cliente: desenho ESTIMADO, com a cor, a vida e o comprimento de lá.
        case 12: Line({J_LASER, 20, 8, 40, {.5f, .7f, 1}, {}, [o, a](Rope& q) { q.path.clear(); for (int i = 0; i < 8; i++) q.path.push_back(Up(o, 100) + Ahead(a, 90 + i * 72.f)); q.half = Rf(34, 46); if (q.life < 6) for (float& c : q.rgb) c *= .75f; }});
            for (int i = 0; i < 20; i++) After(i, [=] { for (int k = 0; k < 4; k++) Spark(Up(o, 100) + Ahead(a, Rf(90, 600)), .5f, .7f, 1); Lamp(o + Ahead(a, 300), 4, .3f, .4f, .8f); });
            break;
        case 13: for (int i = 0; i < 2; i++) After(i * 4, [=] { const V at = t + V{Rf(-60, 60), Rf(-60, 60), 0};
            Add(BLAST, 30, at + V{215, 0, 591}, 0, [down = true](Live& l) mutable { l.t.angle[1] = 20; l.t.scale = 1.2f; V p = Pos(l); if (down) { p = p + V{-18.5f, 0, -50.7f}; if (p.z <= Ground(p)) { p.z = Ground(p); down = false; Stones(p, 4); Boom(Up(p, 60), 3); } Put(l, p); } Lamp(p, 4, .4f, .6f, 1); });
            Dart(J_LASER, at + V{215, 0, 591}, at, 54, 50, 9, .5f, .7f, 1); });
            break;
        case 14: Add(INFERNO, 15, Up(o, 5), 0, [](Live& l) { l.t.glow = .8f * std::min(1.f, l.t.life * .1f); l.t.frame += .5f; }); Lamp(o, 5, 1, .5f, .2f); break;
        case 17: Shot(chest, Up(t, 100), 1, 1, 1); break;
        case 19: case 20: case 21: case 22: case 23: Hit(t, 1, .8f, .5f); break;
        case 26: Rise(t, .4f, .6f, 1, false); break; case 27: Rise(t, .4f, 1, .6f, true); break; case 28: Rise(t, 1, .6f, .4f, false); break;
        case 60: for (int i = 0; i < 2; i++) After(i * 3, [=] { Fly(WAVES, 12, Up(front, 100), a, 40, [](Live& l) { l.t.glow = l.t.life * .08f; l.t.scale += .08f; }); }); Fly(PIERCE, 12, Up(front, 100), a, 50, [](Live& l) { l.t.glow = l.t.life * .1f; }); break;
        // ---- daqui em diante, tudo ESTIMADO: arquivos originais, arranjo nosso
        case 24: for (int i = -1; i < 2; i++) Fly(ARROW, 14, Up(o, 120), a + i * 15, 60, [](Live& l) { l.t.glow = .8f; }); break;
        case 41: Twist(from, .5f, .45f, .35f); break;
        case 56: Fan(FORCE, o, a, 5, 14, 45, 16, 1); break;
        case 214: for (int i = 0; i < 6; i++) After(i * 2, [=] { Dart(J_ENERGY, Up(t, 90) + V{Rf(-40, 40), Rf(-40, 40), Rf(-30, 50)}, chest, 45, 14, 10, 1, .2f, .3f); }); for (int i = 0; i < 6; i++) Smoke1(Up(t, 60), .8f, .1f, .2f); break;
        case 240: Shot(chest, Up(t, 100), .4f, .7f, 1); Dart(J_SPIRIT, chest, Up(t, 100), 60, 16, 7, .4f, .7f, 1, [](V p) { Hit(Up(p, -90), .5f, .8f, 1); }); break;
        case 241: Fly(BIRD, 22, Up(o, 60), a, 36, [](Live& l) { l.t.frame += .5f; l.t.glow = std::min(1.f, l.t.life * .12f); l.t.scale = .8f; Spark(Up(Pos(l), 60), .9f, .8f, .4f, .8f); Lamp(Pos(l), 3, .7f, .6f, .3f); }); break;
        case 245: Disc(T_GROUND, t, .5f, .16f, 24, .5f, .7f, 1); Disc(T_WAVE, t, .4f, .22f, 16, .6f, .8f, 1); for (int i = 0; i < 3; i++) After(4 + i * 3, [=] { Boom(t + V{Rf(-70, 70), Rf(-70, 70), 70}, 2.2f); Hit(t, .6f, .8f, 1, 8); }); Lamp(t, 4, .4f, .6f, 1); break;
        case 260: case 261: for (int i = 0; i < 4; i++) After(i * 3, [=] { Add(BURST, 8, Up(t, 80) + Ahead(a, -40), a, [](Live& l) { l.t.scale = .35f + l.t.age * .09f; l.t.glow = l.t.life * .12f; }); Hit(t, 1, .7f, .3f, 6); }); break;
        case 271: for (int i = 0; i < 3; i++) After(i * 3, [=] { Add(CROSS, 9, Up(t, 80), a + i * 60, [](Live& l) { l.t.angle[2] += 30; l.t.glow = l.t.life * .12f; }); Hit(t, 1, .8f, .4f, 6); }); break;
        case 274: for (int i = 0; i < 3; i++) After(i * 3, [=] { Fly(PIN, 9, Up(front, 90), a, 45, [](Live& l) { l.t.glow = l.t.life * .13f; }); Dart(J_LASER, Up(front, 90), Up(o, 90) + Ahead(a, 420), 60, 14, 6, .6f, .8f, 1); }); break;
        case 283: for (int i = 0; i < 5; i++) After(i, [=] { const V s = Up(o, 130) + Ahead(a + 90, (i - 2) * 35.f); Dart(J_LASER, s, Up(t, 80), 55, 10, 6, .8f, .5f, 1, [](V p) { Hit(Up(p, -90), .8f, .6f, 1, 4); }); }); break;
        case 292: Fly(FORCE, 16, Up(front, 90), a, 40, [](Live& l) { l.t.glow = l.t.life * .08f; l.t.scale = 1.2f; }); Hit(t, .7f, .8f, 1, 6); break;
        case 2004: for (int i = 0; i < 4; i++) After(i * 2, [=] { Dart(J_LASER, Up(o, 125) + Ahead(a, 50), Up(t, 80) + V{Rf(-30, 30), Rf(-30, 30), 0}, 120, 6, 4, 1, .7f, .3f, [](V p) { Boom(p, 1.8f); }); });
            After(6, [=] { for (int i = 0; i < 14; i++) Flame(t + V{Rf(-70, 70), Rf(-70, 70), 20}, 1); Lamp(t, 4, 1, .5f, .2f); }); break;
        case 2006: for (int i = 0; i < 4; i++) After(i * 2, [=] { Dart(J_LASER, Up(o, 125) + Ahead(a, 50), Up(t, 80), 120, 6, 4, .4f, .8f, 1); }); After(5, [=] { IceBlock(ICEBERG, CHIP, t, 8); }); break;
        case 2028: Add(SWORD, 22, Up(o + Ahead(a, 160), 260), a, [](Live& l) { V p = Pos(l); const float g = Ground(p); if (p.z > g) { p.z = std::max(g, p.z - 45); Put(l, p); if (p.z == g) { Stones(p, 4); Disc(T_WAVE, p, .4f, .2f, 14, .7f, .6f, 1); } } l.t.glow = std::min(1.f, l.t.life * .12f); }); break;
        case 2091: Add(BREW, 34, t, 0, [](Live& l) { l.t.frame += .4f; l.t.angle[2] += 6; l.t.glow = std::min(1.f, l.t.life * .1f); if (l.t.age % 2 == 0) Spark(Up(Pos(l), Rf(20, 120)), .5f, 1, .6f); }); Disc(T_GROUND, t, .8f, .05f, 28, .3f, 1, .6f); Lamp(t, 3, .3f, .8f, .5f); break;
        case 2105: Add(FALL, 26, Up(t, 5), a, [](Live& l) { l.t.frame += .7f; l.t.glow = std::min(1.2f, l.t.life * .1f); }); Add(SHOCK, 14, Up(t, 8), 0, [](Live& l) { l.t.scale = .4f + l.t.age * .12f; l.t.glow = l.t.life * .08f; }); After(5, [=] { Stones(t, 4); Hit(t, 1, .9f, .5f, 14); }); Lamp(t, 4, 1, .8f, .4f); break;
    }
}
void Blade(uint32_t id, const float* a, const float* b) { auto& l = blades[id]; l.insert(l.begin(), Edge{{a[0], a[1], a[2]}, {b[0], b[1], b[2]}, 0}); if (l.size() > 40) l.pop_back(); }

void Step(float dt, Find find) {
    place = find; for (auto i = blades.begin(); i != blades.end();) { auto& l = i->second; for (auto& e : l) e.age += dt; std::erase_if(l, [](auto& e) { return e.age > .22f; }); i = l.empty() ? blades.erase(i) : std::next(i); }
    rest = std::min(rest + dt * 25, 5.f);
    for (; rest >= 1; rest -= 1) {
        // Cada passo pode criar outros: as listas crescem no meio do laço, então o item sai da lista enquanto age.
        for (size_t i = 0, n = soon.size(); i < n; i++) if (soon[i].wait-- <= 0) { auto f = std::move(soon[i].run); f(); }
        std::erase_if(soon, [](auto& s) { return s.wait < 0; });
        for (size_t i = 0, n = live.size(); i < n; i++) { Live l = std::move(live[i]); std::memcpy(l.t.was, l.t.pos, 12); l.t.life--; l.t.age++; if (l.tick) l.tick(l); live[i] = std::move(l); }
        std::erase_if(live, [](auto& l) { return l.t.life <= 0; });
        for (size_t i = 0, n = ropes.size(); i < n; i++) { Rope r = std::move(ropes[i]); r.life--; if (r.tick) r.tick(r); ropes[i] = std::move(r); } std::erase_if(ropes, [](auto& r) { return r.life <= 0; });
        for (auto& q : puffs) { q.life--; q.p = q.p + q.v; q.v.z += q.lift; q.scale += q.grow; q.turn += q.spin; for (float& c : q.rgb) c *= q.fade; } std::erase_if(puffs, [](auto& q) { return q.life <= 0 || q.scale <= 0; });
    }
    shown.clear(); for (auto& l : live) shown.push_back(l.t);
}
void Draw(const float* right, const float* up) {
    float c[4][3];
    for (auto& q : puffs) {
        if (!tex[q.tex]) continue; const float a = q.turn * .0174532925f, h = q.size * .5f * q.scale, s = std::sin(a) * h, k = std::cos(a) * h, rows = (float)q.rows; const int cell = q.rows > 1 ? std::clamp(9 - q.life, 0, 9) : (q.col + 7 - q.life / 4) % q.cols; const float col = (float)(cell % q.cols) / q.cols, row = (float)(cell / q.cols) / rows, uv[] = {col, row, col + 1.f / q.cols, row + 1 / rows};
        const float at[4][2] = {{-k + s, -s - k}, {k + s, s - k}, {k - s, s + k}, {-k - s, -s + k}}, p[] = {q.p.x, q.p.y, q.p.z};
        if (q.flat) { // placa no chão: 36 pedaços que acompanham o relevo
            for (int y = 0; y < 6; y++) for (int x = 0; x < 6; x++) { const float g[4][2] = {{x / 6.f, y / 6.f}, {(x + 1) / 6.f, y / 6.f}, {(x + 1) / 6.f, (y + 1) / 6.f}, {x / 6.f, (y + 1) / 6.f}}, part[] = {g[0][0], g[0][1], g[2][0], g[2][1]};
                for (int n = 0; n < 4; n++) { for (int i = 0; i < 2; i++) c[n][i] = p[i] + (at[0][i] * (1 - g[n][0]) + at[1][i] * g[n][0]) * (1 - g[n][1]) + (at[3][i] * (1 - g[n][0]) + at[2][i] * g[n][0]) * g[n][1]; c[n][2] = world::terrain.HeightAt(c[n][0], c[n][1]) + 6; }
                const float uv2[] = {part[0], 1 - part[3], part[2], 1 - part[1]}; fx::Paint(tex[q.tex], c, uv2, q.rgb); }
            continue;
        }
        for (int n = 0; n < 4; n++) for (int i = 0; i < 3; i++) c[n][i] = p[i] + right[i] * at[n][0] + up[i] * at[n][1];
        fx::Paint(tex[q.tex], c, uv, q.rgb);
    }
    auto quad = [&](V p0, V p1, V p2, V p3) { const V p[] = {p0, p1, p2, p3}; for (int k = 0; k < 4; k++) { c[k][0] = p[k].x; c[k][1] = p[k].y; c[k][2] = p[k].z; } };
    // Fita: duas tiras cruzadas, como em 0x01380200.
    for (auto& r : ropes) {
        const int n = (int)r.path.size() - 1; if (!tex[r.tex]) continue;
        for (int j = 0; j < n; j++) for (int side = 0; side < 2; side++) {
            const V a = r.path[j], b = r.path[j + 1], d = b - a; V w = side ? V{0, 0, 1} : V{-d.y, d.x, 0}; const float l = Len(w); w = l > .01f ? w * (r.half / l) : V{r.half, 0, 0};
            quad(a - w, b - w, b + w, a + w); const float uv[] = {(float)(n - j) / n, 0, (float)(n - j - 1) / n, 1}; fx::Paint(tex[r.tex], c, uv, r.rgb);
        }
    }
    // Rastro da arma: uma tira entre os dois pontos da lâmina.
    if (tex[T_BLUR]) for (auto& [id, l] : blades) for (size_t j = 0; j + 1 < l.size(); j++) { quad(l[j].b, l[j + 1].b, l[j + 1].a, l[j].a); const float f = 1 - l[j].age / .22f, uv[] = {f, 0, 1 - l[j + 1].age / .22f, 1}, rgb[] = {f, f, f}; fx::Paint(tex[T_BLUR], c, uv, rgb); }
}
const std::vector<Thing>& Things() { return shown; }
int KindOf(int model) { return kinds[model]; }
float Between() { return rest; }
void Clear() { live.clear(); shown.clear(); puffs.clear(); ropes.clear(); soon.clear(); blades.clear(); }
} // namespace magic

API int magic_count(int i) { return i == 0 ? (int)magic::live.size() : i == 1 ? (int)magic::puffs.size() : i == 2 ? (int)magic::ropes.size() : (int)magic::blades.size(); }
API void magic_model(int i, int kind) { magic::kinds[i] = kind; }
API void magic_texture(int i, int texture) { magic::tex[i] = texture < 0 ? 0 : textures[texture]; }
API void magic_ready() { magic::ready = true; }
