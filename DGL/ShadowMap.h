#include <glad/glad.h>
#include <iostream>

#pragma once
class ShadowMap
{
public:
	
	ShadowMap();

	void begin();
	void end(int screenWidth,int screenHeight);
	void bindTexture();

	ShadowMap(const ShadowMap&) = delete;
	ShadowMap& operator=(const ShadowMap&) = delete;

	~ShadowMap();

private:
	const int SHADOW_SIZE = 2048;
	unsigned int shadowFBO, shadowMap;
};
