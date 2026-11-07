#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glfw3.h>


class Camera
{
public:
	Camera(GLFWwindow* window);

	void HandleMouseMovement(GLFWwindow* window, double xpos, double ypos);
	void HandleMouseScroll(GLFWwindow* window, double xoffset, double yoffset);

	void ProcessInput(float deltaTime);
	glm::mat4 GetView();

	float fov = 45.0f;
private:
	GLFWwindow* window;

	bool firstMouse = true;
	float yaw = -90.0f;
	float pitch = 0.0f;
	float lastX = 800.0f / 2.0;
	float lastY = 600.0 / 2.0;

	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
};

