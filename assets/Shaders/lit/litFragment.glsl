#version 430 core
out vec4 FragColor;

in vec2 textCoord;
in vec3 normals;
in vec3 fragPos;

uniform sampler2D textureId;
uniform bool hasImage;
uniform bool hasColor;
uniform vec3 tintColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform mat3 normalMatrix = mat3(1.0);;


void main()
{
    vec3 resultNormals = normalMatrix * normals;
    float ambient = 0.3;

    vec4 baseColor = (hasColor) ? vec4(tintColor,1.0) : vec4(1.0, 1.0, 1.0, 1.0);

    baseColor = (hasImage) ? texture(textureId, textCoord) * baseColor : baseColor;


    vec3 norm = normalize(resultNormals);
    vec3 lightDir = normalize(lightPos - fragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    baseColor = vec4((ambient + diffuse) , 1.0) * baseColor;


    FragColor = baseColor;

}