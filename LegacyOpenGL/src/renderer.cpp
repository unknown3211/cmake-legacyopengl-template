#include <GL/freeglut.h>
#include "renderer.h"
#include "lighting.h"
#include "textures.h"

GLuint textureID;

void Renderer::StartRendering()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // background color
    //glShadeModel(GL_SMOOTH); // enables smooth shading
    InitLighting();
    textureID = LoadTexture(RESOURCES_PATH "brick.png");
}

void Renderer::UpdateRenderer()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -5.0f);

    //DrawLights();

    InitTexture(textureID);
    DrawBottomFaceTexture(false);

    glRotatef(_angle, 0.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    // front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, -1.0f, 1.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, -1.0f, 1.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, 1.0f, 1.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, 1.0f, 1.5f);
    // right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, -1.0f, -1.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, 1.0f, -1.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, 1.0f, 1.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, -1.0f, 1.5f);
    // back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, -1.0f, -1.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, -1.0f, -1.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, 1.0f, -1.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, 1.0f, -1.5f);
    // left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, -1.0f, -1.5f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.5f, 1.0f, -1.5f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, 1.0f, 1.5f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, -1.0f, 1.5f);
    glEnd();

    glutSwapBuffers();
}

void Renderer::UpdateScene()
{
    _angle += 1.0f;
    if (_angle > 360) {
        _angle -= 360;
    }

    glutPostRedisplay();
}