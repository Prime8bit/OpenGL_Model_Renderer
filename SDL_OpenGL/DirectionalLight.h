#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Light.h"

class DirectionalLight : public Light
{
public:
	DirectionalLight()
		: Light{},
		direction{ 0.0f, 0.0f, 0.0f },
		shadowMap{}
	{}

	DirectionalLight(
		GLfloat r, GLfloat g, GLfloat b,
		GLfloat ambientLevel, GLfloat diffuseLevel,
		GLuint shadowMapWidth, GLuint shadowMapHeight,
		glm::vec3 lightDirection) :
		Light{ r, g, b, ambientLevel, diffuseLevel },
		direction{ lightDirection },
		shadowMap{shadowMapWidth, shadowMapHeight}
	{
		lightProjection = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
	}

	virtual ~DirectionalLight() {}

	void Initialize() override { shadowMap.Initialize(); }

	glm::vec3 GetDirection() { return direction; }
	ShadowMap* GetShadowMap() override { return &shadowMap; }

	glm::mat4 CalculateLightTransform();

private:
	glm::vec3 direction;

	ShadowMap shadowMap;
};

