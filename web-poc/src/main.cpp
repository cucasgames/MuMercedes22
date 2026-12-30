// Cliente da PoC: WebGL2, câmera, skinning na GPU e rede. Roda no navegador via WebAssembly.
#include "bmd.h"
#include "decrypt.h"
#include "fx.h"
#include "cloth.h"
#include "gl_util.h"
#include "magic.h"
#include "mu_math.h"
#include "world.h"
#include <GLES3/gl3.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <emscripten/emscripten.h>
#include <emscripten/heap.h>
#include <emscripten/html5.h>
#include <emscripten/websocket.h>
#include <malloc.h>
#include <map>

using namespace mu;
#define API extern "C" EMSCRIPTEN_KEEPALIVE

std::vector<GLuint> textures; std::map<GLuint, size_t> textureBytes; std::map<GLuint, std::array<int, 2>> textureSize; size_t gpuBytes = 0; int statDraws = 0, statTris = 0;

namespace {
constexpr float TILE = 100.0f;       // TERRAIN_SCALE, zSources/ClientDLL/MainGame.h
constexpr int MAX_INSTANCES = 1024;
constexpr float IDLE_KEYS = 7.0f;    // PlaySpeed 0,28 das ações do jogador (0x01641BCA) a 25 quadros por segundo; a base 25 é ESTIMADA

struct GpuMesh { std::string texture; GLuint vao = 0, vbo = 0, tex = 0; int kind = 0, count = 0, mode = 0, tint = 0; bool cell = false, held = false; float slide[2] = {}; }; // mode: 0 opaca, 1 recorte, 2 luz somada; held: presa a um osso (asa, arma, escudo)
struct Layer { int mesh, wave; float rgb[3]; GLuint tex = 0; float alpha = -1, lo = 1, hi = 1, speed = 0; int frames = 0; bool lum = false; float slide[2] = {}; }; std::vector<Layer> layers; GLuint waveTex[9] = {}; // brilho por nível: 1 CHROME, 2 METAL, 3 CHROME2, 4 CHROME4; 5 CHROME3 dos itens de conjunto; 6 a própria textura, dos excelentes; 7 e 8 as peças do +15
struct Skeleton { Model model; };
// Um tipo de personagem: um esqueleto, as ações de parado e andar e as peças que usam os ossos dele.
// Arma ou asa: modelo próprio preso a um osso; os ossos dela vêm depois dos do corpo.
// Cada uma tem dois lugares: [0] em uso, fora da cidade; [1] guardada, na área segura. Osso -1 esconde.
struct Spot { int bone, type; float at[3]; }; // ponto de luz preso a um osso, ver Sparks
struct Extra { int skeleton, base; float keys; int bone[2]; float at[2][3][4]; };
// Golpes de um tipo: ação de cada um (o golpe n usa blows[n % quantos], ou um sorteio), quadros por segundo e quanto a velocidade de ataque soma; choque e morte.
struct Fight { std::vector<int> blows; bool draw = false; float keys = 0, perSpeed = 0; int shock = -1, die = -1; float shockKeys = 0, dieKeys = 0; };
struct Move { int act = -1; float keys = 0; }; // ação de andar e quadros por segundo dela
struct Kind { int skeleton, idle, walk; float unitsPerKey, scale = 1, idleKeys = IDLE_KEYS, walkKeys = 0, z = 0; int bones = 0; std::vector<Extra> extra; Move moves[4][3]; int aura = 0; float box[2][3] = {}; std::vector<Spot> spots; Fight fight; std::vector<cloth::Sheet> capes; }; // moves: parado, andando e correndo na área segura, fora dela, na água e no céu (SetPlayerWalk, 0x011713BA); aura: nível do conjunto completo; walkKeys 0: pelo passo do pé
// Montaria em uso. rate: quadros por segundo de cada ação dela; hands: ações da pessoa montada parada, andando, correndo e golpeando, conforme as armas (0x00DDCC2C).
struct Mount { int kind = -1, seat = -1, action = 0; float own = 0, z = 0, anim = 0, rate[8] = {}, at[3] = {}; int hands[4] = {}; double off = 0; fx::Trail2 shine; bool on() const { return kind >= 0 && off <= 0; } }; // off: some enquanto a pessoa ataca, por 3 segundos (0x01173ED0 e 0x00E154CE)
// Ajudante ou espírito que acompanha a pessoa. way 0: voa acima dela (PetActionStand, 0x01076B37); 1: ronda perto do chão (PetActionCollecter, 0x0106F7E3); 2: corvo, pousado no ombro (0x007310D0); 3: MUUN, que fica no lugar e segue quando a pessoa se afasta (0x006E8461 e 0x006E9748).
struct Pet { int kind = -1, way = 0, bone = -1; float own = 1; float pos[3] = {}, angle = 0, anim = 0, keys = 0, speed = 0, plus = 0, high = 0; bool set = false, halt = false; uint32_t prey = 0; double from = 0; bool wide = false; float off[3] = {}, rate[5] = {}, vel[3] = {}, rest = 0; int act = 0; bool shy = false; fx::Motes motes; }; // shy: MUUN que só aparece quando ataca (0x006E81B2)
// Caminho como no cliente original, copiado do PathSystem do servidor (0x1406C22A0): a cada 40 ms anda para o próximo de quatro pontos de uma curva que passa pelas casas e vira no máximo metade do que falta.
struct Way { std::vector<std::array<float, 2>> at; int seg = 1, sub = 0; float x = 0, y = 0, ox = 0, oy = 0, dx = 0, dy = 1, angle = 0, was = 0; double t = 0; bool more = false, done = false; float next[2] = {}; };
struct Actor {
    Mount mount; Pet pets[5]; Way way; bool run = false; float tint[3] = {-1, 0, 0}; float ex = 0, ey = 0; // tint: cor do corpo com um mal (0x0160464C), que toma o lugar da luz do lugar; -1, nenhuma
    // ex, ey: o que falta para o centro da casa quando um golpe interrompe o passo
    int old = -1, was = 0; float mix = 1; // ação e quadro anteriores: o primeiro intervalo da ação nova parte da pose antiga
    int kind = 0, type = 0; float x = 0, y = 0, fx = 0, fy = 0, tx = 0, ty = 0, angle = 0, speed = 0;
    double start = 0, dur = 0, still = 0; float anim = 0; int action = 0;
    float lift = -1e9f, size = 0; // animais: altura e tamanho próprios
    bool scene = false, town = true; // town: na área segura, com as armas guardadas
    enum { FREE, SWING, SHOCK, DEAD }; int state = FREE, blows = 0, queued = -1; float rate = 0, turn = 0; bool asked = false; bool blade = false; int side = -1; // blade: a arma deixa rastro; side: time no Battle Soccer, que veste a capa dele
    // state:  ação que toca uma vez; queued: golpe que chegou antes de o anterior acabar, com a velocidade de ataque
    float top = 0; // ponto mais alto do corpo acima do chão, para o nome
};

// Item ou zen no chão. No ar gira e cai; no chão fica no ângulo do item. zen: valor, que decide quantas moedas se veem.
struct Loot { int kind = 0, group = 0, zen = 0; float x = 0, y = 0, z = 0, speed = 0, rest[3] = {}, scale = 1; bool air = false; double wait = 0; };
constexpr float LIFT[] = {-160, -100, -50, -70, 0}; // grupos 7 a 11, modelados sobre o corpo: 0x016148C4

struct Bust { int kind = -1, action = 0; float anim = 0, rect[4] = {}, cam[3] = {}, angle[3] = {}, scale = 1; } bust;
std::vector<Skeleton> skeletons; std::vector<Kind> kinds; std::vector<GpuMesh> gpu; int strideBones = 0;
GLuint progModel, boneTex;
GLint uLit, uPV, uBase, uBones, uTex, uCut, uEye, uFade, uWave, uTime, uTint, uCell, uMine, uMist, uHeld; float cellAt[2] = {}; GLuint cellTex = 0; // desenho das cartas da 5ª classe: a casa da folha e a folha apagada
const uint32_t SCENE = 0xFFFFFFFF; // id do personagem das cenas de seleção e criação
std::map<uint32_t, int> rests; // pose de descanso trocada pelo servidor: 2, portão do castelo aberto (0x00B1D972); -2, estátua fora do cerco (0x00B1DAFC). Nenhum dos dois pode ser escolhido
std::map<uint32_t, Loot> loots; std::map<uint32_t, Actor> actors; std::vector<Actor> crowd; std::map<int, int> typeKind; int boidKind[8] = {-1, -1, -1, -1, -1, -1, -1, -1}; // 0 anda, 1 voa, 2 a 7 peixes de Atlans
std::vector<float> boneData; float scratch[MAX_BONES][3][4];
uint32_t myId = 0, prey = 0; // prey: monstro que o jogador mandou atacar
EMSCRIPTEN_WEBSOCKET_T sock = 0; bool online = false; std::string lastError;
float camAz_ = -0.7853982f, camInc_ = 0.7243116f, camDist_ = 1300, look[2] = {-1, -1}, view[7] = {}; // view: olho, ângulos X e Z, campo de visão e opções (1 cobre telas largas, 2 sem capim) de uma cena fixa
double clock_ = 0;
float invPV[16], eye[3], lastPV[16]; double statPose = 0, statRtt = -1; int statInst = 0, statSteps = 0, statRejects = 0, closeCode = 0; // closeCode: por que a conexão acabou

const char* VS_MODEL = R"(#version 300 es
precision highp float; precision highp sampler2D;
layout(location=0) in vec3 p; layout(location=1) in vec3 n; layout(location=2) in vec2 t; layout(location=3) in float bone;
uniform mat4 pv; uniform vec2 cell; uniform int base, wave, lit, mine, held; uniform float time; uniform vec3 tint; uniform sampler2D bones; out vec2 uv; out vec3 light, pos;
void main(){
  int i=int(bone)*3; ivec2 r=ivec2(0,base+gl_InstanceID);
  vec4 a=texelFetch(bones,r+ivec2(i,0),0), b=texelFetch(bones,r+ivec2(i+1,0),0), c=texelFetch(bones,r+ivec2(i+2,0),0), q=vec4(p,1.);
  vec3 N=normalize(vec3(dot(a.xyz,n),dot(b.xyz,n),dot(c.xyz,n)));
  // BMD::Transform, 0x01084C62: direcao, fator 0.8, base 0.4 e minimo 0.2. So a cor final do vertice para em 1.
  vec4 own=texelFetch(bones,r+ivec2(textureSize(bones,0).x-1,0),0); vec3 lum=own.rgb; uv=t+cell;
  // Jogador e NPC (own.w = 1) recebem a segunda luz e mais 0.2: RenderMesh, 0x0108897D. O que vai preso ao corpo não tem luz por direção: RenderLinkObject, 0x0108D34A.
  bool person=own.w==1.; float side=max(dot(person?vec3(1.3,-.5,1.8):vec3(1.3,0.,2.),N)*.8+.4,.2);
  light=min(held>0?lum*tint:side*lum*tint+(person?.2:0.),1.);
  // Efeito de magia: own.w traz o brilho das malhas de luz (parte inteira, em 1/64, mais 2) e o deslize da imagem (fração).
  if(own.w>=2. && lit>0){ light=vec3(min((floor(own.w)-2.)/64.,1.)); uv.x+=fract(own.w); }
  if(wave==11){ uv=vec2(N.x,N.y+mod(time*.3,3.)); light=min(tint,1.); } else if(wave==9){} else if(wave>5){ light=min(tint,1.); if(wave==8) uv.y+=abs(sin(time*.5)); }
  else if(wave==5){ float d=dot(vec3(0.,-.1,-.8),N); uv=vec2(d,1.-d); light=min(tint*lum,1.); }
  else if(wave>0){ // brilho dos itens: RenderMesh, 0x01087FDE. A imagem escorrega conforme a normal.
    float w=mod(time,10.)*.1, v=mod(time,4.)*.25-.4; vec3 L=vec3(cos(time),sin(time*2.),1.); light=min(wave>2?tint*lum:tint,1.);
    if(wave==1) uv=vec2(N.z*.5+w,N.y*.5+w*2.); else if(wave==2) uv=vec2(N.z*.5+.2,N.y*.5+.5);
    else if(wave==3) uv=vec2((N.z+N.x)*.8+v*2.,N.y+N.x+v*3.); else { float d=dot(L,N); uv=vec2(N.y*.5+L.y*3.+d,1.-d-(N.z*.5+w*3.)); }
  }
  if(mine>0) light=min(light*own.rgb,1.);
  pos=vec3(dot(a,q),dot(b,q),dot(c,q)); gl_Position=pv*vec4(pos,1.);
})";
const char* FS_MODEL = R"(#version 300 es
precision highp float; in vec2 uv; in vec3 light, pos; uniform sampler2D tex; uniform float cut, mist; uniform vec3 eye; uniform vec2 fade; out vec4 o;
void main(){ vec4 c=texture(tex,uv); if(c.a<cut) discard; o=vec4(c.rgb*light*(1.-smoothstep(fade.x,fade.y,distance(pos,eye))),mist<0.?1.:c.a*mist); })";
} // namespace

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

