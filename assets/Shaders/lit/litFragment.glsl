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
uniform vec3 cameraPos;
uniform mat3 normalMatrix = mat3(1.0);;

uniform mat4 model;
uniform mat4 view;

void main()
{
    vec3 resultNormals = normalize(normalMatrix * normals);
    vec3 lightDir = normalize(lightPos - fragPos);
    vec3 viewDir = normalize(cameraPos - fragPos);
    vec3 reflectedLightDir = reflect(-lightDir, resultNormals);
    float ambient = 0.3;

    vec4 baseColor = (hasColor) ? vec4(tintColor,1.0) : vec4(1.0, 1.0, 1.0, 1.0);

    baseColor = (hasImage) ? texture(textureId, textCoord) * baseColor : baseColor;

    vec4 ambientVec = baseColor * ambient;

    vec4 diffuseVec = baseColor * vec4(lightColor, 1.0) * max(dot(resultNormals, lightDir), 0.0);

    vec4 specularVec = pow(max(dot(reflectedLightDir, viewDir), 0.0), 60.0) * vec4(lightColor, 1.0);

    vec4 finalColor = ambientVec + diffuseVec + specularVec;


    FragColor = finalColor;

}