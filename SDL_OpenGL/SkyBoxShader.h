#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"


class SkyBoxShader :
	public Shader
{
public:
	SkyBoxShader() :
		uniformView{ 0 },
		uniformProjection{ 0 }
	{}
	~SkyBoxShader() {}

	GLuint GetUniformView() { return uniformView; }
	GLuint GetUniformProjection() { return uniformProjection; }

	void UseProjection(glm::mat4 mProjection) { glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(mProjection)); }
	void UseView(glm::mat4 mView) { glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(mView)); }

	void ClearShader() override;
private:
	GLuint uniformProjection, uniformView;

	void CompileProgram() override;
};

