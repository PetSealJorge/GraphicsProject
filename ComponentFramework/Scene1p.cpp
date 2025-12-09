#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene1p.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include <QMath.h>

Scene1p::Scene1p() 
	: sphere{nullptr}
	, shader{nullptr}
	, mesh{nullptr}
	, drawInWireMode{ true }
	, plane{ nullptr }
	, planeMesh{ nullptr }
	, drawNormals{ true }
	, planeAngleRadians{0} {
	Debug::Info("Created Scene1: ", __FILE__, __LINE__);
}

Scene1p::~Scene1p() {
	Debug::Info("Deleted Scene1: ", __FILE__, __LINE__);
}

bool Scene1p::OnCreate() {
	Debug::Info("Loading assets Scene1: ", __FILE__, __LINE__);
	sphere = new Body();
	sphere->OnCreate();
	sphere->mass = 1.0f;
	sphere->radius = 1.0f;
	sphere->pos.y = 1.0f;
	sphere->angularVel.x = 0.0f;
	sphere->angularAcc.y = 0.0f;

	plane = new Body();
	plane->OnCreate();

	// initially, the plane normal points to your nose
	planeNormal.set(0.0f, 0.0f, 1.0f);

	// Impress Scott by knowing this quaternion by heart
	// 90 degrees about x
	//plane->orientation = Quaternion(90, Vec3(0.7071, 0, 0));
	plane->orientation *= QMath::angleAxisRotation(90, Vec3(-1.0f,0.0f,0.0f));
	plane->orientation *= QMath::angleAxisRotation(0, Vec3(0.0f, 0.0f, -1.0f));

	// Rotate normal based on the plane's orientation
	planeNormal = QMath::rotate(planeNormal, plane->orientation);

	//planeShape->normal = Vec3(0, 0, 1.0f); // d = 0 by default;
	
	mesh = new Mesh("meshes/Sphere.obj");
	mesh->OnCreate();

	planeMesh = new Mesh("meshes/Plane.obj");
	planeMesh->OnCreate();

	drawNormalsShader = new Shader("shaders/normalVert.glsl", "shaders/normalFrag.glsl", nullptr, nullptr, "shaders/normalGeom.glsl");
	if (drawNormalsShader->OnCreate() == false) {
		std::cout << "drawNormalsShader failed ... we have a problem\n";
	}

	shader = new Shader("shaders/defaultVert.glsl", "shaders/defaultFrag.glsl");
	if (shader->OnCreate() == false) {
		std::cout << "Shader failed ... we have a problem\n";
	}
	projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
	viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	modelMatrix.loadIdentity();
	return true;
}

void Scene1p::OnDestroy() {
	Debug::Info("Deleting assets Scene1: ", __FILE__, __LINE__);
	sphere->OnDestroy();
	delete sphere;

	plane->OnDestroy();
	delete plane;

	mesh->OnDestroy();
	delete mesh;

	planeMesh->OnDestroy();
	delete planeMesh;

	shader->OnDestroy();
	delete shader;
	
}

