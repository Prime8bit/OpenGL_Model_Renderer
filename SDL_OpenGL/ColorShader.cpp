#include "ColorShader.h"

ColorShader::ColorShader() :
	uniformView{ 0 },
	uniformProjection{ 0 },
	uniformCameraPosition{ 0 },
	uniformPointLightCount{ 0 },
	uniformSpotLightCount{ 0 },
	uniformTexSampler{ 0 },
	uniformDirectionalLightTransform{ 0 },
	uniformDirectionalShadowMap{ 0 }
{
	for (int i = 0; i < PointLight::MAX_LIGHTS + SpotLight::MAX_LIGHTS; i++)
	{
		uniformOmniShadowMaps[i] = ShadowMapHandle{};
	}
}

void ColorShader::UseDirectionalLight(DirectionalLight* directionalLight)
{
	glUniform3f(directionalLightHandle.uniformColor, directionalLight->GetColor().x, directionalLight->GetColor().y, directionalLight->GetColor().z);
	glUniform1f(directionalLightHandle.uniformAmbientIntensity, directionalLight->GetAmbientIntensity());
	glUniform1f(directionalLightHandle.uniformDiffuseIntensity, directionalLight->GetDiffuseIntensity());
	glUniform3f(directionalLightHandle.uniformDirection, directionalLight->GetDirection().x, directionalLight->GetDirection().y, directionalLight->GetDirection().z);
}

void ColorShader::UseDirectionalLightTransform(glm::mat4* directionalLightTransform)
{
	glUniformMatrix4fv(uniformDirectionalLightTransform, 1, GL_FALSE, glm::value_ptr(*directionalLightTransform));
}

void ColorShader::UsePointLights(PointLight* pointLights, unsigned int lightCount, unsigned int initialTextureUnit, unsigned int shadowOffset)
{
	if (lightCount > PointLight::MAX_LIGHTS)
		lightCount = PointLight::MAX_LIGHTS;

	glUniform1i(uniformPointLightCount, lightCount);

	for (unsigned int i = 0; i < lightCount; i++)
	{
		glUniform3f(pointLightHandles[i].uniformColor, pointLights[i].GetColor().x, pointLights[i].GetColor().y, pointLights[i].GetColor().z);
		glUniform1f(pointLightHandles[i].uniformAmbientIntensity, pointLights[i].GetAmbientIntensity());
		glUniform1f(pointLightHandles[i].uniformDiffuseIntensity, pointLights[i].GetDiffuseIntensity());
		glUniform3f(pointLightHandles[i].uniformPosition, pointLights[i].GetPosition().x, pointLights[i].GetPosition().y, pointLights[i].GetPosition().z);
		glUniform1f(pointLightHandles[i].uniformQuadIntensity, pointLights[i].GetQuadIntensity());
		glUniform1f(pointLightHandles[i].uniformLinearIntensity, pointLights[i].GetLinearIntensity());
		glUniform1f(pointLightHandles[i].uniformConstantIntensity, pointLights[i].GetConstantIntensity());

		pointLights[i].GetShadowMap()->Read(GL_TEXTURE0 + initialTextureUnit + i);
		glUniform1i(uniformOmniShadowMaps[i + shadowOffset].shadowMap, initialTextureUnit + i);
		glUniform1f(uniformOmniShadowMaps[i + shadowOffset].farPlane, pointLights[i].GetFarPlane());
	}
}

void ColorShader::UseSpotLights(SpotLight* spotLights, unsigned int lightCount, unsigned int initialTextureUnit, unsigned int shadowOffset)
{
	if (lightCount > SpotLight::MAX_LIGHTS)
		lightCount = SpotLight::MAX_LIGHTS;

	glUniform1i(uniformSpotLightCount, lightCount);

	for (unsigned int i = 0; i < lightCount; i++)
	{
		glUniform3f(spotLightHandles[i].uniformColor, spotLights[i].GetColor().x, spotLights[i].GetColor().y, spotLights[i].GetColor().z);
		glUniform1f(spotLightHandles[i].uniformAmbientIntensity, spotLights[i].GetAmbientIntensity());
		glUniform1f(spotLightHandles[i].uniformDiffuseIntensity, spotLights[i].GetDiffuseIntensity());
		glUniform3f(spotLightHandles[i].uniformPosition, spotLights[i].GetPosition().x, spotLights[i].GetPosition().y, spotLights[i].GetPosition().z);
		glUniform1f(spotLightHandles[i].uniformQuadIntensity, spotLights[i].GetQuadIntensity());
		glUniform1f(spotLightHandles[i].uniformLinearIntensity, spotLights[i].GetLinearIntensity());
		glUniform1f(spotLightHandles[i].uniformConstantIntensity, spotLights[i].GetConstantIntensity());
		glUniform3f(spotLightHandles[i].uniformDirection, spotLights[i].GetDirection().x, spotLights[i].GetDirection().y, spotLights[i].GetDirection().z);
		glUniform1f(spotLightHandles[i].uniformMaxAngleCos, spotLights[i].GetMaxAngleCosine());

		spotLights[i].GetShadowMap()->Read(GL_TEXTURE0 + initialTextureUnit + i);
		glUniform1i(uniformOmniShadowMaps[i + shadowOffset].shadowMap, initialTextureUnit + i);
		glUniform1f(uniformOmniShadowMaps[i + shadowOffset].farPlane, spotLights[i].GetFarPlane());
	}
}

