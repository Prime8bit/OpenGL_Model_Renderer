#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <SDL.h>

class Camera
{
public:
	Camera(glm::vec3 startPosition,
		glm::vec3 startUp,
		GLfloat startSpeed,
		GLfloat startRotSpeed,
		GLfloat startYaw,
		GLfloat startPitch,
		GLfloat startRoll,
		glm::mat4 projectionMatrix);
	~Camera();

	void HandleKeys(bool* keys, GLfloat deltaTime);
	void HandleMouse(GLfloat deltaX, GLfloat deltaY);

	glm::mat4 GetViewMatrix();
	glm::mat4 GetProjectionMatrix() { return projection; }

	glm::vec3 GetPosition() { return position; }


private:
	glm::vec3 position;
	// In OpenGL, the center of the screen is point (0,0,0) in camera space with the
	// x axis pointing right, the y axis pointing up, and the viewer looking in the negative z axis direction.
	glm::vec3 forward, up, right;
	glm::vec3 worldUp;

	GLfloat pitch, yaw, roll;

	GLfloat speed, rotSpeed;

	glm::mat4 projection;

	void Update();
};

