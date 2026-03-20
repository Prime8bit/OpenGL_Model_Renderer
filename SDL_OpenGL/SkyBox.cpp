#include <SDL.h>
#include <SDL_image.h>

#include "SkyBox.h"
#include "Helpers.h"

SkyBox::SkyBox(std::vector<std::string> faceLocations)
{
	InitShaders();
	InitTextures(faceLocations);
	InitMesh();
}

void SkyBox::DrawSkyBox(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	// First I want to remove any translation transforms from the view matrix since I don't
	// want the skybox to move out from around the camera when the camera moves.
	// The projection matrix will never have translations in it so I don't need to worry about
	// doing the same for it.
	viewMatrix = glm::mat4(glm::mat3(viewMatrix));

	// The skybox will only be displayed if there is no object in front of it. Rather than making 
	// a large skybox which requires a large far plane on the camera, the better solution is to
	// make a small box and disable depth calculations for it, making it appear to the GPU as though
	// it has an infinite depath so all other objects are rendered on top of it.
	glDepthMask(GL_FALSE);

	shader.UseShader();
	// The skybox doesn't really need a model matrix, but for the sake of being able
	// to put the model matrix in the base Shader class, I must included it here.
	shader.UseModel(glm::mat4{1.0f});
	shader.UseProjection(projectionMatrix);
	shader.UseView(viewMatrix);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureHandle);

	shader.Validate();

	mesh.Render();

	// Re-enable the depth mask before exitting this function so depth mapping will work for other 
	// steps in the render code.
	glDepthMask(GL_TRUE);

	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

void SkyBox::InitShaders()
{
	shader.CreateFromFiles("Shaders/skyBoxVert.glsl", "Shaders/skyBoxFrag.glsl");

	uniformProjection = shader.GetUniformProjection();
	uniformView = shader.GetUniformView();

	glGenTextures(1, &textureHandle);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureHandle);
}

void SkyBox::InitTextures(std::vector<std::string> faceLocations)
{
	int texWidth, texHeight;

	// ALL faces must have the same extension. I don't know why anyone would do otherwise.
	IMG_InitFlags initFlag = GetFlagsForFilepath(faceLocations[0].c_str());

	IMG_Init(initFlag);

	// I need to load the texture for each of 6 sides of the skybox cube
	for (size_t i = 0; i < 6; i++)
	{
		// Load texture image to void* here
		SDL_Surface* surface = IMG_Load(faceLocations[i].c_str());

		// Skybox textures are supposed to be opaque so the texture should be RGB
		// but I add this code just in case it isn't.
		int mode = GL_RGB;
		if (surface->format->BytesPerPixel == 4)
		{
			mode = GL_RGBA;
		}

		texWidth = surface->w;
		texHeight = surface->h;

		// As a reminder cube maps have six textures with handles at GL_TEXTURE_CUBE_MAP_POSITIVE_X, 
		// GL_TEXTURE_CUBE_MAP_NEGATIVE_X, etc. but each one is one greater than the last, so 
		// GL_TEXTURE_CUBE_MAP_POSITIVE_X + i should allow me to create all six in a for loop
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, mode, texWidth, texHeight, 0, mode, GL_UNSIGNED_BYTE, surface->pixels);

		SDL_FreeSurface(surface);
	}

	// Bilinear interpolation produces smoother edges in the final render, similar to anti-aliasing.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// Because the cube encompases all light/shadow data, I no don't need to 
	// worry about shadowmap edges like I do with directional shadow maps.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	// Cube maps have a third dimension for which wrapping must be defined.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	IMG_Quit();
}

void SkyBox::InitMesh()
{
	unsigned int skyboxIndices[] = {
		// front
		0, 1, 2,
		2, 1, 3,
		// right
		2, 3, 5,
		5, 3, 7,
		// back
		5, 7, 4,
		4, 7, 6,
		// left
		4, 6, 0,
		0, 6, 1,
		// top
		4, 0, 5,
		5, 0, 2,
		// bottom
		1, 6, 3,
		3, 6, 7
	};

	// Because I am using a skybox to allow me to specify "UV" coordinates
	// as vectors. The UV coordinates in this will be set to 0. Ideally,
	// I wouldn't send this data at all, but my mesh class isn't that robust
	// I probably don't need normal data either since a skybox always has constant
	// shading values. As long as I specify vertices/indices in the correct order,
	// the GPU will automatically assume the correct normal directions.
	// TODO: Optimize this in the future.
	float skyboxVertices[] = {
		-1.0f, 1.0f, -1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		-1.0f, -1.0f, -1.0f,	0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		1.0f, 1.0f, -1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		1.0f, -1.0f, -1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,

		-1.0f, 1.0f, 1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		1.0f, 1.0f, 1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		-1.0f, -1.0f, 1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
		1.0f, -1.0f, 1.0f,		0.0f, 0.0f,		0.0f, 0.0f, 0.0f
	};

	mesh.CreateMesh(skyboxVertices, skyboxIndices, 64, 36);
}