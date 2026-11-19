#include "NarrowPhase.h"
#include "Physics.h"

NarrowPhase::NarrowPhase()
{

}

NarrowPhase::~NarrowPhase()
{

}

void NarrowPhase::GenerateContacts(std::vector<Pair>& pairs)
{
	contacts.clear();

	for (size_t i = 0; i < pairs.size(); i++)
	{
		ConvexCollisionInfo collisionInfo;

		if (Physics::CheckBoxCollision(*pairs[i].a, *pairs[i].b, &collisionInfo))
		{
			Contact newContact; 
			Physics::GetConvexContacts(
				collisionInfo.contactNormal, 
				collisionInfo.referenceFace, 
				collisionInfo.incidentFace, 
				collisionInfo.overlap, 
				*pairs[i].a,
				*pairs[i].b,
				newContact);

			if (newContact.contactCount > 0)
			{
				contacts.push_back(newContact);
			}
		}
	}
}

std::vector<Contact>& NarrowPhase::GetContacts()
{
	return contacts;
}
