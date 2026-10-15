#version 450

layout(location=0) out vec4 fragColor;
in vec4 aVertexColorOut;

void main() {
    fragColor = vec4(aVertexColorOut);
}
