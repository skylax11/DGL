#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 uLightSpace;
uniform mat4 uModel;

void main()
{
    vec4 worldPosition = uModel * vec4(aPos, 1.0);
	gl_Position = uLightSpace * worldPosition;
}