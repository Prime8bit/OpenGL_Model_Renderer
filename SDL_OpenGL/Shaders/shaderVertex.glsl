#version 330

// When the vertex buffer object is initialized, numerous calls can be made to glVertexAttribPointer which
// define various attributes within the buffer. Layout will extract th attribute from the given attribute number
// and put the data in the variable that follows.
layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 tex;
layout(location = 2) in vec3 norm;

out vec3 fragPos;
out vec2 fragTex;
out vec3 fragNormal;
out vec4 fragDirectionalLightSpacePos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 directionalLightTransform;

void main()
{
	gl_Position = projection * view * model * vec4(pos, 1.0);

	// When it comes to computing shading, all vertices, normals, cameras, and lights need
	// to be in the same coordinate space. As long as I compute the correct gl_Position for each
	// vertex and use the same space for calulating lighting, the GPU can figure out
	// the calculations in between to ensure the final result is what you expect.
	// The author uses world space, probably because it reduces the number of matrix multiplications
	// that would be necessary if you included the view transformation matrix, but it does
	// require that the position of the camera be sent to the fragment shader.
	// Some people prefer to use camera space so this can be omitted because the camera direction
	// is normal(-fragPos), but this means you will need to do an extra matrix multiply on each
	// vertex. The GPU is fast at doing lots of matrix multiplies in parallel and transferring data
	// is slow. I wonder which is faster.
	fragPos = (model * vec4(pos, 1.0)).xyz;

	// Translation doesn't affect normals so we crop it out with the mat3 call
	// Rotation does affect normals just like it affects vertex positions so you just do rotation * normal
	// Uniform scales don't affect normals, but non-uniform scales do (scales where at least
	// one direction does not equal the others). There is a mathematical proof for why transpose(inverse(model))
	// produces the correct change of a non-uniform scale on the normal, but it is too long
	// for comments. Just know that given a model matrix, the transpose(inverse(model)) handles
	// the case where there is a non-uniform scale affecting the normals.
	// I don't think my college course covered non-uniform scaling
	fragNormal = mat3(transpose(inverse(model))) * norm;
	
	// Texture coordinates are only used by the fragment shader but are passed in with the other
	// vertex data. Forward them along.
	fragTex = tex;

	// To compute shadows, I will need the position of each vertex in light coordinates
	// This is calculated here.
	fragDirectionalLightSpacePos = directionalLightTransform * model * vec4(pos, 1.0);
}
