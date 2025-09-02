#ifndef WINDOW_CLASS_H
#define WINDOW_CLASS_H

class Window
{
public:
	int s_width = 800;
	int s_height = 600;
	int x = 200;
	int y = 100;
	bool running = false;

	void Start(void(*start)());
	void Shutdown(void(*shutdown)());
	void Update(void(*update)());
};

extern Window* window;

void InitGlut(int argc, char** argv);
void handleResize(int w, int h);
void UpdateRenderCallback();
void UpdateSceneCallback(int value);
void ShutdownCallback();

#endif