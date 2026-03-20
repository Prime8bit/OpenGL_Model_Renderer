#pragma once
#include <vector>

#include "Light.h"
#include "OmniShadowMap.h"

class PointLight : public Light
{
public:
	// I nearly lost my mind trying to figure out why my fragment shader stopped working
	// after implementing cube mapping. The reason was I had MAX_LIGHTS set to 16 which meant
	// that the fragment shader was attempting to create 32 shadowMap textures 1 for each of 16 
	// point lights and 1 for each of 16 spot lights. This was apparently too many.
	// TODO I am setting this to a low number for now. Eventually I will probably want to 
	// use the call glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &texture_units); to learn how many
	// textures the GPU can support.
	static constexpr int MAX_LIGHTS{ 3 };

	PointLight()
		: Light{},
		position{ 0.0f, 0.0f, 0.0f },
		quadIntensity{ 0.0f }, linearIntensity { 0.0f }, constantIntensity{ 1.0f },
		shadowMap{},
		nearPlane{ 0.1f }, farPlane { 1.0f }
	{}

	PointLight(
		GLfloat r, GLfloat g, GLfloat b,
		GLfloat ambientLevel, GLfloat diffuseLevel,
		GLuint shadowMapWidth, GLuint shadowMapHeight,
		glm::vec3 lightPosition,
		GLfloat quadraticCoefficient, GLfloat linearCoefficient, GLfloat constantCoefficient,
		GLfloat near, GLfloat far);

	virtual ~PointLight() {}

	void Initialize() override { shadowMap.Initialize(); }

	GLfloat GetFarPlane() { return farPlane; }
	glm::vec3 GetPosition() { return position; }
	GLfloat GetQuadIntensity() { return quadIntensity; }
	GLfloat GetLinearIntensity() { return linearIntensity; }
	GLfloat GetConstantIntensity() { return constantIntensity; }
	ShadowMap* GetShadowMap() override { return &shadowMap; }

	std::vector<glm::mat4> CalculateLightTransforms();

private:
	glm::vec3 position;

	// These are constants for determining light falloff over distance
	// It uses the equation lightIntensity = 1/(ax^2 + bx + c) where 
	// a is the quadratic coefficient, b is the linear coefficient, and c is the constant coefficient.
	// x is the distance from the light source.
	GLfloat constantIntensity, linearIntensity, quadIntensity;

	OmniShadowMap shadowMap;
	GLfloat nearPlane, farPlane;
};

