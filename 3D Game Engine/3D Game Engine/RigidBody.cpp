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
	owner->rotation += angularVelocity * deltaTime;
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

	return 1.0f/ (mass/12.0f);
}

glm::mat3 RigidBody::GetInverseIntertiaTensor() const
{
	float inverseIntertia = GetInverseIntertia();

	return glm::mat3(
		inverseIntertia, 0, 0,
		0, inverseIntertia, 0,
		0, 0, inverseIntertia
	);
}

void RigidBody::SetLinearVelocity(glm::vec3 linearVelocity)
{
	this->linearVelocity = linearVelocity;
}

void RigidBody::SetAngularVelocity(glm::vec3 angularVelocity)
{
	this->angularVelocity = angularVelocity;
}
