#include "Material.h"

Material::Material(Shader* shader)
{
	this->shader = shader;
}

Material::~Material()
{
	delete shader;
	delete texture;
}

void Material::Use()
{
	shader->use();

	if (texture != nullptr)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture->GetTexture());
	}
}

void Material::SetTexture(Texture* texture)
{
	this->texture = texture;
	shader->use();

	shader->setBool("hasTexture", true);
	shader->setInt("texture1", 0);
}

void Material::SetColor(glm::vec3 color)
{
	this->color = color;
}

Shader* Material::GetShader()
{
	return shader;
}
