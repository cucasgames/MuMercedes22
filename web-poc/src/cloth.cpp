#include "cloth.h"
#include "gl_util.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <unordered_map>
namespace {
using cloth::Sheet;
constexpr float TICK = .005f; constexpr int TICKS = 125; // cinco passos de 0,005 por quadro, a 25 quadros por segundo: 0x01141937
struct Knot { float at[3], vel[3], pull[3], shift[3]; int shifts; bool pinned; };
struct Tie { int a, b; float low, len; int kind; }; // kind: 1 segura o comprimento, 2 mola, 4 limite de quem está embaixo
struct Cloth { std::vector<Knot> knots; std::vector<Tie> ties; };
struct Worn { std::vector<Cloth> cloths; std::vector<Sheet> sheets; float light[3]; double left = 0; bool seen = false; float drop = 0; };
std::unordered_map<uint32_t, Worn> all; float wind = 0; double breeze = 0; GLuint prog, vao, vbo; GLint uPV, uEye, uFade, uTex;

void To(const float (*m)[4], const float* p, float* o) { for (int i = 0; i < 3; i++) o[i] = m[i][0] * p[0] + m[i][1] * p[1] + m[i][2] * p[2] + m[i][3]; }
// O osso guarda o eixo trocado: (x, y, z) da capa é (z, -y, x) nele.
void On(const float (*m)[4], float x, float y, float z, float* o) { const float p[3] = {z, -y, x}; To(m, p, o); }
float Bend(const Sheet& s, int i) { const float k = std::fabs((float)i / (s.across - 1) - .5f) * 2; return (s.type & 3) == 1 ? 10 * k * k : 0; }
// Fileira de cima, presa ao osso: 0x00D732F1 e 0x00D72F7A.
void Pin(const Sheet& s, Cloth& c, const float (*m)[4]) {
    const float w = (s.type & 12) == 4 ? s.w * .6f : s.w;
    for (int i = 0; i < s.across; i++) { Knot& k = c.knots[i]; On(m, i * w / (s.across - 1) - .5f * w + s.at[0], s.at[1] - Bend(s, i), s.at[2], k.at); k.pinned = true; }
}
float Gap(const Knot& a, const Knot& b, float* d) { for (int i = 0; i < 3; i++) d[i] = a.at[i] - b.at[i]; return std::max(.001f, std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2])); }
void Make(const Sheet& s, Cloth& c, const float (*m)[4], float angle) {
    c.knots.assign(s.across * s.down, {}); c.ties.clear(); const float r = angle * .01745329f, cs = std::cos(r), sn = std::sin(r);
    for (int j = 0; j < s.down; j++) { const float w = (s.type & 12) == 4 ? s.w * (.6f + .4f * j / (s.down - 1)) : s.w;
        for (int i = 0; i < s.across; i++) { const float x = i * w / (s.across - 1) - .5f * w, y = 20 - Bend(s, i), z = -s.h / (s.down - 1) * j; float* p = c.knots[j * s.across + i].at; p[0] = cs * x - sn * y + m[0][3]; p[1] = sn * x + cs * y + m[1][3]; p[2] = z + m[2][3]; } }
    auto tie = [&](int a, int b, int kind) { float d[3]; const float n = Gap(c.knots[a], c.knots[b], d); c.ties.push_back({a, b, n * .8f, n, kind}); };
    for (int j = 0; j < s.down; j++) for (int i = 0; i < s.across; i++) { const int n = j * s.across + i;
        if (j < s.down - 1) tie(n, n + s.across, 6); if (i >= s.across - 1) continue; tie(n, n + 1, 3); if (j < s.down - 1) tie(n, n + s.across + 1, 1); if (j > 1) tie(n, n + 1 - s.across, 1); }
    Pin(s, c, m);
}
void Settle(Cloth& c) { for (Knot& k : c.knots) { if (!k.pinned && k.shifts) for (int i = 0; i < 3; i++) k.at[i] += k.shift[i] / k.shifts; k.shift[0] = k.shift[1] = k.shift[2] = 0; k.shifts = 0; } }
// Um passo. Falso quando o pano se esticou demais (a pessoa mudou de lugar): começa de novo.
bool Tick(const Sheet& s, Cloth& c, const float (*bones)[3][4], float angle) {
    const int all = (int)c.knots.size(), hit = std::rand() % all; const float r = (180 + angle) * .01745329f, gust[3] = {std::sin(r) * wind, -std::cos(r) * wind, 0}, side = s.type & 0xfc000, weight = 9.8f * .0025f * ((s.type & 0xc00) == 0x400 ? 180 : 100);
    for (int n = 0; n < all; n++) { Knot& k = c.knots[n]; for (float& v : k.pull) v = 0; if (k.pinned) continue;
        const int near = std::clamp(5 - std::abs(hit % s.across - n % s.across) - std::abs(hit / s.across - n / s.across), 0, 4); const float f = near ? near + 2.f : 0; for (int i = 0; i < 3; i++) k.pull[i] = f * gust[i] - .01f * k.vel[i];
        if (side == 0x8000) k.pull[0] -= f * wind * .8f; else if (side == 0x10000) k.pull[0] += f * wind * .8f; k.pull[2] -= weight; }
    for (const Tie& t : c.ties) if (t.kind & 2) { Knot &a = c.knots[t.a], &b = c.knots[t.b]; float d[3]; const float n = Gap(a, b, d); if (n > t.len + .01f) for (int i = 0; i < 3; i++) { const float f = (n - t.len) * d[i] / n; a.pull[i] -= f; b.pull[i] += f; } }
    Pin(s, c, bones[s.bone]);
    for (Knot& k : c.knots) if (!k.pinned) for (int i = 0; i < 3; i++) { k.vel[i] += k.pull[i] * 400 * TICK; k.at[i] += k.vel[i] * TICK; }
    for (auto& b : s.balls) { float o[3]; On(bones[b.bone], b.at[0], b.at[1], b.at[2], o); for (Knot& k : c.knots) { float d[3] = {k.at[0] - o[0], k.at[1] - o[1], k.at[2] - o[2]}, n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]); if (n < .01f) { n = d[0] = .01f; d[1] = d[2] = 0; } if (n < b.radius) { for (int i = 0; i < 3; i++) k.shift[i] += d[i] * (b.radius - n) / n; k.shifts++; } } }
    Settle(c);
    for (const Tie& t : c.ties) if (t.kind & 1) { Knot &a = c.knots[t.a], &b = c.knots[t.b]; float d[3]; const float n = Gap(a, b, d); for (int i = 0; i < 3; i++) { const float v = d[i] * (n - t.len) * .5f / n; a.shift[i] -= v; b.shift[i] += v; } a.shifts++; b.shifts++; }
    Settle(c);
    for (const Tie& t : c.ties) if (t.kind & 4 && t.b >= s.across) { Knot &a = c.knots[t.a], &b = c.knots[t.b]; float d[3]; const float n = Gap(b, a, d); if (n > t.len * 20) return false; const float to = std::clamp(n, t.low, t.len); for (int i = 0; i < 3; i++) b.at[i] -= d[i] * (n - to) / n; }
    return true;
}
const char* VS = R"(#version 300 es
precision highp float; layout(location=0) in vec3 p; layout(location=1) in vec2 t; layout(location=2) in vec3 c; uniform mat4 pv; out vec2 uv; out vec3 light, pos;
void main(){ uv=t; light=c; pos=p; gl_Position=pv*vec4(p,1.); })";
const char* FS = R"(#version 300 es
precision highp float; in vec2 uv; in vec3 light, pos; uniform sampler2D tex; uniform vec3 eye; uniform vec2 fade; out vec4 o;
void main(){ vec4 c=texture(tex,uv); if(c.a<.25) discard; o=vec4(c.rgb*light*(1.-smoothstep(fade.x,fade.y,distance(pos,eye))),c.a); })";
}
namespace cloth {
bool Init() {
    prog = Program(VS, FS); if (!prog) return false; uPV = glGetUniformLocation(prog, "pv"); uEye = glGetUniformLocation(prog, "eye"); uFade = glGetUniformLocation(prog, "fade"); uTex = glGetUniformLocation(prog, "tex");
    glGenVertexArrays(1, &vao); glBindVertexArray(vao); glGenBuffers(1, &vbo); glBindBuffer(GL_ARRAY_BUFFER, vbo); const int n[] = {3, 2, 3}, at[] = {0, 12, 20}; for (int i = 0; i < 3; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, n[i], GL_FLOAT, 0, 32, (void*)(intptr_t)at[i]); } return true;
}
void Pose(uint32_t id, const std::vector<Sheet>& sheets, const float (*bones)[3][4], float angle, const float* light, float dt) {
    Worn& w = all[id]; w.sheets = sheets; w.seen = true; std::copy(light, light + 3, w.light); if (w.cloths.size() != sheets.size()) w.cloths.assign(sheets.size(), {});
    w.left = std::min(w.left + dt * TICKS, 25.); const int ticks = (int)w.left; w.left -= ticks;
    for (size_t i = 0; i < sheets.size(); i++) { const Sheet& s = sheets[i]; Cloth& c = w.cloths[i]; if ((int)c.knots.size() != s.across * s.down) { Make(s, c, bones[s.bone], angle); for (int n = 0; n < TICKS; n++) Tick(s, c, bones, angle); } // já nasce caído. NOSSO
        Pin(s, c, bones[s.bone]); for (int n = 0; n < ticks; n++) if (!Tick(s, c, bones, angle)) { Make(s, c, bones[s.bone], angle); for (int q = 0; q < TICKS; q++) Tick(s, c, bones, angle); break; } if (!i) w.drop = bones[s.bone][2][3] - c.knots.back().at[2]; }
    if (breeze >= .04) { breeze = 0; wind = std::clamp(wind + (std::rand() % 200 - 100) * .001f, -.2f, 1.f); } breeze += dt; // 0x00D76417
}
void Draw(const float* pv, const float* eye, const float* fade) {
    static std::vector<float> v; struct Run { unsigned tex; GLenum cull; int from, n; }; static std::vector<Run> runs; v.clear(); runs.clear();
    for (auto it = all.begin(); it != all.end();) { Worn& w = it->second; if (!w.seen) { it = all.erase(it); continue; } w.seen = false; ++it;
        for (size_t q = 0; q < w.sheets.size(); q++) { const Sheet& s = w.sheets[q]; const auto& k = w.cloths[q].knots; const int from = (int)v.size() / 8;
            auto dot = [&](int i, int j) { const float* p = k[j * s.across + i].at; v.insert(v.end(), {p[0], p[1], p[2], (float)i / (s.across - 1), std::min(.99f, (float)j / (s.down - 1)), std::min(1.f, w.light[0] * s.rgb[0]), std::min(1.f, w.light[1] * s.rgb[1]), std::min(1.f, w.light[2] * s.rgb[2])}); };
            for (int j = 0; j < s.down - 1; j++) for (int i = 0; i < s.across - 1; i++) { dot(i, j); dot(i + 1, j); dot(i + 1, j + 1); dot(i, j); dot(i + 1, j + 1); dot(i, j + 1); }
            const int n = (int)v.size() / 8 - from; if (s.front == s.back) runs.push_back({s.front, 0, from, n}); else { runs.push_back({s.front, GL_BACK, from, n}); runs.push_back({s.back, GL_FRONT, from, n}); } } }
    if (runs.empty()) return; glUseProgram(prog); glUniformMatrix4fv(uPV, 1, 0, pv); glUniform3fv(uEye, 1, eye); glUniform2fv(uFade, 1, fade); glUniform1i(uTex, 0); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo); glBufferData(GL_ARRAY_BUFFER, v.size() * 4, v.data(), GL_STREAM_DRAW);
    glDepthFunc(GL_LEQUAL); glDepthMask(GL_TRUE); glEnable(GL_BLEND); glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE); glActiveTexture(GL_TEXTURE0);
    for (auto& r : runs) { if (r.cull) { glEnable(GL_CULL_FACE); glCullFace(r.cull); } else glDisable(GL_CULL_FACE); glBindTexture(GL_TEXTURE_2D, r.tex); glDrawArrays(GL_TRIANGLES, r.from, r.n); statDraws++; statTris += r.n / 3; }
    glDisable(GL_CULL_FACE); glCullFace(GL_BACK); glDisable(GL_BLEND); glDepthFunc(GL_LESS);
}
int Count() { int n = 0; for (auto& [id, w] : all) n += (int)w.cloths.size(); return n; }
float Drop(uint32_t id) { auto it = all.find(id); return it == all.end() ? 0 : it->second.drop; }
}
