#version 450

in vec3 vNormal;
in vec3 vPosition;

uniform vec3 uAmbient;
uniform vec3 uDiffuse;
uniform vec3  uSpecular;
uniform float uShininess;
uniform vec3  uLightPos;

layout( location = 0 ) out vec4 fragColor;

void main()
{
    vec3 N = normalize( vNormal );
    vec3 L = normalize( uLightPos - vPosition );
	vec3 V = normalize( -vPosition );

	if ( dot( N, V ) < 0.f )
        N = -N;

	vec3 H = normalize( L + V );

    float cosTheta = max( dot( N, L ), 0.f );
    float cosPhi   = max( dot( N, H ), 0.f );

    vec3 diffuse  = uDiffuse * cosTheta;
    vec3 specular = uSpecular * pow( cosPhi, uShininess );

    fragColor = vec4( uAmbient + diffuse + specular, 1.f );
}
