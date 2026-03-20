#include "SkyBoxShader.h"

void SkyBoxShader::CompileProgram()
{
	Shader::CompileProgram();

	uniformView = glGetUniformLocation(shaderProgram, "view");
	uniformProjection = glGetUniformLocation(shaderProgram, "projection");
}

void SkyBoxShader::ClearShader()
{
	Shader::ClearShader();

	uniformView = 0;
	uniformProjection = 0;
}