#version 330
layout(location = 0) in vec4 position;

uniform vec4 translationVec;

void main()
{
    gl_Position = position + translationVec;
}
