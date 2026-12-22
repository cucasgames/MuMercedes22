#include "world.h"
#include "fx.h"
#include "gl_util.h"
#include "mu_math.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <emscripten/emscripten.h>
#include <map>
#define API extern "C" EMSCRIPTEN_KEEPALIVE
using namespace mu;

namespace world {
Terrain terrain; int visibleObjects = 0;
namespace {
constexpr int TILES = 48, TILE_PX = 256;
constexpr float TICKS = 25; // quadros por segundo do jogo original. ESTIMADO
// CreateObject, 0x014DB35A: velocidade padrão 0,16 e 0,3 em lampiões, placas e velas; e a malha que o mapa 1 soma como luz.
float ObjectSpeed(int world, int type) { return world == 1 && (type == 90 || type == 96 || type == 97 || type == 150) ? .3f : .16f; }
int BlendMesh(int type) { switch (type) { case 52: case 90: case 150: return 1; case 98: case 119: return 2; case 105: return 3; case 117: case 122: return 4; case 118: return 8; } return -1; }
struct ObjMesh { std::string texture; GLuint vao = 0, vbo = 0, tex = 0; int count = 0; bool alpha = false, bright = false, known = false; }; // known: o main.exe diz qual malha é luz
struct Instance { float m[3][4], light[3]; };
struct Placed { Instance i; float radius; int type; };
struct ObjType { Model model; std::vector<int> meshes; std::vector<int> placed; float radius = 0; int first = 0, visible = 0, row = 0; float keys = 4; bool blend = false; };
std::map<int, ObjType> types; std::vector<ObjMesh> meshes; std::vector<Placed> placed;
GLuint progGround, progGrass, progObj, vaoGround, vaoGrass, texTiles, texCells, texWall, texBones, vboInst, grassTex[2] = {0, 0};
int grassCount[2] = {0, 0}, boneWidth = 1; float tileScale[TILES], target[2] = {-1, -1}; bool showWall = false, ready = false;
std::map<std::pair<GLuint, std::string>, GLint> locs;
GLint U(GLuint p, const char* n) { auto [it, fresh] = locs.try_emplace({p, n}, 0); if (fresh) it->second = glGetUniformLocation(p, n); return it->second; }

// Luz dos fogos e lampiões, por vértice do chão.
#define LAMPS "uniform vec4 lampAt[24]; uniform vec3 lampRgb[24]; uniform int lamps; vec3 Lamps(vec2 p){ vec3 s=vec3(0.); for(int i=0;i<lamps;i++) s+=lampRgb[i]*max(0.,1.-distance(p/100.,lampAt[i].xy)/lampAt[i].z); return s; }\n"
#define FADE "uniform vec3 eye; uniform vec2 fade; vec3 Fade(vec3 c, vec3 p){ return c*(1.-smoothstep(fade.x,fade.y,distance(p,eye))); }\n"
const char* VS_GROUND = "#version 300 es\nprecision highp float;\n" LAMPS R"(layout(location=0) in vec3 p; layout(location=1) in vec3 l; uniform mat4 pv; out vec3 light, pos;
void main(){ light=l+Lamps(p.xy); pos=p; gl_Position=pv*vec4(p,1.); })";
const char* FS_GROUND = "#version 300 es\nprecision highp float; precision highp sampler2DArray; in vec3 light, pos; out vec4 o;\n" FADE R"(
uniform sampler2DArray tiles; uniform highp sampler2D cells, wall; uniform float scale[48]; uniform float time, showWall; uniform vec2 target;
vec3 Tile(int i, vec2 c, vec2 dx, vec2 dy){ if(i>47) return vec3(0.); float s=scale[i]; vec2 u=c*s; if(i==5) u.x+=fract(time*.05); return textureGrad(tiles,vec3(u,float(i)),dx*s,dy*s).rgb; }
void main(){
  vec2 c=pos.xy/100.; ivec2 t=ivec2(floor(c)), m=ivec2(255); vec2 f=c-vec2(t), dx=dFdx(c), dy=dFdy(c);
  vec4 a=texelFetch(cells,min(t,m),0), b=texelFetch(cells,min(t+ivec2(1,0),m),0), d=texelFetch(cells,min(t+ivec2(0,1),m),0), e=texelFetch(cells,min(t+1,m),0);
  float k=mix(mix(a.b,b.b,f.x),mix(d.b,e.b,f.x),f.y); int l1=int(a.r*255.+.5), l2=int(a.g*255.+.5);
  vec3 r=Tile(l1,c,dx,dy); if(l2<48&&k>0.) r=mix(r,Tile(l2,c,dx,dy),k);
  r*=light; if(showWall>0.) r=mix(r,texture(wall,c/256.).rgb,.55);
  if(floor(c)==target){ vec2 g=abs(f-.5); r+=vec3(.5,.38,.1)*smoothstep(.36,.48,max(g.x,g.y)); }
  o=vec4(Fade(r,pos),1.);
})";
const char* VS_GRASS = "#version 300 es\nprecision highp float;\n" LAMPS R"(layout(location=0) in vec3 p; layout(location=1) in vec3 l; layout(location=2) in vec3 t; uniform mat4 pv; uniform float time; out vec2 uv; out vec3 light, pos;
void main(){ vec3 q=p; q.y+=t.z*sin(time*2.+p.x*.05)*10.; uv=t.xy; light=l+Lamps(p.xy); pos=q; gl_Position=pv*vec4(q,1.); })";
const char* FS_GRASS = "#version 300 es\nprecision highp float; in vec2 uv; in vec3 light, pos; uniform sampler2D tex; out vec4 o;\n" FADE
    "void main(){ vec4 c=texture(tex,uv); if(c.a<.25) discard; o=vec4(Fade(c.rgb*light,pos),1.); }";