void ColorShader::CompileProgram()
{
	Shader::CompileProgram();

	uniformView = glGetUniformLocation(shaderProgram, "view");
	uniformProjection = glGetUniformLocation(shaderProgram, "projection");
	uniformCameraPosition = glGetUniformLocation(shaderProgram, "cameraPosition");

	directionalLightHandle.uniformColor = glGetUniformLocation(shaderProgram, "directionalLight.base.color");
	directionalLightHandle.uniformAmbientIntensity = glGetUniformLocation(shaderProgram, "directionalLight.base.ambientIntensity");
	directionalLightHandle.uniformDiffuseIntensity = glGetUniformLocation(shaderProgram, "directionalLight.base.diffuseIntensity");
	directionalLightHandle.uniformSpecularIntensity = glGetUniformLocation(shaderProgram, "material.specularIntensity");
	directionalLightHandle.uniformShininess = glGetUniformLocation(shaderProgram, "material.shininess");
	directionalLightHandle.uniformDirection = glGetUniformLocation(shaderProgram, "directionalLight.direction");

	uniformPointLightCount = glGetUniformLocation(shaderProgram, "pointLightCount");

	for (int i = 0; i < PointLight::MAX_LIGHTS; i++)
	{
		char locBuff[100] = { '\0' };
		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].base.color", i);
		pointLightHandles[i].uniformColor = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].base.ambientIntensity", i);
		pointLightHandles[i].uniformAmbientIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].base.diffuseIntensity", i);
		pointLightHandles[i].uniformDiffuseIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].position", i);
		pointLightHandles[i].uniformPosition = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].quadIntensity", i);
		pointLightHandles[i].uniformQuadIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].linearIntensity", i);
		pointLightHandles[i].uniformLinearIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "pointLights[%d].constantIntensity", i);
		pointLightHandles[i].uniformConstantIntensity = glGetUniformLocation(shaderProgram, locBuff);
	}

	uniformSpotLightCount = glGetUniformLocation(shaderProgram, "spotLightCount");

	for (int i = 0; i < SpotLight::MAX_LIGHTS; i++)
	{
		char locBuff[100] = { '\0' };
		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.base.color", i);
		spotLightHandles[i].uniformColor = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.base.ambientIntensity", i);
		spotLightHandles[i].uniformAmbientIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.base.diffuseIntensity", i);
		spotLightHandles[i].uniformDiffuseIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.position", i);
		spotLightHandles[i].uniformPosition = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.quadIntensity", i);
		spotLightHandles[i].uniformQuadIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.linearIntensity", i);
		spotLightHandles[i].uniformLinearIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].base.constantIntensity", i);
		spotLightHandles[i].uniformConstantIntensity = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].direction", i);
		spotLightHandles[i].uniformDirection = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "spotLights[%d].maxAngleCos", i);
		spotLightHandles[i].uniformMaxAngleCos = glGetUniformLocation(shaderProgram, locBuff);
	}

	for (int i = 0; i < PointLight::MAX_LIGHTS + SpotLight::MAX_LIGHTS; i++)
	{
		char locBuff[100] = { '\0' };

		snprintf(locBuff, sizeof(locBuff), "omniShadowMaps[%d].shadowMap", i);
		uniformOmniShadowMaps[i].shadowMap = glGetUniformLocation(shaderProgram, locBuff);

		snprintf(locBuff, sizeof(locBuff), "omniShadowMaps[%d].farPlane", i);
		uniformOmniShadowMaps[i].farPlane = glGetUniformLocation(shaderProgram, locBuff);
	}

	uniformTexSampler = glGetUniformLocation(shaderProgram, "texSampler");
	uniformDirectionalLightTransform = glGetUniformLocation(shaderProgram, "directionalLightTransform");
	uniformDirectionalShadowMap = glGetUniformLocation(shaderProgram, "directionalShadowMapSampler");
}

void ColorShader::ClearShader()
{
	Shader::ClearShader();

	uniformView = 0;
	uniformProjection = 0;
	directionalLightHandle.uniformColor = 0;
	directionalLightHandle.uniformAmbientIntensity = 0;
	directionalLightHandle.uniformDiffuseIntensity = 0;
	directionalLightHandle.uniformSpecularIntensity = 0;
	directionalLightHandle.uniformShininess = 0;
	directionalLightHandle.uniformDirection = 0;
	uniformCameraPosition = 0;
	uniformTexSampler = 0;
	uniformDirectionalLightTransform = 0;
	uniformDirectionalShadowMap = 0;
}