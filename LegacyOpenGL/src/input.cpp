#include <GL/freeglut.h>
#include <iostream>
#include "lighting.h"

void handleKeypress(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(1);
    }
    if (key == 'e')
    {
        DrawLights();
        std::cout << "Lights Enabled !" << std::endl;
    }
}
