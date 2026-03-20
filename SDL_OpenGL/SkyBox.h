#pragma once

#include <vector>
#include <string>

#include <GL/glew.h>

#include "Mesh.h"
#include "SkyBoxShader.h"

class SkyBox
{
public:
	SkyBox() :
		mesh{ },
		shader{ },
		textureHandle{ 0 },
		uniformProjection{ 0 },
		uniformView{ 0 }
	{}
	// The order of the faces should be right, left, up, down, back, front
	SkyBox(std::vector<std::string> faceLocations);
	~SkyBox() {}

	void DrawSkyBox(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);

private:
	Mesh mesh;
	SkyBoxShader shader;

	GLuint textureHandle;
	GLuint uniformProjection, uniformView;

	void InitShaders();
	void InitTextures(std::vector<std::string> faceLocations);
	void InitMesh();
};

