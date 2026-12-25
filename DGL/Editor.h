#pragma once
#include "CameraController.h"
#include "DirectionalLight.h"

class Editor
{
public:
	Editor(GLFWwindow* window, DirectionalLight& sun);
	~Editor();

	Editor(const Editor&) = delete;
	Editor& operator=(const Editor&) = delete;

	void draw(CameraController* camCt);

private:
	GLFWwindow* window;
	DirectionalLight& sun;

	float azimuth;     // degrees, around the horizon
	float elevation;   // degrees, above the horizon
};
