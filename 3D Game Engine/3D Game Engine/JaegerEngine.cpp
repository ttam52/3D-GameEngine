#include "JaegerEngine.h"

JaegerEngine::JaegerEngine()
{
	renderer = new Renderer();

	deltaTime = 0.0f;
	lastFrame = 0.0f;

	GameObject* obj = new GameObject(glm::vec3(0, 0, 0), glm::vec3(1, 0, 0));
	gameObjects.push_back(obj);
}

JaegerEngine::~JaegerEngine()
{
	delete renderer;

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
