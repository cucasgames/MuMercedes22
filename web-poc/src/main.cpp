// Cliente da PoC: WebGL2, câmera, skinning na GPU e rede. Roda no navegador via WebAssembly.
#include "bmd.h"
#include "mu_math.h"
#include <GLES3/gl3.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <emscripten/emscripten.h>
#include <emscripten/heap.h>
#include <emscripten/html5.h>
#include <emscripten/websocket.h>
#include <malloc.h>
#include <map>

using namespace mu;
#define API extern "C" EMSCRIPTEN_KEEPALIVE

namespace {
constexpr float TILE = 100.0f;       // TERRAIN_SCALE, zSources/ClientDLL/MainGame.h
constexpr int MAX_INSTANCES = 1024;
// ESTIMADOS, sem fonte no repositório: ações 0/2 = parado/andar e ritmo em quadros por segundo.
constexpr int ACT_IDLE = 0, ACT_WALK = 2;
constexpr float KEYS_PER_SECOND = 7.0f;

struct GpuMesh { GLuint vao = 0, vbo = 0, tex = 0; int count = 0; bool alpha = false; };
struct Actor {
    float x = 0, y = 0, fx = 0, fy = 0, tx = 0, ty = 0, angle = 0;
    double start = 0, dur = 0; float anim = 0; int action = ACT_IDLE;
};

Model model; std::vector<GpuMesh> gpu;
GLuint progModel, progGround, boneTex, groundVao, groundTex;
GLint uPV, uBones, uTex, uCut, gPV, gTex, gTarget;
std::map<uint32_t, Actor> actors; std::vector<Actor> crowd;
std::vector<float> boneData; float scratch[MAX_BONES][3][4];
uint32_t myId = 0; EMSCRIPTEN_WEBSOCKET_T sock = 0; bool online = false;
float camAz = -2.36f, camInc = 0.85f, camDist = 1100, target[2] = {-1, -1};
float invPV[16], eye[3]; double statPose = 0, statRtt = -1; int statDraws = 0, statTris = 0, statInst = 0, statSteps = 0, statRejects = 0; size_t gpuBytes = 0;

const char* VS_MODEL = R"(#version 300 es
precision highp float; precision highp sampler2D;
layout(location=0) in vec3 p; layout(location=1) in vec3 n; layout(location=2) in vec2 t; layout(location=3) in float bone;
uniform mat4 pv; uniform sampler2D bones; out vec2 uv; out float light;
void main(){
  int i=int(bone)*3; ivec2 r=ivec2(0,gl_InstanceID);
  vec4 a=texelFetch(bones,r+ivec2(i,0),0), b=texelFetch(bones,r+ivec2(i+1,0),0), c=texelFetch(bones,r+ivec2(i+2,0),0), q=vec4(p,1.);
  vec3 N=normalize(vec3(dot(a.xyz,n),dot(b.xyz,n),dot(c.xyz,n)));
  // Direcao da luz e formula: ModelTransform.cpp. A base 0.4 e o fator 0.8 chegam do main.exe por parametro: ESTIMADOS.
  light=max(dot(vec3(1.3,0.,2.),N)*.8+.4,.2);
  uv=t; gl_Position=pv*vec4(dot(a,q),dot(b,q),dot(c,q),1.);
})";
const char* FS_MODEL = R"(#version 300 es
precision mediump float; in vec2 uv; in float light; uniform sampler2D tex; uniform float cut; out vec4 o;
void main(){ vec4 c=texture(tex,uv); if(c.a<cut) discard; o=vec4(c.rgb*min(light,1.),1.); })";
const char* VS_GROUND = R"(#version 300 es
precision highp float; uniform mat4 pv; out vec2 w;
void main(){ vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1)*256.; w=q; gl_Position=pv*vec4(q*100.,0.,1.); })";
const char* FS_GROUND = R"(#version 300 es
precision highp float; in vec2 w; uniform sampler2D tex; uniform vec2 target; out vec4 o;
void main(){ vec3 c=texture(tex,w/256.).rgb; vec2 f=abs(fract(w)-.5); float g=smoothstep(.47,.5,max(f.x,f.y));
 c=mix(c,c*.7,g); if(floor(w)==target) c=vec3(1.,.8,.2); o=vec4(c,1.); })";

