#pragma once

#include <string>
#include <vector>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Material.h"
#include "Mesh.h"

class Model
{
public:
	Model() :
		meshList{},
		textureList{},
		meshToTex{},
		uniformShininess{ 0 },
		uniformSpecularIntensity{ 0 }
	{}

	~Model() {}

	void CreateMesh(
		GLfloat* vertices,
		unsigned int* indices,
		unsigned int vertexCount,
		unsigned int indexCount,
		const char* textureLocation
	);

	void Load(const std::string& fileName);

	// TODO: for now only one material can be specified for each model.
	// I may update this later when I learn how to load materials using ASSIMP.
	void CreateMaterials(GLfloat specularIntensity, GLfloat shininess);

	void UseMaterial(GLuint specularIntensityLocation, GLuint shininessLocation);

	void Render(bool shouldRenderMaterials);
	void Clear();
private:
	std::vector<Mesh*> meshList;
	// I may decide to use the same texture for multiple meshes. Rather than wasting
	// valuable VRAM loading the same texture more than once, I will simply store them
	// separate from the meshes.
	std::vector<Texture*> textureList;
	std::vector<unsigned int> meshToTex;

	GLuint uniformSpecularIntensity, uniformShininess;

	void LoadNode(aiNode* node, const aiScene* scene);
	void LoadMesh(aiMesh* mesh, const aiScene* scene);
	void LoadMaterials(const aiScene* scene);
};

