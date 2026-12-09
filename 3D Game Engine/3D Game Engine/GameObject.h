#pragma once
#include <memory>
#include "Renderer.h"
#include "Renderable.h"

class BoxCollider;
class RigidBody;

class GameObject
{
private:
	Mesh* mesh;
	Material* material;

	BoxCollider* boxCollider;
	RigidBody* rigidBody;

public:
	GameObject(glm::vec3 position, glm::vec3 rotation, float mass = 0, glm::vec3 velocity = glm::vec3(0,0,0), glm::vec3 angularVelocity = glm::vec3(0,0,0), const char* texturePath = nullptr);
	~GameObject();

	void Update(float deltaTime);
	void Render(Renderer* renderer);
	
	glm::vec3 position;
	glm::quat rotation;

	RigidBody& GetRigidBody();
	BoxCollider& GetBoxCollider();
};