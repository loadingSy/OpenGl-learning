#version 430 core
out vec4 FragColor;

in vec3 vertexColor;
in vec2 textCoord;
in vec3 normals;
in vec3 fragPos;
uniform sampler2D textureId;
uniform bool hasImage;

uniform vec3 lightColor;
uniform vec3 lightPos;

void main()
{
    float ambientStrength = 0.2;
    
    vec3 norm = normalize(normals);
    vec3 lightDir = normalize(lightPos - fragPos);  
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    vec3 result = (ambientStrength + diffuse) * vertexColor;
    if(hasImage)
    {
        FragColor = texture(textureId, textCoord) * vec4(result, 1);
    }
    else
    {
        FragColor = vec4(result, 1);
    }
}