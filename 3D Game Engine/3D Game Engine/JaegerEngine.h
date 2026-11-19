#pragma once
#include "Renderer.h"
#include "CollisionManager.h"
#include "GameObject.h"

class JaegerEngine
{
public:
	JaegerEngine();
	~JaegerEngine();

	void Run();
private:
	void Update(float deltaTime);
	void Render();

	Renderer* renderer;
	CollisionManager* collisionManager;

	float deltaTime, lastFrame;
	std::vector<GameObject*> gameObjects;
};