const char* VS_OBJ = R"(#version 300 es
precision highp float; precision highp sampler2D;
layout(location=0) in vec3 p; layout(location=1) in vec3 n; layout(location=2) in vec2 t; layout(location=3) in float bone;
layout(location=4) in vec4 A; layout(location=5) in vec4 B; layout(location=6) in vec4 C; layout(location=7) in vec3 l;
uniform mat4 pv; uniform sampler2D bones; uniform int row; uniform float scroll; out vec2 uv; out vec3 light, pos;
void main(){
  int i=int(bone)*3; vec4 a=texelFetch(bones,ivec2(i,row),0), b=texelFetch(bones,ivec2(i+1,row),0), c=texelFetch(bones,ivec2(i+2,row),0), q=vec4(p,1.);
  q=vec4(dot(a,q),dot(b,q),dot(c,q),1.); vec3 m=vec3(dot(a.xyz,n),dot(b.xyz,n),dot(c.xyz,n));
  pos=vec3(dot(A,q),dot(B,q),dot(C,q)); m=normalize(vec3(dot(A.xyz,m),dot(B.xyz,m),dot(C.xyz,m)));
  light=min(l*max(dot(vec3(1.3,0.,2.),m)*.8+.4,.2),1.); uv=vec2(t.x,t.y+scroll); gl_Position=pv*vec4(pos,1.);
})";
const char* FS_OBJ = "#version 300 es\nprecision highp float; in vec2 uv; in vec3 light, pos; uniform sampler2D tex; uniform float cut, bright; out vec4 o;\n" FADE
    "void main(){ vec4 c=texture(tex,uv); if(c.a<cut) discard; o=vec4(Fade(bright>0.?c.rgb*bright:c.rgb*light,pos),c.a); }";

