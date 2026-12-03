#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTextCoord;
layout (location = 3) in vec3 aNormals;

out vec2 textCoord;
out vec3 normals;
out vec3 fragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 vertexColor;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vertexColor = aColor;
    textCoord = aTextCoord;
    normals = aNormals;
    fragPos = vec3(model * vec4(aPos,1.0));
}