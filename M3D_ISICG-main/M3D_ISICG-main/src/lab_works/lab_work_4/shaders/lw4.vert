#version 450

layout( location = 0 ) in vec3 aVertexPosition;
layout( location = 1 ) in vec3 aVertexNormal;

uniform mat4 uMVPMatrix;
uniform mat4 uMVMatrix;
uniform mat4 uNormalMatrix;

out vec3 vNormal;   
out vec3 vPosition; 

void main()
{
    vNormal     = mat3( uNormalMatrix ) * aVertexNormal;
    vPosition   = vec3( uMVMatrix * vec4( aVertexPosition, 1.f ) );
    gl_Position = uMVPMatrix * vec4( aVertexPosition, 1.f );
}