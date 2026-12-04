#version 430 core
out vec4 FragColor;

in vec2 textCoord;
uniform sampler2D textureId;
uniform bool hasImage;
uniform bool hasColor;
uniform vec3 tintColor;


void main()
{
    vec3 baseColor = (hasColor) ? tintColor : vec3(1.0, 1.0, 1.0);

    if(hasImage)
    {
        FragColor = texture(textureId, textCoord) * vec4(baseColor, 1.0);
    }
    else
    {
        FragColor = vec4(baseColor, 1.0);
    }
}