#include <iostream>
#include <vector>

#include <glm/gtc/type_ptr.hpp>

#include "Camera.h"
#include "ColorShader.h"
#include "DirectionalShadowShader.h"
#include "Entity.h"
#include "DirectionalLight.h"
#include "Material.h"
#include "OmniShadowShader.h"
#include "PointLight.h"
#include "SkyBox.h"
#include "SkyBoxShader.h"
#include "SpotLight.h"
#include "Window.h"

// TODO: the author of the course uses raw pointers everywhere
// look into changing them out for smart pointers

std::vector<Entity*> entityList;
DirectionalLight mainLight;
PointLight pointLights[PointLight::MAX_LIGHTS];
size_t pointLightCount;
SpotLight spotLights[SpotLight::MAX_LIGHTS];
size_t spotLightCount;

ColorShader colorShader;
DirectionalShadowShader directionalShadowShader;
OmniShadowShader omniShadowShader;
SkyBox skyBox;

bool moveRight = true;

void calcAverageNormals(
	unsigned int* indices,
	unsigned int indexCount,
	GLfloat* vertices,
	unsigned int vertexCount,
	unsigned int countPerVertex,
	unsigned int normalOffset
)
{
	for (int i = 0; i < indexCount; i += 3)
	{
		// get the three indexes for each triangle
		unsigned int index0 = indices[i] * countPerVertex;
		unsigned int index1 = indices[i + 1] * countPerVertex;
		unsigned int index2 = indices[i + 2] * countPerVertex;

		// Create two vectors. vec1 = point1 - point0; vec2 = point2 - point0;
		glm::vec3 triangleSide1{vertices[index1] - vertices[index0], vertices[index1 + 1] - vertices[index0 + 1], vertices[index1 + 2] - vertices[index0 + 2]};
		glm::vec3 triangleSide2{vertices[index2] - vertices[index0], vertices[index2 + 1] - vertices[index0 + 1], vertices[index2 + 2] - vertices[index0 + 2]};
		// Calculate the normal between these vectors
		glm::vec3 normal = glm::normalize(glm::cross(triangleSide1, triangleSide2));

		// Add the normal's data to the existing normal values, we will normalize this below. This
		// will make the normal at each vertex the average of the normals of each face it is connected to.
		index0 += normalOffset;
		index1 += normalOffset;
		index2 += normalOffset;

		vertices[index0] += normal.x;
		vertices[index0 + 1] += normal.y;
		vertices[index0 + 2] += normal.z;

		vertices[index1] += normal.x;
		vertices[index1 + 1] += normal.y;
		vertices[index1 + 2] += normal.z;

		vertices[index2] += normal.x;
		vertices[index2 + 1] += normal.y;
		vertices[index2 + 2] += normal.z;
	}

	// Normalize our new normals
	for (int i = 0; i < vertexCount / countPerVertex; i++)
	{
		unsigned int offset = i * countPerVertex + normalOffset;
		glm::vec3 normal{vertices[offset], vertices[offset + 1], vertices[offset + 2]};
		normal = glm::normalize(normal);
		vertices[offset] = normal.x;
		vertices[offset + 1] = normal.y;
		vertices[offset + 2] = normal.z;
	}
}

