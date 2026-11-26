#version 450

in vec2 vTexCoords;
in vec3 vPositionTS; 
in vec3 vLightPosTS;

uniform vec3 uAmbient;
uniform vec3 uDiffuse;
uniform vec3 uSpecular;
uniform float uShininess;

uniform bool uHasDiffuseMap;
uniform bool uHasSpecularMap;
uniform bool uHasShininessMap;
uniform bool uHasNormalMap;

layout(location = 0) out vec4 fragColor;

layout(binding = 1) uniform sampler2D uDiffuseMap;
layout(binding = 3) uniform sampler2D uSpecularMap;
layout(binding = 4) uniform sampler2D uShininessMap;
layout(binding = 5) uniform sampler2D uNormalMap;

void main()
{
   if(texture(uDiffuseMap, vTexCoords).a < 0.5)
        discard;
   
   vec3 N  = uHasNormalMap
        ? normalize( texture( uNormalMap, vTexCoords ).xyz * 2.0 - 1.0 ) // [0,1] -> [-1,1]
        : vec3( 0.0, 0.0, 1.0 );                  // normale du maillage en Tangent space
    vec3 L = normalize( vLightPosTS - vPositionTS ); // direction vers la lumière
    vec3 V = normalize( -vPositionTS );              // direction vers la caméra
   
    if (dot(N, V) < 0.0)
        N = -N;

    vec3 H = normalize(L + V);

    float cosTheta = max(dot(N, L), 0.0);
    float cosPhi = max(dot(N, H), 0.0);

    
    vec3 diffuse;
    if (uHasDiffuseMap)
    {
        diffuse = texture(uDiffuseMap, vTexCoords).rgb * cosTheta;
    }
    else
    {
        diffuse = uDiffuse * cosTheta;
    }

    float shininess;
    if (uHasShininessMap)
    {
        shininess = texture(uShininessMap, vTexCoords).x;
    }
    else
    {
        shininess = uShininess;
    }

    vec3 specular;
    if (uHasSpecularMap)
    {
        float specularValue = texture(uSpecularMap, vTexCoords).x;
        specular = vec3(specularValue) * uSpecular * pow(cosPhi, shininess);
    }
    else
    {
        specular = uSpecular * pow(cosPhi, shininess);
    }

    fragColor = vec4(uAmbient + diffuse + specular, 1);
}
