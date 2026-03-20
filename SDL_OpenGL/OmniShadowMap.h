#pragma once

#include "ShadowMap.h"

class OmniShadowMap : public ShadowMap
{
public:
	OmniShadowMap()
		: ShadowMap()
	{}

	OmniShadowMap(GLuint width, GLuint height)
		: ShadowMap(width, height)
	{}

	~OmniShadowMap()
	{}

	bool Initialize() override;

	void Write() override;

	void Read(GLenum textureUnit) override;
};

