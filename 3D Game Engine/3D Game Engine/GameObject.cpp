#include "GameObject.h"
#include "BoxCollider.h"
#include "RigidBody.h"
#include "Primitives.h"

GameObject::GameObject(glm::vec3 position, glm::vec3 rotation, float mass, glm::vec3 linearVelocity, glm::vec3 angularVelocity)
{
	this->position = position;
	this->rotation = rotation;

	boxCollider = new BoxCollider(*this, 0.5f);
	rigidBody = new RigidBody(*this, mass, linearVelocity, angularVelocity);

	mesh = new Mesh(Primitives::Cube());
	material = new Material(new Shader("Shaders/shader.vs", "Shaders/shader.fs"));
}

GameObject::~GameObject()
{
	delete rigidBody;
	delete boxCollider;
	delete mesh;
	delete material;
}

void GameObject::Update(float deltaTime)
{
	rigidBody->Update(deltaTime);
}

void GameObject::Render(Renderer* renderer)
{
	Renderable renderPacket;

	renderPacket.material = material;
	renderPacket.mesh = mesh;

	glm::mat4 transform = glm::mat4(1);
	transform = glm::translate(transform, position);

	transform = glm::rotate(
		transform,
		glm::radians(rotation.x),
		glm::vec3(1, 0, 0)
	);

	transform = glm::rotate(
		transform,
		glm::radians(rotation.y),
		glm::vec3(0, 1, 0)
	);

	transform = glm::rotate(
		transform,
		glm::radians(rotation.z),
		glm::vec3(0, 0, 1)
	);

	renderPacket.transform = transform;

	renderer->Render(renderPacket);
}

RigidBody& GameObject::GetRigidBody()
{
	return *rigidBody;
}

BoxCollider& GameObject::GetBoxCollider()
{
	return *boxCollider;
}

