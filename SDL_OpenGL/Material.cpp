#include "Material.h"

void Material::UseMaterial(GLuint uniformSpecularIntensity, GLuint uniformShininess)
{
	glUniform1f(uniformSpecularIntensity, specularIntensity);
	glUniform1f(uniformShininess, shininess);
}