GLuint VertexArray(const std::vector<Vertex>& v, GLuint* vbo) {
    GLuint vao; size_t bytes = v.size() * sizeof(Vertex); gpuBytes += bytes; glGenVertexArrays(1, &vao); glBindVertexArray(vao); glGenBuffers(1, vbo); glBindBuffer(GL_ARRAY_BUFFER, *vbo);
    glBufferData(GL_ARRAY_BUFFER, bytes, v.data(), GL_STATIC_DRAW); const int comps[] = {3, 3, 2, 1}, offs[] = {0, 12, 24, 32};
    for (int i = 0; i < 4; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, comps[i], GL_FLOAT, 0, sizeof(Vertex), (void*)(intptr_t)offs[i]); }
    return vao;
}

namespace {
void BuildCamera(float cx, float cy, float cz, float aspect, float* PV) {
    const bool fixed = view[5] > 0; float camAz = camAz_, camInc = camInc_, camDist = camDist_;
    // Ângulos -45 e -48,5 graus: 0x0C280050 e 0x01DA6C60 no main.exe. Campo de visão de 39 graus: CameraNew.cpp. A distância é ESTIMADA.
    const float fov = fixed ? view[5] * .01745329f : 0.6806784f, zn = 20, zf = fixed ? 60000 : 12000; float c[3] = {cx, cy, cz + 60};
    if (fixed) { camInc = (90 + view[3]) * .01745329f; camAz = std::atan2(-std::cos(view[4] * .01745329f), -std::sin(view[4] * .01745329f)); camDist = 1000; float d[3] = {std::cos(camInc) * std::cos(camAz), std::cos(camInc) * std::sin(camAz), std::sin(camInc)}; for (int i = 0; i < 3; i++) c[i] = view[i] - d[i] * camDist; }
    float d[3] = {std::cos(camInc) * std::cos(camAz), std::cos(camInc) * std::sin(camAz), std::sin(camInc)};
    for (int i = 0; i < 3; i++) eye[i] = c[i] + d[i] * camDist;
    float f[3] = {-d[0], -d[1], -d[2]}, s[3] = {f[1], -f[0], 0};
    float l = std::sqrt(s[0] * s[0] + s[1] * s[1]); s[0] /= l; s[1] /= l;
    float u[3];
    u[0] = s[1] * f[2] - s[2] * f[1]; u[1] = s[2] * f[0] - s[0] * f[2]; u[2] = s[0] * f[1] - s[1] * f[0];
    auto dot = [](const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
    float t = (fixed && (int)view[6] & 1 ? std::max(1.f, aspect * 9 / 16) : 1) / std::tan(fov / 2), // opção 1: em telas mais largas que 16:9 corta em cima, para o fundo cobrir tudo
          A = (zf + zn) / (zn - zf), B = 2 * zf * zn / (zn - zf);
    float ds = -dot(s, eye), du = -dot(u, eye), df = dot(f, eye);
    for (int i = 0; i < 3; i++) { PV[i * 4] = s[i] * t / aspect; PV[i * 4 + 1] = u[i] * t; PV[i * 4 + 2] = -f[i] * A; PV[i * 4 + 3] = f[i]; }
    PV[12] = ds * t / aspect; PV[13] = du * t; PV[14] = df * A + B; PV[15] = -df;
    // Para o clique: base da câmera em vez de inverter a matriz.
    for (int i = 0; i < 3; i++) { invPV[i] = s[i] * aspect / t; invPV[4 + i] = u[i] / t; invPV[8 + i] = f[i]; }
}

const Model& ModelOf(const Actor& a) { return skeletons[kinds[a.kind].skeleton].model; }

void PoseExtras(const Kind& k, bool town, float (*out)[3][4]) {
    static float own[MAX_BONES][3][4], at[3][4];
    for (auto& e : k.extra) {
        const Model& m = skeletons[e.skeleton].model; if (e.bone[town] < 0) { std::memset(out[e.base], 0, m.bones.size() * 48); continue; }
        int span = std::max(1, m.actions[0].keys - 1); float f = (float)std::fmod(clock_ * e.keys, span); int n = (int)f;
        m.Animate(0, 0, (float)std::min(n + 1, m.actions[0].keys - 1) + (f - n), (float)n, Body(), own);
        ConcatTransforms(out[e.bone[town]], e.at[town], at);
        for (size_t i = 0; i < m.bones.size(); i++) ConcatTransforms(at, own[i], out[e.base + i]);
    }
}

void PoseActor(const Actor& a, float (*out)[3][4]) {
    const Model& model = ModelOf(a); const Kind& kind = kinds[a.kind];
    Body b; b.angle[2] = a.angle; b.origin[0] = a.x; b.origin[1] = a.y; b.origin[2] = world::terrain.HeightAt(a.x, a.y) + kind.z; b.scale = kind.scale; if (a.mount.on()) std::memcpy(b.origin, a.mount.at, 12); if (a.size > 0) { b.origin[2] = a.lift; b.scale = a.size; }
    // O último quadro repete o primeiro no ciclo de andar: percorre keys-1 intervalos.
    int span = std::max(1, model.actions[a.action].keys - 1);
    if (a.mix < 1 && a.old >= 0) { model.Animate(a.action, a.old, a.mix, (float)a.was, b, out); if (!kind.extra.empty()) PoseExtras(kind, a.town, out); return; }
    float f = a.state ? std::min(a.anim, (float)span) : std::fmod(a.anim, (float)span); int k = (int)f;
    // Animate mistura prior -> inteiro(frame) pela fração, então o destino é k+1.
    model.Animate(a.action, a.action, (float)std::min(k + 1, model.actions[a.action].keys - 1) + (f - k), (float)k, b, out);
    if (!kind.extra.empty()) PoseExtras(kind, a.town, out);
}

// Posa a montaria sob a pessoa, com a mesma casa e direção.
void PoseMount(const Actor& a, float (*out)[3][4]) {
    const Mount& r = a.mount; const Kind& kind = kinds[r.kind]; const Model& m = skeletons[kind.skeleton].model; Body b; b.angle[2] = a.angle; b.origin[0] = a.x; b.origin[1] = a.y; b.origin[2] = world::terrain.HeightAt(a.x, a.y); b.scale = kind.scale;
    const int span = std::max(1, m.actions[r.action].keys - 1); const float f = std::fmod(r.anim, (float)span); const int k = (int)f; m.Animate(r.action, r.action, (float)(k + 1) + (f - k), (float)k, b, out);
}
// Ação da montaria pela da pessoa (0x00DDC6BD): parada 0, andando 2, correndo 3, golpe 4, choque 5, morte 7. O assento é um osso dela.
void Ride(Actor& a, float dt, int state) {
    Mount& r = a.mount; const Model& m = skeletons[kinds[r.kind].skeleton].model; static float bones[MAX_BONES][3][4]; if (state == 3 && r.rate[3] <= 0) state = 2; /* MUUN de montar não tem corrida própria */ if (state >= (int)m.actions.size() || m.actions[state].keys < 2) state = 0; if (state != r.action) { r.action = state; r.anim = 0; } r.anim += dt * r.rate[state];
    if (r.seat < 0) { r.at[0] = a.x; r.at[1] = a.y; r.at[2] = world::terrain.HeightAt(a.x, a.y) + r.z; return; } PoseMount(a, bones); for (int i = 0; i < 3; i++) r.at[i] = bones[r.seat][i][3]; r.at[2] += r.z;
}
float LootGround(const Loot& l) { return world::terrain.HeightAt(l.x, l.y) + (l.group < 6 ? 70 : 30); }
// Queda: MoveItems, 0x015F70E9, a 25 passos por segundo.
void Fall(Loot& l, float dt) {
    if (!l.air) return; const float floor = LootGround(l); for (l.wait += dt; l.wait >= .04 && l.air; l.wait -= .04) { l.z += l.speed; l.speed -= 6; if (l.z <= floor) { l.z = floor; l.air = false; } }
}
// Moedas de um monte: 0x015F6553. As demais coisas são uma peça só.
template <class F> void EachPiece(uint32_t id, const Loot& l, F pose) {
    static int dice[100]; static bool cast = false; if (!cast) { cast = true; for (int& d : dice) d = std::rand(); }
    Body b; for (int i = 0; i < 3; i++) b.angle[i] = l.rest[i]; b.scale = l.scale; b.origin[0] = l.x; b.origin[1] = l.y; b.origin[2] = l.z;
    if (l.air) { b.angle[0] = l.group == 6 ? 0 : -l.speed * 10; b.angle[1] = l.group == 6 ? -l.speed * 10 : 0; }
    if (l.zen) { const int n = std::clamp((int)(std::sqrt((float)l.zen) / 2), 3, 80); for (uint32_t j = 1; j < (uint32_t)n; j++) { Body c = b; c.angle[2] = (float)(dice[(id * 20 + j) % 100] % 360); const float r = c.angle[2] * .01745329f, d = (float)(dice[(id + j) % 100] % (n + 20)); c.origin[0] += std::cos(r) * d; c.origin[1] += std::sin(r) * d; pose(c); } return; }
    if (l.group >= 7 && l.group <= 11) { float R[3][4]; AngleMatrix(b.angle, R); for (int i = 0; i < 3; i++) b.origin[i] += R[i][2] * LIFT[l.group - 7] * l.scale; }
    pose(b);
}

// Cor do item conforme o nível: RenderPartObjectEffect, 0x015EDF9B a 0x015EE3E1. 1: +3 e +4; 2: +5 e +6; 3: +7 e +8; 4: +9 em diante.
// Tipo do objeto (+0x3B): 1 jogador e 4 NPC. Lista tirada de SetCharacterKind, 0x0119BC33, executada para cada número de 0 a 1099.
bool Person(int type) {
    static const std::vector<bool> npc = [] { std::vector<bool> v(1100); for (auto [a, b] : std::initializer_list<std::pair<int, int>>{{201, 259}, {367, 371}, {375, 377}, {379, 385}, {406, 408}, {414, 415}, {417, 417}, {450, 450}, {452, 453}, {464, 465}, {467, 475}, {478, 479}, {522, 522}, {540, 547}, {566, 568}, {577, 584}, {604, 604}, {643, 643}, {651, 651}, {658, 669}, {683, 688}, {695, 695}, {719, 724}, {748, 748}, {750, 753}, {758, 758}, {764, 766}, {873, 873}, {891, 891}, {939, 941}}) for (int i = a; i <= b; i++) v[i] = true; return v; }();
    return type < 256 || (type - 256 < (int)npc.size() && npc[type - 256]);
}
void Tint(int t) {
    const float k = .6f + .15f * (float)std::sin(clock_ * 4), c[5][3] = {{1, 1, 1}, {k, k * .6f, k * .6f}, {k * .5f, k * .7f, k}, {.8f, .8f, .8f}, {.9f, .9f, .9f}}; glUniform3fv(uTint, 1, c[t]);
}
// Cor da camada neste instante. 5: conjunto, 0x015F2788; 6: excelente, 0x015EF772; 7 e 8: peças do +15, 0x014FF3E1.
void Pulse(const Layer& l, float* c) {
    const float t = (float)std::fmod(clock_, 6283.185307), s = .5f * std::sin(t * 2) + .5f, beat = l.lo + (l.hi - l.lo) * (.5f + .5f * std::sin(t * l.speed)), piece = .7f - std::abs(.5f * std::sin(1.8f * t));
    if (l.wave == 6) { c[0] = s; c[1] = s * .3f; c[2] = 1 - s; return; }
    const float k = l.wave == 5 ? std::max(0.f, .4f + .5f * std::sin(t)) : l.wave == 7 ? piece : l.wave == 8 ? std::max(0.f, piece - .2f) : beat; for (int i = 0; i < 3; i++) c[i] = l.rgb[i] * k;
}
// Luzes do +15 e aura do conjunto completo de um personagem recém-posado (ossos em scratch).
void Sparks(uint32_t id, const Actor& a) {
    const Kind& k = kinds[a.kind]; if (!k.aura && k.spots.empty()) return;
    const float at[3] = {a.x, a.y, world::terrain.HeightAt(a.x, a.y)}; if (k.aura >= 10) fx::Aura(id, k.aura, at);
    const float t = (float)std::fmod(clock_, 6283.185307), p = std::abs(std::sin(10 * t)), w = std::abs(std::sin(2 * t));
    for (auto& s : k.spots) { if (a.town && (s.type == 1 || s.type == 2)) continue; // a luz das armas acompanha a mão: na cidade elas ficam nas costas
        const auto& m = scratch[s.bone]; float o[3]; for (int i = 0; i < 3; i++) o[i] = m[i][0] * s.at[0] + m[i][1] * s.at[1] + m[i][2] * s.at[2] + m[i][3];
        using namespace fx;
        switch (s.type) {
            case 0: Sprite(MAGIC, o, .12f, .2f * p, .4f * p, p); Sprite(SHINY4, o, .4f, .4f, .7f, 1); Sprite(PIN, o, .6f, .1f, .3f, 1, 90); break; // peça do +15, 0x014FF3E1
            case 1: Sprite(FLARE1, o, .6f, 1, .6f, 0); break;                                                                                  // ao longo da mão, 0x014D7B97
            case 2: Sprite(MAGIC, o, .35f, .3f + .7f * w, .1f + .1f * w, 0); Sprite(RED, o, .4f + .006f * (std::rand() % 60), 1, 1, 1); break;
            case 3: Sprite(SHINY5, o, .5f, .2f, .4f, .8f); Sprite(PIN, o, 1.3f * w + .5f, .1f, .15f, 1); fx::Trail(id, s.at[2] > 0, o); break; // olhos do conjunto +15, 0x01155BFA
        }
    }
}
// Fio da arma na mão direita, de 20 a 120 do punho; o comprimento é ESTIMADO.
void Edges(uint32_t id) { const auto& m = scratch[33]; float p[2][3]; for (int k = 0; k < 2; k++) for (int i = 0; i < 3; i++) p[k][i] = m[i][3] - m[i][1] * (k ? 120 : 20); magic::Blade(id, p[0], p[1]); }
void Shape(const GpuMesh& g, int count) { glBindVertexArray(g.vao); glDrawArraysInstanced(GL_TRIANGLES, 0, g.count, count); statDraws++; statTris += g.count / 3 * count; }
// Imagem que desliza sobre a malha, em voltas por segundo.
bool Slide(const float* s) { if (!s[0] && !s[1]) return false; glUniform2f(uCell, (float)std::fmod(clock_ * s[0], 1.), (float)std::fmod(clock_ * s[1], 1.)); return true; }
// Desenha as malhas: primeiro o que é sólido, depois as que são luz e por último o brilho dos itens. range(tipo) diz a linha de ossos e quantos são.
template <class R> void DrawParts(R range, bool icon = false) {
    glUniform1i(uWave, 0); glUniform1f(uTime, (float)std::fmod(clock_, 6283.185307)); glDepthFunc(GL_LEQUAL);
    auto add = [&] { glEnable(GL_BLEND); if (icon) glBlendFuncSeparate(GL_ONE, GL_ONE, GL_ZERO, GL_ONE); else glBlendFunc(GL_ONE, GL_ONE); glDepthMask(GL_FALSE); };
    for (int pass = 0; pass < 2; pass++) {
        if (pass) add(); glUniform1i(uLit, pass);
        for (auto& g : gpu) {
            if (!g.tex || g.mode == 3 || (g.mode == 2) != (pass == 1)) continue; // malhas "hide" ficam sem textura
            auto [base, count] = range(g.kind); if (!count) continue;
            glUniform1i(uBase, base); glUniform1i(uHeld, g.held); Tint(g.tint); glUniform1f(uCut, g.mode == 1 ? .25f : 0.f); const bool moves = Slide(g.slide); if (g.cell) glUniform2fv(uCell, 1, cellAt); glBindTexture(GL_TEXTURE_2D, g.cell && cellTex ? cellTex : g.tex); Shape(g, count); if (g.cell || moves) glUniform2f(uCell, 0, 0);
        }
    }
    glUniform1f(uCut, 0); glUniform1i(uLit, 0);
    for (auto& l : layers) { const GpuMesh& g = gpu[l.mesh]; const GLuint tex = l.tex ? l.tex : l.wave == 6 || l.wave == 7 || l.wave > 8 ? g.tex : waveTex[l.wave]; if (!g.tex || !tex) continue; auto [base, count] = range(g.kind); if (!count) continue;
        glUniform1i(uBase, base); glUniform1i(uWave, l.wave); float c[3]; Pulse(l, c); glUniform3fv(uTint, 1, c); glBindTexture(GL_TEXTURE_2D, tex); glUniform1i(uMine, l.lum); glUniform1f(uMist, l.alpha);
        // Malhas dos MUUNs (0x01605D30): alpha de 0 a 1 mistura com o fundo; frames, folha de 4 x 4 com 20 ms por quadro.
        if (l.alpha >= 0) { if (icon) glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE); else glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glUniform1f(uCut, .01f); glDepthMask(l.alpha >= .99f); }
        if (l.frames) { const int f = (int)(clock_ * 50) % l.frames; glUniform2f(uCell, f % 4 * .25f, f / 4 * .25f); }
        const bool moves = Slide(l.slide); Shape(g, count); if (l.frames || moves) glUniform2f(uCell, 0, 0); if (l.alpha >= 0) { add(); glUniform1f(uCut, 0); } }
    glUniform1i(uMine, 0); glUniform1f(uMist, -1);
    glDepthMask(GL_TRUE); glDisable(GL_BLEND); glDepthFunc(GL_LESS);
}

// Troca de ação guardando a pose de agora, como SetAction no original. Begin toca a ação desde o começo, mesmo que seja a mesma.
void Keep(Actor& a) { if (a.action < 0 || a.kind < 0) return; const auto& acts = ModelOf(a).actions; if (a.action >= (int)acts.size()) return; const int span = std::max(1, acts[a.action].keys - 1); a.old = a.action; a.was = std::min(span, (int)((a.state ? std::min(a.anim, (float)span) : std::fmod(a.anim, (float)span)) + .5f)); a.mix = 0; }
void Begin(Actor& a, int act) { Keep(a); a.action = act; a.anim = 0; }
// Voz do monstro: 0 ao andar ou parar, uma vez em cada 16 (0x011713BA e 0x011711F9); 2 no golpe e no choque; 4 na morte. A página escolhe entre os dois sons.
void Voice(const Actor& a, int slot) { if (a.type >= 256 && a.type < 65535 && (slot || !(std::rand() % 16))) magic::Voice(a.type - 256, slot, a.x, a.y); }
// Grito da pessoa ao levar dano (2) e ao morrer (4): fim de SetPlayerShock (0x01170FFF) e de SetPlayerDie (0x011757C8).
void Cry(const Actor& a, int slot, uint32_t id) { if (a.type < 256) magic::Voice(-1 - (a.type & 15), slot, a.x, a.y, id); else if (a.type < 65535) magic::Voice(a.type - 256, slot == 2 ? 9 : slot, a.x, a.y); } // 9: levou o golpe; quem tem corpo de gente só grita aí e na morte
// Começa um golpe: SetPlayerAttack, 0x01173FB1. O de número n escolhe a ação; a velocidade de ataque acelera a do jogador (0x0116E98B).
void Swing(Actor& a, int speed) {
    a.mount.off = 3;
    const Fight& f = kinds[a.kind].fight; if (f.blows.empty() || a.state == Actor::DEAD) return; const int n = f.draw ? std::rand() : a.blows; a.blows++; a.queued = -1; a.asked = a.blade = false;
    Voice(a, 2); Begin(a, f.blows[n % f.blows.size()]); a.state = Actor::SWING; a.rate = f.keys + f.perSpeed * speed; a.angle = a.turn; if (f.perSpeed == .1f && speed >= 288) a.rate = f.keys + 1.148f * 25;
}
void Send(int type, uint32_t id);
constexpr double TICK = 40, SLACK = 60; // passo do cliente original; SLACK é nosso: folga para o próximo aviso do servidor chegar antes de o passo acabar
float Turn(float from, float to) { float w = std::fmod(to - from, 360.f); return w > 180 ? w - 360 : w < -180 ? w + 360 : w; }
void Tread(Actor& a) { // um passo de 40 ms
    Way& w = a.way; const int last = (int)w.at.size() - 1; const double left = a.start + a.dur + SLACK - w.t;
    if (w.seg >= last && (!w.more || w.sub > 1 || left < -200)) { if (!w.more || left < -200) w.done = true; return; } // o aviso não veio: espera um pouco e para
    static const float curve[3][4] = {{-.0703125f, .8671875f, .2265625f, -.0234375f}, {-.0625f, .5625f, .5625f, -.0625f}, {-.0234375f, .2265625f, .8671875f, -.0703125f}};
    auto point = [&](int i, int c) { return i > last && w.more ? w.next[c] : w.at[std::clamp(i, 0, last)][c]; };
    float to[2]; for (int c = 0; c < 2; c++) { to[c] = point(w.seg + 1, c); if (w.sub < 3) { to[c] = 0; for (int i = 0; i < 4; i++) to[c] += curve[w.sub][i] * point(w.seg - 1 + i, c); } }
    const float ax = to[0] - w.x, ay = to[1] - w.y, d = std::hypot(ax, ay); float go = a.speed * .04f;
    if (w.seg < last) { // acerta a velocidade para chegar junto com o servidor, que manda no tempo de cada casa (nosso)
        float rest = d + std::hypot(point(w.seg + 1, 0) - to[0], point(w.seg + 1, 1) - to[1]); for (int i = w.seg + 1; i < last; i++) rest += std::hypot(w.at[i + 1][0] - w.at[i][0], w.at[i + 1][1] - w.at[i][1]);
        go = std::clamp(left > TICK ? rest / (float)left * 40 : rest, go * .6f, go * 1.6f);
    }
    const bool end = w.seg == last - 1 && w.sub == 3 && !w.more;
    if (end && d <= go) { w.x = to[0]; w.y = to[1]; const float fx = point(last, 0) - point(last - 1, 0), fy = point(last, 1) - point(last - 1, 1); if (fx || fy) w.angle = std::atan2(fy, fx) * 57.2957795f + 90; w.seg = last; w.sub = 0; w.done = true; return; }
    if (!end && d <= std::max(30.f, go) && ++w.sub > 3) { w.sub = 0; w.seg++; if (w.seg > 2) { w.at.erase(w.at.begin()); w.seg--; } }
    if (d > .0001f) { const float nx = ax / d, ny = ay / d; if (w.dx * nx + w.dy * ny <= .70710677f) { w.dx = nx; w.dy = ny; } else { const float bx = w.dx + nx, by = w.dy + ny, l = std::hypot(bx, by); w.dx = bx / l; w.dy = by / l; } w.angle = std::atan2(w.dy, w.dx) * 57.2957795f + 90; }
    w.x += w.dx * go; w.y += w.dy * go;
}
int medium = 0; // mapa: 2 debaixo d'água, 3 no céu
int options = 3; // janela de opções: 1 ataque automático, 2 nome das pessoas, 4 nome dos monstros
void Advance(uint32_t id, Actor& a, double now, float dt) {
    const Kind& kind = kinds[a.kind];
    if (a.ex || a.ey) { const float k = 1 - std::exp(-dt * 18), x = a.ex * k, y = a.ey * k; a.x -= x; a.y -= y; a.ex -= x; a.ey -= y; if (std::hypot(a.ex, a.ey) < .5f) { a.x -= a.ex; a.y -= a.ey; a.ex = a.ey = 0; } }
    if (a.state) { // toca uma vez: golpe, choque ou morte (que fica no último quadro)
        if (a.state == Actor::SWING && a.action == 416) a.town = false; // minerando, a picareta sai das costas (ESTIMADO)
        const float end = (float)std::max(1, ModelOf(a).actions[a.action].keys - 1); a.still = 0; const float pace = a.rate * (a.state == Actor::DEAD ? 1 : (end + 1) / end); if (a.mix < 1) a.mix += dt * pace; else a.anim += dt * pace; // a mistura com a pose antiga cabe no tempo do golpe
        // O herói pede o golpe seguinte pouco antes de este acabar, para a resposta chegar a tempo; quem aceita é o servidor. A folga é nossa.
        if (id == myId && prey && !a.asked && a.state == Actor::SWING && a.anim >= end - a.rate * .08f) { a.asked = true; if (options & 1) Send(9, prey); else prey = 0; }
        if (a.state == Actor::DEAD) { a.anim = std::min(a.anim, end); return; }
        if (a.anim < end && !(a.dur > 0 && a.state == Actor::SHOCK)) return; a.state = Actor::FREE; a.blade = false; if (a.queued >= 0) return Swing(a, a.queued); Keep(a); a.action = -1;
    } a.town = (a.scene || world::terrain.wall[std::clamp((int)(a.y / TILE), 0, 255) * 256 + std::clamp((int)(a.x / TILE), 0, 255)] & 1);
    const Move* set = kind.moves[!a.town && medium == 2 ? 2 : medium == 3 ? 3 : !a.town]; const bool own = set[0].act >= 0; const auto rest = rests.find(id); const int idle = rest != rests.end() && rest->second >= 0 ? rest->second : own ? set[0].act : kind.idle, walk = own ? set[a.run ? 2 : 1].act : kind.walk; int act = idle;
    if (a.dur > 0) {
        Way& w = a.way; act = walk; w.t = std::max(w.t, now - 2000);
        while (w.t + TICK <= now) { w.t += TICK; w.ox = w.x; w.oy = w.y; w.was = w.angle; if (w.done) { a.dur = 0; act = idle; Voice(a, 0); break; } Tread(a); }
        const float k = a.dur > 0 ? (float)((now - w.t) / TICK) : 1; a.x = w.ox + (w.x - w.ox) * k; a.y = w.oy + (w.y - w.oy) * k; a.angle = w.was + Turn(w.was, w.angle) * k;
    }
    if (a.mount.on()) act = a.mount.hands[act != walk || !(a.dur > 0) ? 0 : a.speed > 16 * 25 ? 2 : 1]; // correndo: acima da velocidade 15
    if (act != a.action) { if (a.action >= 0) Keep(a); a.action = act; a.anim = 0; }
    const bool moving = a.dur > 0; float keys = kind.idleKeys;
    if (a.mount.on()) keys = act == a.mount.hands[0] ? kind.idleKeys : 7.5f; else if (own && rest == rests.end()) keys = set[moving ? a.run ? 2 : 1 : 0].keys * (moving ? std::clamp(a.speed / (a.run ? 375.f : 300.f), .3f, 1.f) : 1); // devagar, as pernas também (0x01172054)
    else if (moving && walk != idle) keys = kind.walkKeys > 0 ? kind.walkKeys : a.speed / kind.unitsPerKey;
    if (a.mix < 1) a.mix += dt * std::max(keys, 4.f); else a.anim += dt * keys;
    a.still = a.dur > 0 ? 0 : a.still + dt;
}

void PoseBust(float* row, int stride, float dt) {
    constexpr float KEYS = 7.5f; // PlaySpeed 0,3 (0x0163AAFF) a 25 quadros por segundo; a base de 25 é ESTIMADA
    const Model& m = skeletons[kinds[bust.kind].skeleton].model; bust.anim += dt * KEYS; float span = (float)std::max(1, m.actions[bust.action].keys - 1);
    if (bust.anim >= span) { bust.anim = std::fmod(bust.anim, span); if (bust.action) { bust.action = 0; bust.anim = 0; } }
    int k = (int)bust.anim; Body b; std::memcpy(b.angle, bust.angle, 12); b.scale = bust.scale;
    m.Animate(bust.action, bust.action, (float)std::min(k + 1, m.actions[bust.action].keys - 1) + (bust.anim - k), (float)k, b, scratch);
    std::memcpy(row, scratch, m.bones.size() * 48); for (int i = 1; i < 5; i++) row[stride - i] = 1;
}

template <class T> T rd(const uint8_t* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
// Quanto o corpo avança por quadro da ação de andar, medido no pé que está mais baixo. Assim o pé não desliza.
float MeasureStride(const Model& m, int action) {
    std::vector<int> feet; for (size_t i = 0; i < m.bones.size(); i++) if (m.bones[i].name.find("Foot") != std::string::npos && m.bones[i].name.find("steps") == std::string::npos) feet.push_back((int)i);
    if (feet.size() < 2 || action >= (int)m.actions.size()) return 40;
    float sum = 0; int n = 0; static float a[MAX_BONES][3][4], b[MAX_BONES][3][4];
    for (int k = 0; k + 1 < m.actions[action].keys; k++) {
        m.Animate(action, action, (float)k, (float)k, Body(), a); m.Animate(action, action, (float)k + 1, (float)k + 1, Body(), b);
        int low = feet[0]; for (int f : feet) if (a[f][2][3] + b[f][2][3] < a[low][2][3] + b[low][2][3]) low = f;
        sum += b[low][1][3] - a[low][1][3]; n++;
    }
    float u = n ? sum / n : 0; return u > 5 ? u : 40;
}
float Center(uint8_t t) { return (t + .5f) * TILE; }

// Conversa e nomes são texto: só o HUD usa.
EM_JS(void, ToPage, (const uint8_t* d, int n), { if (Module['onpacket']) Module['onpacket'](HEAPU8.slice(d, d + n)); });

// Golpe: quem bate, quem recebe, tipo de dano (16: errou), dano, vida que sobra em % e velocidade de ataque.
void Halt(Actor& a) { if (a.dur > 0) { a.ex = a.x - a.tx; a.ey = a.y - a.ty; a.dur = 0; if (std::hypot(a.ex, a.ey) > 250) { a.x = a.tx; a.y = a.ty; a.ex = a.ey = 0; } } } // termina o passo em curso
void Blow(const uint8_t* d) {
    const uint32_t from = rd<uint32_t>(d + 1), to = rd<uint32_t>(d + 5); const int kind = d[9], dmg = (int)rd<uint32_t>(d + 10), speed = rd<uint16_t>(d + 15); auto a = actors.find(from), t = actors.find(to);
    if (a != actors.end() && a->second.kind >= 0 && !(kind & (32 | 64))) { // 32: dano de magia; 64: elemental. Os dois sem golpe
        Actor& o = a->second; o.turn = o.angle; if (t != actors.end()) { const float dx = t->second.x - o.x, dy = t->second.y - o.y; if (dx || dy) o.turn = std::atan2(dy, dx) * 57.2957795f + 90; }
        if (o.state == Actor::SWING) o.queued = speed; else { Halt(o); Swing(o, speed); }
    }
    if (t != actors.end() && t->second.kind >= 0 && !(kind & 128)) { // 128: só o movimento de quem bate
        Actor& o = t->second; const float at[3] = {o.x, o.y, world::terrain.HeightAt(o.x, o.y)}; if (kind & 64) fx::Elemental(at, dmg, kind & 15); else fx::Number(at, dmg, kind & 16 ? -1 : kind & 15, to == myId); const Fight& f = kinds[o.kind].fight;
        if (dmg > 0 && f.shock >= 0 && o.state == Actor::FREE && !(o.dur > 0)) { Cry(o, 2, to); Begin(o, o.mount.on() ? o.mount.hands[0] : f.shock); o.state = Actor::SHOCK; o.rate = f.shockKeys; } // SetPlayerShock, 0x01170CAF
    }
    ToPage(d, 17);
}
// Magia: quem lança, número, alvo (0: nenhum), casa mirada e velocidade.
void Spell(const uint8_t* d) {
    auto it = actors.find(rd<uint32_t>(d + 1)); if (it == actors.end() || it->second.kind < 0) return; Actor& a = it->second; const int n = rd<uint16_t>(d + 5), speed = rd<uint16_t>(d + 13); if (a.state == Actor::DEAD) return;
    const uint32_t to = rd<uint32_t>(d + 7); auto t = actors.find(to); const float x = t != actors.end() ? t->second.x : Center(d[11]), y = t != actors.end() ? t->second.y : Center(d[12]), dx = x - a.x, dy = y - a.y;
    if (n == 59) { const float at[3] = {x, y, world::terrain.HeightAt(x, y)}; magic::Cast(n, to, to, at, 0); return; } // efeito do combo: nasce no alvo e não mexe em quem bate
    Halt(a); if (std::hypot(dx, dy) > 30) a.angle = std::atan2(dy, dx) * 57.2957795f + 90; a.turn = a.angle; const magic::Motion m = magic::MotionOf(n); const Model& model = ModelOf(a);
    if (m.action >= 0 && m.action < (int)model.actions.size() && model.actions[m.action].keys > 1) { a.mount.off = 3; Begin(a, m.action); a.state = Actor::SWING; a.rate = m.keys + m.more * speed; a.queued = -1; a.asked = false; } else Swing(a, speed);
    a.blade = m.blade; const float mark[3] = {Center(d[11]), Center(d[12]), world::terrain.HeightAt(Center(d[11]), Center(d[12]))}; magic::Cast(n, it->first, to, mark, a.state == Actor::SWING ? a.rate : 0);
}
bool OnMessage(int, const EmscriptenWebSocketMessageEvent* e, void*) {
    if (e->isText || e->numBytes < 1) return true;
    const uint8_t* d = e->data; uint32_t n = e->numBytes;
    if (d[0] == 1 && n == 5) myId = rd<uint32_t>(d + 1);
    else if (d[0] == 2 && n == 14) { // passo: id, origem, destino, duração, 1 se há outro depois e 2 se corre, e a casa seguinte
        auto it = actors.find(rd<uint32_t>(d + 1)); if (it == actors.end()) return true;
        Actor& a = it->second; Way& w = a.way; const float from[2] = {Center(d[5]), Center(d[6])}; a.tx = Center(d[7]); a.ty = Center(d[8]); const double now = emscripten_get_now();
        if (!(a.dur > 0) || w.at.empty() || w.at.back()[0] != from[0] || w.at.back()[1] != from[1]) { // começa um caminho
            const float r = (a.angle - 90) * .01745329f; const bool go = a.dur > 0; const double t = go ? w.t : now; w = Way{}; w.at = {{from[0], from[1]}, {from[0], from[1]}}; w.x = w.ox = a.x; w.y = w.oy = a.y; w.angle = w.was = a.angle; w.dx = std::cos(r); w.dy = std::sin(r); w.t = t; }
        w.at.push_back({a.tx, a.ty}); w.done = false; w.more = d[11] & 1; w.next[0] = Center(d[12]); w.next[1] = Center(d[13]); a.run = d[11] & 2; a.ex = a.ey = 0;
        a.start = now; a.dur = std::max<int>(1, rd<uint16_t>(d + 9));
        a.speed = std::hypot(a.tx - from[0], a.ty - from[1]) * 1000 / (float)a.dur;
        if (a.state != Actor::DEAD) { if (a.state) { Keep(a); a.action = -1; } a.state = Actor::FREE; a.queued = -1; Voice(a, 0); }
        if (it->first == myId) statSteps++;
    } else if (d[0] == 3 && n == 10) { // aparece: id, casa, tipo (0 a 15 classes; 256 + número do MonsterList) e direção
        Actor a; a.type = rd<uint16_t>(d + 7); a.kind = -1; a.angle = (d[9] - 1) * 45.f; a.anim = (float)(rd<uint32_t>(d + 1) * 37 % 100) * .1f; a.x = a.tx = Center(d[5]); a.y = a.ty = Center(d[6]); actors[rd<uint32_t>(d + 1)] = a; }
    else if (d[0] == 4 && n == 5) { actors.erase(rd<uint32_t>(d + 1)); magic::Leave(rd<uint32_t>(d + 1)); }
    else if (d[0] == 5 && n == 9) statRtt = emscripten_get_now() - rd<double>(d + 1);
    else if (d[0] == 6) { statRejects++; prey = 0; }
    else if (d[0] == 14 && n == 17) Blow(d);
    else if (d[0] == 25 && n == 13) { // magia de monstro: quem, alvo, ação e quadros por segundo x 100
        auto it = actors.find(rd<uint32_t>(d + 1)), t = actors.find(rd<uint32_t>(d + 5)); if (it != actors.end() && it->second.kind >= 0 && it->second.state != Actor::DEAD) {
            Actor& a = it->second; Halt(a); if (t != actors.end() && t != it) { const float dx = t->second.x - a.x, dy = t->second.y - a.y; if (dx || dy) a.turn = a.angle = std::atan2(dy, dx) * 57.2957795f + 90; }
            const Model& model = ModelOf(a); if (d[9] < model.actions.size() && model.actions[d[9]].keys > 1) { Voice(a, 2); Begin(a, d[9]); a.state = Actor::SWING; a.rate = rd<uint16_t>(d + 10) * .01f; a.queued = -1; a.asked = a.blade = false; } else Swing(a, 0); } }
    else if (d[0] == 19 && n == 15) { Spell(d); ToPage(d, (int)n); }
    else if (d[0] == 15 && n == 9) { // morte: SetPlayerDie, 0x01174E2F
        const uint32_t id = rd<uint32_t>(d + 1); if (id == prey || id == myId) prey = 0; auto it = actors.find(id);
        if (it != actors.end()) { Actor& a = it->second; Halt(a); a.queued = -1; if ((a.type >= 256 + 131 && a.type <= 256 + 134) || a.type == 256 + 277 || a.type == 256 + 283) { // castelo: 0x00B1EF31 e 0x00B1EFEF
                a.type = 65535; typeKind[a.type] = -1; a.kind = -1; } // portões e estátuas somem na hora (0x0075D085 e 0x0075D2A2)
            else if (a.kind >= 0 && kinds[a.kind].fight.die >= 0) { Cry(a, 4, id); Begin(a, kinds[a.kind].fight.die); a.state = Actor::DEAD; a.rate = kinds[a.kind].fight.dieKeys; } } ToPage(d, (int)n); }
    else if ((d[0] >= 7 && d[0] <= 13) || (d[0] >= 16 && d[0] <= 18) || (d[0] >= 20 && d[0] <= 24)) ToPage(d, (int)n);
    return true;
}
void Send(int type, uint32_t id) { uint8_t b[5] = {(uint8_t)type}; std::memcpy(b + 1, &id, 4); if (online) emscripten_websocket_send_binary(sock, b, 5); }
bool OnOpen(int, const EmscriptenWebSocketOpenEvent*, void*) { online = true; return true; }
bool OnClose(int, const EmscriptenWebSocketCloseEvent* e, void*) { online = false; closeCode = e->code; actors.clear(); rests.clear(); loots.clear(); magic::Clear(); magic::Leave(0); myId = prey = 0; return true; }

GLuint Texture(int w, int h, const void* px, bool mip) {
    GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    textureSize[t] = {w, h}; glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px); gpuBytes += textureBytes[t] = (size_t)w * h * 4 * (mip ? 4 : 3) / 3;
    if (mip) glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mip ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mip ? GL_LINEAR : GL_NEAREST);
    return t;
}
} // namespace

