#version 450

layout( location = 0 ) in vec2 aVertexPosition;
layout( location = 1 ) in vec4 aVertexColorIn;

out vec4 aVertexColorOut;

uniform float uTranslationX;

void main()
{
	gl_Position = vec4( aVertexPosition.x + uTranslationX, aVertexPosition.y, 0.f, 1.f );
	aVertexColorOut = aVertexColorIn;
}