GLuint Program(const char* vs, const char* fs) {
    GLuint p = glCreateProgram();
    for (auto [type, src] : {std::pair{GL_VERTEX_SHADER, vs}, std::pair{GL_FRAGMENT_SHADER, fs}}) {
        GLuint s = glCreateShader(type); glShaderSource(s, 1, &src, nullptr); glCompileShader(s);
        GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) { char log[1024]; glGetShaderInfoLog(s, sizeof log, nullptr, log); fprintf(stderr, "shader: %s\n", log); return 0; }
        glAttachShader(p, s); glDeleteShader(s);
    }
    glLinkProgram(p); GLint ok; glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { fprintf(stderr, "falha ao ligar o programa de shader\n"); return 0; }
    return p;
}

void BuildCamera(float cx, float cy, float aspect, float* PV) {
    const float fov = 0.6f, zn = 20, zf = 12000, c[3] = {cx, cy, 60};
    float d[3] = {std::cos(camInc) * std::cos(camAz), std::cos(camInc) * std::sin(camAz), std::sin(camInc)};
    for (int i = 0; i < 3; i++) eye[i] = c[i] + d[i] * camDist;
    float f[3] = {-d[0], -d[1], -d[2]}, s[3] = {f[1], -f[0], 0};
    float l = std::sqrt(s[0] * s[0] + s[1] * s[1]); s[0] /= l; s[1] /= l;
    float u[3];
    u[0] = s[1] * f[2] - s[2] * f[1]; u[1] = s[2] * f[0] - s[0] * f[2]; u[2] = s[0] * f[1] - s[1] * f[0];
    auto dot = [](const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
    float t = 1 / std::tan(fov / 2), A = (zf + zn) / (zn - zf), B = 2 * zf * zn / (zn - zf);
    float ds = -dot(s, eye), du = -dot(u, eye), df = dot(f, eye);
    for (int i = 0; i < 3; i++) { PV[i * 4] = s[i] * t / aspect; PV[i * 4 + 1] = u[i] * t; PV[i * 4 + 2] = -f[i] * A; PV[i * 4 + 3] = f[i]; }
    PV[12] = ds * t / aspect; PV[13] = du * t; PV[14] = df * A + B; PV[15] = -df;
    // Para o clique: base da câmera em vez de inverter a matriz.
    for (int i = 0; i < 3; i++) { invPV[i] = s[i] * aspect / t; invPV[4 + i] = u[i] / t; invPV[8 + i] = f[i]; }
}

void PoseActor(const Actor& a, float (*out)[3][4]) {
    Body b; b.angle[2] = a.angle; b.origin[0] = a.x; b.origin[1] = a.y;
    // O último quadro repete o primeiro no ciclo de andar: percorre keys-1 intervalos.
    int span = std::max(1, model.actions[a.action].keys - 1);
    float f = std::fmod(a.anim, (float)span); int k = (int)f;
    // Animate mistura prior -> inteiro(frame) pela fração, então o destino é k+1.
    model.Animate(a.action, a.action, (float)std::min(k + 1, model.actions[a.action].keys - 1) + (f - k), (float)k, b, out);
}

void Advance(Actor& a, double now, float dt) {
    int act = ACT_IDLE;
    if (a.dur > 0) {
        double k = std::min(1.0, (now - a.start) / a.dur);
        a.x = a.fx + (a.tx - a.fx) * (float)k; a.y = a.fy + (a.ty - a.fy) * (float)k; act = ACT_WALK;
        if (now > a.start + a.dur + 80) { a.dur = 0; act = ACT_IDLE; } // folga para o próximo passo chegar
    }
    if (act >= (int)model.actions.size()) act = 0;
    if (act != a.action) { a.action = act; a.anim = 0; }
    a.anim += dt * KEYS_PER_SECOND;
}

template <class T> T rd(const uint8_t* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
float Center(uint8_t t) { return (t + .5f) * TILE; }

bool OnMessage(int, const EmscriptenWebSocketMessageEvent* e, void*) {
    if (e->isText || e->numBytes < 1) return true;
    const uint8_t* d = e->data; uint32_t n = e->numBytes;
    if (d[0] == 1 && n == 5) myId = rd<uint32_t>(d + 1);
    else if (d[0] == 2 && n == 11) { // passo: id, origem, destino, duração
        auto it = actors.find(rd<uint32_t>(d + 1)); if (it == actors.end()) return true;
        Actor& a = it->second; a.fx = a.x; a.fy = a.y; a.tx = Center(d[7]); a.ty = Center(d[8]);
        a.start = emscripten_get_now(); a.dur = rd<uint16_t>(d + 9);
        float dx = (float)d[7] - d[5], dy = (float)d[8] - d[6];
        if (dx || dy) a.angle = std::atan2(dy, dx) * 57.2957795f + 90;
        if (it->first == myId) statSteps++;
    } else if (d[0] == 3 && n == 7) { Actor a; a.x = a.tx = Center(d[5]); a.y = a.ty = Center(d[6]); actors[rd<uint32_t>(d + 1)] = a; }
    else if (d[0] == 4 && n == 5) actors.erase(rd<uint32_t>(d + 1));
    else if (d[0] == 5 && n == 9) statRtt = emscripten_get_now() - rd<double>(d + 1);
    else if (d[0] == 6) statRejects++;
    return true;
}
bool OnOpen(int, const EmscriptenWebSocketOpenEvent*, void*) { online = true; return true; }
bool OnClose(int, const EmscriptenWebSocketCloseEvent*, void*) { online = false; actors.clear(); myId = 0; return true; }

GLuint Texture(int w, int h, const void* px, bool mip) {
    GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px); gpuBytes += (size_t)w * h * 4 * (mip ? 4 : 3) / 3;
    if (mip) glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mip ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mip ? GL_LINEAR : GL_NEAREST);
    return t;
}
} // namespace

