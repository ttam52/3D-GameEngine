#include "JaegerEngine.h"
#include "Physics.h"

JaegerEngine::JaegerEngine()
{
	renderer = new Renderer();
	collisionManager = new CollisionManager();

	deltaTime = 0.0f;
	lastFrame = 0.0f;

	srand(time(0));

	//static cubes
	//gameObjects.push_back(new GameObject(glm::vec3(-1, 0, 0), glm::vec3(0, 0, 0), 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0)));
	//gameObjects.push_back(new GameObject(glm::vec3(1, 0, 0), glm::vec3(0, 0, 0), 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), "Textures/erenHandCut.jpg"));

	//face-face collision
	gameObjects.push_back(new GameObject(glm::vec3(-4, 0, -5), glm::vec3(0, 45, 0), 1, glm::vec3(5, 0, 0), glm::vec3(0, 0, 0)));
	gameObjects.push_back(new GameObject(glm::vec3(1, 0, -5), glm::vec3(0, 0, 45), 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0)));

	//rotational collision pt1
	//gameObjects.push_back(new GameObject(glm::vec3(-3,0,-5), glm::vec3(0,0,0), 1, glm::vec3(1,0,0), glm::vec3(-1,0.5f,0)));
	//gameObjects.push_back(new GameObject(glm::vec3(1,0,-5), glm::vec3(0,0,0), 1, glm::vec3(0,0,0), glm::vec3(0, 0, 0)));

	//gameObjects.push_back(new GameObject(glm::vec3(1, 4, -5), glm::vec3(0, 0, 0), 1, glm::vec3(0, -1, 0), glm::vec3(1, 0.5f, 0)));
	//gameObjects.push_back(new GameObject(glm::vec3(1, -4, -5), glm::vec3(0, 0, 0), 1, glm::vec3(0, 1, 0), glm::vec3(0.7, 0, 0.6)));

	//gameObjects.push_back(new GameObject(glm::vec3(1, 0, -9), glm::vec3(0, 0, 0), 1, glm::vec3(0, 0, 1.2), glm::vec3(0.7, 0, 0.6)));

	//rotational collision pt2
	//gameObjects.push_back(new GameObject(glm::vec3(-0.5,0,-5), glm::vec3(0,0,0), 1, glm::vec3(0,0,0), glm::vec3(-0.1,0.05f,0)));
	//gameObjects.push_back(new GameObject(glm::vec3(0.6,0,-5), glm::vec3(0,0,0), 1, glm::vec3(0,0,0), glm::vec3(0, 0, 0)));

	//overlap
	//gameObjects.push_back(new GameObject(glm::vec3(0, 0, -5), glm::vec3(0, 0, 0), 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0)));
	//gameObjects.push_back(new GameObject(glm::vec3(0, 0, -5), glm::vec3(0, 0, 0), 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0)));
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
