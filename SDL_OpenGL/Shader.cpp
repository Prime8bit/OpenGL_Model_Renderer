#include <fstream>
#include <iostream>
#include <string>

#include <string.h>

#include "Shader.h"

#define DEBUG

void Shader::Validate()
{
#ifdef DEBUG
	GLint result = 0;
	GLchar error[1024] = { 0 };

	// perhaps only do this section if in DEBUG
	glValidateProgram(shaderProgram);
	glGetProgramiv(shaderProgram, GL_VALIDATE_STATUS, &result);
	if (!result)
	{
		glGetProgramInfoLog(shaderProgram, sizeof(error), NULL, error);
		std::cout << "Error validating shaders: " << error << std::endl;
		return;
	}
#endif // DEBUG
}

void Shader::CreateFromFiles(const char* vertexFilePath, const char* fragmentFilePath)
{
	std::string vertexStr = ReadFile(vertexFilePath);
	std::string fragmentStr = ReadFile(fragmentFilePath);
	const char* vertexCode = vertexStr.c_str();
	const char* fragmentCode = fragmentStr.c_str();

	CompileShaders(vertexCode, fragmentCode);
}

void Shader::CreateFromFiles(const char* vertexFilePath, const char* fragmentFilePath, const char* geometryFilePath)
{
	std::string vertexStr = ReadFile(vertexFilePath);
	std::string fragmentStr = ReadFile(fragmentFilePath);
	std::string geometryStr = ReadFile(geometryFilePath);
	const char* vertexCode = vertexStr.c_str();
	const char* fragmentCode = fragmentStr.c_str();
	const char* geometryCode = geometryStr.c_str();

	CompileShaders(vertexCode, fragmentCode, geometryCode);
}

std::string Shader::ReadFile(const char* path)
{
	std::string content;
	std::ifstream fileStream{path, std::ios::in};

	if (!fileStream.is_open()) {
		std::cout << "File " << path << " cannot be read. It is opened by another application." << std::endl;
	}

	std::string line = "";
	while (!fileStream.eof())
	{
		std::getline(fileStream, line);
		content.append(line + "\n");
	}

	return content;
}

void Shader::AddShader(const char* shaderCode, GLenum shaderType)
{
	GLuint shaderHandle = glCreateShader(shaderType);

	const GLchar* shaderCodeArr[1];
	shaderCodeArr[0] = shaderCode;

	GLint codeLength[1];
	codeLength[0] = strlen(shaderCode);

	// Even though I am not using the VAO yet, if I don't enable it here
	// then the binding for it won't be available at compile time. This will cause
	// the compiler to be recompiled on the first render pass when the VAO is being used
	// by enabling this now, I can prevent the recompile.
	glEnableVertexAttribArray(0);
	glShaderSource(shaderHandle, 1, shaderCodeArr, codeLength);
	glCompileShader(shaderHandle);

	GLint result = 0;

	glGetShaderiv(shaderHandle, GL_COMPILE_STATUS, &result);

	if (!result)
	{
		GLchar error[1024] = { 0 };
		glGetShaderInfoLog(shaderHandle, sizeof(error), NULL, error);
		const char* shaderTypeStr = (shaderType == GL_VERTEX_SHADER) ? "vertex" : "fragment";
		std::cout << "Error compiling the " << shaderTypeStr << " shader." << std::endl;
		std::cout << error << std::endl;
		return;
	}

	glAttachShader(shaderProgram, shaderHandle);
}

void Shader::CompileShaders(const char* vertexCode, const char* fragmentCode)
{
	shaderProgram = glCreateProgram();

	if (!shaderProgram)
	{
		std::cout << "Error creating shader." << std::endl;
		return;
	}

	AddShader(vertexCode, GL_VERTEX_SHADER);
	AddShader(fragmentCode, GL_FRAGMENT_SHADER);

	CompileProgram();
}

void Shader::CompileShaders(const char* vertexCode, const char* fragmentCode, const char* geometryCode)
{
	shaderProgram = glCreateProgram();

	if (!shaderProgram)
	{
		std::cout << "Error creating shader." << std::endl;
		return;
	}

	AddShader(vertexCode, GL_VERTEX_SHADER);
	AddShader(geometryCode, GL_GEOMETRY_SHADER);
	AddShader(fragmentCode, GL_FRAGMENT_SHADER);

	CompileProgram();
}

void Shader::CompileProgram()
{
	GLint result = 0;
	GLchar error[1024] = { 0 };

	glLinkProgram(shaderProgram);
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &result);

	if (!result)
	{
		glGetProgramInfoLog(shaderProgram, sizeof(error), NULL, error);
		std::cout << "Error linking shaders. " << error << std::endl;
		return;
	}

	uniformModel = glGetUniformLocation(shaderProgram, "model");
}



void Shader::ClearShader()
{
	if (shaderProgram != 0)
	{
		glDeleteProgram(0);
		shaderProgram = 0;
	}
}