API int poc_init(const char* canvas) {
    EmscriptenWebGLContextAttributes at; emscripten_webgl_init_context_attributes(&at);
    at.majorVersion = 2; at.antialias = true; at.alpha = false; at.powerPreference = EM_WEBGL_POWER_PREFERENCE_HIGH_PERFORMANCE;
    auto ctx = emscripten_webgl_create_context(canvas, &at); if (ctx <= 0) return 0;
    emscripten_webgl_make_context_current(ctx);
    progModel = Program(VS_MODEL, FS_MODEL); progGround = Program(VS_GROUND, FS_GROUND); if (!progModel || !progGround) return 0;
    uPV = glGetUniformLocation(progModel, "pv"); uBones = glGetUniformLocation(progModel, "bones"); uTex = glGetUniformLocation(progModel, "tex"); uCut = glGetUniformLocation(progModel, "cut");
    gPV = glGetUniformLocation(progGround, "pv"); gTex = glGetUniformLocation(progGround, "tex"); gTarget = glGetUniformLocation(progGround, "target");
    glGenVertexArrays(1, &groundVao);
    return 1;
}

API const char* poc_model_load(const uint8_t* data, int size) {
    static std::string err; err.clear();
    if (!model.Load(data, size, err)) return err.c_str();
    for (auto& m : model.meshes) {
        GpuMesh g; g.count = (int)m.vertices.size(); size_t bytes = m.vertices.size() * sizeof(Vertex); gpuBytes += bytes;
        glGenVertexArrays(1, &g.vao); glBindVertexArray(g.vao); glGenBuffers(1, &g.vbo); glBindBuffer(GL_ARRAY_BUFFER, g.vbo);
        glBufferData(GL_ARRAY_BUFFER, bytes, m.vertices.data(), GL_STATIC_DRAW);
        const int comps[] = {3, 3, 2, 1}, offs[] = {0, 12, 24, 32};
        for (int i = 0; i < 4; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, comps[i], GL_FLOAT, 0, sizeof(Vertex), (void*)(intptr_t)offs[i]); }
        gpu.push_back(g);
    }
    glGenTextures(1, &boneTex); glBindTexture(GL_TEXTURE_2D, boneTex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA32F, (int)model.bones.size() * 3, MAX_INSTANCES);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    boneData.resize(model.bones.size() * 12 * MAX_INSTANCES); gpuBytes += boneData.size() * 4;
    return err.c_str();
}
API int poc_mesh_count() { return (int)model.meshes.size(); }
API const char* poc_mesh_texture(int i) { return model.meshes[i].texture.c_str(); }
API int poc_action_keys(int a) { return a < (int)model.actions.size() ? model.actions[a].keys : 0; }
API int poc_bone_count() { return (int)model.bones.size(); }
API void poc_texture_rgba(int mesh, const uint8_t* px, int w, int h) { gpu[mesh].tex = Texture(w, h, px, true); }

