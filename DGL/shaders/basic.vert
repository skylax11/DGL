#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;

out vec3 vertexColor;
out vec3 vNormal;

uniform mat4 uModel;
uniform mat4 uProjection;
uniform mat4 uView;

out vec4 worldPosition;

void main()
{
    worldPosition = uModel * vec4(aPos, 1.0);

    gl_Position = uProjection * uView * worldPosition;
    vertexColor = aColor;
    vNormal = transpose(inverse(mat3(uModel))) * aNormal;
}