static bool smooth = true; // serrilhado suavizado; o celular desliga antes de começar
API void poc_smooth(int on) { smooth = on; }
API int poc_init(const char* canvas) {
    EmscriptenWebGLContextAttributes at; emscripten_webgl_init_context_attributes(&at);
    at.majorVersion = 2; at.antialias = smooth; at.alpha = false; at.powerPreference = EM_WEBGL_POWER_PREFERENCE_HIGH_PERFORMANCE;
    auto ctx = emscripten_webgl_create_context(canvas, &at); if (ctx <= 0) return 0;
    emscripten_webgl_make_context_current(ctx);
    progModel = Program(VS_MODEL, FS_MODEL); if (!progModel || !world::Init() || !fx::Init() || !cloth::Init()) return 0;
    uPV = glGetUniformLocation(progModel, "pv"); uMine = glGetUniformLocation(progModel, "mine"); uHeld = glGetUniformLocation(progModel, "held"); uMist = glGetUniformLocation(progModel, "mist"); glUseProgram(progModel); glUniform1f(uMist, -1); uBase = glGetUniformLocation(progModel, "base"); uBones = glGetUniformLocation(progModel, "bones"); uTex = glGetUniformLocation(progModel, "tex"); uCut = glGetUniformLocation(progModel, "cut");
    uEye = glGetUniformLocation(progModel, "eye"); uFade = glGetUniformLocation(progModel, "fade"); uWave = glGetUniformLocation(progModel, "wave"); uTime = glGetUniformLocation(progModel, "time"); uTint = glGetUniformLocation(progModel, "tint"); uLit = glGetUniformLocation(progModel, "lit"); uCell = glGetUniformLocation(progModel, "cell");
    return 1;
}

