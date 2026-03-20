#version 330

in vec4 fragPos;

uniform vec3 lightPos;
uniform float farPlane;

void main() 
{
	// I want the distance between the fragment ant the light normalized
	// to a value of 0-1 so I divide the length by the farPlane distance;
	gl_FragDepth = length(fragPos.xyz - lightPos) / farPlane;
}