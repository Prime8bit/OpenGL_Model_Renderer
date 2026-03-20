#pragma once

#include <iostream>

#include <GL/glew.h>

class ShadowMap
{
public:
	// Reminder, shadow maps must be square for cube mapping to work
	static constexpr GLuint SHADOW_MAP_RESOLUTION{ 2048 };

	ShadowMap() :
		frameBufferObject{ 0 },
		shadowMap{ 0 },
		shadowWidth{ 0 },
		shadowHeight{ 0 }
	{}

	ShadowMap(GLuint width, GLuint height) :
		frameBufferObject{ 0 },
		shadowMap{ 0 },
		shadowWidth{ width },
		shadowHeight{ height }
	{}

	virtual ~ShadowMap();

	virtual bool Initialize();

	virtual void Write();

	virtual void Read(GLenum textureUnit);

	GLuint GetShadowWidth() { return shadowWidth; }
	GLuint GetShadowHeight() { return shadowHeight; }
protected:
	GLuint frameBufferObject, shadowMap;
	GLuint shadowWidth, shadowHeight;

};

