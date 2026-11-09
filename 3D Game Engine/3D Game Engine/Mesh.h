#pragma once
#include "Vertex.h"
#include <glad.h>
#include <glm/glm.hpp>

class Mesh
{
public:
	Mesh(const std::vector<Vertex>& vertices);
	~Mesh();

	void Draw() const;
	void Bind() const;

private:
	unsigned int VBO, VAO;
	int vertexCount;
};

