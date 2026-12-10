#version 430 core
out vec4 FragColor;

struct Material
{
    bool hasImage;
    bool hasColor;
    vec3 tintColor;
    sampler2D imageId;
};

uniform Material mat;

in vec2 textCoord;


void main()
{
    vec3 baseColor = (mat.hasColor) ? mat.tintColor : vec3(1.0, 1.0, 1.0);

    if(mat.hasImage)
    {
        FragColor = texture(mat.imageId, textCoord) * vec4(baseColor, 1.0);
    }
    else
    {
        FragColor = vec4(baseColor, 1.0);
    }
}