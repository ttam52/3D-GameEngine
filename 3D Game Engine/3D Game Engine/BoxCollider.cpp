#include "BoxCollider.h"

BoxCollider::BoxCollider(GameObject& owner, float radius)
{
	this->radius = radius;
	this->owner = &owner;
}

std::vector<glm::vec3> BoxCollider::GetVertices() const
{
	std::vector<glm::vec3> vertices(8);

	glm::vec3 position = owner->position;
	glm::vec3 rotation = owner->rotation;

	//top
	vertices[0] = glm::vec3( radius,  radius,  radius);
	vertices[1] = glm::vec3( radius,  radius, -radius);
	vertices[2] = glm::vec3(-radius,  radius, -radius);
	vertices[3] = glm::vec3(-radius,  radius,  radius);

	//bottom
	vertices[4] = glm::vec3( radius, -radius,  radius);
	vertices[5] = glm::vec3( radius, -radius, -radius);
	vertices[6] = glm::vec3(-radius, -radius, -radius);
	vertices[7] = glm::vec3(-radius, -radius,  radius);

	glm::mat4 rotationMatrix = glm::mat4(glm::quat(glm::radians(rotation)));
	for (size_t i = 0; i < vertices.size(); i++)
	{
		vertices[i] = position + glm::vec3(rotationMatrix * glm::vec4(vertices[i], 0.0f));
	}

	return vertices;
}

std::vector<glm::vec3> BoxCollider::GetFaceNormals() const
{
	glm::vec3 rotation = owner->rotation;

	std::vector<glm::vec3> faceNormals
	{
		{ 0, 1, 0}, //top
		{ 1, 0, 0}, //right
		{ 0, 0,-1}, //back
		{-1, 0, 0}, //left
		{ 0, 0, 1}, //front
		{ 0,-1, 0}  //bottom
	};

	glm::mat4 rotationMatrix = glm::mat4(glm::quat(glm::radians(rotation)));
	for (size_t i = 0; i < faceNormals.size(); i++)
	{
		faceNormals[i] = glm::normalize(glm::vec3(rotationMatrix * glm::vec4(faceNormals[i], 0.0f)));
	}

	return faceNormals;
}

std::vector<std::vector<int>> BoxCollider::GetFaceIndicies() const
{
	std::vector<std::vector<int>> faceIndicies
	{
		//points listed in anticlockwise order around the plane

		{ 0, 1, 2, 3 }, //top
		{ 0, 4, 5, 1 }, //right
		{ 1, 5, 6, 2 }, //back
		{ 2, 6, 7, 3 }, //left
		{ 3, 7, 4, 0 }, //front
		{ 4, 7, 6, 5 }  //bottom
	};

	return faceIndicies;
}


