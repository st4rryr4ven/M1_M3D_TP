#version 450

// Couleur finale du pixel
layout( location = 0 ) out vec4 color;

// Textures du G-Buffer
layout( binding = 0 ) uniform sampler2D uPositionMap;
layout( binding = 1 ) uniform sampler2D uNormalMap;
layout( binding = 2 ) uniform sampler2D uAmbientMap;
layout( binding = 3 ) uniform sampler2D uDiffuseMap;
layout( binding = 4 ) uniform sampler2D uSpecularMap; // xyz : spéculaire, w : shininess

// Lumière, en View space
uniform vec3 uLightPos;

void main()
{
   
    ivec2 coord = ivec2(gl_FragCoord.xy);

    vec3  dataPosition              = texelFetch( uPositionMap, coord, 0 ).xyz;
    vec3  dataNormal                = texelFetch( uNormalMap, coord, 0 ).xyz;
    vec3  dataAmbient               = texelFetch( uAmbientMap, coord, 0 ).rgb;
    vec3  dataDiffuse               = texelFetch( uDiffuseMap, coord, 0 ).rgb;
    vec4  dataSpecular              = texelFetch( uSpecularMap, coord, 0 );
    vec3  dataSpecularColor         = dataSpecular.rgb;
    float dataSpecularShininess     = dataSpecular.w;

    
    vec3 L = normalize( uLightPos - dataPosition ); // direction vers la lumière
    vec3 V = normalize( -dataPosition );              // direction vers la caméra
    vec3 H = normalize(L + V);

    float cosTheta = max( dot( dataNormal, L ), 0.0 );
    float cosPhi   = max( dot( dataNormal, H ), 0.0 );

    vec3 diffuse = dataDiffuse * cosTheta;
    vec3 specular = vec3(0.0);
    if(cosTheta > 0.0){
        specular = dataSpecularColor * pow( cosPhi, dataSpecularShininess );
    }

    color = vec4(0.1 *dataAmbient + diffuse + specular, 1.0);

}