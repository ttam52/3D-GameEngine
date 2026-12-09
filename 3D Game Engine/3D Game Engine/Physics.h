#pragma once
#include <glm/glm.hpp>
#include "GameObject.h"
#include "Contact.h"

struct AxesInfo
{
	glm::vec3 axis;
	int faceIndex;
	bool fromA;
};

struct Face
{
	std::vector<glm::vec3> vertices;
	glm::vec3 normal;
};

struct ConvexCollisionInfo
{
	glm::vec3 contactNormal;
	Face referenceFace;
	Face incidentFace;
	float overlap;
};

namespace Physics
{
	bool CheckBoxCollision(GameObject& a, GameObject& b, ConvexCollisionInfo* collisionInfo = nullptr);
	void GetConvexContacts(const glm::vec3 contactNormal, const Face& referenceFace, const Face& incidentFace, float overlap, GameObject& a, GameObject& b, Contact& contact);
	int ClipIncidentVerticesToReferenceFaceEdge(const std::vector<glm::vec3>& pointsIn, std::vector<glm::vec3>& pointsOut, glm::vec3 edgeNormal, glm::vec3 edgePoint);
	void ProjectVerticesOntoAxis(const glm::vec3& axis, const std::vector<glm::vec3>& vertices, float& min, float& max);
	Face GetFace(BoxCollider& collider, glm::vec3 normal, int faceIndex);
	int FindFaceIndex(BoxCollider& collider, glm::vec3 targetNormal);
	Face GetBestFace(BoxCollider& collider, const glm::vec3& direction);
};