// OZT: quatro bytes repetidos e um TGA sem compressão.
API int poc_texture_ozt(int mesh, const uint8_t* d, int n) {
    if (n < 22 || d[6] != 2) return 0;
    int w = rd<uint16_t>(d + 16), h = rd<uint16_t>(d + 18), bpp = d[20] / 8, at = 22 + d[4];
    if ((bpp != 3 && bpp != 4) || (long)at + (long)w * h * bpp > n) return 0;
    std::vector<uint8_t> o((size_t)w * h * 4); bool top = d[21] & 0x20;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        const uint8_t* s = d + at + ((top ? y : h - 1 - y) * w + x) * bpp; uint8_t* q = &o[(y * w + x) * 4];
        q[0] = s[2]; q[1] = s[1]; q[2] = s[0]; q[3] = bpp == 4 ? s[3] : 255;
    }
    gpu[mesh].tex = Texture(w, h, o.data(), true); gpu[mesh].alpha = true; return 1;
}

// Chão de teste: só mostra os atributos de colisão. Não é o terreno gráfico do jogo.
API int poc_ground(const uint8_t* att, int n) {
    if (n != 3 + 65536) return 0;
    std::vector<uint8_t> px(65536 * 4);
    for (int i = 0; i < 65536; i++) {
        uint8_t a = att[3 + i]; const uint8_t *c, blocked[] = {52, 50, 56}, safe[] = {84, 110, 122}, open[] = {92, 104, 74};
        c = (a & 12) ? blocked : (a & 1) ? safe : open; std::memcpy(&px[i * 4], c, 3); px[i * 4 + 3] = 255;
    }
    groundTex = Texture(256, 256, px.data(), false); return 1;
}

API void poc_camera(float az, float inc, float dist) { camAz += az; camInc = std::clamp(camInc + inc, .15f, 1.5f); camDist = std::clamp(camDist * dist, 250.f, 6000.f); }

API void poc_crowd(int n) {
    crowd.clear(); int side = (int)std::ceil(std::sqrt((float)n));
    for (int i = 0; i < std::min(n, MAX_INSTANCES - 64); i++) {
        Actor a; a.x = 14200 + (i % side - side / 2) * 160.f; a.y = 12700 + (i / side - side / 2) * 160.f;
        a.action = i % (int)model.actions.size(); a.anim = i * .37f; a.angle = i * 37.f; crowd.push_back(a);
    }
}

