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


struct DirectionalLight
{
    float ambientIntensity;
    float lightIntensity;
    vec3 lightColor;
    vec3 lightDir;
};
uniform DirectionalLight directionalLight;

struct PointLight
{
    float ambientIntensity;
    float lightIntensity;
    vec3 lightColor;
    vec3 lightPos;
    float constant;
    float linear;
    float quadratic;
};

#define MAXIMUM_POINT_LIGHTS 4
uniform PointLight pointLights[MAXIMUM_POINT_LIGHTS];
uniform int pointLightsNumber = 0;

vec4 calculateDirectionalLight(DirectionalLight light, vec3 normals, vec3 viewDir);
vec4 calculatePointLight(PointLight light, vec3 normals, vec3 viewDir);

void main()
{
    vec3 resultNormals = normalize(normalMatrix * normals);
    vec3 viewDirection = normalize(cameraPos - fragPos);

    vec4 fragOutput = vec4(0.0);

    fragOutput += calculateDirectionalLight(directionalLight, resultNormals, viewDirection);

    for(int i = 0; i < pointLightsNumber; i++)
    {
        if(i >= MAXIMUM_POINT_LIGHTS) break;
        fragOutput += calculatePointLight(pointLights[i], resultNormals, viewDirection);
    }

     
    // vec3 reflectedLightDir = reflect(-normalize(light.lightDir), resultNormals);

    // vec4 baseColor = (mat.hasColor) ? vec4(mat.tintColor,1.0) : vec4(1.0, 1.0, 1.0, 1.0);

    // baseColor = (mat.hasImage) ? texture(mat.imageId, textCoord) * baseColor : baseColor;


    // vec4 ambientVec = baseColor * vec4(lightColor, 1) * light.ambientIntensity;

    // vec4 diffuseVec = baseColor * vec4(lightColor, 1.0) * max(dot(resultNormals, -normalize(light.lightDir)), 0.0);

    // vec3 specularStrength = mat.hasSpecularMap ? texture(mat.specularId, textCoord).rgb : vec3(1.0);
    // vec4 specularVec = pow(max(dot(reflectedLightDir, viewDir), 0.0), mat.specularPow) * vec4(lightColor * specularStrength, 1.0) * light.lightIntensity;

    // vec4 finalColor = ambientVec + diffuseVec + specularVec;

    // finalColor = (mat.hasEmissionTexture) ? finalColor + (texture(mat.emissionId, textCoord) * texture(mat.specularId, textCoord)) : finalColor;

    fragOutput = (mat.hasImage) ? fragOutput * texture(mat.imageId, textCoord) : fragOutput;
    fragOutput = (mat.hasColor) ? fragOutput * vec4(mat.tintColor,1.0) : fragOutput;

    fragOutput = (mat.hasEmissionTexture) ? fragOutput + (texture(mat.emissionId, textCoord) * texture(mat.specularId, textCoord)) : fragOutput;

    FragColor = fragOutput;


    // FragColor = finalColor;

}

vec4 calculateDirectionalLight(DirectionalLight light, vec3 normals, vec3 viewDir)
{
    vec4 ambientVec = vec4(light.lightColor, 1) * light.ambientIntensity;
    vec4 diffuseVec = vec4(light.lightColor, 1.0) * max(dot(normals, -normalize(light.lightDir)), 0.0);
    
    vec4 finalColor = (ambientVec + diffuseVec) * light.lightIntensity;

    return finalColor;
}

vec4 calculatePointLight(PointLight light, vec3 normals, vec3 viewDir)
{
    float lightDistance = length(light.lightPos - fragPos);
    float attenuation = (light.constant + light.linear * lightDistance + light.quadratic *  (lightDistance * lightDistance)); 
    float luminosity = 1.0/attenuation;

    vec3 lightDir = normalize(light.lightPos - fragPos);
    vec4 ambientVec = vec4(light.lightColor, 1.0) * light.ambientIntensity;
    vec4 diffuseVec = vec4(light.lightColor, 1.0) * max(dot(normals, lightDir), 0.0);

    vec3 reflectedLightDir = reflect(lightDir, normals);
    vec3 specularStrength = mat.hasSpecularMap ? texture(mat.specularId, textCoord).rgb : vec3(1.0);                                                     
    vec4 specularVec = pow(max(dot(reflectedLightDir, viewDir), 0.0), mat.specularPow) * vec4(light.lightColor * specularStrength, 1.0);
    
    vec4 finalColor = (ambientVec + diffuseVec + specularVec) * luminosity * light.lightIntensity;

    return finalColor;
}