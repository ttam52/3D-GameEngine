#pragma once
#include <glm/glm.hpp>

class GameObject;

class RigidBody
{
private:
	glm::vec3 linearVelocity;
	glm::vec3 angularVelocity;

	float mass;

	GameObject* owner;

public:
	RigidBody(GameObject& owner, float mass = 0, glm::vec3 linearVelocity = glm::vec3(0,0,0), glm::vec3 angularVelocity = glm::vec3(0, 0, 0));

	void Update(float deltaTime);

	glm::vec3 GetLinearVelocity() const;
	glm::vec3 GetAngularVelocity() const;
	float GetInverseMass() const;
	float GetInverseIntertia() const;
	glm::mat3 GetInverseIntertiaTensor() const;

	void SetLinearVelocity(glm::vec3 linearVelocity);
	void SetAngularVelocity(glm::vec3 angularVelocity);
};