API void poc_frame(float dt, int w, int h) {
    double now = emscripten_get_now(); statDraws = statTris = 0;
    glViewport(0, 0, w, h); glEnable(GL_DEPTH_TEST); glClearColor(.09f, .10f, .13f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int stride = (int)model.bones.size() * 12, n = 0;
    float cx = 14200, cy = 12700;
    for (auto& [id, a] : actors) {
        Advance(a, now, dt); if (id == myId) { cx = a.x; cy = a.y; }
        if (n < MAX_INSTANCES) { PoseActor(a, scratch); std::memcpy(&boneData[n++ * stride], scratch, stride * 4); }
    }
    for (auto& a : crowd) if (n < MAX_INSTANCES) { a.anim += dt * KEYS_PER_SECOND; PoseActor(a, scratch); std::memcpy(&boneData[n++ * stride], scratch, stride * 4); }
    statPose = emscripten_get_now() - now; statInst = n;
    float PV[16]; BuildCamera(cx, cy, (float)w / std::max(1, h), PV);
    glActiveTexture(GL_TEXTURE0);
    if (groundTex) {
        glUseProgram(progGround); glUniformMatrix4fv(gPV, 1, 0, PV); glUniform1i(gTex, 0); glUniform2f(gTarget, target[0], target[1]);
        glBindTexture(GL_TEXTURE_2D, groundTex); glBindVertexArray(groundVao); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); statDraws++;
    }
    if (!n) return;
    glUseProgram(progModel); glUniformMatrix4fv(uPV, 1, 0, PV); glUniform1i(uTex, 0); glUniform1i(uBones, 1);
    glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, boneTex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, stride / 4, n, GL_RGBA, GL_FLOAT, boneData.data()); glActiveTexture(GL_TEXTURE0);
    for (auto& g : gpu) {
        if (!g.tex) continue; // malhas "hide" ficam sem textura
        glUniform1f(uCut, g.alpha ? .25f : 0.f); glBindTexture(GL_TEXTURE_2D, g.tex); glBindVertexArray(g.vao);
        glDrawArraysInstanced(GL_TRIANGLES, 0, g.count, n); statDraws++; statTris += g.count / 3 * n;
    }
}

API int poc_connect(const char* url) {
    EmscriptenWebSocketCreateAttributes a; emscripten_websocket_init_create_attributes(&a); a.url = url;
    sock = emscripten_websocket_new(&a); if (sock <= 0) return 0;
    emscripten_websocket_set_onopen_callback(sock, nullptr, OnOpen); emscripten_websocket_set_onmessage_callback(sock, nullptr, OnMessage);
    emscripten_websocket_set_onclose_callback(sock, nullptr, OnClose); return 1;
}
API void poc_ping() { if (!online) return; uint8_t b[9] = {2}; double t = emscripten_get_now(); std::memcpy(b + 1, &t, 8); emscripten_websocket_send_binary(sock, b, 9); }
API void poc_move(int x, int y) { if (!online) return; target[0] = x; target[1] = y; uint8_t b[3] = {1, (uint8_t)x, (uint8_t)y}; emscripten_websocket_send_binary(sock, b, 3); }

// x e y entre -1 e 1. Manda ao servidor só o pedido; quem decide é ele.
API void poc_click(float x, float y) {
    float d[3]; for (int i = 0; i < 3; i++) d[i] = invPV[8 + i] + invPV[i] * x + invPV[4 + i] * y;
    if (d[2] >= -1e-4f) return; float k = -eye[2] / d[2];
    int tx = (int)std::floor((eye[0] + d[0] * k) / TILE), ty = (int)std::floor((eye[1] + d[1] * k) / TILE);
    if (tx >= 0 && ty >= 0 && tx < 256 && ty < 256) poc_move(tx, ty);
}

API double poc_stat(int i) {
    auto me = actors.find(myId);
    switch (i) {
        case 0: return statPose; case 1: return statDraws; case 2: return statTris; case 3: return statInst;
        case 4: return (double)emscripten_get_heap_size(); case 5: return (double)mallinfo().uordblks; case 6: return (double)gpuBytes;
        case 7: return online; case 8: return statRtt; case 9: return me == actors.end() ? -1 : me->second.x / TILE;
        case 10: return me == actors.end() ? -1 : me->second.y / TILE; case 11: return (double)actors.size();
        case 12: return statSteps; case 13: return statRejects;
    }
    return 0;
}

// Para os testes: uma pose sem corpo, comparável com o motor JS, e o tempo de muitas poses.
API float* poc_pose(int action, float frame, float prior) { model.Animate(action, action, frame, prior, Body(), scratch); return &scratch[0][0][0]; }
API double poc_bench_pose(int n) {
    double t = emscripten_get_now(); volatile float sink = 0;
    for (int i = 0; i < n; i++) { int a = i % (int)model.actions.size(), k = std::max(1, model.actions[a].keys - 1); int f = i % k; model.Animate(a, a, f + 1 + .37f, (float)f, Body(), scratch); sink = sink + scratch[1][0][3]; }
    return emscripten_get_now() - t;
}
