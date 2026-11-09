#include "RenderWindow.h"

RenderWindow::RenderWindow(float width, float height, const char* title)
{
	Init();
	this->width = width;
	this->height = height;

	window = glfwCreateWindow(width, height, "JaegerEngine", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "failed to create FLFW window" << std::endl;
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to init GLAD" << std::endl;
		return;
	}

	glViewport(0, 0, width, height);

	glfwSetWindowUserPointer(window, this);
}

RenderWindow::~RenderWindow()
{
	glfwDestroyWindow(window);
	glfwTerminate();
}

void RenderWindow::Init()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

GLFWwindow* RenderWindow::GetWindow()
{
	return window;
}

float RenderWindow::GetWidth() const
{
	return width;
}

float RenderWindow::GetHeight() const
{
	return height;
}
