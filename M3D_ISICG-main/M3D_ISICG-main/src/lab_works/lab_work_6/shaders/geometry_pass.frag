#version 450

in vec2 vTexCoords;
in vec3 vPositionVS; 
in mat3 vTBN;

uniform vec3 uAmbient;
uniform vec3 uDiffuse;
uniform vec3 uSpecular;
uniform float uShininess;

uniform bool uHasDiffuseMap;
uniform bool uHasSpecularMap;
uniform bool uHasShininessMap;
uniform bool uHasNormalMap;
uniform bool uHasAmbientMap;

layout(binding = 1) uniform sampler2D uDiffuseMap;
layout(binding = 2) uniform sampler2D uAmbientMap;
layout(binding = 3) uniform sampler2D uSpecularMap;
layout(binding = 4) uniform sampler2D uShininessMap;
layout(binding = 5) uniform sampler2D uNormalMap;

layout( location = 0 ) out vec4 outPosition;
layout( location = 1 ) out vec4 outNormal;
layout( location = 2 ) out vec4 outAmbient;
layout( location = 3 ) out vec4 outDiffuse;
layout( location = 4 ) out vec4 outSpecular; 


void main()
{
   if(uHasDiffuseMap && texture(uDiffuseMap, vTexCoords).a < 0.5)
        discard;
   
    vec3 N  = vec3( 0.0, 0.0, 1.0 );   

    if ( uHasNormalMap )
		N = texture( uNormalMap, vTexCoords ).xyz * 2.0 - 1.0;
	N = normalize( vTBN * N );

	vec3 V = normalize( -vPositionVS ); 
	if ( dot( vTBN[ 2 ], V ) < 0.0 )
		N = -N;
    

    vec3 diffuse;
    if (uHasDiffuseMap)
    {
        //diffuse = texture(uDiffuseMap, vTexCoords).rgb;
        //pour corriger gamma :
        diffuse = pow( texture( uDiffuseMap, vTexCoords ).rgb, vec3( 2.2 ) );
    }
    else
    {
        diffuse = uDiffuse;
    }

    vec3 ambient;
    if (uHasAmbientMap)
    {
        //ambient = texture(uAmbientMap, vTexCoords).rgb;
        ambient = pow( texture( uAmbientMap, vTexCoords ).rgb, vec3( 2.2 ) );
    }
    else
    {
        ambient = uAmbient;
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
        specular = uSpecular * texture(uSpecularMap, vTexCoords).x;
    }
    else
    {
        specular = uSpecular;
    }

    // Ecriture dans le G-Buffer
    outPosition = vec4( vPositionVS, 1.0 );
	outNormal	= vec4( N, 1.0 );
	outAmbient	= vec4( ambient, 1.0 );
	outDiffuse	= vec4( diffuse, 1.0 );
	outSpecular = vec4( specular, shininess );
}
