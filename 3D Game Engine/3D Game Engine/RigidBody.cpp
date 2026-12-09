#include "RigidBody.h"
#include "GameObject.h"

RigidBody::RigidBody(GameObject& owner, float mass, glm::vec3 linearVelocity, glm::vec3 angularVelocity)
{
	this->owner = &owner;
	this->mass = mass;
	this->linearVelocity = linearVelocity;
	this->angularVelocity = angularVelocity;
}

void RigidBody::Update(float deltaTime)
{
	owner->position += linearVelocity * deltaTime;

	owner->rotation = glm::normalize(owner->rotation + 0.5f * glm::quat(0, angularVelocity) * owner->rotation * deltaTime);
}

glm::vec3 RigidBody::GetLinearVelocity() const
{
	return linearVelocity;
}

glm::vec3 RigidBody::GetAngularVelocity() const
{
	return angularVelocity;
}

float RigidBody::GetInverseMass() const
{
	if (mass <= 0.0f)
	{
		return 0.0f;
	}

	return 1.0f / mass;
}

float RigidBody::GetInverseIntertia() const
{
	if (mass <= 0.0f)
	{
		return 0.0f;
	}

	return 6.0f/mass;
}

glm::mat3 RigidBody::GetInverseIntertiaTensor() const
{
	return glm::mat3(GetInverseIntertia());
}

void RigidBody::SetLinearVelocity(glm::vec3 linearVelocity)
{
	this->linearVelocity = linearVelocity;
}

void RigidBody::SetAngularVelocity(glm::vec3 angularVelocity)
{
	this->angularVelocity = angularVelocity;
}
