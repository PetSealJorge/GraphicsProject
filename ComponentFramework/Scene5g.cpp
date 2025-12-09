#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene5g.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include "Texture.h"
#include "QMath.h"

Scene5g::Scene5g() :shader{ nullptr }, tessShader{ nullptr }, drawInWireMode { true }, texture{ nullptr }, sphere{ nullptr }, sphereMesh{ nullptr }, terrain{ nullptr }, terrainMesh{ nullptr },
terrainTexture{ nullptr }, heightMap{ nullptr } {
	Debug::Info("Created Scene3: ", __FILE__, __LINE__);
}

Scene5g::~Scene5g() {
	Debug::Info("Deleted Scene3: ", __FILE__, __LINE__);
}

bool Scene5g::OnCreate() {
	Debug::Info("Loading assets Scene3: ", __FILE__, __LINE__);

	sphere = new Body();
	sphere->OnCreate();
	sphere->scale = 2;
	sphere->orientation = QMath::angleAxisRotation(90, Vec3(0, 1, 0));
	sphere->pos.z = -5;
	
	sphereMesh = new Mesh("meshes/Sphere.obj");
	sphereMesh->OnCreate();

	GLint MaxPatchVertices = 0;
	glGetIntegerv(GL_MAX_PATCH_VERTICES, &MaxPatchVertices);
	printf("Max supported patch vertices %d\n", MaxPatchVertices);
	glPatchParameteri(GL_PATCH_VERTICES, 3);

	terrain = new Body();
	terrain->OnCreate();

	terrainMesh = new Mesh("meshes/Plane.obj");
	terrainMesh->OnCreate();

	//terrainTexture = new Texture();
	//terrainTexture->LoadImage("texture/8x8_checkered_board.png");
	terrainModelMatrix = MMath::translate(0, -3.5, -12) * MMath::rotate(-90, Vec3(1.0f, 0.0f, 0.0f)) * MMath::scale(4.0f, 4.0f, 4.0f);

	heightMap = new Texture();
	heightMap->LoadImage("textures/terrainHeight.png");
	
	normalMap = new Texture();
	normalMap->LoadImage("textures/terrainNormal.png");

	diffuseMap = new Texture();
	diffuseMap->LoadImage("textures/terrainDiffuse.png");

	shader = new Shader("shaders/refractionVert.glsl", "shaders/refractionFrag.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader borked" << "\n";
	}

	tessShader = new Shader("shaders/tessTexturePhongVert.glsl", "shaders/tessTexturePhongFrag.glsl", 
		"shaders/tessTexturePhongCtrl.glsl", "shaders/tessTexturePhongEval.glsl");
	if (tessShader->OnCreate() == false) {
		std::cout << "Shader borked" << "\n";
	}

	projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
	viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	viewMatrix.print("View matrix");
	modelMatrix.loadIdentity();
	lightPos = Vec3(10.0f, 0.0f, 0.0f);

	camera.OnCreate();
	return true;
}

void Scene5g::OnDestroy() {
	Debug::Info("Deleting assets Scene3: ", __FILE__, __LINE__);

	sphere->OnDestroy();
	delete sphere;

	sphereMesh->OnDestroy();
	delete sphereMesh;

	shader->OnDestroy();
	delete shader;

	terrain->OnDestroy();
	delete terrain;

	terrainMesh->OnDestroy();
	delete terrainMesh;

	//delete terrainTexture;

	delete heightMap;
	delete normalMap;
	delete diffuseMap;

	tessShader->OnDestroy();
	delete tessShader;
}

void Scene5g::HandleEvents(const SDL_Event& sdlEvent) {
	camera.HandelEvents(sdlEvent);
	switch (sdlEvent.type) {
	case SDL_KEYDOWN:
		switch (sdlEvent.key.keysym.scancode) {
		case SDL_SCANCODE_W:
			drawInWireMode = !drawInWireMode;
			break;
		case SDL_SCANCODE_E:
			tessLevelInner *= 2;
			tessLevelOuter *= 2;
			break;
		case SDL_SCANCODE_D:
			tessLevelInner /= 2;
			tessLevelOuter /= 2;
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

void Scene5g::Update(const float deltaTime) {
	static float totalTime = 0.0f;
	totalTime += deltaTime;
}

void Scene5g::Render() const {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	if (drawInWireMode) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}

	camera.RenderSkyBox();

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);

	// Switch on shader for the sub (sphere)
	glUseProgram(shader->GetProgram());

	//// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	//// Send Over the camera matrices
	glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera.GetProjectionMatrix());
	glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, camera.GetViewMatrix());
	glBindTexture(GL_TEXTURE_CUBE_MAP, camera.GetSkyBox()->GetTextureID());
	
	glUseProgram(tessShader->GetProgram());
	glUniformMatrix4fv(tessShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(tessShader->GetUniformID("viewMatrix"), 1, GL_FALSE, camera.GetViewMatrix());
	glUniformMatrix4fv(tessShader->GetUniformID("modelMatrix"), 1, GL_FALSE, terrainModelMatrix); 
	glUniform3fv(tessShader->GetUniformID("lightPos"), 1, lightPos);
	
	glActiveTexture(GL_TEXTURE0); 
	glBindTexture(GL_TEXTURE_2D, heightMap->getTextureID());

	glActiveTexture(GL_TEXTURE1); 
	glBindTexture(GL_TEXTURE_2D, normalMap->getTextureID());

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, diffuseMap->getTextureID());
	

	if (drawInWireMode) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}

	glUniform1f(tessShader->GetUniformID("tessLevelOuter"), tessLevelOuter);
	glUniform1f(tessShader->GetUniformID("tessLevelInner"), tessLevelInner);
	terrainMesh->Render(GL_PATCHES);

	// Unbind the cube map texture
	//glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	glBindTexture(GL_TEXTURE_2D, 0);
	glUseProgram(0);
}