void CreateObjects()
{
	unsigned int pyramidIndices[] = {
		0, 1, 3, // Left face
		1, 2, 3, // Right face
		2, 0, 3, // Back face
		0, 2, 1 // Bottom face
	};

	// TODO: for the moment, uv coordinates and normal values are stored with the position data
	// This data is in the format x, y, z, u, v, norm.x, norm.y, norm.z. I plan to separate these later.
	// Once I start adding bone weights to vertices, it becomes unruly to include all the data together.
	GLfloat pyramidVerts[] = {
		-1.0f, -1.0f, -1.0f,	0.0f, 0.0f,		0.0f, 0.0f, 0.0f, // back bottom left
		0.0f, -1.0f, 1.0f,		0.5f, 0.0f,		0.0f, 0.0f, 0.0f, // front bottom center
		1.0f, -1.0f , -1.0f,	1.0f, 0.0f,		0.0f, 0.0f, 0.0f, // back bottom right
		0.0f, 1.0f, 0.0f,		0.5f, 1.0f,		0.0f, 0.0f, 0.0f  // top
	};

	unsigned int floorIndices[] =
	{
		0, 2, 1,
		1, 2, 3
	};

	GLfloat floorSize = 10.0f;
	GLfloat floorVerts[] = 
	{
		-floorSize, 0.0f, -floorSize,	0.0f, 0.0f,				0.0f, 1.0f, 0.0f, // back left
		floorSize, 0.0f, -floorSize,	floorSize, 0.0f,		0.0f, 1.0f, 0.0f, // back right
		-floorSize, 0.0f, floorSize,	0.0f, floorSize,		0.0f, 1.0f, 0.0f, // forward left
		floorSize, 0.0f, floorSize,		floorSize, floorSize,	0.0f, 1.0f, 0.0f, // forward right
	};

	calcAverageNormals(pyramidIndices, 12, pyramidVerts, 32, 8, 5);

	Entity* pyramidEntity = new Entity();
	pyramidEntity->CreateMesh(pyramidVerts, pyramidIndices, 32, 12, "Textures/grid.png");
	pyramidEntity->CreateMaterial(1.0f, 256.0f); //shiny - 1, 32; dull 0.3, 4
	// For this example, the mesh never translates/scales past its initial values.
	pyramidEntity->TranslateWorld(2.0f, 0.0f, -2.5f);
	pyramidEntity->ScaleWorld(0.4f, 0.4f, 0.4f);
	entityList.push_back(pyramidEntity);

	Entity* customEntity = new Entity();
	customEntity->Load("Models/rex.fbx");
	//customEntity->ScaleWorld(0.1f, 0.1f, 0.1f);
	customEntity->RotateXYZWorld(270.0f, 0.0f, 0.0f);
	// In blender the camera is looking down the y axis with the z axis pointing up
	// To move a blender model back and down a little, we use the following values.
	customEntity->TranslateWorld(0.0f, 4.0f, -1.02f);
	customEntity->CreateMaterial(1.0f, 256.0f);
	entityList.push_back(customEntity);

	Entity* floorEntity = new Entity();
	floorEntity->CreateMesh(floorVerts, floorIndices, 32, 6, "Textures/stone.jpg");
	floorEntity->CreateMaterial(1.0f, 32.0f); //shiny - 1, 32; dull 0.3, 4
	// For this example, the mesh never translates/scales past its initial values.
	floorEntity->TranslateWorld(0.0f, -1.0f, -floorSize / 2.0f);
	floorEntity->ScaleWorld(1.0f, 1.0f, 1.0f);
	entityList.push_back(floorEntity);
}

void CreateShaders()
{
	colorShader = ColorShader();
	colorShader.CreateFromFiles("Shaders/shaderVertex.glsl", "Shaders/shaderFragment.glsl");

	directionalShadowShader = DirectionalShadowShader();
	directionalShadowShader.CreateFromFiles("Shaders/directionalShadowVert.glsl", "Shaders/directionalShadowFrag.glsl");

	omniShadowShader = OmniShadowShader();
	omniShadowShader.CreateFromFiles("Shaders/omniShadowVert.glsl", "Shaders/omniShadowFrag.glsl", "Shaders/omniShadowGeom.glsl");
}

void RenderEntities(Shader& shader, bool shouldRenderMaterials)
{
	for (auto iter = entityList.begin(); iter != entityList.end(); iter++)
	{
		Entity* entity = *iter;

		shader.UseModel(entity->GetWorldTransform()); 
		if (shouldRenderMaterials)
		{
			//The color shader is the only class to use materials. I could do an expensive
			// cast of 'shader' but I'll just pass the shader I know it is instead.
			entity->UseMaterial(
				colorShader.GetDirectionalLightHandle()->uniformSpecularIntensity,
				colorShader.GetDirectionalLightHandle()->uniformShininess
			);
		}
		entity->Render(shouldRenderMaterials);
	}
}

