#version 330 core
out vec4 FragColor;

in vec3 vNormal;
in vec4 worldPosition;
in vec4 lightSpacePos;

uniform sampler2D uShadowMap;
uniform vec4 uColor;
uniform vec3 uSunDir;
uniform vec3 uCamPos;
uniform float uAmbient;
uniform float uShadowBias;

// 1.0 = tamamen aydinlik, 0.0 = tamamen golge, arasi = yumusak kenar
float sunVisibility(float diffuse)
{
	vec3 p = lightSpacePos.xyz / lightSpacePos.w;   // NDC: -1..1
	p = p * 0.5 + 0.5;                              // doku koordinati: 0..1

	float current = p.z;                            // bu pikselin gunese uzakligi

	// yuzey gunese ne kadar yan duruyorsa tolerans o kadar buyuk
	float bias = uShadowBias * max(1.0 - diffuse, 0.33);

	vec2 texel = 1.0 / vec2(textureSize(uShadowMap, 0));   // bir hucrenin boyu

	// PCF: kendi hucrem + 8 komsu, sonuclarin ortalamasi
	float lit = 0.0;
	for (int x = -1; x <= 1; x++)
	{
		for (int y = -1; y <= 1; y++)
		{
			float closest = texture(uShadowMap, p.xy + vec2(x, y) * texel).r;
			lit += current - bias > closest ? 0.0 : 1.0;
		}
	}
	return lit / 9.0;
}

void main()
{
	vec3 N = normalize(vNormal);
	float diffuse = max(dot(N, uSunDir), 0.0);

	vec3 V = normalize(uCamPos - worldPosition.xyz);
	vec3 H = normalize(uSunDir + V);
	float spec = pow(max(dot(N,H), 0.0),32.0);

	float lit = sunVisibility(diffuse);

	vec3 sunColor = vec3(1.0, 0.95, 0.85);
	vec3 baseColor = pow(uColor.rgb, vec3(2.2));    // gamma: hesap oncesi dogrusal uzaya
	vec3 color = baseColor * (uAmbient + diffuse * lit * sunColor) + spec * lit * sunColor;

	FragColor = vec4(pow(color, vec3(1.0 / 2.2)), 1.0);   // gamma: ekrana geri cevir
}