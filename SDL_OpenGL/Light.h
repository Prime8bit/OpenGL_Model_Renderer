#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "ShadowMap.h"

class Light
{
public:

	Light() :
		color{ 1.0f, 1.0f, 1.0f },
		ambientIntensity{ 1.0f },
		diffuseIntensity{ 1.0f },
		lightProjection{ 1.0f }
	{}

	Light(
		GLfloat r, GLfloat g, GLfloat b, 
		GLfloat ambientLevel, GLfloat diffuseLevel
	) :
		color{ r, g, b },
		ambientIntensity{ ambientLevel },
		diffuseIntensity{ diffuseLevel },
		lightProjection{ 1.0f }
	{}

	virtual ~Light() {}

	virtual void Initialize() = 0;
	virtual ShadowMap* GetShadowMap() = 0;

	const glm::vec3 GetColor() { return color; }
	const GLfloat GetAmbientIntensity() { return ambientIntensity; }
	const GLfloat GetDiffuseIntensity() { return diffuseIntensity; }
protected:
	glm::vec3 color;
	GLfloat ambientIntensity;
	GLfloat diffuseIntensity;

	glm::mat4 lightProjection;
};

