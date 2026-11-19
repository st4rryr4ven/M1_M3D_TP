#version 450

in vec3 vNormal;
in vec3 vPosition;
in vec2 vTexCoords;

uniform vec3 uAmbient;
uniform vec3 uDiffuse;
uniform vec3 uSpecular;
uniform float uShininess;
uniform vec3 uLightPos;
uniform bool uHasDiffuseMap;

layout(location = 0) out vec4 fragColor;
layout(binding = 1) uniform sampler2D uDiffuseMap;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vPosition);
    vec3 V = normalize(-vPosition);

    if (dot(N, V) < 0.0)
        N = -N;

    vec3 H = normalize(L + V);

    float cosTheta = max(dot(N, L), 0.0);
    float cosPhi = max(dot(N, H), 0.0);

    vec3 diffuse;

    if (uHasDiffuseMap)
    {
        vec3 diffuseMapColor = texture(uDiffuseMap, vTexCoords).rgb;
        diffuse = diffuseMapColor * cosTheta;
    }
    else
    {
        diffuse = uDiffuse * cosTheta;
    }

    vec3 specular = uSpecular * pow(cosPhi, uShininess);

    fragColor = vec4(uAmbient + diffuse + specular, 1.0);
}
