#pragma once
#include "GameObject.h";

struct Contact
{
    GameObject* objA = nullptr;
    GameObject* objB = nullptr;

    std::vector<glm::vec3> contactPoints;
    int contactCount = 0;

    glm::vec3 normal;
    float penetration = 0.f;

    std::vector<float> accumulatedImpulse;
    std::vector<float> targetVelocity;
};