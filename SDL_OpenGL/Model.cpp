#include "Model.h"

#include <iostream>

void Model::CreateMesh(GLfloat* vertices, unsigned int* indices, unsigned int vertexCount, unsigned int indexCount, const char* textureLocation)
{
	Mesh *newMesh = new Mesh();
	newMesh->CreateMesh(vertices, indices, vertexCount, indexCount);
	meshList.push_back(newMesh);

	Texture* newTexture = new Texture(textureLocation);
	newTexture->LoadTexture();
	textureList.push_back(newTexture);
	
	meshToTex.push_back(textureList.size() - 1);
}

void Model::Load(const std::string& fileName)
{
	Assimp::Importer importer;

	//aiProcess_Triangulate will convert quads into triangles automatically.
	//aiProcess_FlipUV's will flip the UV coordinates' y values so instead of having the origin at the
	//	top left, it is at the bottom left
	// aiProcess_GenSmoothNormals - This will convert flat shaded objects to smooth shaded objects by smoothing the normals.
	//	This probably isn't needed because if the model uses smooth shading, then assimp will load the smooth shaded normals
	// aiProcess_JoinIdenticalVertices - Joins vertices with the same coordinates. This could cause unexpected issues, but 
	//	if the modeller is doing their job, it shouldn't be needed and it shouldn't hurt anything..

	const aiScene* scene = importer.ReadFile
	(
		fileName,
		aiProcess_Triangulate | 
		aiProcess_FlipUVs | 
		//aiProcess_GenSmoothNormals | 
		aiProcess_JoinIdenticalVertices
	);

	if (!scene)
	{
		std::cout << "Failed to load the scene in " << fileName << std::endl;
		return;
	}

	LoadNode(scene->mRootNode, scene);
	LoadMaterials(scene);
}


void Model::CreateMaterials(GLfloat specularIntensity, GLfloat shininess)
{
	for (int i = 0; i < meshList.size(); i++)
	{
		meshList[i]->CreateMaterial(specularIntensity, shininess);
	}
}

void Model::UseMaterial(GLuint specularIntensityLocation, GLuint shininessLocation)
{
	uniformSpecularIntensity = specularIntensityLocation;
	uniformShininess = shininessLocation;	
}

void Model::Render(bool shouldRenderMaterials)
{
	for (size_t i = 0; i < meshList.size(); i++)
	{
		if (shouldRenderMaterials)
		{
			unsigned int textureIndex = meshToTex[i];

			// I may change this function so I pass a pointer to the shader
			// so I can do a call like shader->UseMaterial (meshList[i].material.GetSpecularIntensit(), ...)
			meshList[i]->UseMaterial(uniformSpecularIntensity, uniformShininess);

			if (textureIndex < textureList.size()
				&& textureList[textureIndex])
			{
				textureList[textureIndex]->UseTexture();
			}
		}

		meshList[i]->Render();
	}
}

void Model::Clear()
{
	for (size_t i = 0; i < meshList.size(); i++)
	{
		if (meshList[i])
		{
			delete meshList[i];
			meshList[i] = nullptr;
		}
	}
	
	for (size_t i = 0; i < textureList.size(); i++)
	{
		if (textureList[i])
		{
			delete textureList[i];
			textureList[i] = nullptr;
		}
	}

	for (size_t i = 0; i < meshToTex.size(); i++)
	{
		meshToTex[i] = 0;
	}
}

void Model::LoadNode(aiNode* node, const  aiScene* scene)
{
	// aiNodes contain metadata for meshes

	// First we load the mesh for the current node
	for (size_t i = 0; i < node->mNumMeshes; i++)
	{
		// node->mMeshes[i] contains the id for the ith mesh in the scene
		LoadMesh(scene->mMeshes[node->mMeshes[i]], scene);
	}

	// Then we recursively call LoadNode on any child nodes of the current node.
	for (size_t i = 0; i < node->mNumChildren; i++)
	{
		LoadNode(node->mChildren[i], scene);
	}
}

void Model::LoadMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<GLfloat> vertices;
	std::vector<unsigned int> indices;

	for (size_t vertIndex = 0; vertIndex < mesh->mNumVertices; vertIndex++)
	{
		vertices.insert(vertices.end(), { mesh->mVertices[vertIndex].x, mesh->mVertices[vertIndex].y, mesh->mVertices[vertIndex].z });

		// mesh->mTextureCoords is a 2D array where the first element is the number of the texture.
		// Some meshes have multiple textures assigned to them, after all. This checks if the first texture exists.
		if (mesh->mTextureCoords[0])
		{
			vertices.insert(vertices.end(), { mesh->mTextureCoords[0][vertIndex].x, mesh->mTextureCoords[0][vertIndex].y});
		}
		else
		{
			vertices.insert(vertices.end(), { 0.0f, 0.0f});
		}

		vertices.insert(vertices.end(), { mesh->mNormals[vertIndex].x, mesh->mNormals[vertIndex].y, mesh->mNormals[vertIndex].z });
	}

	for (size_t faceIndex = 0; faceIndex < mesh->mNumFaces; faceIndex++)
	{
		aiFace face = mesh->mFaces[faceIndex];
		for (size_t indexIndex = 0; indexIndex < face.mNumIndices; indexIndex++)
		{
			indices.push_back(face.mIndices[indexIndex]);
		}
	}

	Mesh* newMesh = new Mesh();
	// Vectors are stored in contiguous memory, so you can "convert" from a vector to an array
	// by using &vectorName[0]
	newMesh->CreateMesh(&vertices[0], &indices[0], vertices.size(), indices.size());
	meshList.push_back(newMesh);
	meshToTex.push_back(mesh->mMaterialIndex);
}

void Model::LoadMaterials(const aiScene* scene)
{
	// TODO: Figure out how to load materials from ASSIMP.
	// TODO: figure out how to load additional textures so I can support normal mapping and AO mapping.

	// I need the index of each texture to match the indices found in the source mapping, without
	// this I would need to create a custom mapping, but that would make the code more complex and 
	// make debugging more difficult, especially once I start supporting normal mapping and AO mapping.
	textureList.resize(scene->mNumMaterials);

	for (size_t i = 0; i < scene->mNumMaterials; i++)
	{
		aiMaterial* material = scene->mMaterials[i];

		textureList[i] = nullptr;

		if (material->GetTextureCount(aiTextureType_DIFFUSE))
		{
			aiString path;
			if (material->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
			{
				// Just in case the texture path includes folders, I will strip them out
				std::string filename{path.data};
				int slashIndex = filename.rfind("\\");
				filename = filename.substr(slashIndex + 1);
				slashIndex = filename.rfind("/");
				filename = filename.substr(slashIndex + 1);

				std::string texPath{"Textures/" + filename};

				textureList[i] = new Texture(texPath.c_str());

				if (!textureList[i]->LoadTexture())
				{
					std::cout << "Failed to load texture " << texPath << std::endl;
					delete textureList[i];
					textureList[i] = nullptr;
				}
			}
		}

		// If no texture loads then load the default - grid.png
		if (!textureList[i])
		{
			textureList[i] = new Texture("Textures/grid.png");
			textureList[i]->LoadTexture();
		}
	}
}
