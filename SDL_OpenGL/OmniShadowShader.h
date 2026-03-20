#pragma once

#include "Shader.h"

class OmniShadowShader :
	public Shader
{
public:
	OmniShadowShader() :
		uniformModel{ 0 },
		uniformOmniLightPos{ 0 },
		uniformOmniFarPlane{ 0 },
		uniformLightTransformMatrices{ 0 }
	{}
	~OmniShadowShader() {}

	GLuint GetUniformModel() { return uniformModel; }
	
	void UseOmniLightPos(glm::vec3 position) { glUniform3f(uniformOmniLightPos, position.x, position.y, position.z); }
	void UseOmniFarPlane(GLfloat far) {	glUniform1f(uniformOmniFarPlane, far); }
	void UseOmniLightMatrices(std::vector<glm::mat4> lightTransformMatrices);

	void ClearShader() override;
private:
	static constexpr size_t NUM_SIDES{6};

	GLuint uniformModel;
	GLuint uniformOmniLightPos, uniformOmniFarPlane;

	GLuint uniformLightTransformMatrices[NUM_SIDES];

	void CompileProgram() override;
};

