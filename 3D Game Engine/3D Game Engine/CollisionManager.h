#pragma once
#include <glm/glm.hpp>
#include "GameObject.h"

class BroadPhase;
class NarrowPhase;
class Solver;

class CollisionManager
{
private:
    BroadPhase* broadPhase;
    NarrowPhase* narrowPhase;
    Solver* solver;

public:
    CollisionManager();
    ~CollisionManager();

    void Update(std::vector<GameObject*>& gameObjects);
};

