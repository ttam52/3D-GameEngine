#pragma once
#include "GameObject.h"

struct Pair
{
	GameObject* a;
	GameObject* b;
};

class BroadPhase
{
private:
	std::vector<Pair> pairs;

public:
	BroadPhase();
	~BroadPhase();

	void GeneratePairs(std::vector<GameObject*>& gameObjects);
	std::vector<Pair>& GetPairs();
};

