#include "Solver.h"
#include "RigidBody.h"

Solver::Solver()
{
}

Solver::~Solver()
{
}

void Solver::ResolveCollision(std::vector<Contact>& contacts)
{
	for (int i = 0; i < 8; i++) //8 for iterations, can be changed for better performance or accuracy
	{
		for (auto& contact : contacts)
		{
			ResolveVelocity(contact);
		}
	}

	for (auto& contact : contacts)
	{
		ResolvePenetration(contact);
	}
}

void Solver::ResolveVelocity(Contact& contact)
{
	GameObject* a = contact.objA;
	GameObject* b = contact.objB;

	RigidBody& aRB = a->GetRigidBody();
	RigidBody& bRB = b->GetRigidBody();

	for (size_t i = 0; i < contact.contactCount; i++)
	{
		glm::vec3 aRadius = contact.contactPoints[i] - a->position;
		glm::vec3 bRadius = contact.contactPoints[i] - b->position;

		glm::vec3 aVelocity = aRB.GetLinearVelocity() + glm::cross(aRadius, aRB.GetAngularVelocity());
		glm::vec3 bVelocity = bRB.GetLinearVelocity() + glm::cross(bRadius, bRB.GetAngularVelocity());

		glm::vec3 relativeVelocity = bVelocity - aVelocity;

		float velocityAlongNormal = glm::dot(relativeVelocity, contact.normal);

		if (velocityAlongNormal > 0) { continue; } // shapes are seperating

		float e = 1;

		glm::vec3 aCross = glm::cross(aRadius, contact.normal);
		glm::vec3 bCross = glm::cross(bRadius, contact.normal);

		float totalInverseMass = aRB.GetInverseMass() + bRB.GetInverseMass() + glm::dot(aCross, aCross * aRB.GetInverseIntertiaTensor()) + glm::dot(bCross, bCross * bRB.GetInverseIntertiaTensor());

		float impulseMagnitude = (-(1 + e) * velocityAlongNormal) / totalInverseMass;

		//currently disabled as this stops convex collisions from being perfectly elastic when there are multiple contact points
		//impulseMagnitude /= contact.contactCount;

		glm::vec3 impulse = contact.normal * impulseMagnitude;

		aRB.SetLinearVelocity(aRB.GetLinearVelocity() - impulse * aRB.GetInverseMass());
		aRB.SetAngularVelocity(aRB.GetAngularVelocity() - aRB.GetInverseIntertiaTensor() * aCross * impulseMagnitude);

		bRB.SetLinearVelocity(bRB.GetLinearVelocity() + impulse * bRB.GetInverseMass());
		bRB.SetAngularVelocity(bRB.GetAngularVelocity() + bRB.GetInverseIntertiaTensor() * bCross * impulseMagnitude);
	}
}

void Solver::ResolvePenetration(Contact& contact)
{
	GameObject* a = contact.objA;
	GameObject* b = contact.objB;

	RigidBody& aRB = a->GetRigidBody();
	RigidBody& bRB = b->GetRigidBody();

	float positionCorrection = 0.6f;
	float penetrationAllowance = 0.01f;

	float correctionMagnitude = std::max(contact.penetration - penetrationAllowance, 0.0f) / (aRB.GetInverseMass() + bRB.GetInverseMass()) * positionCorrection;
	glm::vec3 correction = contact.normal * correctionMagnitude;

	a->position = a->position - correction * aRB.GetInverseMass();
	b->position = b->position + correction * bRB.GetInverseMass();
}
