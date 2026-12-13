#Vertex Shader
#version 430 core
layout(location = 0) in vec3 aPos;
out vec4 pos;
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
void main()
{
    gl_Position = Projection * View * Model * vec4(aPos, 1.0);
    pos = gl_Position;
}
#Fragment Shader
#version 430 core
out vec4 fragColor;
in vec4 pos;

void main()
{
    fragColor = vec4(0.04, 0.28, 0.26, 1.0);
}
