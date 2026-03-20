#include "ShadowMap.h"

ShadowMap::~ShadowMap()
{
	if (frameBufferObject)
	{
		glDeleteFramebuffers(1, &frameBufferObject);
	}

	if (shadowMap)
	{
		glDeleteTextures(1, &shadowMap);
	}
}

bool ShadowMap::Initialize()
{
	// Generate a framebuffer for my depth map. Without this, OpenGL will use
	// the framebuffers created for drawing to the display. I don't want to overwrite those.
	glGenFramebuffers(1, &frameBufferObject);

	// Generate a texture for writing the shadowMap
	glGenTextures(1, &shadowMap);
	// Bind the new shadowMap texture handle to the 2D texture target
	glBindTexture(GL_TEXTURE_2D, shadowMap);
	// Same as with model textures, but we use the GL_DEPTH_COMPONENT as the format because 
	// I only have one depth value per fragment. Textures usually have RGB or RGBA.
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, shadowWidth, shadowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
	
	// I will be using my own algorithm for smoothing shadow edges
	// but for it to work I need these set to GL_NEAREST
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	// Bind the new framebuffer to the framebuffer target.
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);
	// Makes shadowMap a logical framebuffer of my newly attached framebuffer. 
	// This will allow the data to persist once the framebuffer has been switched back to the 
	// usual rendering framebuffers.
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowMap, 0);

	// I am not drawing colors for this one, so set the 
	// draw buffer and read buffer to GL_NONE
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	
	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "Framebuffer error in ShadowMap::Init << " << status << std::endl;
		return false;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, 0);

	return true;
}

void ShadowMap::Write()
{
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);
}

void ShadowMap::Read(GLenum textureUnit)
{
	glActiveTexture(textureUnit);
	glBindTexture(GL_TEXTURE_2D, shadowMap);
}
