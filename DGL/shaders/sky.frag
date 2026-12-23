#version 330 core

in vec2 vNdc;
out vec4 FragColor;

uniform mat4 uInvViewProj;
uniform vec3 uSunDir;

// sky color transitions
const vec3 skyTop     = vec3(0.15, 0.35, 0.75);
const vec3 skyHorizon = vec3(0.7, 0.85, 1.0);
const vec3 skyBottom  = vec3(0.35, 0.38, 0.42);

void main()
{
    FragColor = vec4(1.0, 0.0, 0.0, 1.0);

    vec4 p = uInvViewProj * vec4(vNdc,1.0,1.0);
    vec3 dir = normalize(p.xyz / p.w);

    vec3 skyColor;

    if(dir.y >= 0)
    {
        float t = pow(dir.y,0.5);
        skyColor = mix(skyHorizon,skyTop,t);
    }
    else
    {
        float t = pow(-dir.y, 0.5);
        skyColor = mix(skyHorizon, skyBottom, t);
    }

    float s = max(dot(dir, uSunDir), 0.0);
    float disk = pow(s, 2000.0);
    float glow = pow(s, 8.0) * 0.4;
    skyColor += vec3(1.0, 0.95, 0.8) * (disk + glow);

    FragColor = vec4(skyColor, 1.0);
}