API const char* poc_error() { return lastError.c_str(); }
API int poc_skeleton(const uint8_t* data, int size) {
    Skeleton s; if (!s.model.Load(data, size, lastError)) return -1;
    if (s.model.bones.empty() || s.model.actions.empty()) { lastError = "modelo sem ossos ou acoes"; return -1; }
    strideBones = std::max(strideBones, (int)s.model.bones.size()); skeletons.push_back(std::move(s)); return (int)skeletons.size() - 1;
}
API int poc_kind(int skeleton, int idle, int walk, float scale, float idleKeys, float walkKeys, float z) {
    int n = (int)skeletons[skeleton].model.actions.size(); if (idle >= n || walk >= n) return -1;
    Kind k{skeleton, idle, walk, MeasureStride(skeletons[skeleton].model, walk) * scale, scale, idleKeys > 0 ? idleKeys : IDLE_KEYS, walkKeys, z, (int)skeletons[skeleton].model.bones.size()};
    kinds.push_back(k); return (int)kinds.size() - 1;
}
// Prende uma arma ou asa a um osso do tipo. place: osso e matriz 3x4 em uso e, depois, guardada. Devolve o primeiro osso dela, para poc_part, ou -1.
API int poc_attach(int kind, int skeleton, const float* place, float keys) {
    Kind& k = kinds[kind]; int n = (int)skeletons[skeleton].model.bones.size(), body = (int)skeletons[k.skeleton].model.bones.size(); if (place[0] >= body || place[13] >= body || k.bones + n > MAX_BONES) return -1;
    Extra e{skeleton, k.bones, keys, {(int)place[0], (int)place[13]}, {}}; std::memcpy(e.at[0], place + 1, 48); std::memcpy(e.at[1], place + 14, 48);
    k.extra.push_back(e); k.bones += n; strideBones = std::max(strideBones, k.bones); return k.bones - n;
}
// Ações com a arma na mão, usadas fora da área segura.
// Golpes de um tipo: modo (1 sorteia a ação), quadros por segundo, soma por ponto de velocidade, choque e morte com as velocidades delas, e as ações.
API void poc_kind_fight(int kind, int draw, float keys, float perSpeed, int shock, float shockKeys, int die, float dieKeys, const int* blows, int n) {
    const int have = (int)skeletons[kinds[kind].skeleton].model.actions.size(); Fight f; f.draw = draw; f.keys = keys; f.perSpeed = perSpeed; f.shockKeys = shockKeys; f.dieKeys = dieKeys; if (shock < have) f.shock = shock; if (die < have) f.die = die;
    for (int i = 0; i < n; i++) if (blows[i] < have) f.blows.push_back(blows[i]); kinds[kind].fight = f;
}
// Ações de andar: doze pares de ação e quadros por segundo, na ordem de moves.
API void poc_kind_moves(int kind, const float* v) { Kind& k = kinds[kind]; const int n = (int)skeletons[k.skeleton].model.actions.size(); for (int i = 0; i < 12; i++) if (v[i * 2] >= n) return; for (int i = 0; i < 12; i++) k.moves[i / 3][i % 3] = {(int)v[i * 2], v[i * 2 + 1]}; }
API void poc_medium(int n) { medium = n; }
API void poc_tint(uint32_t id, float r, float g, float b) { if (auto it = actors.find(id); it != actors.end()) { it->second.tint[0] = r; it->second.tint[1] = g; it->second.tint[2] = b; } }
// Para os testes: 0 e 1 lugar, 2 direção, 3 ação, 4 se anda, 5 se corre.
API float poc_seen(uint32_t id, int i) { auto it = actors.find(id); if (it == actors.end()) return -1; const Actor& a = it->second; const float v[] = {a.x, a.y, a.angle, (float)a.action, a.dur > 0 ? 1.f : 0.f, a.run ? 1.f : 0.f}; return v[std::clamp(i, 0, 5)]; }
// Aura do conjunto completo (nível) e pontos de luz presos aos ossos.
API void poc_kind_aura(int kind, int level) { kinds[kind].aura = level; }
// Capa de pano. v: osso, colunas, linhas, tipo, x, y, z, largura, altura, quantas esferas e, de cada uma, x, y, z, raio e osso. Números: 0x0113664C.
cloth::Sheet SheetOf(int front, int back, const float* v) { cloth::Sheet s{(int)v[0], (int)v[1], (int)v[2], (int)v[3], {v[4], v[5], v[6]}, v[7], v[8], {1, 1, 1}, textures[front], textures[back], {}}; for (int i = 0; i < (int)v[9]; i++) { const float* b = v + 10 + i * 5; s.balls.push_back({{b[0], b[1], b[2]}, b[3], (int)b[4]}); } return s; }
API void poc_kind_cape(int kind, int front, int back, const float* v) { if (v[0] < kinds[kind].bones) kinds[kind].capes.push_back(SheetOf(front, back, v)); }
std::vector<cloth::Sheet> banners; // as duas capas do Battle Soccer: vermelha (1; 0,2; 0) e azul (0; 0,2; 1), 0x01145D5F
API void poc_banner(int front, int back, const float* v) { banners.assign(2, SheetOf(front, back, v)); const float c[2][3] = {{1, .2f, 0}, {0, .2f, 1}}; for (int i = 0; i < 2; i++) std::memcpy(banners[i].rgb, c[i], 12); }
API void poc_side(uint32_t id, int side) { if (auto it = actors.find(id); it != actors.end()) it->second.side = side; }
API int poc_capes() { return cloth::Count(); }
API float poc_cape_drop(uint32_t id) { return cloth::Drop(id); }
API void poc_kind_spot(int kind, int bone, int type, float x, float y, float z) { if (bone < kinds[kind].bones) kinds[kind].spots.push_back({bone, type, {x, y, z}}); }
// Solta as malhas de um tipo que ninguém mais usa.
API void poc_kind_drop(int kind) {
    for (auto& [id, a] : actors) if (a.kind == kind || a.mount.kind == kind || std::any_of(std::begin(a.pets), std::end(a.pets), [&](const Pet& p) { return p.kind == kind; })) return;
    for (auto& [id, l] : loots) if (l.kind == kind) return;
    for (auto& g : gpu) if (g.kind == kind && g.vao) { glDeleteVertexArrays(1, &g.vao); glDeleteBuffers(1, &g.vbo); gpuBytes -= (size_t)g.count * sizeof(Vertex); g.vao = g.vbo = g.tex = 0; g.count = 0; }
    std::erase_if(layers, [&](const Layer& l) { return gpu[l.mesh].kind == kind; });
}
// Troca a aparência de um personagem que está à vista.
API void poc_dress(uint32_t id, int kind) { auto it = actors.find(id); if (it == actors.end() || kind < 0 || it->second.kind == kind) return; it->second.kind = kind; if (it->second.state == Actor::FREE) it->second.action = kinds[kind].idle; }
// Montaria de um personagem à vista. kind -1: a pé. seat: nome do osso; rates: 8 velocidades; hands: 4 ações da pessoa.
// own: a cor própria da montaria, somada à luz do chão: 0 na comum (0x00DDBCFB não muda o zero do construtor) e 1 na de MUUN (0x006FF7A0).
API void poc_ride(uint32_t id, int kind, const char* seat, float z, const float* rates, const int* hands, float own) {
    auto it = actors.find(id); if (it == actors.end()) return; Actor& a = it->second; Mount r; r.kind = kind; r.z = z; r.own = own; if (a.mount.kind != kind && a.state != Actor::DEAD) { a.state = Actor::FREE; a.action = -1; }
    if (kind >= 0) { const Model& m = skeletons[kinds[kind].skeleton].model; for (size_t i = 0; i < m.bones.size(); i++) if (m.bones[i].name == seat) { r.seat = (int)i; break; } std::memcpy(r.rate, rates, sizeof r.rate); std::memcpy(r.hands, hands, sizeof r.hands); if (a.mount.kind == kind) { r.action = a.mount.action; r.anim = a.mount.anim; r.off = a.mount.off; } } a.mount = r;
}
// own: cor própria do objeto, somada à luz do chão: 3 no ajudante (0x0106018A) e 0,5 no corvo (0x0072E9F9); -1, a do Demon, que vai de 0 a 1 e volta em 10 s (0x010756A5). O MUUN tem 1 (0x006E7D6D).
API void poc_pet(uint32_t id, int slot, int kind, int way, float keys, float plus, float speed, float high, float own, int halt) { auto it = actors.find(id); if (it == actors.end() || it->second.pets[slot].kind == kind) return; Pet p; p.kind = kind; p.way = way; p.own = own; p.halt = halt; p.keys = keys; p.plus = plus; p.speed = speed; p.high = high; it->second.pets[slot] = p; }
API void poc_peck(uint32_t id, uint32_t to, int wide) { auto it = actors.find(id); if (it == actors.end() || it->second.pets[1].kind < 0) return; Pet& p = it->second.pets[1]; p.prey = to; p.from = emscripten_get_now(); p.wide = wide; }
// MUUN: casas 2 a 4 (a 4 é a do herói). v: deslocamento x, y, z e quadros por passo parado, brincando, andando, atacando e na habilidade.
API void poc_muun(uint32_t id, int slot, int kind, const float* v) { auto it = actors.find(id); if (it == actors.end() || it->second.pets[slot].kind == kind) return; Pet p; p.kind = kind; p.way = 3; p.shy = it->second.pets[slot].shy; std::memcpy(p.off, v, 12); std::memcpy(p.rate, v + 3, 20); it->second.pets[slot] = p; }
// Partículas soltas do MUUN (muunrenderinfo.bmd, 0x120 a 0x234). v: tipo, quantas, cor, tamanho, se ficam presas ao corpo e se a imagem mistura em vez de somar.
API void poc_muun_motes(uint32_t id, int slot, int texture, const float* v) { auto it = actors.find(id); if (it == actors.end()) return; fx::Motes m; m.tex = textures[texture]; m.type = (int)v[0]; m.count = (int)v[1]; for (int i = 0; i < 3; i++) m.rgb[i] = v[2 + i]; m.scale = v[5]; m.fixed = v[6] > 0; m.soft = v[7] > 0; m.w = (float)textureSize[m.tex][0]; m.h = (float)textureSize[m.tex][1]; it->second.pets[slot].motes = m; }
// Luz dos MUUNs de montar, no osso raiz: 0x007006C1.
API void poc_ride_shine(uint32_t id, int a, int b, int c, const float* v) { auto it = actors.find(id); if (it == actors.end()) return; fx::Trail2 t; t.on = a >= 0; if (t.on) { const int n[3] = {a, b, c}; for (int i = 0; i < 3; i++) { t.tex[i] = textures[n[i]]; t.size[i] = (float)textureSize[t.tex[i]][0]; } std::memcpy(t.rgb, v, 24); } it->second.mount.shine = t; }
API void poc_muhit(uint32_t id, int slot, uint32_t to) { auto it = actors.find(id); if (it == actors.end() || it->second.pets[slot].kind < 0) return; Pet& p = it->second.pets[slot]; p.prey = to; p.act = 3; p.anim = 0; }
API void poc_muun_shy(uint32_t id, int slot, int shy) { if (auto it = actors.find(id); it != actors.end()) it->second.pets[slot].shy = shy; }
API int poc_muun_act(uint32_t id, int slot) { auto it = actors.find(id); return it == actors.end() || it->second.pets[slot].kind < 0 ? -1 : it->second.pets[slot].act; }
// Quadro em que o ajudante está; 0 é parado.
API float poc_pet_frame(uint32_t id, int slot) { auto it = actors.find(id); return it == actors.end() || it->second.pets[slot].kind < 0 ? -1.f : it->second.pets[slot].anim; }
API int poc_mounted(uint32_t id) { auto it = actors.find(id); return it == actors.end() ? -1 : it->second.mount.kind; }
// Diz qual tipo desenha cada personagem ou monstro. poc_need devolve um tipo à vista que ainda não foi carregado.
// Distância em casas até outra pessoa, a maior das duas direções; -1 se não está à vista.
API int poc_gap(uint32_t id) { auto it = actors.find(id), me = actors.find(myId); return it == actors.end() || me == actors.end() ? -1 : std::max(std::abs((int)(it->second.x / TILE) - (int)(me->second.x / TILE)), std::abs((int)(it->second.y / TILE) - (int)(me->second.y / TILE))); }
API int poc_type_of(uint32_t id) { auto it = actors.find(id); return it == actors.end() ? -1 : it->second.type; }
API int poc_kind_of(uint32_t id) { auto it = actors.find(id); return it == actors.end() ? -1 : it->second.kind; }
API void poc_rest(uint32_t id, int action) { if (action == -1) rests.erase(id); else rests[id] = action; }
API uint32_t poc_actor(int i) { for (auto& [id, a] : actors) if (id != SCENE && i-- == 0) return id; return 0; }
API void poc_type(int type, int kind) { typeKind[type] = kind; }
API int poc_need() { for (auto& [id, a] : actors) if (id != SCENE && !typeKind.count(a.type)) return a.type; return -1; }
API void poc_boid(int slot, int kind) { boidKind[slot & 7] = kind; }
API float poc_kind_stride(int k) { return kinds[k].unitsPerKey; }
// Acrescenta as malhas de um arquivo ao tipo. Devolve quantas entraram, ou -1.
API int poc_part(int kind, const uint8_t* data, int size, int base) {
    Model part; if (!part.Load(data, size, lastError)) return -1;
    for (auto& m : part.meshes) if (base) for (auto& v : m.vertices) v.bone += base;
    // O arquivo pode trazer ossos a mais que nenhum vértice usa (Manticore, Lightning): só importa o osso usado.
    float top = 0; for (auto& m : part.meshes) for (auto& v : m.vertices) top = std::max(top, v.bone);
    if (!base && top >= (float)skeletons[kinds[kind].skeleton].model.bones.size()) { lastError = "a peca tem mais ossos que o esqueleto"; return -1; }
    if (!base) { // caixa do corpo na pose parada, para as partículas dos MUUNs (0x006E9BF0)
        Kind& k = kinds[kind]; static float pose[MAX_BONES][3][4]; Body b; b.scale = k.scale; skeletons[k.skeleton].model.Animate(k.idle, k.idle, 0, 0, b, pose); for (int i = 0; i < 3; i++) { k.box[0][i] = 9999; k.box[1][i] = -9999; }
        for (auto& m : part.meshes) for (auto& v : m.vertices) { const auto& t = pose[(int)v.bone]; for (int i = 0; i < 3; i++) { const float at = t[i][0] * v.pos[0] + t[i][1] * v.pos[1] + t[i][2] * v.pos[2] + t[i][3]; k.box[0][i] = std::min(k.box[0][i], at); k.box[1][i] = std::max(k.box[1][i], at); } }
    }
    for (auto& m : part.meshes) {
        GpuMesh g; g.held = base > 0; g.kind = kind; g.texture = m.texture; g.count = (int)m.vertices.size(); g.vao = VertexArray(m.vertices, &g.vbo);
        gpu.push_back(g);
    }
    return (int)part.meshes.size();
}
// Bicho que acompanha, em passos de 1/25 s. A menos de 50 (ou 80) unidades ele não sai do lugar; longe demais, aparece ao lado.
// Um passo do cliente (1/25 s): mola de rigidez 1,4, atrito 20 e massa 25 até a pessoa, giro de 10 graus e troca de ação só no fim da animação.
void MuunStep(Actor& a, Pet& p) {
    const Model& m = skeletons[kinds[p.kind].skeleton].model; const int last = (int)m.actions.size() - 1; const float to[3] = {a.x, a.y, world::terrain.HeightAt(a.x, a.y) + p.off[2]}, reach = std::hypot(p.off[0], p.off[1]);
    p.anim += p.rate[p.act]; const bool done = p.anim >= std::max(1, m.actions[std::min(p.act, last)].keys - 1); if (done) p.anim = std::fmod(p.anim, (float)std::max(1, m.actions[std::min(p.act, last)].keys - 1));
    const float d = std::hypot(to[0] - p.pos[0], to[1] - p.pos[1]); auto face = [&](float x, float y) { float w = std::fmod(std::atan2(y - p.pos[1], x - p.pos[0]) * 57.2957795f + 90 - p.angle, 360.f); if (w > 180) w -= 360; if (w < -180) w += 360; p.angle += std::clamp(w, -10.f, 10.f); }; auto go = [&](int n) { p.act = n; p.anim = 0; };
    if (p.act >= 3) { auto it = actors.find(p.prey); if (it != actors.end()) face(it->second.x, it->second.y); if (done) go(0); return; }
    if (p.act == 2) { face(to[0], to[1]); for (int i = 0; i < 3; i++) { p.vel[i] += (1.4f * (to[i] - p.pos[i]) - 20 * p.vel[i]) / 25; p.pos[i] += p.vel[i]; } if (d <= reach + 10 && done) { go(0); std::fill(p.vel, p.vel + 3, 0.f); } return; }
    if (d > reach + 10) return go(2); if (p.act == 1) { if (done) go(0); } else if (rand() % 500 == 0) go(1);
}
void Follow(Actor& a, Pet& p, double now, float dt) {
    if (p.way == 3) { if (!p.set || std::hypot(a.x - p.pos[0], a.y - p.pos[1]) > 2500) { p.pos[0] = a.x + p.off[0]; p.pos[1] = a.y + p.off[1]; p.pos[2] = world::terrain.HeightAt(a.x, a.y) + p.off[2]; p.angle = a.angle; p.set = true; } p.rest = std::min(p.rest + dt * 25, 10.f); while (p.rest >= 1) { p.rest -= 1; MuunStep(a, p); p.motes.Step(p.pos, p.angle, kinds[p.kind].box); } return; }
    const float ground = world::terrain.HeightAt(a.x, a.y), t = (float)std::fmod(now, 4000) * .00157f; float to[3] = {a.x, a.y, ground}; p.anim += dt * p.keys;
    if (p.way == 2) { // pousado no osso 35 da pessoa; a ida até o alvo e a volta são nossas, no tempo do golpe do servidor
        static float bones[MAX_BONES][3][4]; PoseActor(a, bones); const auto& m = bones[std::min<size_t>(35, ModelOf(a).bones.size() - 1)]; for (int i = 0; i < 3; i++) to[i] = m[i][1] * 20 + m[i][2] * 20 + m[i][3]; to[2] += 30; p.angle = a.angle; const float hit = p.wide ? 300.f : 600.f, s = (float)(now - p.from) / hit; auto it = actors.find(p.prey);
        if (p.prey && s < 2 && it != actors.end()) { const Actor& o = it->second; const float k = s < 1 ? s : 2 - s, e[3] = {o.x, o.y, world::terrain.HeightAt(o.x, o.y) + 100}; p.angle = std::atan2(e[1] - to[1], e[0] - to[0]) * 57.2957795f + (s < 1 ? 90 : 270); for (int i = 0; i < 3; i++) to[i] += (e[i] - to[i]) * k; p.anim += dt * p.keys; } else p.prey = 0;
        std::memcpy(p.pos, to, 12); p.set = true; return;
    }
    const float near_ = p.way ? 80.f : 50.f, far_ = p.way ? 900.f : 2500.f, turn = (p.way ? 8.f : 10.f) * 25 * dt; if (p.way && !p.halt) { to[0] += std::cos(t) * 50; to[1] += std::sin(t) * 50; } to[2] += p.high; const float dx = to[0] - p.pos[0], dy = to[1] - p.pos[1], d = std::hypot(dx, dy);
    if (!p.set || d > far_) { std::memcpy(p.pos, to, 12); p.angle = a.angle; p.set = true; return; } p.pos[2] = to[2];
    auto face = [&] { float want = std::fmod(std::atan2(dy, dx) * 57.2957795f + 90 - p.angle, 360.f); if (want > 180) want -= 360; if (want < -180) want += 360; p.angle += std::clamp(want, -turn, turn); };
    if (p.way && !p.halt) face(); // na ronda ele se vira sempre, mesmo sem andar (0x0107DA56); por isso para perto da pessoa
    if (d < near_) { // o unicórnio só tem o galope: parado, termina a passada e fica na primeira pose
        if (p.halt) { const Kind& k = kinds[p.kind]; const float was = p.anim - dt * p.keys, span = (float)std::max(1, skeletons[k.skeleton].model.actions[k.idle].keys - 1); if (was <= 0 || std::floor(was / span) < std::floor(p.anim / span)) p.anim = 0; }
        return;
    }
    if (!p.way || p.halt) face(); const float go = std::min(d, (std::log(d * d) * p.speed + p.plus) * 25 * dt), r = p.halt ? std::atan2(dy, dx) : (p.angle - 90) * .01745329f; /* em linha reta: assim ele chega e para */ p.pos[0] += std::cos(r) * go; p.pos[1] += std::sin(r) * go;
}
void PosePet(const Pet& p, float (*out)[3][4]) {
    const Kind& kind = kinds[p.kind]; const Model& m = skeletons[kind.skeleton].model; const int act = p.way == 3 ? std::min(p.act, (int)m.actions.size() - 1) : p.way == 2 && p.prey ? kind.walk : kind.idle, span = std::max(1, m.actions[act].keys - 1); Body b; b.angle[2] = p.angle; std::memcpy(b.origin, p.pos, 12); b.scale = kind.scale; const float f = std::fmod(p.anim, (float)span); const int k = (int)f; m.Animate(act, act, (float)(k + 1) + (f - k), (float)k, b, out);
}
// A textura de ossos acompanha o maior esqueleto carregado.
void EnsureBones() {
    static int size = 0; if (size == strideBones) return;
    if (boneTex) { glDeleteTextures(1, &boneTex); gpuBytes -= boneData.size() * 4; } size = strideBones;
    glGenTextures(1, &boneTex); glBindTexture(GL_TEXTURE_2D, boneTex);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA32F, strideBones * 3 + 1, MAX_INSTANCES + 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    boneData.resize(((size_t)strideBones * 12 + 4) * (MAX_INSTANCES + 1)); gpuBytes += boneData.size() * 4;
}
// Decifra uma imagem da interface (.ozd). O conteúdo fica em poc_plain até a próxima chamada.
std::vector<uint8_t> plain;
API int poc_decrypt(const uint8_t* d, int n) { return DecryptModulus(d, n, plain) ? (int)plain.size() : -1; }
API const uint8_t* poc_plain() { return plain.data(); }
API int poc_mesh_count() { return (int)gpu.size(); }
API const char* poc_mesh_texture(int i) { return gpu[i].texture.c_str(); }
// Brilho de uma malha pelo nível do item: cor da base e, em seguida, cada camada.
API void poc_mesh_tint(int mesh, int tint) { gpu[mesh].tint = tint; }
API void poc_mesh_layer(int mesh, int wave, float r, float g, float b) { layers.push_back({mesh, wave, {r, g, b}}); }
API void poc_mesh_coat(int mesh, int wave, float r, float g, float b, int texture) { layers.push_back({mesh, wave, {r, g, b}, texture < 0 ? 0 : textures[texture]}); } // camada com textura própria; 9 é somada com a luz do vértice
// Malha de MUUN (muunmeshinfo.bmd). v: cor, alpha (-1 soma), brilho mínimo e máximo, ritmo, quadros e se a luz do lugar entra na cor.
API void poc_mesh_glow(int mesh, int wave, int texture, const float* v) { Layer l{mesh, wave, {v[0], v[1], v[2]}, texture < 0 ? 0 : textures[texture]}; l.alpha = v[3]; l.lo = v[4]; l.hi = v[5]; l.speed = v[6]; l.frames = (int)v[7]; l.lum = v[8] > 0; layers.push_back(l); }
API void poc_mesh_mode(int mesh, int mode) { gpu[mesh].mode = mode; }
API void poc_mesh_slide(int mesh, float u, float v) { gpu[mesh].slide[0] = u; gpu[mesh].slide[1] = v; }
API void poc_layer_slide(float u, float v) { layers.back().slide[0] = u; layers.back().slide[1] = v; } // a última camada posta
API void poc_waves(int chrome, int metal, int chrome2, int mix) { waveTex[1] = textures[chrome]; waveTex[2] = textures[metal]; waveTex[3] = waveTex[4] = waveTex[5] = textures[chrome2]; waveTex[8] = textures[mix]; }
API void poc_mesh_cell(int mesh) { gpu[mesh].cell = true; }
API void poc_cell(float u, float v, int texture) { cellAt[0] = u; cellAt[1] = v; cellTex = texture < 0 ? 0 : textures[texture]; }
API void poc_mesh_use(int mesh, int texture, int mode) { gpu[mesh].tex = textures[texture]; gpu[mesh].mode = mode; }
API void poc_texture_free(int i) { gpuBytes -= textureBytes[textures[i]]; textureBytes.erase(textures[i]); glDeleteTextures(1, &textures[i]); textures[i] = 0; }
API int poc_texture_rgba(const uint8_t* px, int w, int h) { textures.push_back(Texture(w, h, px, true)); return (int)textures.size() - 1; }