void Scene1p::HandleEvents(const SDL_Event &sdlEvent) {
	float deltaTheta = 5.0f;
	Quaternion rot = QMath::angleAxisRotation(-deltaTheta, Vec3(1.0f, 0.0f, 0.0f));
	Quaternion rot2 = QMath::angleAxisRotation(-deltaTheta, Vec3(0.0f, 1.0f, 0.0f));
	Quaternion rot3 = QMath::angleAxisRotation(-deltaTheta, Vec3(0.0f, -1.0f, 0.0f));
	Quaternion rot4 = QMath::angleAxisRotation(-deltaTheta, Vec3(-1.0f, 0.0f, 0.0f));
	Quaternion rot5 = QMath::angleAxisRotation(-deltaTheta, Vec3(0.0f, 0.0f, -1.0f));
	Quaternion rot6 = QMath::angleAxisRotation(-deltaTheta, Vec3(0.0f, 0.0f, 1.0f));
	switch (sdlEvent.type) {
	case SDL_KEYDOWN:
		switch (sdlEvent.key.keysym.scancode) {
		case SDL_SCANCODE_T:
			drawInWireMode = !drawInWireMode;
			break;
		case SDL_SCANCODE_N:
			if (drawNormals == false) {
				drawNormals = true;
			}
			else {
				drawNormals = false;
			}
			break;
		case SDL_SCANCODE_H:
			sphere->angularAcc.print("Angular Acc: ");
			sphere->accel.print("Accel: ");
			sphere->angularVel.print("Angular Vel: ");
			sphere->vel.print("Vel: ");
			break;
		case SDL_SCANCODE_W:
			plane->orientation *= rot;
			planeNormal = QMath::rotate(planeNormal, rot);
			planeNormal.print("Plane normal: ");
			break;
		case SDL_SCANCODE_A:
			plane->orientation *= rot2;
			planeNormal = QMath::rotate(planeNormal, rot2);
			planeNormal.print("Plane normal: ");
			break;
		case SDL_SCANCODE_D:
			plane->orientation *= rot3;
			planeNormal = QMath::rotate(planeNormal, rot3);
			planeNormal.print("Plane normal: ");
			break;
		case SDL_SCANCODE_S:
			plane->orientation *= rot4;
			planeNormal = QMath::rotate(planeNormal, rot4);
			planeNormal.print("Plane normal: ");
			break;
		case SDL_SCANCODE_E:
			plane->orientation *= rot5;
			planeNormal = QMath::rotate(planeNormal, rot5);
			planeNormal.print("Plane normal: ");
			break;
		case SDL_SCANCODE_R:
			plane->orientation *= rot6;
			planeNormal = QMath::rotate(planeNormal, rot6);
			planeNormal.print("Plane normal: ");
			break;
		}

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

void Scene1p::Update(const float deltaTime) {
	// TODO FOR YOU (me)
	// Calculate the plane angle using Umer's other scribbles
	// planeAngleRadians = acos(plane_normal_normalized DOT up_normalized)

	Vec3 planeNormalized = VMath::normalize(planeNormal);
	Vec3 upNormalized = VMath::normalize(Vec3(0, 1, 0));
	planeAngleRadians = acos(VMath::dot(planeNormalized, upNormalized));

	// Calculate torque mag using Umer's scribbles
	// Torque magnitude = mgrsin(theta)
	float gravAcc = 9.8;
	float torqueMag = sphere->mass * sphere->radius * gravAcc * sin(planeAngleRadians);

	//Vec3 rotationAxis = VMath::cross(Vec3(0,0,1), planeNormalized); // Calculate using the cross of up and normal (or other way round...) | Make sure this is normalized
	Vec3 rotationAxis = VMath::cross(Vec3(0, 1, 0), planeNormal);
	if (VMath::mag(rotationAxis) < VERY_SMALL) {
		return;
	}
	Vec3 rotNormal = VMath::normalize(rotationAxis);

	Vec3 torque = torqueMag * rotNormal;

	//sphere->accel.y = gravAcc; 
	sphere->ApplyForce(torque); 
	sphere->ApplyTorque(torque);
	sphere->UpdateOrientation(deltaTime); // update the orientation
	//sphere->UpdateLinearVel(planeNormal);
	sphere->UpdateAngularVel(deltaTime);
	//sphere->UpdatePos(deltaTime);
	sphere->GetModelMatrix();

	

		// Update the linear velocity using "vel = angular velocity cross r vector"
		// (r vector is the normal of plane * radius)
}

void Scene1p::Render() const {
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
	//glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, plane->GetModelMatrix());
	planeMesh->Render(GL_TRIANGLES);
	glUseProgram(0);

	/// Added by Scott
	if (drawNormals == true) {
		DrawNormals(Vec4(1.0f, 1.0f, 0.0f, 0.5f));
	}
}

void Scene1p::DrawNormals(const Vec4 color) const {

	glUseProgram(drawNormalsShader->GetProgram());
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniform4fv(drawNormalsShader->GetUniformID("color"), 1, color);

	//glUniformMatrix4fv(drawNormalsShader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	//mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(drawNormalsShader->GetUniformID("modelMatrix"), 1, GL_FALSE, plane->GetModelMatrix());
	planeMesh->Render(GL_TRIANGLES);

	glUseProgram(0);

}


	
