#include "JaegerEngine.h"
#include "Physics.h"

JaegerEngine::JaegerEngine()
{
	renderer = new Renderer();
	collisionManager = new CollisionManager();

	deltaTime = 0.0f;
	lastFrame = 0.0f;

	srand(time(0));

	for (size_t i = 0; i < 5; i++)
	{
		float xPos = (rand() % 20) - 10;
		float yPos = (rand() % 20) - 10;
		float zPos = (rand() % 20) - 10;

		float xRot = (rand() % 360);
		float yRot = (rand() % 360);
		float zRot = (rand() % 360);

		float xVel = (rand() % 2);
		float yVel = (rand() % 2);
		float zVel = (rand() % 2);

		gameObjects.push_back(new GameObject(glm::vec3(xPos, yPos, zPos), glm::vec3(xRot, yRot, zRot), 1, glm::vec3(xVel, yVel, zVel)));
	}
}

JaegerEngine::~JaegerEngine()
{
	delete renderer;
	delete collisionManager;

	for (GameObject* obj : gameObjects)
	{
		delete obj;
	}
}

void JaegerEngine::Run()
{
	while (!glfwWindowShouldClose(renderer->GetRenderWindow()->GetWindow()))
	{
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		glfwPollEvents();

		Update(deltaTime);
		Render();
	}
}

void JaegerEngine::Update(float deltaTime)
{
	for (GameObject* obj : gameObjects)
	{
		obj->Update(deltaTime);
	}

	collisionManager->Update(gameObjects);
}

void JaegerEngine::Render()
{
	renderer->ProcessInput(deltaTime);

	renderer->BeginFrame();
	for (GameObject* obj : gameObjects)
	{
		obj->Render(renderer);
	}
	renderer->EndFrame();
}
