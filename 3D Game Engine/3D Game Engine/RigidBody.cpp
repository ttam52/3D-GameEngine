#include "RigidBody.h"

RigidBody::RigidBody(glm::vec3 velocity)
{
	this->velocity = velocity;
}

glm::vec3 RigidBody::GetVelocity() const
{
	return velocity;
}

void RigidBody::SetVelocity(glm::vec3 velocity)
{
	this->velocity = velocity;
}
