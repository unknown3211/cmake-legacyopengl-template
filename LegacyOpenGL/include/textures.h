#pragma once

#include <GL/freeglut.h>

GLuint LoadTexture(const char* filename);
void InitTexture(GLuint textureID);
void DrawBottomFaceTexture(bool linear);