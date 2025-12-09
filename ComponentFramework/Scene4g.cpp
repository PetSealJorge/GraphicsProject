#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene4g.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include "Texture.h"
#include "QMath.h"

Scene4g::Scene4g() :shader{ nullptr }, tessShader{ nullptr }, drawInWireMode { true }, texture{ nullptr }, sphere{ nullptr }, sphereMesh{ nullptr }, terrain{ nullptr }, terrainMesh{ nullptr },
terrainTexture{ nullptr }, mapTexture{ nullptr } {
	Debug::Info("Created Scene3: ", __FILE__, __LINE__);
}

Scene4g::~Scene4g() {
	Debug::Info("Deleted Scene3: ", __FILE__, __LINE__);
}

bool Scene4g::OnCreate() {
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
	terrainModelMatrix = MMath::translate(0, 0, -5) * MMath::rotate(90, Vec3(1.0f, 0.0f, 0.0f)) * MMath::scale(0.5f, 0.5f, 0.5f);

	mapTexture = new Texture();
	mapTexture->LoadImage("textures/terrainHeight.jpg");

    diffuseMap = new Texture();
	diffuseMap->LoadImage("textures/terrainDiffuse.png");
	
	normalMap = new Texture();
	normalMap->LoadImage("textures/terrainNormal.png");

	/*shader = new Shader("shaders/refractionVert.glsl", "shaders/refractionFrag.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader borked" << "\n";
	}*/

	tessShader = new Shader("shaders/tessTexturePhongVert.glsl", "shaders/tessTexturePhongFrag.glsl", 
		"shaders/tessTexturePhongCtrl.glsl", "shaders/tessTexturePhongEval.glsl");
	if (tessShader->OnCreate() == false) {
		std::cout << "Shader borked" << "\n";
	}

	projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
	viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	viewMatrix.print("View matrix");
	modelMatrix.loadIdentity();
	//lightPos = Vec3(10.0f, 0.0f, 0.0f);

	//camera.OnCreate();
	return true;
}

void Scene4g::OnDestroy() {
	Debug::Info("Deleting assets Scene3: ", __FILE__, __LINE__);

	sphere->OnDestroy();
	delete sphere;

	sphereMesh->OnDestroy();
	delete sphereMesh;

	//shader->OnDestroy();
	//delete shader;

	terrain->OnDestroy();
	delete terrain;

	terrainMesh->OnDestroy();
	delete terrainMesh;

	//delete terrainTexture;

	delete mapTexture;

	tessShader->OnDestroy();
	delete tessShader;
}

void Scene4g::HandleEvents(const SDL_Event& sdlEvent) {
	//camera.HandelEvents(sdlEvent);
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

void Scene4g::Update(const float deltaTime) {
	static float totalTime = 0.0f;
	totalTime += deltaTime;
}

void Scene4g::Render() const {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//camera.RenderSkyBox();

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);

	if (drawInWireMode) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
	
	// Switch on shader for the sub (sphere)
	//glUseProgram(shader->GetProgram());

	//// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	//// Send Over the camera matrices
	//glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera.GetProjectionMatrix());
	//glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, camera.GetViewMatrix());
	//glBindTexture(GL_TEXTURE_CUBE_MAP, camera.GetSkyBox()->GetTextureID());

	//Render the sub (sphere)
	//glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	//sphereMesh->Render(GL_TRIANGLES);

	//Render the Plane (the flat one, not the flying one)
	////glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, terrainModelMatrix);
	////terrainMesh->Render(GL_TRIANGLES);
	
	glUseProgram(tessShader->GetProgram());
	glUniformMatrix4fv(tessShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(tessShader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(tessShader->GetUniformID("modelMatrix"), 1, GL_FALSE, terrain->GetModelMatrix()); 
	//glUniform3fv(shader->GetUniformID("lightpos"), 1, lightPos);
	
	glActiveTexture(GL_TEXTURE0); 
	glBindTexture(GL_TEXTURE_2D, mapTexture->getTextureID()); 

	glActiveTexture(GL_TEXTURE1); 
	glBindTexture(GL_TEXTURE_2D, normalMap->getTextureID());

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, diffuseMap->getTextureID());

	//glActiveTexture(GL_TEXTURE3);
	//glBindTexture(GL_TEXTURE_2D, terrainTexture->getTextureID());

	glUniform1f(tessShader->GetUniformID("tessLevelOuter"), tessLevelOuter);
	glUniform1f(tessShader->GetUniformID("tessLevelInner"), tessLevelInner);
	//terrainMesh->Render(GL_TRIANGLES);
	terrainMesh->Render(GL_PATCHES);

	// Unbind the cube map texture
	//glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

	glUseProgram(0);
}




