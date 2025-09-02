#include <GL/freeglut.h>
#include <iostream>
#include "window.h"
#include "renderer.h"
#include "input.h"

Renderer* renderer;
Window* window;

void UpdateRenderCallback()
{
    renderer->UpdateRenderer();
}

void UpdateSceneCallback(int value)
{
    renderer->UpdateScene();
    glutTimerFunc(25, UpdateSceneCallback, 0);
}

void InitGlut(int argc, char** argv)
{
    glutInit(&argc, argv);
}

void handleResize(int w, int h)
{
    glViewport(0, 0, w, h); // tells open gl how to convert from coords to pixel values
    glMatrixMode(GL_PROJECTION); // sets camera perspective
    glLoadIdentity(); // resets the camera
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0); // angle, width -> height ratio, near z clipping coord, far z clipping coord
}

void Window::Start(void(*start)())
{
    start();
    window = this;
    glutInitWindowSize(s_width, s_height);
    glutInitWindowPosition(x, y);
    int win = glutCreateWindow("Retro Engine");
    std::cout << "Window ID: " << win << std::endl;

    window = new Window();
    renderer = new Renderer();
    renderer->StartRendering();

    glutDisplayFunc(UpdateRenderCallback);
    glutReshapeFunc(handleResize);
    glutKeyboardFunc(handleKeypress);
    glutCloseFunc(ShutdownCallback);

    glutTimerFunc(25, UpdateSceneCallback, 0);
}

void Window::Update(void(*update)())
{
    while (running)
    {
        update();
        glutMainLoopEvent();
        glutPostRedisplay();
    }
}

void ShutdownCallback()
{
    std::cout << "Program Shutdown" << std::endl;
    if (window)
    {
        window->running = false;

        delete renderer;
        delete window;
        renderer = nullptr;
        window = nullptr;
   }
}

void Window::Shutdown(void(*shutdown)()) // [fix]: idk why not working
{
    shutdown();

    delete renderer;
    renderer = nullptr;
}