size_t ownBytes = 0; std::vector<GLuint> ownBuffers, ownArrays, ownTextures; // para trocar de mapa
GLuint Buffer(GLenum kind, const void* d, size_t n) { GLuint b; glGenBuffers(1, &b); ownBuffers.push_back(b); glBindBuffer(kind, b); glBufferData(kind, n, d, GL_STATIC_DRAW); gpuBytes += n; return b; }
void Attribs(int stride, std::initializer_list<int> sizes) {
    int i = 0; size_t off = 0; for (int n : sizes) { glEnableVertexAttribArray(i); glVertexAttribPointer(i++, n, GL_FLOAT, 0, stride, (void*)off); off += n * 4; }
}
GLuint Cells(const uint8_t* px, GLenum filter) {
    GLuint t; glGenTextures(1, &t); ownTextures.push_back(t); glBindTexture(GL_TEXTURE_2D, t); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, MAP, MAP, 0, GL_RGBA, GL_UNSIGNED_BYTE, px); gpuBytes += CELLS * 4; ownBytes += CELLS * 4;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter); return t;
}
void Common(GLuint p, const View& v) { glUseProgram(p); glUniformMatrix4fv(U(p, "pv"), 1, 0, v.pv); glUniform3fv(U(p, "eye"), 1, v.eye); glUniform2fv(U(p, "fade"), 1, v.fade); }
void Lamps(GLuint p) { const float *at, *rgb; int n = fx::Lights(&at, &rgb); glUniform1i(U(p, "lamps"), n); if (n) { glUniform4fv(U(p, "lampAt"), n, at); glUniform3fv(U(p, "lampRgb"), n, rgb); } }

void BuildGround() {
    std::vector<float> v; v.reserve(CELLS * 6); std::vector<uint32_t> ix;
    for (int y = 0; y < MAP; y++) for (int x = 0; x < MAP; x++) { int i = y * MAP + x; const float* l = &terrain.light[i * 3]; for (float f : {x * 100.f, y * 100.f, terrain.height[i], l[0], l[1], l[2]}) v.push_back(f); }
    // Blocos de 16x16 casas em sequência, para descartar os que estão fora da tela.
    for (int by = 0; by < MAP; by += 16) for (int bx = 0; bx < MAP; bx += 16)
        for (int y = by; y < by + 16; y++) for (int x = bx; x < bx + 16; x++) { if (x == 255 || y == 255) { for (int k = 0; k < 6; k++) ix.push_back(0); continue; }
            uint32_t i = y * MAP + x; for (uint32_t k : {i, i + 1, i + 257, i, i + 257, i + 256}) ix.push_back(k); }
    glGenVertexArrays(1, &vaoGround); ownArrays.push_back(vaoGround); glBindVertexArray(vaoGround); Buffer(GL_ARRAY_BUFFER, v.data(), v.size() * 4); Attribs(24, {3, 3}); Buffer(GL_ELEMENT_ARRAY_BUFFER, ix.data(), ix.size() * 4);
    std::vector<uint8_t> px(CELLS * 4), wp(CELLS * 4);
    for (int i = 0; i < CELLS; i++) {
        uint8_t* p = &px[i * 4]; p[0] = terrain.layer1[i]; p[1] = terrain.layer2[i]; p[2] = terrain.alpha[i]; p[3] = 255;
        const uint8_t blocked[] = {200, 40, 40, 255}, safe[] = {60, 140, 255, 255}, open[] = {60, 170, 70, 255}; std::memcpy(&wp[i * 4], terrain.wall[i] & 12 ? blocked : terrain.wall[i] & 1 ? safe : open, 4);
    }
    glBindVertexArray(0); texCells = Cells(px.data(), GL_NEAREST); texWall = Cells(wp.data(), GL_NEAREST);
}

