#pragma once
#include <glm/glm.hpp>

class RigidBody
{
public:
	RigidBody(glm::vec3 velocity);

	glm::vec3 GetVelocity() const;

	void SetVelocity(glm::vec3 velocity);

private:
	glm::vec3 velocity;
};

