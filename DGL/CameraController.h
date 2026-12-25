#pragma once
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "MouseSettings.h"

class CameraController
{
public:
	glm::vec3 position = glm::vec3(0, 0, 5);

	CameraController(GLFWwindow* window, void (*fn)(GLFWwindow* window, double xpos, double ypos), MouseSettings* mouseSettings);
	~CameraController();

	void toggleCursor(GLFWwindow* window);

	void SetMouseProperties(float _sensitivity, float _maxPitch, float _minPitch);

	void onMouseMove(double xpos, double ypos);        // fare: bakis yonunu gunceller
	void move(GLFWwindow* window, float deltaTime);    // WASD: konumu gunceller
	glm::mat4 getViewMatrix() const;

private:

	bool locked = true;
	float speed = 2.0f;

	float yaw = -90.0f;
	float pitch = 0.0f;
	float lastX = 400, lastY = 300;   // pencere ortasi
	bool firstMouse = true;

	glm::vec3 cameraFront = glm::vec3(0, 0, -1);
	glm::vec3 right = glm::normalize(glm::cross(cameraFront, glm::vec3(0, 1, 0)));

	float sensitivity;
	float minPitch;
	float maxPitch;
};
