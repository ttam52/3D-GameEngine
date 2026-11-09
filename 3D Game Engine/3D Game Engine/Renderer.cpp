#include "Renderer.h"
#include "Camera.h"
#include "Shader.h"

Renderer::Renderer()
{ 
	renderWindow = new RenderWindow(800, 600, "JaegerEngine");

	glfwSetWindowUserPointer(renderWindow->GetWindow(), this);
	glfwSetFramebufferSizeCallback(renderWindow->GetWindow(), FramebufferSizeCallback);
	glfwSetCursorPosCallback(renderWindow->GetWindow(), MouseCallback);
	glfwSetScrollCallback(renderWindow->GetWindow(), ScrollCallback);

	camera = new Camera(renderWindow->GetWindow());

	glfwSetInputMode(renderWindow->GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glEnable(GL_DEPTH_TEST);
}

Renderer::~Renderer()
{
	delete camera;
	delete renderWindow;
}

void Renderer::ProcessInput(float deltaTime)
{
	if (glfwGetKey(renderWindow->GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(renderWindow->GetWindow(), true);
	}

	camera->ProcessInput(deltaTime);
}

void Renderer::BeginFrame()
{
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	renderQueue.clear();
}

void Renderer::Render(Renderable& object)
{
	Renderable renderPacket;

	renderPacket.mesh = object.mesh;
	renderPacket.material = object.material;
	renderPacket.transform = object.transform;

	renderQueue.push_back(renderPacket);
}

void Renderer::EndFrame()
{
	for (Renderable packet : renderQueue)
	{
		packet.material->Use();

		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);
		glm::mat4 model = packet.transform;

		view = camera->GetView();
		projection = glm::perspective(glm::radians(camera->fov), renderWindow->GetWidth() / renderWindow->GetHeight(), 0.1f, 100.0f);

		packet.material->GetShader()->setMat4("view", view);
		packet.material->GetShader()->setMat4("projection", projection);
		packet.material->GetShader()->setMat4("model", model);

		packet.mesh->Bind();
		packet.mesh->Draw();
	}

	glfwSwapBuffers(renderWindow->GetWindow());
}

RenderWindow* Renderer::GetRenderWindow() const
{
	return renderWindow;
}

void Renderer::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void Renderer::MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
	Renderer* renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));

	if (renderer)
	{
		renderer->camera->HandleMouseMovement(window, xpos, ypos);
	}
}

void Renderer::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
	Renderer* renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));

	if (renderer)
	{
		renderer->camera->HandleMouseScroll(window, xoffset, yoffset);
	}
}

//void framebuffer_size_callback(GLFWwindow* window, int width, int height)
//{
//	glViewport(0, 0, width, height);
//}
//
//void mouse_callback(GLFWwindow* window, double xpos, double ypos)
//{
//	Renderer* renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
//
//	if (renderer)
//	{
//		renderer->camera.HandleMouseMovement(window, xpos, ypos);
//	}
//}
//
//void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
//{
//
//}