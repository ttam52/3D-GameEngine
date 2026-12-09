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
	for (auto& contact : contacts)
	{
		PrepareContact(contact);
	}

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

void Solver::PrepareContact(Contact& contact)
{
	GameObject* a = contact.objA;
	GameObject* b = contact.objB;

	RigidBody& aRB = a->GetRigidBody();
	RigidBody& bRB = b->GetRigidBody();

	contact.accumulatedImpulse.assign(contact.contactCount, 0.0f);
	contact.targetVelocity.assign(contact.contactCount, 0.0f);

	float e = 1;

	for (size_t i = 0; i < contact.contactCount; i++)
	{
		glm::vec3 aRadius = contact.contactPoints[i] - a->position;
		glm::vec3 bRadius = contact.contactPoints[i] - b->position;

		glm::vec3 aVelocity = aRB.GetLinearVelocity() + glm::cross(aRB.GetAngularVelocity(), aRadius);
		glm::vec3 bVelocity = bRB.GetLinearVelocity() + glm::cross(bRB.GetAngularVelocity(), bRadius);

		glm::vec3 relativeVelocity = bVelocity - aVelocity;

		float velocityAlongNormal =	glm::dot(relativeVelocity, contact.normal);

		contact.targetVelocity[i] =	-e * std::min(velocityAlongNormal, 0.0f);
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
		//std::cout << contact.contactPoints[i].x << " " << contact.contactPoints[i].y << " " << contact.contactPoints[i].z << std::endl;

		glm::vec3 aRadius = contact.contactPoints[i] - a->position;
		glm::vec3 bRadius = contact.contactPoints[i] - b->position;

		glm::vec3 aVelocity = aRB.GetLinearVelocity() + glm::cross(aRB.GetAngularVelocity(), aRadius);
		glm::vec3 bVelocity = bRB.GetLinearVelocity() + glm::cross(bRB.GetAngularVelocity(), bRadius);

		glm::vec3 relativeVelocity = bVelocity - aVelocity;

		float velocityAlongNormal = glm::dot(relativeVelocity, contact.normal);

		glm::vec3 aCross = glm::cross(aRadius, contact.normal);
		glm::vec3 bCross = glm::cross(bRadius, contact.normal);

		float totalInverseMass = aRB.GetInverseMass() + bRB.GetInverseMass() + glm::dot(aCross, aRB.GetInverseIntertiaTensor() * aCross) + glm::dot(bCross, bRB.GetInverseIntertiaTensor() * bCross);

		float impulseMagnitude = (contact.targetVelocity[i] - velocityAlongNormal) / totalInverseMass;

		float oldImpulse = contact.accumulatedImpulse[i];
		contact.accumulatedImpulse[i] =	std::max(oldImpulse + impulseMagnitude, 0.0f);
		impulseMagnitude =	contact.accumulatedImpulse[i] - oldImpulse;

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

	float positionCorrection = 0.8f;
	float penetrationAllowance = 0.001f;

	float correctionMagnitude = std::max(contact.penetration - penetrationAllowance, 0.0f) / (aRB.GetInverseMass() + bRB.GetInverseMass()) * positionCorrection;
	glm::vec3 correction = contact.normal * correctionMagnitude;

	a->position = a->position - correction * aRB.GetInverseMass();
	b->position = b->position + correction * bRB.GetInverseMass();
}
