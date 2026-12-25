#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct DirectionalLight
{
	glm::vec3 direction = glm::normalize(glm::vec3(0.3f, 0.5f, -0.8f));   // sahneden gunese dogru

	float distance = 20.0f;      // golge kamerasi sahneden ne kadar uzakta
	float halfSize = 15.0f;      // golge alaninin yari genisligi
	float nearPlane = 0.1f;
	float farPlane = 50.0f;

	float ambient = 0.12f;       // light that still reaches shadowed areas
	float shadowBias = 0.003f;   // depth tolerance for surfaces at grazing angles

	// dunya -> gunesin gozu (projection * view)
	glm::mat4 getLightSpaceMatrix() const
	{
		glm::mat4 view = glm::lookAt(direction * distance, glm::vec3(0.0f), glm::vec3(0, 1, 0));
		glm::mat4 projection = glm::ortho(-halfSize, halfSize, -halfSize, halfSize, nearPlane, farPlane);

		return projection * view;
	}
};
