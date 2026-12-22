#pragma once
#include "bmd.h"
#include <GLES3/gl3.h>
#include <vector>

GLuint Program(const char* vs, const char* fs);
GLuint VertexArray(const std::vector<mu::Vertex>& v, GLuint* vbo); // atributos 0 a 3: posição, normal, uv, osso
extern std::vector<GLuint> textures; extern size_t gpuBytes; extern int statDraws, statTris;
