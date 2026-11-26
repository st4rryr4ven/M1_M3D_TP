#version 450

layout( location = 0 ) in vec3 aVertexPosition;
layout( location = 1 ) in vec3 aVertexNormal;
layout( location = 2 ) in vec2 aTexCoords;
layout( location = 3 ) in vec3 aTangent;
layout( location = 4 ) in vec3 aBitangent;

uniform mat4 uMVPMatrix;
uniform mat4 uMVMatrix;
uniform mat4 uNormalMatrix;
uniform vec3 uLightPos; 

out vec2 vTexCoords;
out vec3 vPositionTS; // position du sommet en Tangent space
out vec3 vLightPosTS; // position de la lumière en Tangent space

void main()
{
	// La normale se transforme avec la "normal matrix".
	vec3 N = normalize( mat3( uNormalMatrix ) * aVertexNormal );

	vec3 T = mat3( uMVMatrix ) * aTangent;
	vec3 B = mat3( uMVMatrix ) * aBitangent;

	T = normalize( T - dot( T, N ) * N );

	float handedness = dot( cross( N, T ), B ) < 0.0 ? -1.0 : 1.0;
	B = handedness * cross( N, T );

	mat3 inv_TBN = transpose( mat3( T, B, N ) );

	vec3 positionVS = vec3( uMVMatrix * vec4( aVertexPosition, 1.0 ) );

	vPositionTS = inv_TBN * positionVS;
	vLightPosTS = inv_TBN * uLightPos;

	vTexCoords  = aTexCoords;
	gl_Position = uMVPMatrix * vec4( aVertexPosition, 1.0 );
}