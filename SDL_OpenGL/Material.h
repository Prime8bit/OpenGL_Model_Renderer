#pragma once

#include <GL/glew.h>

class Material
{
public:
	Material() :
		specularIntensity{ 0 },
		shininess{ 0 }
	{}

	Material(GLfloat specularStrength, GLfloat shine) :
		specularIntensity{ specularStrength },
		shininess{ shine }
	{}

	~Material() {}

	void UseMaterial(GLuint uniformSpecularIntensity, GLuint uniformShininess);
private:
	GLfloat specularIntensity;
	GLfloat shininess;
};