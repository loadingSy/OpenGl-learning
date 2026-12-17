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

struct SpotLight
{
    float ambientIntensity;
    float lightIntensity;
    vec3 lightColor;
    vec3 lightPos;
    vec3 lightDir;
    float innerAngle;
    float outerAngle;
};

#define MAXIMUM_SPOT_LIGHTS 4
uniform SpotLight spotLights[MAXIMUM_SPOT_LIGHTS];
uniform int spotLightsNumber = 0;

vec4 calculateDirectionalLight(DirectionalLight light, vec3 normals, vec3 viewDir);
vec4 calculatePointLight(PointLight light, vec3 normals, vec3 viewDir);
vec4 calculateSpotLight(SpotLight light, vec3 normals, vec3 viewDir);
vec3 calculateSpecular(vec3 lightDir, vec3 normals, vec3 viewDir, vec3 lightColor);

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
    for(int i = 0; i < spotLightsNumber; i++)
    {
        if(i >= MAXIMUM_SPOT_LIGHTS) break;
        fragOutput += calculateSpotLight(spotLights[i], resultNormals, viewDirection);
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
    vec3 lightDir = normalize(-light.lightDir);
    vec3 ambientVec = light.lightColor * light.ambientIntensity;
    vec3 diffuseVec = light.lightColor * max(dot(normals, lightDir), 0.0);
    vec3 specularVec = calculateSpecular(lightDir, normals, viewDir, light.lightColor);

    return vec4((ambientVec + diffuseVec + specularVec) * light.lightIntensity, 1.0);
}

vec4 calculatePointLight(PointLight light, vec3 normals, vec3 viewDir)
{
    float lightDistance = length(light.lightPos - fragPos);
    float attenuation = (light.constant + light.linear * lightDistance + light.quadratic *  (lightDistance * lightDistance)); 
    float luminosity = 1.0/attenuation;

    vec3 lightDir = normalize(light.lightPos - fragPos);
    vec3 ambientVec = light.lightColor * light.ambientIntensity;
    vec3 diffuseVec = light.lightColor * max(dot(normals, lightDir), 0.0);
    vec3 specularVec = calculateSpecular(lightDir, normals, viewDir, light.lightColor);
    
    return vec4((ambientVec + diffuseVec + specularVec) * luminosity * light.lightIntensity, 1.0);
}

vec4 calculateSpotLight(SpotLight light, vec3 normals, vec3 viewDir)
{
    vec3 lightDir = normalize(light.lightPos - fragPos);
    float angleBetween = dot(-light.lightDir, lightDir);
    float coneIntensity = 0.0;
    if(angleBetween > light.innerAngle)
    {
        coneIntensity = 1.0;
    }
    else if(angleBetween > light.outerAngle)
    {
        float epsilon = max(light.innerAngle - light.outerAngle, 0.0001);
        coneIntensity = clamp((angleBetween - light.outerAngle) / epsilon, 0.0, 1.0);
    }

    vec3 ambientVec = light.lightColor * light.ambientIntensity;
    vec3 diffuseVec = light.lightColor * max(dot(normals, lightDir), 0.0);
    vec3 specularVec = calculateSpecular(lightDir, normals, viewDir, light.lightColor);
    vec3 finalColor = (ambientVec + diffuseVec + specularVec) * coneIntensity * light.lightIntensity;
    return vec4(finalColor, 1.0);
}

vec3 calculateSpecular(vec3 lightDir, vec3 normals, vec3 viewDir, vec3 lightColor)
{
    vec3 specularStrength = mat.hasSpecularMap
        ? texture(mat.specularId, textCoord).rgb
        : vec3(1.0);
    vec3 reflectedLightDir = reflect(-lightDir, normals);
    float specularAmount = pow(max(dot(reflectedLightDir, viewDir), 0.0), mat.specularPow);
    return lightColor * specularStrength * specularAmount;
}