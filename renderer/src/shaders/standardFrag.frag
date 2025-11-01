#version 330

out vec4 outputColor;
uniform vec4 colorVec;

void main()
{
    outputColor = colorVec;
   // outputColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
}