// Uma folha por casa de grama, na diagonal, com 128 de altura e inclinada 50, como o modo original.
void BuildGrass() {
    std::vector<float> v[2];
    for (int y = 0; y < MAP - 1; y++) for (int x = 0; x < MAP - 1; x++) {
        int i = y * MAP + x, k = terrain.layer1[i]; if (k > 1 || terrain.alpha[i] || terrain.alpha[i + 1] || terrain.alpha[i + 256] || terrain.alpha[i + 257]) continue;
        float u = ((y * 7 + 3) % 4) * .25f + x * .25f; int c[2] = {i, i + 257};
        for (int q : {0, 1, 3, 0, 3, 2}) { // 0 e 1: base; 2 e 3: topo
            int e = c[q & 1], top = q >> 1; const float* l = &terrain.light[e * 3];
            for (float f : {(e % MAP) * 100.f - top * 50, (e / MAP) * 100.f, terrain.height[e] + top * 128, l[0], l[1], l[2], u + (q & 1) * .25f, top ? .01f : .99f, (float)top}) v[k].push_back(f);
        }
    }
    grassCount[0] = (int)v[0].size() / 9; grassCount[1] = (int)v[1].size() / 9; v[0].insert(v[0].end(), v[1].begin(), v[1].end()); if (v[0].empty()) return;
    glGenVertexArrays(1, &vaoGrass); ownArrays.push_back(vaoGrass); glBindVertexArray(vaoGrass); Buffer(GL_ARRAY_BUFFER, v[0].data(), v[0].size() * 4); Attribs(36, {3, 3, 3}); glBindVertexArray(0);
}
struct Frustum { float p[6][4];
    explicit Frustum(const float* m) { for (int i = 0; i < 6; i++) { float s = i & 1 ? -1.f : 1.f, l = 0; for (int k = 0; k < 4; k++) p[i][k] = m[k * 4 + 3] + s * m[k * 4 + i / 2]; l = std::sqrt(p[i][0] * p[i][0] + p[i][1] * p[i][1] + p[i][2] * p[i][2]); for (float& f : p[i]) f /= l; } }
    bool Sphere(float x, float y, float z, float r) const { for (auto& q : p) if (q[0] * x + q[1] * y + q[2] * z + q[3] < -r) return false; return true; } };
} // namespace

bool Init() { progGround = Program(VS_GROUND, FS_GROUND); progGrass = Program(VS_GRASS, FS_GRASS); progObj = Program(VS_OBJ, FS_OBJ); return progGround && progGrass && progObj; }
bool Ready() { return ready; }
void Target(int x, int y) { target[0] = x; target[1] = y; }

bool Ray(const float* eye, const float* dir, float* hit) {
    auto under = [&](float t) { return eye[2] + dir[2] * t < terrain.HeightAt(eye[0] + dir[0] * t, eye[1] + dir[1] * t); };
    float len = std::sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]), step = 25 / len, t = 0, end = 15000 / len;
    while (t < end && !under(t)) t += step; if (t >= end || t == 0) return false;
    float a = t - step, b = t; for (int i = 0; i < 12; i++) { float m = (a + b) / 2; (under(m) ? b : a) = m; }
    hit[0] = eye[0] + dir[0] * b; hit[1] = eye[1] + dir[1] * b; return true;
}