// OZT: quatro bytes repetidos e um TGA sem compressão. Devolve o número da textura, ou -1.
API int poc_texture_ozt(const uint8_t* d, int n) {
    if (n < 22 || d[6] != 2) return -1;
    int w = rd<uint16_t>(d + 16), h = rd<uint16_t>(d + 18), bpp = d[20] / 8, at = 22 + d[4];
    if ((bpp != 3 && bpp != 4) || (long)at + (long)w * h * bpp > n) return -1;
    std::vector<uint8_t> o((size_t)w * h * 4); bool top = d[21] & 0x20;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        const uint8_t* s = d + at + ((top ? y : h - 1 - y) * w + x) * bpp; uint8_t* q = &o[(y * w + x) * 4];
        q[0] = s[2]; q[1] = s[1]; q[2] = s[0]; q[3] = bpp == 4 ? s[3] : 255;
    }
    textures.push_back(Texture(w, h, o.data(), true)); return (int)textures.size() - 1;
}

API void poc_camera(float az, float inc, float dist) { camAz_ += az; camInc_ = std::clamp(camInc_ + inc, .15f, 1.5f); camDist_ = std::clamp(camDist_ * dist, 250.f, 4000.f); }

// Cena fixa (login, seleção), com os valores de Camera_Angle_Position.bmd. fov 0 volta à câmera do jogo.
API void poc_view(float x, float y, float z, float ax, float az, float fov, float options) { float v[] = {x, y, z, ax, az, fov, options}; std::memcpy(view, v, sizeof v); }
// Personagem local de uma cena, sem servidor. kind -1 tira.
API void poc_scene_actor(int kind, float x, float y, float angle) {
    actors.erase(SCENE); if (kind < 0 || kind >= (int)kinds.size()) return;
    Actor a; a.kind = kind; a.x = a.tx = x; a.y = a.ty = y; a.angle = angle; a.action = kinds[kind].idle; a.scene = true; actors[SCENE] = a;
}
// Busto da tela de criação: retângulo em pixels da tela (y de cima), câmera, giro e escala da classe. kind -1 tira.
API void poc_bust(int kind, float x, float y, float w, float h, float cx, float cy, float cz, float ax, float ay, float az, float scale) {
    if (kind >= (int)kinds.size()) kind = -1;
    if (kind != bust.kind) { bust.anim = 0; bust.action = kind >= 0 ? kinds[kind].walk : 0; } // o gesto é a segunda ação; depois fica na primeira
    bust.kind = kind; float r[] = {x, y, w, h}, c[] = {cx, cy, cz}, a[] = {ax, ay, az}; std::memcpy(bust.rect, r, 16); std::memcpy(bust.cam, c, 12); std::memcpy(bust.angle, a, 12); bust.scale = scale;
}
// Câmera solta, para visitar o mapa. x negativo volta ao personagem.
API void poc_look(float x, float y, float dist, float az, float inc) { look[0] = x * TILE; look[1] = y * TILE; camDist_ = dist; camAz_ = az; camInc_ = inc; }
API void poc_crowd(int n) {
    crowd.clear(); int side = (int)std::ceil(std::sqrt((float)n));
    for (int i = 0; i < std::min(n, MAX_INSTANCES - 64); i++) {
        Actor a; a.x = 14200 + (i % side - side / 2) * 160.f; a.y = 12700 + (i / side - side / 2) * 160.f;
        auto t = typeKind.find(i % 16); a.kind = t != typeKind.end() && t->second >= 0 ? t->second : i % std::min(17, (int)kinds.size()); // as 16 classes
        const Kind& k = kinds[a.kind]; a.action = i % 3 ? k.idle : k.walk; a.speed = k.unitsPerKey * 7; a.anim = i * .37f; a.angle = i * 37.f; crowd.push_back(a);
    }
}

