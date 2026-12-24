#version 330 core
out vec4 FragColor;

in vec3 vNormal;
in vec4 worldPosition;
in vec4 lightSpacePos;

uniform sampler2D uShadowMap;
uniform vec4 uColor;
uniform vec3 uSunDir;
uniform vec3 uCamPos;

void main()
{
   //FragColor = vec4(uColor, 1.0);

	vec3 N = normalize(vNormal);
	float diffuse = max(dot(N, uSunDir), 0.0);
	float ambient = 0.25;

	vec3 V = normalize(uCamPos - worldPosition.xyz);
	vec3 H = normalize(uSunDir + V);
	float spec = pow(max(dot(N,H), 0.0),32.0);

	vec3 p = lightSpacePos.xyz / lightSpacePos.w;   // NDC: -1..1
	p = p * 0.5 + 0.5;                              // doku koordinati: 0..1
	
	float closest = texture(uShadowMap, p.xy).r;    // gunesin gordugu en yakin yuzey
	float current = p.z;                            // bu pikselin gunese uzakligi

	float bias = 0.001;
	float lit = current - bias > closest ? 0.0 : 1.0;
	
	vec3 color = uColor.rgb * (ambient + diffuse * lit) + spec * lit;
	FragColor = vec4(color, 1.0);
}