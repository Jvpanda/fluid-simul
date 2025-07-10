#version 330

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 color;

smooth out vec4 theColor;

uniform mat4 cameraToClipMatrix;
uniform mat4 modelToCameraMatrix;

/*Something to remember is that because the left matrix gets squashed into a vector
    That ultimately these matrices are becoming vector positions still
    All we are doing is adjusting the xyz all at the same time rather than
    doing one at a time
    */
void main()
{
	vec4 cameraPos = modelToCameraMatrix * position;
	gl_Position = cameraToClipMatrix * cameraPos;
	theColor = color;
}