void Draw(const View& v) {
    if (!ready) return;
    Frustum fr(v.pv); glEnable(GL_DEPTH_TEST); glDisable(GL_BLEND); glDepthMask(1);
    auto useBones = [&] { glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, texBones); glActiveTexture(GL_TEXTURE0); };

    // Objetos visíveis. O telhado some quando o herói pisa no piso 4, que é o interior das casas.
    int hx = std::clamp((int)(v.hero[0] / 100), 0, 255), hy = std::clamp((int)(v.hero[1] / 100), 0, 255); bool inside = terrain.layer1[hy * MAP + hx] == 4;
    static std::vector<Instance> buf; static float pose[MAX_BONES][3][4]; buf.clear(); useBones(); glActiveTexture(GL_TEXTURE1);
    for (auto& [id, t] : types) {
        t.first = (int)buf.size(); t.visible = 0; if (inside && (id == 125 || id == 126)) continue;
        for (int k : t.placed) { const Placed& p = placed[k]; float x = p.i.m[0][3], y = p.i.m[1][3], z = p.i.m[2][3], d = std::hypot(x - v.eye[0], y - v.eye[1], z - v.eye[2]);
            if (d - p.radius < v.fade[1] && fr.Sphere(x, y, z, p.radius)) buf.push_back(p.i); } // a luz do objeto é a do terreno, sem as lâmpadas (0x015F93CF)
        t.visible = (int)buf.size() - t.first; if (!t.visible) continue;
        int span = std::max(1, t.model.actions[0].keys - 1); float f = (float)std::fmod(v.time * t.keys, span); int k = (int)f;
        t.model.Animate(0, 0, (float)std::min(k + 1, t.model.actions[0].keys - 1) + (f - k), (float)k, Body(), pose);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, t.row, (int)t.model.bones.size() * 3, 1, GL_RGBA, GL_FLOAT, pose);
    }
    visibleObjects = (int)buf.size(); glActiveTexture(GL_TEXTURE0);
    glBindBuffer(GL_ARRAY_BUFFER, vboInst); glBufferData(GL_ARRAY_BUFFER, buf.size() * sizeof(Instance), buf.data(), GL_STREAM_DRAW);
    Common(progObj, v); glUniform1i(U(progObj, "tex"), 0); glUniform1i(U(progObj, "bones"), 1);
    auto objects = [&](auto pass, float bright) {
        glUseProgram(progObj); glUniform1f(U(progObj, "bright"), bright); glUniform1f(U(progObj, "scroll"), 0);
        for (auto& [id, t] : types) if (t.visible) for (int k : t.meshes) { ObjMesh& g = meshes[k]; if (!g.tex || !pass(g)) continue;
            glBindVertexArray(g.vao); glBindBuffer(GL_ARRAY_BUFFER, vboInst);
            for (int i = 0; i < 4; i++) glVertexAttribPointer(4 + i, i < 3 ? 4 : 3, GL_FLOAT, 0, sizeof(Instance), (void*)(t.first * sizeof(Instance) + i * 16));
            glUniform1i(U(progObj, "row"), t.row); if (g.bright) { glUniform1f(U(progObj, "bright"), fx::Glow(id)); glUniform1f(U(progObj, "scroll"), fx::Scroll(id)); } glUniform1f(U(progObj, "cut"), g.alpha ? .25f : 0); glBindTexture(GL_TEXTURE_2D, g.tex);
            glDrawArraysInstanced(GL_TRIANGLES, 0, g.count, t.visible); statDraws++; statTris += g.count / 3 * t.visible; }
    };
    objects([](ObjMesh& g) { return !g.alpha && !g.bright; }, 0);

    Common(progGround, v); Lamps(progGround); GLuint p = progGround; glUniform1f(U(p, "time"), (float)std::fmod(v.time, 20)); glUniform1f(U(p, "showWall"), showWall); glUniform2fv(U(p, "target"), 1, target); glUniform1fv(U(p, "scale"), TILES, tileScale);
    glUniform1i(U(p, "tiles"), 0); glUniform1i(U(p, "cells"), 1); glUniform1i(U(p, "wall"), 2);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texTiles); glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, texCells); glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, texWall); glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(vaoGround);
    for (int b = 0; b < 256; ) { // junta blocos visíveis vizinhos em uma chamada
        auto seen = [&](int i) { float x = (i % 16) * 1600 + 800, y = (i / 16) * 1600 + 800; return fr.Sphere(x, y, terrain.HeightAt(x, y), 1300) && std::hypot(x - v.eye[0], y - v.eye[1]) < v.fade[1] + 1300; };
        if (!seen(b)) { b++; continue; } int e = b + 1; while (e < 256 && seen(e)) e++;
        glDrawElements(GL_TRIANGLES, (e - b) * 1536, GL_UNSIGNED_INT, (void*)(intptr_t)(b * 1536 * 4)); statDraws++; statTris += (e - b) * 512; b = e;
    }
    if (vaoGrass && v.grass) { Common(progGrass, v); Lamps(progGrass); glUniform1f(U(progGrass, "time"), (float)std::fmod(v.time, 3600)); glUniform1i(U(progGrass, "tex"), 0); glBindVertexArray(vaoGrass);
        for (int i = 0; i < 2; i++) if (grassTex[i] && grassCount[i]) { glBindTexture(GL_TEXTURE_2D, grassTex[i]); glDrawArrays(GL_TRIANGLES, i ? grassCount[0] : 0, grassCount[i]); statDraws++; statTris += grassCount[i] / 3; } }
    useBones(); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); objects([](ObjMesh& g) { return g.alpha && !g.bright; }, 0);
    glDepthMask(0); glBlendFunc(GL_ONE, GL_ONE); objects([](ObjMesh& g) { return g.bright; }, 1); glDepthMask(1); glDisable(GL_BLEND);
}
} // namespace world

