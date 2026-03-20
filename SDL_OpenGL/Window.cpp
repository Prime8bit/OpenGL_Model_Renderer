#include <iostream>

#include "Debug.h"
#include "ErrCodes.h";
#include "Window.h"

Window::Window() :
	window{ NULL },
	context{},
	isRunning{ true },
	width{ 1280 },
	height{ 720 },
	bufferWidth{ (GLfloat)width },
	bufferHeight{ (GLfloat)height },
	frameRate{ 60.0 },
	mouseDeltaX{ 0 },
	mouseDeltaY{ 0 },
	lastNumTicks{ 0 }
{
	for (int i = 0; i < numKeys; i++)
	{
		keys[i] = false;
	}
}

int Window::Initialize()
{
	SDL_Init(SDL_INIT_EVERYTHING);

	// Set the OpenGL profile to Standard PC profile (as opposed to opengl es)
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	// Set the OpenGL version I wish to use.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	// Tell SDL that I will not use old OpenGL functionality for better optimization.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG | SDL_GL_CONTEXT_DEBUG_FLAG);
	// The stencil buffer lets us specify which pixels should be used for openGL operations.
	// I am not sure what a size of 8 really does.
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);


	// Creates the window.
	window = SDL_CreateWindow("SDL OpenGL", 50, 50, width, height, SDL_WINDOW_OPENGL);

	switch (windowType)
	{
	case WindowType::Fullscreen:
		SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);
		break;
	case WindowType::Borderless:
		SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
		break;
	default:
		// By default make it windowed
		SDL_SetWindowFullscreen(window, 0);
		break;
	}

	// Creates an OpenGL context in the window;
	context = SDL_GL_CreateContext(window);
	// Tells glew that I are using new features from OpenGL 3.1+
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		Delete();
		std::cout << "GLEW failed to intialize." << std::endl;
		return WINDOW_INIT_ERROR;
	}

	int contextFlags = 0;
	glGetIntegerv(GL_CONTEXT_FLAGS, &contextFlags);
	if (contextFlags & GL_CONTEXT_FLAG_DEBUG_BIT) {
		std::cout << "GL Debug context enabled." << std::endl;
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(glDebugOutput, nullptr);
		glDebugMessageControl(
			GL_DONT_CARE,
			GL_DONT_CARE,
			GL_DEBUG_SEVERITY_HIGH,
			0,
			nullptr,
			GL_TRUE
		);
	}

	// Make sure the depth buffer is enabled so only front faces are rendered.
	glEnable(GL_DEPTH_TEST);

	// Sets the viewport dimensions within the GL Context.
	glViewport(0, 0, width, height);

	// Sets mouse movements to give relative position changes rather than absolute
	// position changes from 0-Width in the x and 0-Height in the y. This also
	// hides the cursor and reports movement even if the mouse is at the edge of the window.
	int result = SDL_SetRelativeMouseMode(SDL_TRUE);

	return 0;
}

void Window::Delete()
{
	SDL_GL_DeleteContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Window::PollEvents()
{
	SDL_Event windowEvent;

	// Resetting the mouse values as I am only concerned 
	// about how the mouse has moved since the last frame
	mouseDeltaX = 0;
	mouseDeltaY = 0;

	// Poll for the any window events
	while (SDL_PollEvent(&windowEvent))
	{
		// Signal the main loop to close if the user attempts to close the window.
		if (windowEvent.type == SDL_QUIT)
			isRunning = false;

		// Handle key down
		if (windowEvent.type == SDL_KEYDOWN 
			&& windowEvent.key.keysym.sym > 0
			&& windowEvent.key.keysym.sym < 1024)
		{
			keys[windowEvent.key.keysym.sym] = true;
		}

		if (windowEvent.type == SDL_KEYUP
			&& windowEvent.key.keysym.sym > 0
			&& windowEvent.key.keysym.sym < 1024)
		{
			keys[windowEvent.key.keysym.sym] = false;
		}

		// Handle mouse move
		// NOTE the top left corner is 0,0 in this window system.
		// The distance is measured in pixels. 
		if(windowEvent.type == SDL_MOUSEMOTION 
			|| windowEvent.type == SDL_MOUSEBUTTONDOWN 
			|| windowEvent.type == SDL_MOUSEBUTTONUP)
		{
			int mouseX, mouseY;
			SDL_GetRelativeMouseState(&mouseX, &mouseY);
			mouseDeltaX += mouseX;
			mouseDeltaY += mouseY;
		}
	}
}

void Window::DelayForFramerate(GLfloat deltaTimeMilli)
{
	Uint32 msPerFrame = 1000.0f / frameRate;

	if (msPerFrame > deltaTimeMilli)
	{
		SDL_Delay(msPerFrame - deltaTimeMilli);
	}
}