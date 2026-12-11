#version 430 core
out vec4 FragColor;

struct Material
{
    bool hasImage;
    bool hasColor;
    bool hasSpecularMap;
    bool hasEmissionTexture;
    vec3 tintColor;
    sampler2D imageId;
    sampler2D specularId;
    sampler2D emissionId;
    float specularPow;
};

struct Light
{
    float ambientIntensity;
    float lightIntensity;
};

uniform Light light;

in vec2 textCoord;
in vec3 normals;
in vec3 fragPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 cameraPos;
uniform mat3 normalMatrix = mat3(1.0);

uniform Material mat;

uniform mat4 model;
uniform mat4 view;

void main()
{
    vec3 resultNormals = normalize(normalMatrix * normals);
    vec3 lightDir = normalize(lightPos - fragPos);
    vec3 viewDir = normalize(cameraPos - fragPos);
    vec3 reflectedLightDir = reflect(-lightDir, resultNormals);

    vec4 baseColor = (mat.hasColor) ? vec4(mat.tintColor,1.0) : vec4(1.0, 1.0, 1.0, 1.0);

    baseColor = (mat.hasImage) ? texture(mat.imageId, textCoord) * baseColor : baseColor;


    vec4 ambientVec = baseColor * vec4(lightColor, 1) * light.ambientIntensity;

    vec4 diffuseVec = baseColor * vec4(lightColor, 1.0) * max(dot(resultNormals, lightDir), 0.0);

    vec3 specularStrength = mat.hasSpecularMap ? texture(mat.specularId, textCoord).rgb : vec3(1.0);
    vec4 specularVec = pow(max(dot(reflectedLightDir, viewDir), 0.0), mat.specularPow) * vec4(lightColor * specularStrength, 1.0) * light.lightIntensity;

    vec4 finalColor = ambientVec + diffuseVec + specularVec;

    finalColor = (mat.hasEmissionTexture) ? finalColor + (texture(mat.emissionId, textCoord) * texture(mat.specularId, textCoord)) : finalColor;

    FragColor = finalColor;

}