using namespace world;
static std::string error;
// Solta tudo do mapa atual, menos as texturas de modelo, que o carregador solta com poc_texture_free.
API void world_reset() {
    ready = false; gpuBytes -= ownBytes; ownBytes = 0;
    for (GLuint b : ownBuffers) if (b != vboInst) { GLint n = 0; glBindBuffer(GL_ARRAY_BUFFER, b); glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &n); gpuBytes -= n; }
    glDeleteTextures((GLsizei)ownTextures.size(), ownTextures.data()); glDeleteBuffers((GLsizei)ownBuffers.size(), ownBuffers.data()); glDeleteVertexArrays((GLsizei)ownArrays.size(), ownArrays.data());
    ownTextures.clear(); ownBuffers.clear(); ownArrays.clear(); types.clear(); meshes.clear(); placed.clear(); terrain = Terrain();
    texTiles = texCells = texWall = texBones = vaoGround = vaoGrass = vboInst = 0; grassTex[0] = grassTex[1] = 0; grassCount[0] = grassCount[1] = 0; boneWidth = 1; Target(-1, -1);
}
API const char* world_error() { return error.c_str(); }
API int world_map(const uint8_t* d, int n) { return terrain.LoadMap(d, n, error); }
API int world_wall(const uint8_t* d, int n) { return terrain.LoadWall(d, n, error); }
API int world_objects(const uint8_t* d, int n) { return terrain.LoadObjects(d, n, error); }
API int world_height(const uint8_t* d, int n) { return terrain.LoadHeight(d, n, error); }
API int world_light(const uint8_t* d, int n) { return terrain.BakeLight(d, n, error); }
API float world_height_at(float x, float y) { return terrain.HeightAt(x * 100, y * 100); }
API void world_show_wall(int on) { showWall = on; }
// Casa mais cheia de objetos, para a visita começar em um lugar interessante.
API int world_busy() { std::vector<int> n(256); int b = 136; for (auto& o : terrain.objects) if (o.pos[0] >= 0 && o.pos[1] >= 0 && o.pos[0] < 25600 && o.pos[1] < 25600) { int k = (int)(o.pos[1] / 1600) * 16 + (int)(o.pos[0] / 1600); if (++n[k] > n[b]) b = k; } return b; }
API int world_visible() { return visibleObjects; }
// Próximo número de objeto maior que "after" usado no mapa, ou -1.
API int world_next_type(int after) { int r = -1; for (auto& o : terrain.objects) if (o.type > after && (r < 0 || o.type < r)) r = o.type; return r; }
API const char* world_model_name(int w, int type) { static std::string s; s = ObjectModelName(w, type); return s.c_str(); }
API int world_model(int world, int type, const uint8_t* d, int n) {
    ObjType t; if (!t.model.Load(d, n, error)) return -1; if (t.model.bones.empty() || t.model.actions.empty()) { error = "objeto sem ossos ou acoes"; return -1; }
    t.keys = ObjectSpeed(world, type) * TICKS; int lamp = world == 1 ? BlendMesh(type) : -1, order = 0; t.blend = lamp >= 0;
    static float pose[MAX_BONES][3][4]; t.model.Animate(0, 0, 0, 0, Body(), pose);
    for (auto& m : t.model.meshes) {
        for (auto& x : m.vertices) { auto& b = pose[(int)x.bone]; float r = 0; for (int i = 0; i < 3; i++) { float c = b[i][0] * x.pos[0] + b[i][1] * x.pos[1] + b[i][2] * x.pos[2] + b[i][3]; r += c * c; } t.radius = std::max(t.radius, r); }
        ObjMesh g; g.known = t.blend; g.bright = order++ == lamp; g.texture = m.texture; g.count = (int)m.vertices.size(); if (g.count) { g.vao = VertexArray(m.vertices, &g.vbo); ownArrays.push_back(g.vao); ownBuffers.push_back(g.vbo); for (int i = 4; i < 8; i++) { glEnableVertexAttribArray(i); glVertexAttribDivisor(i, 1); } }
        t.meshes.push_back((int)meshes.size()); meshes.push_back(g); std::vector<Vertex>().swap(m.vertices);
    }
    t.radius = std::sqrt(t.radius) * 1.2f; types[type] = std::move(t); return (int)meshes.size();
}
API int world_mesh_count() { return (int)meshes.size(); }
API const char* world_mesh_texture(int i) { return meshes[i].texture.c_str(); }
API void world_mesh_use(int i, int tex, int alpha, int bright) { if (!meshes[i].count) return; meshes[i].tex = textures[tex]; meshes[i].alpha = alpha; if (!meshes[i].known) meshes[i].bright = bright; }
API void world_tile(int i, const uint8_t* rgba, int width) { // sempre 256x256; width é a largura original
    if (!texTiles) { glGenTextures(1, &texTiles); ownTextures.push_back(texTiles); glBindTexture(GL_TEXTURE_2D_ARRAY, texTiles); glTexStorage3D(GL_TEXTURE_2D_ARRAY, 9, GL_RGBA8, TILE_PX, TILE_PX, TILES); gpuBytes += (size_t)TILE_PX * TILE_PX * 4 * TILES * 4 / 3; ownBytes += (size_t)TILE_PX * TILE_PX * 4 * TILES * 4 / 3; for (float& s : tileScale) s = .25f; }
    glBindTexture(GL_TEXTURE_2D_ARRAY, texTiles); glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, i, TILE_PX, TILE_PX, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba); tileScale[i] = 64.f / width;
}
API int world_tile_used(int i) { for (int c = 0; c < CELLS; c++) if (terrain.layer1[c] == i || (terrain.layer2[c] == i && terrain.alpha[c])) return 1; return 0; }
API void world_grass(int i, int tex) { grassTex[i] = textures[tex]; }
API void world_ready() {
    if (texTiles) { glBindTexture(GL_TEXTURE_2D_ARRAY, texTiles); glGenerateMipmap(GL_TEXTURE_2D_ARRAY); glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameterf(GL_TEXTURE_2D_ARRAY, 0x84FE, 8); }
    int row = 0; for (auto& [id, t] : types) { t.row = row++; boneWidth = std::max(boneWidth, (int)t.model.bones.size() * 3); }
    for (auto& o : terrain.objects) { auto it = types.find(o.type); if (it == types.end()) continue; Placed p; p.type = o.type; AngleMatrix(o.angle, p.i.m);
        for (int r = 0; r < 3; r++) { for (int c = 0; c < 3; c++) p.i.m[r][c] *= o.scale; p.i.m[r][3] = o.pos[r]; } terrain.LightAt(o.pos[0], o.pos[1], p.i.light); p.radius = it->second.radius * o.scale; it->second.placed.push_back((int)placed.size()); placed.push_back(p); }
    glGenTextures(1, &texBones); ownTextures.push_back(texBones); glBindTexture(GL_TEXTURE_2D, texBones); glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA32F, boneWidth, std::max(1, row)); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glGenBuffers(1, &vboInst); ownBuffers.push_back(vboInst); BuildGround(); BuildGrass(); ready = true;
}
