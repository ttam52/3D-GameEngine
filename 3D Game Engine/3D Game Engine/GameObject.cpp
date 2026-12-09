#include "GameObject.h"
#include "BoxCollider.h"
#include "RigidBody.h"
#include "Primitives.h"
#include "Texture.h"

GameObject::GameObject(glm::vec3 position, glm::vec3 rotation, float mass, glm::vec3 linearVelocity, glm::vec3 angularVelocity, const char* texturePath)
{
	this->position = position;
	this->rotation = glm::quat(glm::radians(rotation));

	boxCollider = new BoxCollider(*this, 0.5f);
	rigidBody = new RigidBody(*this, mass, linearVelocity, angularVelocity);

	mesh = new Mesh(Primitives::Cube());
	material = new Material(new Shader("Shaders/shader.vs", "Shaders/shader.fs"));

	if (texturePath)
	{
		material->SetTexture(new Texture(texturePath));
	}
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

	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
	renderPacket.transform = translationMatrix * rotationMatrix;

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

