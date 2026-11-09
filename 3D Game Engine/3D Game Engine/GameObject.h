#pragma once
#include <memory>
#include "Renderer.h"
#include "Renderable.h"
#include "RigidBody.h"
#include "Primitives.h"

class GameObject
{
public:
	GameObject(glm::vec3 position, glm::vec3 velocity);
	~GameObject();

	void Update(float deltaTime);
	void Render(Renderer* renderer);

private:
	Mesh* mesh;
	Material* material;

	RigidBody* rigidBody;
	glm::vec3 position;
};

