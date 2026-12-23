#version 330 core
out vec4 FragColor;

in vec3 vertexColor;
in vec3 vNormal;
in vec4 worldPosition;

uniform vec3 uSunDir;
uniform vec3 uCamPos;

void main()
{
   //FragColor = vec4(vertexColor, 1.0);

	vec3 N = normalize(vNormal);
	float diffuse = max(dot(N, uSunDir), 0.0);
	float ambient = 0.25;

	vec3 V = normalize(uCamPos - worldPosition.xyz);
	vec3 H = normalize(uSunDir + V);
	float spec = pow(max(dot(N,H), 0.0),32.0);
	
	vec3 color = vertexColor * (ambient + diffuse) + spec;
	FragColor = vec4(color, 1.0);
}