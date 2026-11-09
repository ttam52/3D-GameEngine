#include "GameObject.h"

GameObject::GameObject(glm::vec3 position, glm::vec3 velocity)
{
	this->position = position;
	rigidBody = new RigidBody(velocity);

	mesh = new Mesh(Primitives::Cube());
	material = new Material(new Shader("Shaders/shader.vs", "Shaders/shader.fs"));
}

GameObject::~GameObject()
{
	delete rigidBody;
	delete mesh;
	delete material;
}

void GameObject::Update(float deltaTime)
{
	position += rigidBody->GetVelocity() * deltaTime;
}

void GameObject::Render(Renderer* renderer)
{
	Renderable renderPacket;

	renderPacket.material = material;
	renderPacket.mesh = mesh;
	renderPacket.transform = glm::translate(glm::mat4(1), position);

	renderer->Render(renderPacket);
}

