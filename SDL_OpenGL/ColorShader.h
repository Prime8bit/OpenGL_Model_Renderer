#pragma once

#include "Shader.h"

class ColorShader :
    public Shader
{
public:
	ColorShader();
    ~ColorShader() {}

	DirectionalLightHandle* GetDirectionalLightHandle() { return &directionalLightHandle; }
	PointLightHandle* GetPointLightHandles() { return pointLightHandles; }

	void UseProjection(glm::mat4 mProjection) { glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(mProjection)); }
	void UseView(glm::mat4 mView) { glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(mView)); }
	void UseCameraPosition(glm::vec3 vCameraPos) { glUniform3f(uniformCameraPosition, vCameraPos.x, vCameraPos.y, vCameraPos.z); }
	void UseDirectionalLight(DirectionalLight* directionalLight);
	void UseDirectionalLightTransform(glm::mat4* directionalLightTransform);
	void UsePointLights(PointLight* pointLights, unsigned int lightCount, unsigned int initialTextureUnit, unsigned int shadowOffset);
	void UseSpotLights(SpotLight* spotLights, unsigned int lightCount, unsigned int initialTextureUnit, unsigned int shadowOffset);
	void UseTexture(GLuint textureUnit) { glUniform1i(uniformTexSampler, textureUnit); }
	void UseDirectionalShadowMap(GLuint textureUnit) { glUniform1i(uniformDirectionalShadowMap, textureUnit); }

	void ClearShader() override;
private:
	GLuint uniformProjection, uniformView;
	GLuint uniformCameraPosition;

	// For now I will allow for 1 directional light and up to 64 point lights.
	DirectionalLightHandle directionalLightHandle;
	PointLightHandle pointLightHandles[PointLight::MAX_LIGHTS];
	SpotLightHandle spotLightHandles[SpotLight::MAX_LIGHTS];
	GLuint uniformPointLightCount;
	GLuint uniformSpotLightCount;

	GLuint uniformTexSampler;

	GLuint uniformDirectionalShadowMap;
	GLuint uniformDirectionalLightTransform;

	// As a reminder, this is used for all point lights and spot lights
	// TODO split this up later so I don't have remember which one comes first in the array.
	ShadowMapHandle uniformOmniShadowMaps[PointLight::MAX_LIGHTS + SpotLight::MAX_LIGHTS];

	void CompileProgram() override;
};

