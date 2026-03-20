#version 330

layout(location = 0) in vec3 pos;

out vec3 fragTexCoords;

// It is likely that the model matrix will always be the identity matrix
// but including this does make it possible to pout the model matrix in the shader
// base class. I consider this one wasted matrix of waste worth that.
uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;

void main() 
{
	// The texture coordinates are for a texture cube and the mesh is a 1x1x1 cube
	// therefore the texture coordinates are always equal to the mesh coordinates
	// for this skybox shader.
	fragTexCoords = pos;
	gl_Position = projection * view * model * vec4(pos, 1.0);
}