#include "Sky.h"

const char* skyVertexPath = "shaders/sky.vert";
const char* skyFragmentPath = "shaders/sky.frag";

Sky::Sky() : shader(skyVertexPath, skyFragmentPath)   
{
	glGenVertexArrays(1, &VAO);                       
}

Sky::~Sky()
{
    glDeleteVertexArrays(1, &VAO);
}

void Sky::draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& sunDir)
{
	glm::mat4 skyView = glm::mat4(glm::mat3(view));
	glm::mat4 invViewProj = glm::inverse(projection * skyView);

    glDepthFunc(GL_LEQUAL);
    shader.use();
    shader.setVec3("uSunDir", sunDir);
    shader.setMat4("uInvViewProj", invViewProj);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glDepthFunc(GL_LESS);
}
