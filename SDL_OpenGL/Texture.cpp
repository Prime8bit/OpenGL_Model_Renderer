#include <SDL.h>
#include <SDL_image.h>

#include "Texture.h"
#include "Helpers.h"


bool Texture::LoadTexture()
{
	// ALL faces must have the same extension. I don't know why anyone would do otherwise.
	IMG_InitFlags initFlag = GetFlagsForFilepath(filePath);

	IMG_Init(initFlag);
	// Load texture image to void* here
	SDL_Surface* surface = IMG_Load(filePath);

	int mode = GL_RGB;
	if (surface->format->BytesPerPixel == 4)
	{
		mode = GL_RGBA;
	}

	width = surface->w;
	height = surface->h;

	// Generate 1 new texture handle and store it in textureHandle
	glGenTextures(1, &textureHandle);
	// Create bind texture handle to the 2D texture on the GPU
	glBindTexture(GL_TEXTURE_2D, textureHandle);

	// Set the parameters WRAP_S and WRAP_T to repeat so the image repeats
	// if UV coordinates exceed 1.0f
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// This tells the GPU to use a linear average when a UV coordinate potentially overlaps
	// multiple pixels on the texture upon zooming out (MIN_FILTER). This gives an antialiased 
	// look to textures which is usually desirable. NEAREST will instead give a more pixelated 
	// look, but the pixels may look slightly distorted. Think of what happens when you take 
	// an image and shrink it.
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	// Same as above but this tells it what to do when you zoom in and teh image must be scaled 
	// by a non power of two
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Param 1 - which texture to use on the gpu
	// Param 2 - which mipmap level to put this texture on. If you want to be efficient with VRAM then
	//	you can specify multiple levels of textures based on distance from the camera. The farther an
	//	an object is from the camera the higher the level of mipmapped texture will be use. If these textures
	//	are lower resolution than 0 then you can save a great deal of VRAM over many objects. This can be done
	//	manually by creating separate glTexImage2D calls, but I will do it automatically as seen below.
	// Param 3 - Specifies the number of color components in the texture. This will usually have the same 
	//	value as Param 7
	// Param 4/5 - Width and height of texture
	// Param 6 - Always zero, not really used any more.
	// Param 7 - Specifies the format of the colors
	// Param 8 - Specifies the type of the data
	// Param 9 - pointer to the data
	glTexImage2D(GL_TEXTURE_2D, 0, mode, width, height, 0, mode, GL_UNSIGNED_BYTE, surface->pixels);
	// Automatically generate mipmaps
	glGenerateMipmap(GL_TEXTURE_2D);

	// Unbind texture and free texture image data
	glBindTexture(GL_TEXTURE_2D, 0);
	SDL_FreeSurface(surface);
	IMG_Quit();

	return true;
}

void Texture::UseTexture()
{
	// Sets the active texture unit to texture unit 0
	glActiveTexture(GL_TEXTURE1);
	// Binds the texture data stored in textureHandle to the active texture unit.
	glBindTexture(GL_TEXTURE_2D, textureHandle);
}

void Texture::ClearTexture()
{
	glDeleteTextures(1, &textureHandle);
	textureHandle = 0;
	width = 0;
	height = 0;
	filePath = "";
}
