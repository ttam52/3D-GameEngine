#pragma once
#include <glad.h>
#include <glfw3.h>
#include <iostream>

class RenderWindow
{
public:
	RenderWindow(float width, float height, const char* title);
	~RenderWindow();

	void Init();

	GLFWwindow* GetWindow();
	float GetWidth() const;
	float GetHeight() const;
private:
	float width, height;
	const char* title;
	GLFWwindow* window;
};

