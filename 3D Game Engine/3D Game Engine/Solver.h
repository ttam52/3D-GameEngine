#pragma once
#include "Contact.h"

class Solver
{
private:
public:
	Solver();
	~Solver();

	void ResolveCollision(std::vector<Contact>& contacts);
	void PrepareContact(Contact& contact);
	void ResolveVelocity(Contact& contact);
	void ResolvePenetration(Contact& contact);
};

