#pragma once
#include <glm/glm.hpp>
#include "GameObject.h"
#include <iostream>

class BoxCollider
{
private:
	GameObject* owner;
	float radius;

public:
	BoxCollider(GameObject& owner, float radius);

	std::vector<glm::vec3> GetVertices() const;
	std::vector<glm::vec3> GetFaceNormals() const;
	std::vector<std::vector<int>> GetFaceIndicies() const;
};
