#include "Renderer.h"
#include <glad/glad.h>
#include <glad/glad.h>

void Renderer :: begin(float r, float g, float b)
{
	commands.clear();

	glClearColor(r,g,b,1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::submit(Mesh* mesh, Shader* shader,glm::mat4 model,glm::vec4 color)
{
	RenderCommand command;

	command.mesh = mesh;
	command.shader = shader;
	command.model = model;
	command.color = color;

	commands.push_back(command);
}

void Renderer::drawDepth(Shader* shader)
{
	shader->use();

	for (const RenderCommand& command : commands) {
		shader->setMat4("uModel", command.model);
		command.mesh->draw();
	}
}

void Renderer::end() 
{
	for (const RenderCommand& command : commands) {
		command.shader->use();
		command.shader->setMat4("uModel", command.model);
		command.shader->setColor("uColor", command.color.r,command.color.g,command.color.b,command.color.a);
		command.mesh->draw();
	}
}