void RenderDirectionalShadowMap()
{
	directionalShadowShader.UseShader();

	glViewport(0, 0, mainLight.GetShadowMap()->GetShadowWidth(), mainLight.GetShadowMap()->GetShadowHeight());

	mainLight.GetShadowMap()->Write();
	
	glClear(GL_DEPTH_BUFFER_BIT);

	glm::mat4 lightTransform = mainLight.CalculateLightTransform();
	directionalShadowShader.UseDirectionalLightTransform(&lightTransform);
	directionalShadowShader.Validate();

	RenderEntities(directionalShadowShader, false);

	// Bind the framebuffer back to the default frame buffer once I am done.
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void RenderOmniShadowMap(PointLight* light)
{	
	omniShadowShader.UseShader();

	glViewport(0, 0, light->GetShadowMap()->GetShadowWidth(), light->GetShadowMap()->GetShadowHeight());

	light->GetShadowMap()->Write();
	
	glClear(GL_DEPTH_BUFFER_BIT);

	omniShadowShader.UseOmniLightPos(light->GetPosition());
	omniShadowShader.UseOmniFarPlane(light->GetFarPlane());
	omniShadowShader.UseOmniLightMatrices(light->CalculateLightTransforms());

	omniShadowShader.Validate();
	RenderEntities(omniShadowShader, false);

	// Bind the framebuffer back to the default frame buffer once I am done.
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void RenderCamera(
	Camera* camera
)
{
	//Clear the color buffer to all grey
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	skyBox.DrawSkyBox(camera->GetViewMatrix(), camera->GetProjectionMatrix());

	// The viewport needs to be set back to the gl context resolution
	// after the shadow map has been rendered.
	colorShader.UseShader();

	colorShader.UseView(camera->GetViewMatrix());
	colorShader.UseProjection(camera->GetProjectionMatrix());
	colorShader.UseCameraPosition(camera->GetPosition());

	glm::mat4 lightTransform = mainLight.CalculateLightTransform();
	colorShader.UseDirectionalLight(&mainLight);
	// I start at texture unit 3 because unit 1 is used for diffuse textures
	// and unit 2 is used for the directional shadow map
	// Unit 0 is not used so if any point/spot lights are not used
	// they can still be safely set to GL_TEXTURE0 by default
	colorShader.UsePointLights(pointLights, pointLightCount, 3, 0);
	colorShader.UseSpotLights(spotLights, spotLightCount, 3 + pointLightCount, pointLightCount);
	colorShader.UseDirectionalLightTransform(&lightTransform);

	// TODO: It may be a good idea to use custom defines for my various textures so I am not
	// using magic numbers and have to try to remember which is which. i.e. #define SHADOW_TEXTURE_UNIT GL_TEXTURE_1
	// It can be hard to remember when you have a texture, normal map, ao map, transparency map, etc.
	mainLight.GetShadowMap()->Read(GL_TEXTURE2);
	colorShader.UseTexture(1);
	colorShader.UseDirectionalShadowMap(2);

	colorShader.Validate();
	RenderEntities(colorShader, true);
}

void Clean(Window* window)
{
	for (std::vector<Entity*>::iterator entityIter = entityList.begin(); entityIter != entityList.end(); entityIter++)
	{
		Entity* pEntity = *entityIter;
		delete pEntity;
	}

	window->Delete();
}

int main(int argc, char** argv)
{
	const float TO_RADIANS = 0.0174532924f; // 2pi/360
	const float rotationsPerFrame = 10.0f * TO_RADIANS;

	GLfloat deltaTimeMilli = 0.0f;
	Uint32 lastTicks = 0;
	Uint32 nowTicks = 0;

	Window window;
	int windowError = window.Initialize();

	if (windowError)
		return windowError;

	glm::mat4 projection = glm::perspective(glm::radians(60.0f), (GLfloat)window.GetBufferWidth() / (GLfloat)window.GetBufferHeight(), 0.1f, 100.0f);

	Camera camera{
		glm::vec3{0.0f, 0.0f, 0.0f},
		glm::vec3{0.0f, 1.0f, 0.0f},
		2.0f,
		0.25f,
		0.0f,
		0.0f,
		0.0f,
		projection };

	// I separated teh initialize function from the constructor because when I do the following line, it creates a temporary DirectionalLight
	// with a temporary shadowmap which it then copies to mainLight, then destructs. If I had initialize in the constructor, then it would
	// create the shadowmap, bind its framebuffer on the gpu, assign it to mainLight's shadowmap, then in the destructor, it would free the shadowmap
	// framebuffer from the GPU before it even gets used. This way, the shadowmap framebuffer is still 0 when the destructor of the temp
	// DirectionalLight is destructed, so the framebuffer isn't freed.
	mainLight = DirectionalLight{ 1.0f, 1.0f, 0.2f, 0.0f, 0.6f, ShadowMap::SHADOW_MAP_RESOLUTION, ShadowMap::SHADOW_MAP_RESOLUTION, glm::vec3{-2.0f, -2.0f, 4.0f}};
	mainLight.Initialize();
	pointLightCount = 0;
	spotLightCount = 0;

	pointLights[0] = PointLight{ 
		0.0f, 1.0f, 1.0f, 
		0.1f, 2.0f, 
		ShadowMap::SHADOW_MAP_RESOLUTION, ShadowMap::SHADOW_MAP_RESOLUTION,
		glm::vec3{4.0f, 3.0f, -1.0f}, 
		0.1f, 0.2f, 0.5f,
		0.01f, 100.0f
	};
	pointLights[0].Initialize();
	pointLightCount++;

	pointLights[1] = PointLight{
		1.0f, 0.0f, 1.0f, 
		0.1f, 2.0f, 
		ShadowMap::SHADOW_MAP_RESOLUTION, ShadowMap::SHADOW_MAP_RESOLUTION,
		glm::vec3{-2.0f, 3.0f, -1.0f}, 
		0.1f, 0.2f, 0.5f,
		0.01f, 100.0f 
	};
	pointLights[1].Initialize();
	pointLightCount++;

	spotLights[0] = SpotLight{
		1.0f, 1.0f, 1.0f,
		0.0f, 1.0f,
		ShadowMap::SHADOW_MAP_RESOLUTION, ShadowMap::SHADOW_MAP_RESOLUTION,
		glm::vec3{-5.0f, 6.0f, -3.0f},
		0.0f, 0.0f, 1.0f,
		0.01f, 100.0f,
		glm::vec3{4.0f, -4.0f, 0.0f},
		20.0f
	};
	spotLights[0].Initialize();
	// I'm disabling the spot light for now because it is annoying.
	//spotLightCount++;

	std::vector<std::string> skyBoxFaces
	{
		"Textures/cupertin-lake_rt.png",
		"Textures/cupertin-lake_lf.png",
		"Textures/cupertin-lake_up.png",
		"Textures/cupertin-lake_dn.png",
		"Textures/cupertin-lake_bk.png",
		"Textures/cupertin-lake_ft.png"
	};

	skyBox = SkyBox{skyBoxFaces};

	CreateObjects();
	CreateShaders();

	while (window.GetIsRunning())
	{
		nowTicks = SDL_GetTicks();
		// I am not sure why sdl does it this way but it keeps a counter that it increments at regular intervals
		// To get the elapsed time between counts you need to divide that by the counter frequency
		// This provides you with the elapsed time in seconds.
		deltaTimeMilli = nowTicks - lastTicks;
		lastTicks = nowTicks;

		window.PollEvents();
		bool* keyState = window.GetKeys();
		camera.HandleKeys(keyState, deltaTimeMilli);
		camera.HandleMouse((GLfloat)window.GetMouseDeltaX(), (GLfloat)window.GetMouseDeltaY());

		if (keyState[SDLK_1])
		{
			spotLightCount = 1;
		}
		else
		{
			spotLightCount = 0;
		}

		entityList[1]->RotateXYZWorld(0.0f, 0.0f, .005f * deltaTimeMilli);

		RenderDirectionalShadowMap();
		
		for (size_t i = 0; i < pointLightCount; i++)
		{
			RenderOmniShadowMap(&pointLights[i]);
		}

		for (size_t i = 0; i < spotLightCount; i++)
		{
			RenderOmniShadowMap(&spotLights[i]);
		}

		glViewport(0, 0, window.GetWidth(), window.GetHeight());

		RenderCamera(&camera);
		 
		glUseProgram(0);
		window.DelayForFramerate(deltaTimeMilli);
		window.SwapBuffers();
	}

	Clean(&window);

	return 0;
}