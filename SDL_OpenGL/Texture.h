#pragma once

#include <GL/glew.h>

class Texture
{
public:
	Texture() :
		filePath{ "" },
		textureHandle{ 0 },
		width{ 0 },
		height{ 0 }
	{}
	Texture(const char* fileLocation) :
		filePath{ fileLocation },
		textureHandle{ 0 },
		width{ 0 },
		height{ 0 }
	{}
	~Texture() { ClearTexture(); }

	bool LoadTexture();
	void UseTexture();
	void ClearTexture();

private:
	const char* filePath;

	GLuint textureHandle;
	int width, height;

};

