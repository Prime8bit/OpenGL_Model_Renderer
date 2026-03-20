#pragma once

#include <string>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "DirectionalLight.h"
#include "PointLight.h"
#include "SpotLight.h"

struct LightHandle
{
	GLuint uniformColor{ 0 };
	GLuint uniformAmbientIntensity{ 0 }, uniformDiffuseIntensity{ 0 }, uniformSpecularIntensity{ 0 };
	GLuint uniformShininess{ 0 };
};

struct DirectionalLightHandle : LightHandle
{
	GLuint uniformDirection{ 0 };
};

struct PointLightHandle : LightHandle
{
	GLuint uniformQuadIntensity{ 0 }, uniformLinearIntensity{ 0 }, uniformConstantIntensity{ 0 };
	GLuint uniformPosition{ 0 };
};

struct SpotLightHandle : PointLightHandle
{
	GLuint uniformDirection{ 0 };
	GLuint uniformMaxAngleCos{ 0 };
};

struct ShadowMapHandle
{
	GLuint shadowMap{ 0 };
	GLuint farPlane{ 0 };
};

class Shader
{
public:
	Shader() :
		shaderProgram{ 0 }
	{}
	~Shader() { ClearShader(); }

	void Validate();

	void CreateFromString(const char* vertexCode, const char* fragmentCode) { CompileShaders(vertexCode, fragmentCode); }
	void CreateFromFiles(const char* vertexFilePath, const char* fragmentFilePath);
	void CreateFromFiles(const char* vertexFilePath, const char* fragmentFilePath, const char* geometryFilePath);

	std::string ReadFile(const char* path);

	void UseShader() { glUseProgram(shaderProgram); }
	void UseModel(glm::mat4 modelMatrix) { glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(modelMatrix)); }

	virtual void ClearShader();
protected:
	GLuint shaderProgram;
	virtual void CompileProgram();

private:
	GLuint uniformModel;
	void CompileShaders(const char* vertexCode, const char* fragmentCode);
	void CompileShaders(const char* vertexCode, const char* fragmentCode, const char* geometryCode);
	void AddShader(const char* shaderCode, GLenum shaderType);

};

