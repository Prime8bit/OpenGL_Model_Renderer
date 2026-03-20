#include "Entity.h"
void Entity::RotateXYZ(float x, float y, float z)
{
	if (x != 0)
	{
		mLocalTransform = glm::rotate(mLocalTransform, x, glm::vec3{1.0, 0.0, 0.0});
	}

	if (y != 0)
	{
		mLocalTransform = glm::rotate(mLocalTransform, y, glm::vec3{0.0, 1.0, 0.0});
	}

	if (z != 0)
	{
		mLocalTransform = glm::rotate(mLocalTransform, z, glm::vec3{0.0, 0.0, 1.0});
	}
}

void Entity::RotateXYZWorld(float x, float y, float z)
{
	// NOTE: Despite what the documentation says, the angles you specify must be in radians
	// when calling glm::rotate
	if (x != 0)
	{
		mWorldTransform = glm::rotate(mWorldTransform, glm::radians(x), glm::vec3{1.0, 0.0, 0.0});
	}

	if (y != 0)
	{
		mWorldTransform = glm::rotate(mWorldTransform, glm::radians(y), glm::vec3{0.0, 1.0, 0.0});
	}

	if (z != 0)
	{
		mWorldTransform = glm::rotate(mWorldTransform, glm::radians(z), glm::vec3{0.0, 0.0, 1.0});
	}
}
