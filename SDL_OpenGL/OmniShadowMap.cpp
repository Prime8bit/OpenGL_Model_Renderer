#include "OmniShadowMap.h"

//
bool OmniShadowMap::Initialize()
{
	// Generate a framebuffer for my depth map. Without this, OpenGL will use
	// the framebuffers created for drawing to the display. I don't want to overwrite those.
	glGenFramebuffers(1, &frameBufferObject);

	// Generate a texture for writing the shadowMap
	glGenTextures(1, &shadowMap);
	// Bind the new shadowMap texture handle to the cube map texture target
	glBindTexture(GL_TEXTURE_CUBE_MAP, shadowMap);

	// Create textures for the six sides of the cube map
	for (size_t i = 0; i < 6; i++)
	{
		// The author claims that GL_TEXTURE_CUBE_MAP_NEGATIVE_X is always numerically
		// after GL_TEXTURE_CUBE_MAP_POSITIVE_X. Positive and negative Y then follow those
		// and positive and negative z follow the y's. If this ever changes then this code
		// may not work.
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, shadowWidth, shadowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
	}

	// I will be using my own algorithm for smoothing shadows, so this should
	// be set to GL_NEAREST.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	// Because the cube encompases all light/shadow data, I no don't need to 
	// worry about shadowmap edges like I do with directional shadow maps.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	// Cube maps have a third dimension for which wrapping must be defined.
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	// Bind the new framebuffer to the framebuffer target.
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);
	// Makes shadowMap a logical framebuffer of my newly attached framebuffer. 
	// This will allow the data to persist once the framebuffer has been switched back to the 
	// usual rendering framebuffers.
	glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, shadowMap, 0);

	// I am not drawing colors for this one, so set the 
	// draw buffer and read buffer to GL_NONE
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

	if (status != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "Framebuffer error in OmniShadowMap::Init << " << status << std::endl;
		return false;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

	return true;
}

void OmniShadowMap::Write()
{
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);
}

void OmniShadowMap::Read(GLenum textureUnit)
{
	glActiveTexture(textureUnit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, shadowMap);
}
