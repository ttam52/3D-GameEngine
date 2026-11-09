#pragma once
#include <glm/glm.hpp>
#include "Material.h"
#include "Mesh.h" 

struct Renderable
{
	Mesh* mesh;
	Material* material;

	glm::mat4 transform;
};