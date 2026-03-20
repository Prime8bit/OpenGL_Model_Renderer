#include "OmniShadowShader.h"

void OmniShadowShader::UseOmniLightMatrices(std::vector<glm::mat4> lightTransformMatrices)
{
	for (size_t i = 0; i < NUM_SIDES; i++)
	{
		glUniformMatrix4fv(uniformLightTransformMatrices[i], 1, GL_FALSE, glm::value_ptr(lightTransformMatrices[i]));
	}
}

void OmniShadowShader::CompileProgram()
{
	Shader::CompileProgram();

	uniformModel = glGetUniformLocation(shaderProgram, "model");

	uniformOmniLightPos = glGetUniformLocation(shaderProgram, "lightPos");
	uniformOmniFarPlane = glGetUniformLocation(shaderProgram, "farPlane");

	for (unsigned int i = 0; i < NUM_SIDES; i++)
	{
		char locBuff[100] = { '\0' };
		snprintf(locBuff, sizeof(locBuff), "lightTransformMatrices[%d]", i);
		uniformLightTransformMatrices[i] = glGetUniformLocation(shaderProgram, locBuff);
	}
}

void OmniShadowShader::ClearShader()
{
	Shader::ClearShader();

	uniformModel = 0;
	uniformOmniLightPos = 0;
	uniformOmniFarPlane = 0;
	
	for (unsigned int i = 0; i < NUM_SIDES; i++)
	{
		uniformLightTransformMatrices[i] = 0;
	}
}