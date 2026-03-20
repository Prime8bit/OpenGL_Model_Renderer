#version 330

// First is an input in a geometry shader that defines the expected type of data
// this can be points, lines, tris, etc. In this case it is triangles.
layout (triangles) in;
// Second, the output type is defined
// The max vertices is 18 because for each triangle input, it must be converted
// to "camera space" for each of the six sides of the shadow map cube. Now there
// are six triangles, which each have 3 vertices for a total of 18 vertices.
layout (triangle_strip, max_vertices=18) out;

// Each side of the cube map has its own transformation matrix.
// This contains view * model for each light coordinate space
uniform mat4 lightTransformMatrices[6];

out vec4 fragPos;

void main() 
{
	// Each triangle must be evaluated by each face of the cube map.
	for (int face = 0; face < 6; face ++)
	{
		// Defines which of the six textures is used for shadow map output.
		gl_Layer = face;

		// iterate through each vertex in the triangle
		for (int i = 0; i < 3; i ++)
		{
			// I am not sure why, but inputs to a geometry shader seem to require 
			// a gl_ prefix when used. In this case to reference "in" above I must use "gl_in"
			fragPos = gl_in[i].gl_Position;
			// Update the position with the light transform. gl_Position is used by EmitVertex();
			gl_Position = lightTransformMatrices[face] * fragPos;
			// Emits a vertex with the gl_Position position to the gl_Layer shadowMap.
			EmitVertex();
		}

		// After emitting all vertices for an output triangle strip, 
		// I end the strip by calling EndPrimitive().
		EndPrimitive();
	}
}