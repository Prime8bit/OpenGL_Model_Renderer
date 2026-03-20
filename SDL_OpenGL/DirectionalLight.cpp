#include "DirectionalLight.h"

glm::mat4 DirectionalLight::CalculateLightTransform()
{
	glm::vec3 lightUp{ 0.0f, 1.0f, 0.0f };
	// if the light is pointing straight up or straight down then a different "up" vector is needed
	// for the lookAt function
	if (direction.x == 0.0f && direction.z == 0.0f)
	{
		lightUp = glm::vec3{ 1.0f, 0.0f, 0.0f };
	}

	return lightProjection * glm::lookAt(-direction, glm::vec3(0.0f, 0.0f, 0.0f), lightUp);
}