#include "DirectionalShadowShader.h"

void DirectionalShadowShader::UseDirectionalLightTransform(glm::mat4* directionalLightTransform)
{
	glUniformMatrix4fv(uniformDirectionalLightTransform, 1, GL_FALSE, glm::value_ptr(*directionalLightTransform));
}

void DirectionalShadowShader::CompileProgram()
{
	Shader::CompileProgram();

	uniformModel = glGetUniformLocation(shaderProgram, "model");
	uniformDirectionalLightTransform = glGetUniformLocation(shaderProgram, "directionalLightTransform");
}

void DirectionalShadowShader::ClearShader()
{
	Shader::ClearShader();

	uniformModel = 0;
	uniformDirectionalLightTransform = 0;
}