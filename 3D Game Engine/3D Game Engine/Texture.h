#pragma once
#include <glad.h>
#include <iostream>

class Texture
{
public:
	Texture(const char* path);

	unsigned int GetTexture();
private:
	unsigned int texture;
	int width, height, channelCount;
};

