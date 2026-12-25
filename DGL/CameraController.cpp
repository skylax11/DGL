#include "CameraController.h"
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

CameraController::CameraController(GLFWwindow* window, void(*fn)(GLFWwindow* window, double xpos, double ypos), MouseSettings* mouseSettings)
{
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, fn);

	SetMouseProperties(mouseSettings->m_sensitivity, mouseSettings->m_maxPitch, mouseSettings->m_minPitch);
}

void CameraController::SetMouseProperties(float _sensitivity, float _maxPitch, float _minPitch)
{
	sensitivity = _sensitivity;
	maxPitch = _maxPitch;
	minPitch = _minPitch;
}

void CameraController::onMouseMove(double xpos, double ypos)
{
	if (!locked)
	{
		return;
	}

	float x = static_cast<float>(xpos);
	float y = static_cast<float>(ypos);

	if (firstMouse)
	{
		lastX = x;
		lastY = y;
		firstMouse = false;
	}

	float xOffset = (x - lastX) * sensitivity;
	float yOffset = (lastY - y) * sensitivity;

	lastX = x;
	lastY = y;

	yaw += xOffset;
	pitch = std::clamp(pitch + yOffset, minPitch, maxPitch);

	float xzLen = glm::cos(glm::radians(pitch));

	glm::vec3 direction;
	direction.x = xzLen * glm::cos(glm::radians(yaw));
	direction.y = glm::sin(glm::radians(pitch));
	direction.z = xzLen * glm::sin(glm::radians(yaw));

	cameraFront = glm::normalize(direction);
	right = glm::normalize(glm::cross(cameraFront, glm::vec3(0, 1, 0)));
}

void CameraController::move(GLFWwindow* window, float deltaTime)
{
	// y sifirlaniyor: yukari bakarken W'ye basinca ucmayalim
	glm::vec3 flatFront = glm::normalize(glm::vec3(cameraFront.x, 0, cameraFront.z));
	glm::vec3 flatRight = glm::normalize(glm::vec3(right.x, 0, right.z));

	float step = speed * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		position += flatFront * step;
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		position -= flatFront * step;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		position += flatRight * step;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		position -= flatRight * step;
	}
}

glm::mat4 CameraController::getViewMatrix() const
{
	return glm::lookAt(position, position + cameraFront, glm::vec3(0, 1, 0));
}

CameraController::~CameraController()
{
}

void CameraController::toggleCursor(GLFWwindow* window)
{
	locked = !locked;
	glfwSetInputMode(window, GLFW_CURSOR, locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	firstMouse = true;
}
