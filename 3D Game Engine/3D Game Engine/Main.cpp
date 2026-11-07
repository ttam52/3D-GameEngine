#include "Renderer.h"


int main()
{
	float deltaTime = 0.0f;
	float lastFrame = 0.0f;

	Renderer renderer;

	while (renderer.Render(deltaTime))
	{
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;
	}
	
	return 0;
}
