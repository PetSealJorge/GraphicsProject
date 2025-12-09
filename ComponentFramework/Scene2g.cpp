#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene2g.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include "Texture.h"
#include "QMath.h"

Scene2g::Scene2g() :sphere{ nullptr }, skull{ nullptr }, shader { nullptr }, mesh{ nullptr }, skullMesh{ nullptr },
drawInWireMode{ false }, texture{ nullptr } {
	Debug::Info("Created Scene1: ", __FILE__, __LINE__);
}

Scene2g::~Scene2g() {
	Debug::Info("Deleted Scene1: ", __FILE__, __LINE__);
}

bool Scene2g::OnCreate() {
	Debug::Info("Loading assets Scene1: ", __FILE__, __LINE__);
	sphere = new Body();
	sphere->OnCreate();

	skull = new Body();
	skull->OnCreate();
	
	mesh = new Mesh("meshes/Sphere.obj");
	mesh->OnCreate();

	skullMesh = new Mesh("meshes/Skull.obj");
	skullMesh->OnCreate();

	eye1Texture = new Texture();
	eye1Texture->LoadImage("textures/evilEye.jpg");
	eye2Texture = new Texture();
	eye2Texture->LoadImage("textures/evilEye.jpg");
	skullTexture = new Texture();
	skullTexture->LoadImage("textures/skull_texture.jpg");

	shader = new Shader("textures/texturePhongVert_Light_2.glsl", "textures/texturePhongFrag_Light_2.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader failed ... we have a problem\n";
	}

	projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
	viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	viewMatrix.print("View matrix");
	modelMatrix.loadIdentity();
	lightPos1 = Vec3(0.0f, 8.0f, 0.0f);
	lightPos2 = Vec3(0.0f, -8.0f, 0.0f);
	return true;
}

void Scene2g::OnDestroy() {
	Debug::Info("Deleting assets Scene0: ", __FILE__, __LINE__);
	sphere->OnDestroy();
	delete sphere;

	skull->OnDestroy();
	delete skull;

	mesh->OnDestroy();
	delete mesh;

	skullMesh->OnDestroy();
	delete skullMesh;

	shader->OnDestroy();
	delete shader;	
}

void Scene2g::HandleEvents(const SDL_Event &sdlEvent) {
	trackball.HandleEvents(sdlEvent);
	switch( sdlEvent.type ) {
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

void Scene2g::Update(const float deltaTime) {
	static float totalTime = 0.0f;
	totalTime += deltaTime;
	
	skullModelMatrix = MMath::toMatrix4(trackball.getQuat());
	eye1ModelMatrix = skullModelMatrix * MMath::translate(0.56f, 0.20f, 0.95f) * MMath::scale(0.25f, 0.25f, 0.25f) * MMath::rotate(-90.0f, Vec3(0.0f, 1.0f, 0.0f));
	eye2ModelMatrix = skullModelMatrix * MMath::translate(-0.56f, 0.20f, 0.95f) * MMath::scale(0.25f, 0.25f, 0.25f) * MMath::rotate(-90.0f, Vec3(0.0f, 1.0f, 0.0f));
	
}

void Scene2g::Render() const {
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	/// Set the background color then clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if(drawInWireMode){
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}else{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	glUseProgram(shader->GetProgram());
	glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniform3fv(shader->GetUniformID("lightPos1"), 1, lightPos1);
	glUniform3fv(shader->GetUniformID("lightPos2"), 1, lightPos2);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, eye1ModelMatrix);
	glBindTexture(GL_TEXTURE_2D, eye1Texture->getTextureID());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, eye2ModelMatrix);
	glBindTexture(GL_TEXTURE_2D, eye2Texture->getTextureID());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, skullModelMatrix);
	glBindTexture(GL_TEXTURE_2D, skullTexture->getTextureID());
	glRotatef(180, 0, 1, 0);
	skullMesh->Render(GL_TRIANGLES);

	glBindTexture(GL_TEXTURE_2D, 0);
	glUseProgram(0);
}



	
