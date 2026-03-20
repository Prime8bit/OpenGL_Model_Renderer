#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "PointLight.h"

class SpotLight : public PointLight
{
public:
	SpotLight()
		: PointLight{},
		direction{ 0.0f, 1.0f, 0.0f },
		maxAngle{ 45.0 }, maxAngleCos{ cosf(glm::radians(maxAngle)) }
	{}

	SpotLight
	(
		GLfloat r, GLfloat g, GLfloat b,
		GLfloat ambientLevel, GLfloat diffuseLevel,
		GLuint shadowMapWidth, GLuint shadowMapHeight,
		glm::vec3 lightPosition,
		GLfloat quadraticCoefficient, GLfloat linearCoefficient, GLfloat constantCoefficient,
		GLfloat near, GLfloat far,
		glm::vec3 lightDirection,
		GLfloat lightAngle
	) :
		PointLight
	{ 
		r, g, b, 
		ambientLevel, diffuseLevel,
		shadowMapWidth, shadowMapHeight,
		lightPosition,
		quadraticCoefficient, linearCoefficient, constantCoefficient,
		near, far
	},
		direction{ glm::normalize(lightDirection) },
		maxAngle { lightAngle }, maxAngleCos{ cosf(glm::radians(maxAngle)) }
	{}

	virtual ~SpotLight() {}

	glm::vec3 GetDirection() { return direction; }
	GLfloat GetMaxAngleCosine() { return maxAngleCos; }
private:
	glm::vec3 direction;

	GLfloat maxAngle, maxAngleCos;
};

