#version 330

in vec3 fragTexCoords;

out vec4 color;

uniform samplerCube skyboxSampler;

void main() 
{
	color = texture(skyboxSampler, fragTexCoords);
}