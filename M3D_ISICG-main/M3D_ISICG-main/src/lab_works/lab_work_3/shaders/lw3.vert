#version 450

layout (location = 0) in vec3 aVertexPosition;
layout( location = 1 ) in vec3 aVertexColorIn;

out vec4 aVertexColorOut;

uniform mat4 uModelMatrix;

uniform mat4 uViewMatrix;

uniform mat4 uProjectionMatrix;

void main() {
    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * vec4(aVertexPosition, 1.f);
    aVertexColorOut = vec4( aVertexColorIn, 1.0 );
}