API void poc_frame(float dt, int w, int h) {
    EnsureBones(); double now = emscripten_get_now(); statDraws = statTris = 0;
    glViewport(0, 0, w, h); glEnable(GL_DEPTH_TEST); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int stride = strideBones * 12 + 4, n = 0; clock_ += dt;
    float cx = 14200, cy = 12700;
    for (auto& [id, a] : actors) { if (a.kind < 0) { auto it = typeKind.find(a.type); if (it != typeKind.end() && it->second >= 0) { a.kind = it->second; a.action = kinds[a.kind].idle; } }
        if (a.kind >= 0) { Advance(id, a, now, dt); if (a.mount.off > 0) a.mount.off -= dt; if (a.mount.on()) Ride(a, dt, a.state == Actor::DEAD ? 7 : a.state == Actor::SHOCK ? 5 : a.dur > 0 ? a.speed > 16 * 25 ? 3 : 2 : 0); for (Pet& p : a.pets) if (p.kind >= 0) Follow(a, p, now, dt); } if (id == myId) { cx = a.x; cy = a.y; } }
    if (look[0] >= 0) { cx = look[0]; cy = look[1]; }
    auto me = actors.find(myId); const float hero[3] = {cx, cy, world::terrain.HeightAt(cx, cy)};
    magic::Step(dt, [](uint32_t id) { auto it = actors.find(id); if (it == actors.end()) return magic::Where{}; const Actor& a = it->second; return magic::Where{true, {a.x, a.y, world::terrain.HeightAt(a.x, a.y)}, a.angle}; });
    magic::Scenery(dt, hero); fx::Step(dt, hero, me != actors.end() ? (int)(me->second.still * 25) : look[0] >= 0 ? 0 : -1); std::vector<Actor> animals;
    for (auto& b : fx::boids) if (b.live && boidKind[b.kind] >= 0) { Actor a; a.kind = boidKind[b.kind]; a.x = b.pos[0]; a.y = b.pos[1]; a.lift = b.pos[2]; a.angle = b.angle; a.anim = b.anim; a.size = b.scale; animals.push_back(a); }
    for (auto& a : crowd) a.anim += dt * IDLE_KEYS;
    for (auto& [id, l] : loots) Fall(l, dt);
    // As instâncias de cada tipo ficam em linhas seguidas da textura de ossos.
    std::vector<int> first(kinds.size() + 1);
    auto store = [&](int kind, float x, float y, float own = .3f) { float* row = &boneData[(size_t)n++ * stride]; std::memcpy(row, scratch, kinds[kind].bones * 48); float* l = row + stride - 4; world::terrain.LightAt(x, y, l); for (int i = 0; i < 3; i++) l[i] += own; l[3] = 0; };
    // Montarias, ajudantes e MUUNs têm tipo 0 e o corvo 0x40, não 1 nem 4: seguem com a luz por direção dos monstros.
    auto pose = [&](const Actor& a) { if (n < MAX_INSTANCES) { PoseActor(a, scratch); store(a.kind, a.x, a.y); float* l = &boneData[(size_t)n * stride - 4]; l[3] = Person(a.type); if (a.tint[0] >= 0) std::memcpy(l, a.tint, 12); } }; // BodyLight, 0x015F93CF: o terreno, sem as lâmpadas, mais os 0,3 do personagem (0x0115F314)
    magic::Bodies(now); auto glow = [&](const Actor& a, size_t k, uint32_t id) { const float at[3] = {a.x, a.y, world::terrain.HeightAt(a.x, a.y)}; magic::Body((int)k, id, scratch, (int)ModelOf(a).bones.size(), at, a.angle); };
    for (size_t k = 0; k < kinds.size(); k++) {
        first[k] = n;
        for (auto& [id, a] : actors) if (a.kind == (int)k) { if (auto r = rests.find(id); r != rests.end() && r->second == -2) continue; if (n < MAX_INSTANCES) { pose(a); Sparks(id, a); glow(a, k, id); if (const auto& own = kinds[k].capes; a.side >= 0 && a.side < (int)banners.size() && kinds[k].bones > 19) cloth::Pose(id, {banners[a.side]}, scratch, a.angle, &boneData[(size_t)n * stride - 4], dt); else if (!own.empty()) cloth::Pose(id, own, scratch, a.angle, &boneData[(size_t)n * stride - 4], dt); if (a.blade && a.state == Actor::SWING) Edges(id); } const float ground = world::terrain.HeightAt(a.x, a.y); for (size_t b = 0; b < ModelOf(a).bones.size(); b++) a.top = std::max(a.top, scratch[b][2][3] - ground); }
        for (auto& [id, a] : actors) if (a.kind >= 0) { if (a.mount.kind == (int)k && a.mount.on() && n < MAX_INSTANCES) { PoseMount(a, scratch); store((int)k, a.x, a.y, a.mount.own); if (a.mount.shine.on) { const float root[3] = {scratch[0][0][3], scratch[0][1][3], scratch[0][2][3]}; a.mount.shine.Draw(root, dt); } } for (const Pet& p : a.pets) if (p.kind == (int)k && p.set && (!p.shy || p.act == 3) && n < MAX_INSTANCES) { PosePet(p, scratch); store((int)k, p.pos[0], p.pos[1], p.own < 0 ? (float)std::sin(std::fmod(now, 1e4) * .000314) : p.own); p.motes.Draw(p.pos, p.angle, kinds[k].box); } }
        for (auto& a : crowd) if (a.kind == (int)k) { pose(a); glow(a, k, 1); }
        for (auto& a : animals) if (a.kind == (int)k) pose(a);
        for (auto& [id, l] : loots) if (l.kind == (int)k) EachPiece(id, l, [&](const Body& b) { if (n < MAX_INSTANCES) { skeletons[kinds[k].skeleton].model.Animate(0, 0, 0, 0, b, scratch); store((int)k, l.x, l.y); } });
    }
    first[kinds.size()] = n;
    statPose = emscripten_get_now() - now; statInst = n;
    float PV[16]; BuildCamera(cx, cy, world::terrain.HeightAt(cx, cy), (float)w / std::max(1, h), PV); std::memcpy(lastPV, PV, sizeof PV);
    glActiveTexture(GL_TEXTURE0);
    world::View wv{PV, eye, {view[5] > 0 ? 1e8f : camDist_ + 2200, view[5] > 0 ? 2e8f : camDist_ + 3600}, clock_, {cx, cy}, !(view[5] > 0 && (int)view[6] & 2)}; world::Draw(wv);
    if (bust.kind >= 0) PoseBust(&boneData[(size_t)n * stride], stride, dt);
    const float len = std::sqrt(invPV[0] * invPV[0] + invPV[1] * invPV[1]), up = std::sqrt(invPV[4] * invPV[4] + invPV[5] * invPV[5] + invPV[6] * invPV[6]), sx[3] = {invPV[0] / len, invPV[1] / len, 0}, sy[3] = {invPV[4] / up, invPV[5] / up, invPV[6] / up};
    if (!n && bust.kind < 0) return fx::Draw(wv, sx, sy);
    glUseProgram(progModel); glUniformMatrix4fv(uPV, 1, 0, PV); glUniform1i(uTex, 0); glUniform1i(uBones, 1); glUniform3fv(uEye, 1, eye); glUniform2fv(uFade, 1, wv.fade);
    glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, boneTex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, stride / 4, n + (bust.kind >= 0), GL_RGBA, GL_FLOAT, boneData.data()); glActiveTexture(GL_TEXTURE0);
    if (n) DrawParts([&](int k) { return std::pair{first[k], first[k + 1] - first[k]}; });
    cloth::Draw(PV, eye, wv.fade); magic::Draw(PV, sx, sy); fx::Draw(wv, sx, sy); glUseProgram(progModel);
    if (bust.kind >= 0) {
        // Janela própria por cima da cena, com campo de visão de 10 graus olhando para +Y: 0x0089F727 no main.exe.
        const float *r = bust.rect, *c = bust.cam, t = 1 / std::tan(5 * .01745329f), zn = 20, zf = 2000, A = (zf + zn) / (zn - zf), B = 2 * zf * zn / (zn - zf);
        const float BV[16] = {t * r[3] / r[2], 0, 0, 0, 0, 0, -A, 1, 0, t, 0, 0, -c[0] * t * r[3] / r[2], -c[2] * t, c[1] * A + B, -c[1]};
        int x = (int)r[0], y = h - (int)(r[1] + r[3]), bw = (int)r[2], bh = (int)r[3];
        glViewport(x, y, bw, bh); glEnable(GL_SCISSOR_TEST); glScissor(x, y, bw, bh); glClear(GL_DEPTH_BUFFER_BIT); glDisable(GL_SCISSOR_TEST);
        glUniformMatrix4fv(uPV, 1, 0, BV); glUniform3fv(uEye, 1, c); DrawParts([&](int k) { return std::pair{n, k == bust.kind ? 1 : 0}; }); glViewport(0, 0, w, h);
    }
}

