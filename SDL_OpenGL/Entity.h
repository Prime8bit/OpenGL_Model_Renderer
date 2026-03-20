#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Model.h"

class Entity
{
public:
	Entity():
		model{},
		mLocalTransform{ 1.0f },
		mWorldTransform{ 1.0f }
	{}
	~Entity() { Clear(); }

	void CreateMesh(GLfloat* vertices,
		unsigned int* indices,
		unsigned int vertexCount,
		unsigned int indexCount,
		const char* textureLocation)
	{ model.CreateMesh(vertices, indices, vertexCount, indexCount, textureLocation);}

	void Load(const std::string& fileName) { model.Load(fileName); }

	void CreateMaterial(GLfloat specularIntensity, GLfloat shininess) { model.CreateMaterials(specularIntensity, shininess); }

	void UseMaterial(GLuint uniformSpecularIntensity, GLuint uniformShininess) { model.UseMaterial(uniformSpecularIntensity, uniformShininess); }
	void Render(bool shouldRenderMaterials) { model.Render(shouldRenderMaterials); }
	void Clear() { model.Clear(); }

	void Translate(float x, float y, float z) { mLocalTransform = glm::translate(mLocalTransform, glm::vec3{x, y, z}); }
	void RotateXYZ(float x, float y, float z);
	void Scale(float x, float y, float z) { mLocalTransform = glm::scale(mLocalTransform, glm::vec3{x, y, z}); }

	void TranslateWorld(float x, float y, float z) { mWorldTransform = glm::translate(mWorldTransform, glm::vec3{x, y, z}); }
	void RotateXYZWorld(float x, float y, float z);
	void ScaleWorld(float x, float y, float z) { mWorldTransform = glm::scale(mWorldTransform, glm::vec3{x, y, z}); }

	glm::mat4& GetLocalTransform() { return mLocalTransform; }
	const glm::mat4& GetLocalTransform() const{ return mLocalTransform; }
	glm::mat4& GetWorldTransform() { return mWorldTransform; }
	const glm::mat4& GetWorldTransform() const{ return mWorldTransform; }
private:
	const float TO_RADIANS{ 0.0174532924f }; // 2pi/360

	Model model;
	glm::mat4 mLocalTransform;
	glm::mat4 mWorldTransform;
};

