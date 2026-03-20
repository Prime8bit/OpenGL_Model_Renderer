#pragma once

#include<GL\glew.h>

#include "Material.h"
#include "Texture.h"

class Mesh
{
public:
	Mesh();
	~Mesh();

	void CreateMesh(GLfloat* vertices, 
		unsigned int* indices, 
		unsigned int vertexCount, 
		unsigned int indexCount);

	void CreateMaterial(GLfloat specularIntensity, GLfloat shininess) { material = Material{ specularIntensity, shininess }; }

	void UseMaterial(GLuint uniformSpecularIntensity, GLuint uniformShininess){	material.UseMaterial(uniformSpecularIntensity, uniformShininess); }
	void Render();
	
	void Clear();

private:
	GLuint vertexArrayObject, vertexBufferObject, indexBufferObject;
	GLsizei numIndices;

	Material material;
};

