#pragma once

#include "Shader.h"

class DirectionalShadowShader :
	public Shader
{
public:
	DirectionalShadowShader() :
		uniformModel{ 0 },
		uniformDirectionalLightTransform{ 0 }
	{}
	~DirectionalShadowShader() {}

	GLuint GetUniformModel() { return uniformModel; }
	void UseDirectionalLightTransform(glm::mat4* directionalLightTransform);

	void ClearShader() override;
private:
	GLuint uniformModel;
	GLuint uniformDirectionalLightTransform;

	void CompileProgram() override;
};

