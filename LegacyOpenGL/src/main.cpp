#include <GL/freeglut.h>
#include <iostream>
#include "window.h"

Window Appwindow;

static void OnStart()
{
    Appwindow.running = true;
}

static void OnUpdate()
{
    //std::cout << "Hello, World !" << std::endl;
}

int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
    Appwindow.Start(OnStart);
    Appwindow.Update(OnUpdate);
    return 0;
}