// Desenha um item sozinho, para o inventário: projeção reta em pixels, como RenderItem3D (0x014C2726). Devolve w x h pixels RGBA, de cima para baixo.
API uint8_t* poc_icon(int kind, int w, int h, float ox, float oy, float scale, float ax, float ay, float az, float height) {
    static GLuint fbo[2], color, depth, flat; static int W = 0, H = 0; static std::vector<uint8_t> px, line; EnsureBones();
    if (!fbo[0]) { glGenFramebuffers(2, fbo); glGenRenderbuffers(1, &color); glGenRenderbuffers(1, &depth); glGenRenderbuffers(1, &flat); }
    if (w != W || h != H) {
        W = w; H = h; glBindRenderbuffer(GL_RENDERBUFFER, color); glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_RGBA8, w, h); glBindRenderbuffer(GL_RENDERBUFFER, depth); glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_DEPTH_COMPONENT24, w, h); glBindRenderbuffer(GL_RENDERBUFFER, flat); glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, w, h);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo[0]); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo[1]); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, flat);
    }
    const Model& m = skeletons[kinds[kind].skeleton].model; Body b; b.angle[0] = ax; b.angle[1] = ay; b.angle[2] = az; b.scale = scale; float R[3][4]; AngleMatrix(b.angle, R); for (int i = 0; i < 3; i++) b.origin[i] = R[i][2] * height * scale;
    m.Animate(0, 0, 0, 0, b, scratch); const int stride = strideBones * 12 + 4; std::vector<float> row(stride, 1.f); std::memcpy(row.data(), scratch, m.bones.size() * 48); row.back() = 0;
    const float PV[16] = {2.f / w, 0, 0, 0, 0, 2.f / h, 0, 0, 0, 0, -1 / 2000.f, 0, 2 * ox / w - 1, 1 - 2 * oy / h, 0, 1}, zero[3] = {}, far[2] = {1e8f, 2e8f};
    glBindFramebuffer(GL_FRAMEBUFFER, fbo[0]); glViewport(0, 0, w, h); glEnable(GL_DEPTH_TEST); glDepthMask(GL_TRUE); glDisable(GL_BLEND); glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(progModel); glUniformMatrix4fv(uPV, 1, 0, PV); glUniform1i(uTex, 0); glUniform1i(uBones, 1); glUniform3fv(uEye, 1, zero); glUniform2fv(uFade, 1, far);
    glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, boneTex); glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, stride / 4, 1, GL_RGBA, GL_FLOAT, row.data()); glActiveTexture(GL_TEXTURE0);
    DrawParts([&](int k) { return std::pair{0, k == kind ? 1 : 0}; }, true);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo[0]); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]); glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo[1]); px.resize((size_t)w * h * 4); glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data()); glBindFramebuffer(GL_FRAMEBUFFER, 0);
    line.resize((size_t)w * 4); for (int y = 0; y < h / 2; y++) { uint8_t *a = &px[(size_t)y * w * 4], *c = &px[(size_t)(h - 1 - y) * w * 4]; std::memcpy(line.data(), a, w * 4); std::memcpy(a, c, w * 4); std::memcpy(c, line.data(), w * 4); }
    // A luz somada não cobre o fundo: vira transparência pelo próprio brilho. A imagem da página guarda a cor sem multiplicar.
    for (size_t i = 0; i < px.size(); i += 4) { const int a = std::max({px[i], px[i + 1], px[i + 2], px[i + 3]}); if (a) for (int j = 0; j < 3; j++) px[i + j] = (uint8_t)(px[i + j] * 255 / a); px[i + 3] = (uint8_t)a; }
    return px.data();
}

