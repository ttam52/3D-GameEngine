#include "BroadPhase.h"

BroadPhase::BroadPhase()
{

}

BroadPhase::~BroadPhase()
{

}

void BroadPhase::GeneratePairs(std::vector<GameObject*>& gameObjects)
{
	pairs.clear();

	for (size_t i = 0; i < gameObjects.size(); i++)
	{
		for (size_t j = i+1; j < gameObjects.size(); j++)
		{
			pairs.push_back({ gameObjects[i], gameObjects[j] });
		}
	}
}

std::vector<Pair>& BroadPhase::GetPairs()
{
	return pairs;
}
