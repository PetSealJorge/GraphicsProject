#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene0p.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"

Scene0p::Scene0p() :sphere{nullptr}, shader{nullptr}, mesh{nullptr},
drawInWireMode{true} {
	Debug::Info("Created Scene0: ", __FILE__, __LINE__);
}

Scene0p::~Scene0p() {
	Debug::Info("Deleted Scene0: ", __FILE__, __LINE__);
}

bool Scene0p::OnCreate() {
	Debug::Info("Loading assets Scene0: ", __FILE__, __LINE__);
	sphere = new Body();
	sphere->OnCreate();
	sphere->radius = 1.0f;
	sphere->accel.x = 5.0f;
	
	mesh = new Mesh("meshes/Sphere.obj");
	mesh->OnCreate();

	shader = new Shader("shaders/defaultVert.glsl", "shaders/defaultFrag.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader failed ... we have a problem\n";
	}

	projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
	viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	modelMatrix.loadIdentity();
	return true;
}

void Scene0p::OnDestroy() {
	Debug::Info("Deleting assets Scene0: ", __FILE__, __LINE__);
	sphere->OnDestroy();
	delete sphere;

	mesh->OnDestroy();
	delete mesh;

	shader->OnDestroy();
	delete shader;
	
}

void Scene0p::HandleEvents(const SDL_Event &sdlEvent) {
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

void Scene0p::Update(const float deltaTime) {

	sphere->angularVel = Vec3(0.0f, 0.0f, 1.0f);
	sphere->angularAcc = Vec3(0.0f, 0.0f, 1.0f);
	sphere->UpdateOrientation(deltaTime);
	sphere->UpdateAngularVel(deltaTime);
	//sphere->UpdatePos(deltaTime);
	//sphere->ApplyTorque();

		// Update the linear velocity using "vel = angular velocity cross r vector"
		// (r vector is the normal of plane * radius)
	//sphere->vel = sphere->angularVel;

	/*
	// Don't do this
	// torque = rotationalInertia * angularAcc;

	// instead
	// angularAcc = ...;

	// Set a velocity based on the angular velocity
	// using v = omega * r
	float speed = VMath::mag(sphere->angularVel) * sphere->radius;
	sphere->vel = speed * Vec3(1.0f, 0.0f, 0.0f); // <---- this here is the problem for clockwise/anticlockwise ball rolling
	// Use cross product to figure that shit out (I'm taking a picture on phone)

	sphere->UpdatePos(deltaTime);


	// Change the orientation based on angular velocity
	sphere->UpdateOrientation(deltaTime);

	// Bad way of slowing the spin and going the other way:
	//TODO FOR ME: create and use UpdatAngularVel from the assignment page

	// Bad way:
	sphere->angularVel.z += -0.01;

	// Aight way:
	sphere->angularAcc.z = 0.01;
	sphere->angularVel.z += sphere->angularAcc.z;

	// Scott wants a model matrix
	// Let's give him one that only rotates
	modelMatrix = MMath::toMatrix4(sphere->orientation);

	Matrix4 S = MMath::scale(Vec3(sphere->radius, sphere->radius, sphere->radius));
	*/
	Matrix4 T = MMath::translate(sphere->pos);
	Matrix4 R = MMath::toMatrix4(sphere->orientation);
	modelMatrix = T * R;

}

void Scene0p::Render() const {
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
	// glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, modelMatrix);
	mesh->Render(GL_TRIANGLES);
	glUseProgram(0);
}



	