API int poc_connect(const char* url) {
    EmscriptenWebSocketCreateAttributes a; emscripten_websocket_init_create_attributes(&a); a.url = url;
    sock = emscripten_websocket_new(&a); if (sock <= 0) return 0;
    emscripten_websocket_set_onopen_callback(sock, nullptr, OnOpen); emscripten_websocket_set_onmessage_callback(sock, nullptr, OnMessage);
    emscripten_websocket_set_onclose_callback(sock, nullptr, OnClose); return 1;
}
API void poc_ping() { if (!online) return; uint8_t b[9] = {2}; double t = emscripten_get_now(); std::memcpy(b + 1, &t, 8); emscripten_websocket_send_binary(sock, b, 9); }
API void poc_move(int x, int y) { if (!online) return; world::Target(x, y); uint8_t b[3] = {1, (uint8_t)x, (uint8_t)y}; emscripten_websocket_send_binary(sock, b, 3); }

API void poc_item(int from, int to) { if (!online) return; uint8_t b[3] = {4, (uint8_t)from, (uint8_t)to}; emscripten_websocket_send_binary(sock, b, 3); }

// Pedido já montado pela página (loja).
API void poc_send(const uint8_t* d, int n) { if (n > 0 && (d[0] == 5 || d[0] == 10)) prey = 0; if (online && n > 0 && n <= 250) emscripten_websocket_send_binary(sock, const_cast<uint8_t*>(d), n); }

// Ataca um monstro: o servidor leva o personagem até ele e bate uma vez. Repete ao fim de cada golpe, até o monstro morrer ou o jogador mandar outra coisa.
API void poc_attack(uint32_t id) { if (!online) return; prey = id; Send(9, id); }
// Gesto que toca uma vez, virado para uma casa: ação do Player.bmd e quadros por segundo. Devolve 1 se começou.
API int poc_gesture(uint32_t id, int action, float rate, int tx, int ty) {
    auto it = actors.find(id); if (it == actors.end() || it->second.kind < 0 || it->second.state == Actor::DEAD) return 0; Actor& a = it->second; const Model& model = ModelOf(a); if (action < 0 || action >= (int)model.actions.size() || model.actions[action].keys < 2) return 0;
    Halt(a); const float dx = Center((uint8_t)tx) - a.x, dy = Center((uint8_t)ty) - a.y; if (dx || dy) a.angle = std::atan2(dy, dx) * 57.2957795f + 90; a.turn = a.angle; a.mount.off = 3; Begin(a, action); a.state = Actor::SWING; a.rate = rate; a.queued = -1; a.asked = a.blade = false; return 1;
}
// Quadro do gesto em curso, ou -1 se já é outra ação.
API float poc_gesture_at(uint32_t id, int action) { auto it = actors.find(id); return it == actors.end() || it->second.state != Actor::SWING || it->second.action != action ? -1 : it->second.anim; }
API void poc_number(float x, float y, int value) { const float at[3] = {x, y, world::terrain.HeightAt(x, y)}; fx::Jewels(at, value); }
API uint32_t poc_prey() { return prey; }
API int poc_state(uint32_t id) { auto it = actors.find(id); return it == actors.end() ? -1 : it->second.state * 1000 + it->second.action; }

API void poc_say(const uint8_t* text, int n) { if (!online || n < 1 || n > 250) return; uint8_t b[256] = {3}; std::memcpy(b + 1, text, n); emscripten_websocket_send_binary(sock, b, n + 1); }

// Ponto do mundo em fração da tela (0 a 1, y para baixo). Devolve a distância à câmera, ou 0 se está atrás dela.
static float Project(float x, float y, float z, float* o) {
    float c[4]; for (int i = 0; i < 4; i++) c[i] = lastPV[i] * x + lastPV[4 + i] * y + lastPV[8 + i] * z + lastPV[12 + i];
    if (c[3] < 20) return 0; o[0] = .5f + c[0] / c[3] * .5f; o[1] = .5f - c[1] / c[3] * .5f; return c[3];
}
// Personagem, NPC ou monstro sob o ponto (fração da tela): o mais próximo da câmera. 0 se não há.
API uint32_t poc_pick(float x, float y) {
    uint32_t best = 0; float near = 1e9f;
    for (auto& [id, a] : actors) {
        if (id == myId || id == SCENE || rests.count(id) || a.top <= 0 || a.state == Actor::DEAD) continue; const float g = world::terrain.HeightAt(a.x, a.y); float f[2], lo[2] = {9, 9}, hi[2] = {-9, -9}; const float w = Project(a.x, a.y, g, f); if (!w || w >= near) continue;
        // Caixa de -60 a 50 em volta dos pés e 150 de altura, vista em 0x0072EA48 para uma família de personagens; valer para todos é ESTIMADO.
        for (int k = 0; k < 8; k++) if (Project(a.x + (k & 1 ? 50 : -60), a.y + (k & 2 ? 50 : -60), g + (k & 4 ? 150 : 0), f)) for (int i = 0; i < 2; i++) { lo[i] = std::min(lo[i], f[i]); hi[i] = std::max(hi[i], f[i]); }
        if (x > lo[0] && x < hi[0] && y > lo[1] && y < hi[1]) { best = id; near = w; }
    }
    return best;
}
// ---- itens no chão. O giro e a escala vêm da página; zen maior que zero desenha um monte de moedas.
API void poc_loot(uint32_t id, int kind, int group, int tx, int ty, int fresh, float ax, float ay, float az, float scale, int zen) {
    if (kind < 0 || kind >= (int)kinds.size()) return; Loot l; l.kind = kind; l.group = group; l.zen = zen; l.x = Center((uint8_t)tx); l.y = Center((uint8_t)ty); l.rest[0] = ax; l.rest[1] = ay; l.rest[2] = az; l.scale = scale;
    if (fresh) { l.z = world::terrain.HeightAt(l.x, l.y) + 180; l.speed = 20; l.air = true; } else l.z = LootGround(l); loots[id] = l; // 0x014DD3E7
}
API void poc_loot_drop(uint32_t id) { loots.erase(id); }
// Item sob o ponto. A caixa é escolha nossa: 35 para cada lado e 40 de altura.
API uint32_t poc_loot_pick(float x, float y) {
    uint32_t best = 0; float near = 1e9f;
    for (auto& [id, l] : loots) {
        const float g = world::terrain.HeightAt(l.x, l.y); float f[2], lo[2] = {9, 9}, hi[2] = {-9, -9}; const float w = Project(l.x, l.y, g, f); if (!w || w >= near) continue;
        for (int k = 0; k < 8; k++) if (Project(l.x + (k & 1 ? 35 : -35), l.y + (k & 2 ? 35 : -35), g + (k & 4 ? 40 : 0), f)) for (int i = 0; i < 2; i++) { lo[i] = std::min(lo[i], f[i]); hi[i] = std::max(hi[i], f[i]); }
        if (x > lo[0] && x < hi[0] && y > lo[1] && y < hi[1]) { best = id; near = w; }
    }
    return best;
}
// Item mais próximo do personagem até a distância dada, ou 0.
API uint32_t poc_loot_near(float reach) { auto me = actors.find(myId); if (me == actors.end()) return 0; uint32_t best = 0; for (auto& [id, l] : loots) { const float d = std::hypot(l.x - me->second.x, l.y - me->second.y); if (d < reach) { reach = d; best = id; } } return best; }
// Quantidade e, para cada item, id, x e y do nome na tela (x -1: fora dela).
API double* poc_loots() {
    static std::vector<double> out; out.assign(1, (double)loots.size());
    for (auto& [id, l] : loots) { float p[2]; const bool seen = Project(l.x, l.y, l.z + 30, p) && p[0] > -.1f && p[0] < 1.1f && p[1] > -.1f && p[1] < 1.1f; out.insert(out.end(), {(double)id, seen ? p[0] : -1., seen ? p[1] : -1.}); } // 0x015F618D
    return out.data();
}
// Casa do mapa sob o ponto da tela (y * 256 + x), ou -1.
API int poc_tile(float x, float y) {
    float d[3], hit[2]; x = x * 2 - 1; y = 1 - y * 2; for (int i = 0; i < 3; i++) d[i] = invPV[8 + i] + invPV[i] * x + invPV[4 + i] * y; if (!world::Ray(eye, d, hit)) return -1;
    const int tx = (int)std::floor(hit[0] / TILE), ty = (int)std::floor(hit[1] / TILE); return tx < 0 || ty < 0 || tx > 255 || ty > 255 ? -1 : ty * 256 + tx;
}
// Onde escrever os nomes: quantidade e, para cada jogador e para o alvo, id, tipo, x e y (x -1: fora da tela).
API void poc_options(int v) { options = v; }
API double* poc_labels(uint32_t target) {
    static std::vector<double> out; out.assign(1, 0);
    for (auto& [id, a] : actors) {
        if (id == SCENE || (id != target && !(options & (a.type >= 256 ? 4 : 2)))) continue; float p[2];
        const bool seen = a.top > 0 && Project(a.x, a.y, world::terrain.HeightAt(a.x, a.y) + a.top + 25, p) && p[0] > -.1f && p[0] < 1.1f && p[1] > -.1f && p[1] < 1.1f; // folga de 25: ESTIMADA
        out.insert(out.end(), {(double)id, (double)a.type, seen ? p[0] : -1., seen ? p[1] : -1.}); out[0]++;
    }
    return out.data();
}

// Onde fica o selo de cada pessoa: 210 acima do chão e, na tela, mais 25, ou 55 com montaria (RankBar.cpp).
API double* poc_heads() {
    static std::vector<double> out; out.assign(1, 0);
    for (auto& [id, a] : actors) {
        if (id == SCENE || a.type >= 256) continue; float p[2]; if (!Project(a.x, a.y, world::terrain.HeightAt(a.x, a.y) + 210, p) || p[0] < -.1f || p[0] > 1.1f || p[1] < -.1f || p[1] > 1.3f) continue;
        out.insert(out.end(), {(double)id, (double)p[0], (double)p[1], a.mount.on() ? 55. : 25.}); out[0]++;
    }
    return out.data();
}

// x e y entre -1 e 1. Manda ao servidor só o pedido; quem decide é ele.
API void poc_click(float x, float y) {
    prey = 0; float d[3]; for (int i = 0; i < 3; i++) d[i] = invPV[8 + i] + invPV[i] * x + invPV[4 + i] * y;
    float hit[2]; if (!world::Ray(eye, d, hit)) return; int tx = (int)std::floor(hit[0] / TILE), ty = (int)std::floor(hit[1] / TILE);
    if (!online && look[0] >= 0) { look[0] = hit[0]; look[1] = hit[1]; return; }
    if (tx >= 0 && ty >= 0 && tx < 256 && ty < 256) poc_move(tx, ty);
}

API double poc_stat(int i) {
    auto me = actors.find(myId);
    switch (i) {
        case 0: return statPose; case 1: return statDraws; case 2: return statTris; case 3: return statInst;
        case 4: return (double)emscripten_get_heap_size(); case 5: return (double)mallinfo().uordblks; case 6: return (double)gpuBytes;
        case 7: return online; case 8: return statRtt; case 9: return me == actors.end() ? -1 : me->second.x / TILE;
        case 10: return me == actors.end() ? -1 : me->second.y / TILE; case 11: return (double)actors.size();
        case 12: return statSteps; case 13: return statRejects; case 18: return closeCode;
        case 15: return myId; case 17: return me == actors.end() ? 0 : world::terrain.wall[(size_t)(me->second.y / TILE) * 256 + (size_t)(me->second.x / TILE)] & 1; // área segura
        case 16: return me == actors.end() ? 0 : me->second.angle;
        case 14: { int k = 0; for (auto& [id, a] : actors) k += id != SCENE && a.type < 256; return k; } // jogadores à vista
    }
    return 0;
}

// Para os testes: uma pose sem corpo, comparável com o motor JS, e o tempo de muitas poses.
API float* poc_pose(int skeleton, int action, float frame, float prior) { skeletons[skeleton].model.Animate(action, action, frame, prior, Body(), scratch); return &scratch[0][0][0]; }
API double poc_bench_pose(int skeleton, int n) {
    const Model& model = skeletons[skeleton].model;
    double t = emscripten_get_now(); volatile float sink = 0;
    for (int i = 0; i < n; i++) { int a = i % (int)model.actions.size(), k = std::max(1, model.actions[a].keys - 1); int f = i % k; model.Animate(a, a, f + 1 + .37f, (float)f, Body(), scratch); sink = sink + scratch[1][0][3]; }
    return emscripten_get_now() - t;
}
