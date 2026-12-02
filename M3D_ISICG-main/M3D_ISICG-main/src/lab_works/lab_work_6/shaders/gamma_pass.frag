#version 450

layout( location = 0 ) out vec4 color;

layout( binding = 0 ) uniform sampler2D lightedImage;


void main()
{
    ivec2 coord = ivec2(gl_FragCoord.xy);
    vec3  dataLightedImage  = texelFetch( lightedImage, coord, 0 ).xyz;
    float gamma = 2.2;
    color.r = pow(dataLightedImage.r, 1.0/gamma);
    color.g = pow(dataLightedImage.g, 1.0/gamma);
    color.b = pow(dataLightedImage.b, 1.0/gamma);
    color.a = 1.0;
}