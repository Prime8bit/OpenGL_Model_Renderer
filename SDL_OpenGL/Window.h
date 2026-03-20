#pragma once

#include<GL/glew.h>
#include<SDL.h>
#include <SDL_opengl.h>

enum WindowType
{
	Windowed,
	Borderless,
	Fullscreen
};

class Window
{
public:
	Window();

	~Window()
	{}

	int Initialize();
	void Delete();

	GLuint GetWidth() { return width; }
	GLuint GetHeight() { return height; }
	GLfloat GetBufferWidth() { return bufferWidth; }
	GLfloat GetBufferHeight() { return bufferHeight; }

	bool GetIsRunning() { return isRunning; }

	void PollEvents();

	//Swap buffers when double/triple buffering.
	void SwapBuffers() { SDL_GL_SwapWindow(window); }

	bool* GetKeys() { return keys; }

	int GetMouseDeltaX() { return mouseDeltaX; }
	int GetMouseDeltaY() { return mouseDeltaY; }

	void DelayForFramerate(GLfloat deltaTimeSeconds);
private:
	const static int numKeys = 1024;

	// SDL doesn't have a flag for windowed and windowed isn't the default.
	// I hate magic numbers so I will make my own enum.
	const WindowType windowType = WindowType::Windowed;

	SDL_Window* window;
	SDL_GLContext context;

	bool isRunning;

	GLuint width, height;
	GLfloat bufferWidth, bufferHeight;
	GLfloat frameRate;

	// one for each character in ascii
	// This is a waste of memory since there are only 112 or so keys on a keyboard, but I will go with it
	// for the sake of staying true to the videos.
	bool keys[numKeys];

	int mouseDeltaX, mouseDeltaY;

	Uint32 lastNumTicks;
};

