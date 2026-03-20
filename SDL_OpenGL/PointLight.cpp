#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "PointLight.h"

PointLight::PointLight(
	GLfloat r, GLfloat g, GLfloat b,
	GLfloat ambientLevel, GLfloat diffuseLevel,
	GLuint shadowMapWidth, GLuint shadowMapHeight,
	glm::vec3 lightPosition,
	GLfloat quadraticCoefficient, GLfloat linearCoefficient, GLfloat constantCoefficient,
	GLfloat near, GLfloat far) :
	Light{ r, g, b, ambientLevel, diffuseLevel },
	position{ lightPosition },
	quadIntensity{ quadraticCoefficient }, linearIntensity{ linearCoefficient }, constantIntensity{ constantCoefficient },
	shadowMap{ shadowMapWidth, shadowMapHeight },
	nearPlane{ near }, farPlane{ far }
{
	// Aspect should always be 1.0f for cubemaps. I may add an assert here later to check.
	GLfloat aspect = (GLfloat)shadowMapWidth / (GLfloat)shadowMapHeight;
	lightProjection = glm::perspective(glm::radians(90.0f), aspect, near, far);
}

std::vector<glm::mat4> PointLight::CalculateLightTransforms()
{
	std::vector<glm::mat4> lightTransformMatrices;
	// I need to define the matrices in the order +x, -x, +y, -y, +z, -z because
	// that is the order that they are going to be expected in the shader code.
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(-1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(0.0, 1.0, 0.0), glm::vec3(0.0, 0.0, 1.0)));
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(0.0, -1.0, 0.0), glm::vec3(0.0, 0.0, -1.0)));
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(0.0, 0.0, 1.0), glm::vec3(0.0, -1.0, 0.0)));
	lightTransformMatrices.push_back(lightProjection * glm::lookAt(position, position + glm::vec3(0.0, 0.0, -1.0), glm::vec3(0.0, -1.0, 0.0)));

	return lightTransformMatrices;
}