#pragma once
#include <iostream>
#include "RenderWindow.h"
#include "Renderable.h"
#include "Camera.h"	
#include "Vertex.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Renderer
{
public:
	Renderer();
	~Renderer();

	void ProcessInput(float deltaTime);

	void BeginFrame();
	void Render(Renderable& object);
	void EndFrame();

	RenderWindow* GetRenderWindow() const;

	Camera* camera;
private:
	static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
	static void MouseCallback(GLFWwindow* window, double xpos, double ypos);
	static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);

	RenderWindow* renderWindow;
	std::vector<Renderable> renderQueue;
};

