#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene3g.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include "Texture.h"
#include "QMath.h"

Scene3g::Scene3g() :shader{ nullptr }, drawInWireMode{ false }, texture{ nullptr }, sphere{ nullptr }, sphereMesh{ nullptr } {
	Debug::Info("Created Scene3: ", __FILE__, __LINE__);
}

Scene3g::~Scene3g() {
	Debug::Info("Deleted Scene3: ", __FILE__, __LINE__);
}

bool Scene3g::OnCreate() {
	Debug::Info("Loading assets Scene3: ", __FILE__, __LINE__);

	sphere = new Body();
	sphere->OnCreate();
	sphere->scale = 2;
	sphere->orientation = QMath::angleAxisRotation(90, Vec3(0, 1, 0));
	sphere->pos.z = -5;

	sphereMesh = new Mesh("meshes/Sphere.obj");
	sphereMesh->OnCreate();
	
	shader = new Shader("shaders/refractionVert.glsl", "shaders/refractionFrag.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader borked" << "\n";
	}

	lightPos = Vec3(10.0f, 0.0f, 0.0f);
	camera.OnCreate();
	return true;
}

void Scene3g::OnDestroy() {
	Debug::Info("Deleting assets Scene3: ", __FILE__, __LINE__);

	sphere->OnDestroy();
	delete sphere;

	sphereMesh->OnDestroy();
	delete sphereMesh;

	shader->OnDestroy();
	delete shader;
}

void Scene3g::HandleEvents(const SDL_Event& sdlEvent) {
	camera.HandelEvents(sdlEvent);
	switch (sdlEvent.type) {
	case SDL_KEYDOWN:
		switch (sdlEvent.key.keysym.scancode) {
		case SDL_SCANCODE_W:
			drawInWireMode = !drawInWireMode;
			break;
		}
		break;

	case SDL_MOUSEMOTION:
		break;

	case SDL_MOUSEBUTTONDOWN:
		break;

	case SDL_MOUSEBUTTONUP:
		break;

	default:
		break;
	}
}

void Scene3g::Update(const float deltaTime) {
	static float totalTime = 0.0f;
	totalTime += deltaTime;
}

void Scene3g::Render() const {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	camera.RenderSkyBox();
	
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);

	//glBindTexture(GL_TEXTURE_CUBE_MAP, camera.getSkyBox()->getTextureID);

	//glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

	//glBindTexture(GL_TEXTURE_2D, 0);
	

	// Switch on shader for the sub (sphere)
	glUseProgram(shader->GetProgram());

	// Send Over the camera matrices
	glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera.GetProjectionMatrix());
	glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, camera.GetViewMatrix());

	//Render the sub (sphere)
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());

	// We need to bind a texture at some point
	// Use the skybox texture to paint the sub
	glBindTexture(GL_TEXTURE_CUBE_MAP, camera.GetSkyBox()->GetTextureID());

	sphereMesh->Render(GL_TRIANGLES);

	// Unbind the cube map texture
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

	glUseProgram(0);
}




