#include "Physics.h"
#include "RigidBody.h"
#include "BoxCollider.h"
#include "CollisionManager.h"

namespace Physics
{
	bool CheckBoxCollision(GameObject& a, GameObject& b, ConvexCollisionInfo* collisionInfo)
	{
		BoxCollider& aBoxCollider = a.GetBoxCollider();
		BoxCollider& bBoxCollider = b.GetBoxCollider();

		std::vector<glm::vec3> aVertices = aBoxCollider.GetVertices();
		std::vector<glm::vec3> bVertices = bBoxCollider.GetVertices();

		std::vector<glm::vec3> aAxes = aBoxCollider.GetFaceNormals();
		std::vector<glm::vec3> bAxes = bBoxCollider.GetFaceNormals();
		std::vector<AxesInfo> axes;

		for (size_t i = 0; i < aAxes.size(); i++)
		{
			axes.push_back(AxesInfo(aAxes[i], i, true));
		}
		for (size_t i = 0; i < bAxes.size(); i++)
		{
			axes.push_back(AxesInfo(bAxes[i], i, false));
		}

		AxesInfo smallestAxis;
		float overlap = std::numeric_limits<float>::max();

		for (int i = 0; i < axes.size(); i++)
		{
			float aMin, aMax, bMin, bMax;
			ProjectVerticesOntoAxis(axes[i].axis, aVertices, aMin, aMax);
			ProjectVerticesOntoAxis(axes[i].axis, bVertices, bMin, bMax);
			if (aMax < bMin || bMax < aMin)
			{
				return false;
			}

			float axisOverlap = glm::min(aMax, bMax) - glm::max(aMin, bMin);

			if (axisOverlap <= overlap || i == 0)
			{
				overlap = axisOverlap;
				smallestAxis = axes[i];
			}
		}

		//makes sure the normal is pointing from A to B
		glm::vec3 centerDir = b.position - a.position;
		if (glm::dot(centerDir, smallestAxis.axis) < 0.0f)
		{
			smallestAxis.axis = -smallestAxis.axis;
		}
		glm::vec3 contactNormal = smallestAxis.axis;

		//get reference face
		Face referenceFace;
		GameObject* incidentShape;
		if (smallestAxis.fromA)
		{
			referenceFace = GetFace(a.GetBoxCollider(), contactNormal, smallestAxis.faceIndex);
			incidentShape = &b;
		}
		else
		{
			referenceFace = GetFace(b.GetBoxCollider(), -contactNormal, smallestAxis.faceIndex);
			incidentShape = &a;
		}

		//get incident face
		Face incidentFace;
		std::vector<glm::vec3> incidentAxes = incidentShape->GetBoxCollider().GetFaceNormals();

		float minDotProduct = std::numeric_limits<float>::max();
		for (int i = 0; i < incidentAxes.size(); i++)
		{
			Face potentialIncidentFace = GetFace(incidentShape->GetBoxCollider(), incidentAxes[i], i);

			float dotProduct = glm::dot(potentialIncidentFace.normal, referenceFace.normal);

			if (dotProduct < minDotProduct)
			{
				minDotProduct = dotProduct;
				incidentFace = potentialIncidentFace;
			}
		}

		ConvexCollisionInfo contactInfo = {
			contactNormal,
			referenceFace,
			incidentFace,
			overlap
		};

		if (collisionInfo != nullptr)
		{
			*collisionInfo = contactInfo;
		}

		return true;
	}

	void GetConvexContacts(const glm::vec3 contactNormal, const Face& referenceFace, const Face& incidentFace, float overlap, GameObject& a, GameObject& b, Contact& contact)
	{
		contact.objA = &a;
		contact.objB = &b;
		contact.normal = contactNormal;
		contact.penetration = overlap;
		contact.contactCount = 0;
		contact.contactPoints.clear();


		glm::vec3 referenceFaceNormal = referenceFace.normal;
		std::vector<glm::vec3> referenceFaceVertices = referenceFace.vertices;

		std::vector<glm::vec3> referenceFaceEdgeNormals;
		for (size_t i = 0; i < referenceFaceVertices.size(); i++)
		{
			size_t j = (i + 1) % referenceFaceVertices.size();
			glm::vec3 edgeDirection = referenceFaceVertices[j] - referenceFaceVertices[i];
			glm::vec3 edgeNormal = glm::normalize(glm::cross(edgeDirection, referenceFaceNormal));
			referenceFaceEdgeNormals.push_back(edgeNormal);
		}

		std::vector<std::vector<glm::vec3>> clippedPoints(5);
		clippedPoints[0] = incidentFace.vertices;

		for (size_t i = 0; i < referenceFaceEdgeNormals.size(); i++)
		{
			if (ClipIncidentVerticesToReferenceFaceEdge(clippedPoints[i], clippedPoints[i + 1], referenceFaceEdgeNormals[i], referenceFaceVertices[i]) < 1)
			{
				return;
			}
		}

		std::vector<glm::vec3> finalPoints = clippedPoints[4];

		for (size_t i = 0; i < finalPoints.size(); i++)
		{
			float separation = glm::dot(referenceFaceNormal, finalPoints[i] - referenceFace.vertices[0]);

			if (separation <= 0.0f)
			{
				contact.contactPoints.push_back(finalPoints[i]);
				contact.contactCount++;
			}
		}
	}

	int ClipIncidentVerticesToReferenceFaceEdge(const std::vector<glm::vec3>& pointsIn, std::vector<glm::vec3>& pointsOut, glm::vec3 edgeNormal, glm::vec3 edgePoint)
	{
		pointsOut.clear();
		std::vector<float> distancesFromEdge;

		for (size_t i = 0; i < pointsIn.size(); i++)
		{
			distancesFromEdge.push_back(glm::dot(edgeNormal, pointsIn[i] - edgePoint));
		}

		for (size_t i = 0; i < pointsIn.size(); i++)
		{
			size_t j = (i + 1) % pointsIn.size();

			if (distancesFromEdge[i] <= 0.0f)
			{
				pointsOut.push_back(pointsIn[i]);
			}

			if (distancesFromEdge[i] * distancesFromEdge[j] < 0.00001f) //if points are on different sides of the plane
			{
				float intersectionDistance = distancesFromEdge[i] / (distancesFromEdge[i] - distancesFromEdge[j]);
				glm::vec3 intersection = pointsIn[i] + (pointsIn[j] - pointsIn[i]) * intersectionDistance;
				pointsOut.push_back(intersection);
			}
		}

		return pointsOut.size();
	}

	Face GetFace(BoxCollider& collider, glm::vec3 normal, int faceIndex)
	{
		std::vector<std::vector<int>> orderedFaceIndicies = collider.GetFaceIndicies();
		std::vector<glm::vec3> shapeVertices = collider.GetVertices();

		std::vector<glm::vec3> faceVertices;

		for (int index : orderedFaceIndicies[faceIndex])
		{
			faceVertices.push_back(shapeVertices[index]);
		}

		Face face = { faceVertices, normal };
		return face;
	}

	void ProjectVerticesOntoAxis(const glm::vec3& axis, const std::vector<glm::vec3>& vertices, float& min, float& max)
	{
		min = glm::dot(axis, vertices[0]);
		max = min;
		for (size_t i = 0; i < vertices.size(); i++)
		{
			float result = glm::dot(axis, vertices[i]);
			if (min > result)
			{
				min = result;
			}
			else if (max < result)
			{
				max = result;
			}
		}
	}
}