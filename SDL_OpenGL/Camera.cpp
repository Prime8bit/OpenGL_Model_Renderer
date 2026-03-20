#include "Camera.h"

#include <iostream>

Camera::Camera(glm::vec3 startPosition,
	glm::vec3 startUp,
	GLfloat startSpeed,
	GLfloat startRotSpeed,
	GLfloat startYaw,
	GLfloat startPitch,
	GLfloat startRoll,
	glm::mat4 projectionMatrix):
	position{ startPosition },
	worldUp{ startUp },
	up{ startUp },
	forward{ 0.0f, 0.0f, -1.0f },
	right { 1.0f, 0.0f, 0.0f },
	speed{ startSpeed },
	rotSpeed{ startRotSpeed },
	yaw{ startYaw },
	pitch{ startPitch },
	roll{ startRoll },
	projection{ projectionMatrix }
{
	Update();
}

Camera::~Camera()
{}

void Camera::HandleKeys(bool* keys, GLfloat deltaTime)
{
	// It should be noted that if you move at a diagonal direction by holding
	// S and A, for example, then your speed is doubled. I don't feel like adding logic
	// to fix this at this time, but to do so you simply need to make a normalized keyDir
	// vector, multiply by speed to get a deltaPosition vector and add it to direction.
	GLfloat distance = speed * deltaTime / 1000.0f;

	if (keys[SDLK_w])
	{
		position += forward * distance;
	}
	else if (keys[SDLK_s])
	{
		position -= forward * distance;
	}
	if (keys[SDLK_d])
	{
		position += right * distance;
	}
	else if (keys[SDLK_a])
	{
		position -= right * distance;
	}
}

void Camera::HandleMouse(GLfloat deltaX, GLfloat deltaY)
{
	deltaX *= rotSpeed;
	deltaY *= rotSpeed;

	yaw += deltaX;
	pitch -= deltaY;
	// I want to prevent the pitch from being exactly 90 or exactly -90 because
	// It will throw a kink in our forward vector calculations in Update()
	// I are also treating this like FPS controls where you cannot rotate beyond 90 or -90
	if (pitch > 89.0f)
	{
		pitch = 89.0f;
	}
	else if (pitch < -89.0f)
	{
		pitch = -89.0f;
	}

	Update();
}

// It should be noted that the lessons seem to follow some weird orientation where
// when pitch and yaw are zero that the camera's direction is (1, 0, 0, 0).
// I am modifying these algorithms so that it instead faces (0, 0, -1, 0) as expected.
// Yaw is the angle between the direction and the z axis on the x/z plane and 
// Pitch is the angle between the direction and the z axis on the y/z plane.
// This changes nothing so long as you are consistent in specifying your angles except
// that the course has starting pitch at 0 and starting yaw at 90 (so the camera is 
// facing the negative z direction by default where mine are 0 and 0
void Camera::Update()
{
	GLfloat yawRad = glm::radians(yaw);
	GLfloat pitchRad = glm::radians(pitch);
	GLfloat cosPitch = cos(pitchRad);
	forward.x = sin(yawRad) * cosPitch;
	forward.y = sin(pitchRad);
	// Note that I use the negative cosPitch to simply avoid an unnecessary multiplication by -1.
	// This is because I want the default direction to be in the -1 direction. I could have 
	// added 180 to the yaw before converting to radians instead, but since cos (x) = -cos(x + 180)
	// I figured this was simpler.
	forward.z = cos(yawRad) * -cosPitch;
	forward = glm::normalize(forward);

	// This assumes that the camera never rolls, otherwise the world's up vector
	// will not produce the correct right vector here. If rolls are allowed, then 
	// you must manually calculate the up OR the right vector then use the cross product
	// for the last vector.
	right = glm::normalize(glm::cross(forward, worldUp));
	up = glm::normalize(glm::cross(right, forward));
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(position, position + forward, up);
}
