#pragma once
#include "Contact.h"
#include "BroadPhase.h"

class NarrowPhase
{
private:
	std::vector<Contact> contacts;

public:
	NarrowPhase();
	~NarrowPhase();

	void GenerateContacts(std::vector<Pair>& pairs);
	std::vector<Contact>& GetContacts();
};