#pragma once
#include "Shader.h"
#include "Texture.h"

class Material
{
public:
	Material(Shader* shader);
	~Material();

	void Use();

	void SetTexture(Texture* texture);
	void SetColor(glm::vec3 color);

	Shader* GetShader();
private:

	Shader* shader;
	Texture* texture;
	glm::vec3 color;
};

