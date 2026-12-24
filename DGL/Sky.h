#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"

class Sky
{
public:
	Sky();
	~Sky();

	Sky(const Sky&) = delete;
	Sky& operator=(const Sky&) = delete;

	void draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& sunDir);

private:
	Shader shader;
	unsigned int VAO;
};