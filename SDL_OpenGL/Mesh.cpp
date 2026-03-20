#include "Mesh.h"

Mesh::Mesh():
	vertexArrayObject{0},
	vertexBufferObject{0},
	indexBufferObject{0},
	numIndices{0},
	material{ 0.0f, 0.0f }
{}

Mesh::~Mesh()
{
	Clear();
}

void Mesh::CreateMesh(
	GLfloat* vertices,
	unsigned int* indices,
	unsigned int vertexCount,
	unsigned int indexCount)
{
	numIndices = indexCount;

	// index array
	glGenBuffers(1, &indexBufferObject);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBufferObject);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * numIndices, indices, GL_STATIC_DRAW);

	// vertex array
	glGenVertexArrays(1, &vertexArrayObject);
	glBindVertexArray(vertexArrayObject);

	// vertex buffer
	glGenBuffers(1, &vertexBufferObject);
	glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
	
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertexCount, vertices, GL_STATIC_DRAW);
	
	// TODO: The author of the videos puts the vertex data alongside the UV coordinates for each vertex.
	// This can be cumbersome if you want to specify even more data per vertex. I much prefer using
	// glBufferSubData to allow me to put UV data in its own array for easier debugging. This also 
	// scales better for each other unit of data that you want to specify for each vertex.
	// To do what the author wants, I need to modify the stride in glVertexAttribPointer accordingly

	// Set the vertex position data and enable it.
	// 1. the index of the first set of data
	// 2. the number of pieces of data per vertex.
	// 3. the type of data stored
	// 4. Do you want to normalize values before using
	// 5. Which set of data do you want to start with?
	// 6. Pointer to the data you wish to use, if 0 then the data currently bound to the VAO is used.
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vertices[0]) *  8, 0);
	// TODO: Some people prefer to enable attributes in the render function. I will need to find out why.
	glEnableVertexAttribArray(0);
	// Now set the vertex UV coordinate data and enable it also.
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(vertices[0]) * 8, (void*)(sizeof(vertices[0]) * 3));
	glEnableVertexAttribArray(1);
	// Now set the vertex normal data and enable it also.
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(vertices[0]) * 8, (void*)(sizeof(vertices[0]) * 5));
	glEnableVertexAttribArray(2);

	// Now unbind our VBO, VAO, and IBO in reverse order
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	// This must happen AFTER unbinding the vertexArrayObject because the element array
	// is part of the VAO state.
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

}

void Mesh::Render()
{
	// Do nothing if the VAO, EAB, or VBO are not bound
	if (vertexArrayObject == 0
		|| vertexBufferObject == 0
		|| indexBufferObject == 0)
	{
		return;
	}

	glBindVertexArray(vertexArrayObject);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBufferObject);
	glDrawElements(GL_TRIANGLES, numIndices, GL_UNSIGNED_INT, 0);

	// Clear the VAO at the end of each draw
	glBindVertexArray(0);
	// again, must happen after unbinding the vertex array object
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

}

void Mesh::Clear()
{
	if (vertexBufferObject != 0)
	{
		glDeleteBuffers(1, &vertexBufferObject);
		vertexBufferObject = 0;
	}

	if (vertexArrayObject != 0)
	{
		glDeleteVertexArrays(1, &vertexArrayObject);
		vertexArrayObject = 0;
	}

	if (indexBufferObject != 0)
	{
		glDeleteBuffers(1, &indexBufferObject);
		indexBufferObject = 0;
	}

	numIndices = 0;
}