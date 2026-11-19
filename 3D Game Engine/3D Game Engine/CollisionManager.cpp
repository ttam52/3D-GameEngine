#include "CollisionManager.h"
#include "BroadPhase.h"
#include "NarrowPhase.h"
#include "Solver.h"

CollisionManager::CollisionManager()
{
	broadPhase = new BroadPhase();
	narrowPhase = new NarrowPhase();
	solver = new Solver();
}

CollisionManager::~CollisionManager()
{
	delete broadPhase;
	delete narrowPhase;
	delete solver;
}

void CollisionManager::Update(std::vector<GameObject*>& gameObjects)
{
	broadPhase->GeneratePairs(gameObjects);
	narrowPhase->GenerateContacts(broadPhase->GetPairs());
	solver->ResolveCollision(narrowPhase->GetContacts());
}
