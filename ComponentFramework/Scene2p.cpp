#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene2p.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include <QMath.h>
#include "Collision.h"

Scene2p::Scene2p() 
	: sphereA{nullptr}
	, sphereB{ nullptr }
	, shader{nullptr}
	, mesh{nullptr}
	, drawInWireMode{ true }
	, plane{ nullptr }
	, planeMesh{ nullptr }
	, drawNormals{ true }
	, planeAngleRadians{0} {
	Debug::Info("Created Scene1: ", __FILE__, __LINE__);
}

Scene2p::~Scene2p() {
	Debug::Info("Deleted Scene1: ", __FILE__, __LINE__);
}

bool Scene2p::OnCreate() {
	// Warning from Umer
	// Switch off all rolling before doing assignment 2
	Debug::Info("Loading assets Scene1: ", __FILE__, __LINE__);
	sphereA = new Body();
	sphereA->OnCreate();
	sphereA->radius = 1.0f;
	sphereA->mass = 1.0f;
	sphereA->pos.set(0, 1, 0);
	//sphereA->angularVel.x = 0.0f;
	//sphereA->angularAcc.y = 0.0f;

	sphereB = new Body();
	sphereB->OnCreate();
	sphereB->radius = 1.0f;
	sphereB->mass = 2.0f;
	sphereB->pos.set(-1, 1, -5);
	//sphereB->angularVel.x = 0.0f;
	//sphereB->angularAcc.y = 0.0f;

	plane = new Body();
	plane->OnCreate();

	// initially, the plane normal points to your nose
	planeNormal.set(0, 0, 1);

	// Impress Scott by knowing this quaternion by heart
	// 90 degrees about x
	//plane->orientation = Quaternion(88, Vec3(0.7071, 0, 0));
	plane->orientation = QMath::angleAxisRotation(90, Vec3(-1,0,0));
	plane->orientation *= QMath::angleAxisRotation(0, Vec3(0, 0, 1));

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
	//viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 10.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	modelMatrix.loadIdentity();
	
	
	// Let's set the position & orientation of the camera instead of lookAt
	cameraPos = sphereA->pos + Vec3(0, 0, 10);
	
	return true;
}

void Scene2p::OnDestroy() {
	Debug::Info("Deleting assets Scene1: ", __FILE__, __LINE__);
	sphereA->OnDestroy();
	delete sphereA;

	sphereB->OnDestroy();
	delete sphereB;

	plane->OnDestroy();
	delete plane;

	mesh->OnDestroy();
	delete mesh;

	planeMesh->OnDestroy();
	delete planeMesh;

	shader->OnDestroy();
	delete shader;
	
}

void Scene2p::HandleEvents(const SDL_Event &sdlEvent) {
	trackball.HandleEvents(sdlEvent);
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
		case SDL_SCANCODE_W:
			plane->orientation *= rot;
			planeNormal = QMath::rotate(planeNormal, rot);
			break;
		case SDL_SCANCODE_A:
			plane->orientation *= rot2;
			planeNormal = QMath::rotate(planeNormal, rot2);
			break;
		case SDL_SCANCODE_D:
			plane->orientation *= rot3;
			planeNormal = QMath::rotate(planeNormal, rot3);
			break;
		case SDL_SCANCODE_S:
			plane->orientation *= rot4;
			planeNormal = QMath::rotate(planeNormal, rot4);
			break;
		case SDL_SCANCODE_E:
			plane->orientation *= rot5;
			planeNormal = QMath::rotate(planeNormal, rot5);
			break;
		case SDL_SCANCODE_R:
			plane->orientation *= rot6;
			planeNormal = QMath::rotate(planeNormal, rot6);
			break;
		case SDL_SCANCODE_G:
			//whack the cue ball along the direction we are looking;
			// Scott says we always look down the -Z. Umer believes!!!

			// Make velocity a direction (w = 0)
			Vec4 changeInVelCameraSpace = Vec4(0, 0, -1, 0);
			//Vec3 changeInVelCameraSpace = Vec3(0, 0, -1);
			Matrix4 worldToCamera = viewMatrix;
			Matrix4 cameraToWorld = MMath::inverse(worldToCamera);
			//Vec3 changeInVelWorldSpace = cameraToWorld * changeInVelCameraSpace;
			Vec4 changeInVelWorldSpace = cameraToWorld * changeInVelCameraSpace;
			sphereA->vel += changeInVelWorldSpace;

			std::cout << "WHACK!\n";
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

void Scene2p::Update(const float deltaTime) {
	Vec3 planeNormalized = VMath::normalize(planeNormal);
	Vec3 upNormalized = VMath::normalize(Vec3(0, 1, 0));
	planeAngleRadians = acos(VMath::dot(planeNormalized, upNormalized));

	float gravAcc = 9.8;
	float torqueMag = sphereA->mass * sphereA->radius * gravAcc * sin(planeAngleRadians);

	//Vec3 rotationAxis = VMath::cross(Vec3(0,0,1), planeNormalized); // Calculate using the cross of up and normal (or other way round...) | Make sure this is normalized
	Vec3 rotationAxis = VMath::cross(Vec3(0, 1, 0), planeNormal);
	if (VMath::mag(rotationAxis) < VERY_SMALL) {
		return;
	}
	Vec3 rotNormal = VMath::normalize(rotationAxis);

	Vec3 torque = torqueMag * rotNormal;

	//Detect collision between spheres
	if (COLLISION::SphereSphereCollisionDetected(sphereA, sphereB)) {
		std::cout << "COLLISION\n";
		COLLISION::SphereSphereCollisionResponse(sphereA, sphereB);
	}

	sphereA->UpdatePos(deltaTime);
	sphereB->UpdatePos(deltaTime);
	// Rolling
	if (sphereA->vel.x != 0.0f || sphereA->vel.y != 0.0f || sphereA->vel.z != 0.0f) {
		sphereA->rolling = true;
		if (sphereA->rolling == true) {
		//Ball A rolling;
		sphereA->ApplyForce(torque);
		sphereA->ApplyTorque(torque);
		sphereA->UpdateOrientation(deltaTime); // update the orientation
		sphereA->UpdateVel(deltaTime);
		
		Vec3 r = planeNormalized * sphereA->radius;
		sphereA->angularVel = VMath::cross(-sphereA->vel, r);
		}
	}
	
	// Rolling
	if (sphereA->vel.x != 0.0f || sphereA->vel.y != 0.0f || sphereA->vel.z != 0.0f) {
		sphereB->rolling = true;
		if (sphereB->rolling == true) {
		//Ball B rolling;
		sphereB->ApplyForce(torque);
		sphereB->ApplyTorque(torque);
		sphereB->UpdateOrientation(deltaTime); // update the orientation
		sphereB->UpdateVel(deltaTime);
		Vec3 r = planeNormalized * sphereB->radius;
		sphereB->angularVel = VMath::cross(-sphereB->vel, r);
		}
	}

	
	
	




	
	// - Making a Orbit Camera //
	//viewMatrix = MMath::toMatrix4(trackball.getQuat());
	Quaternion start = cameraOri;
	Quaternion end = trackball.getQuat();
	//Quaternion changeInOrientation = end / start;
	Quaternion changeInOrientation = end * QMath::inverse(start); // to divide quaternians, we multiply one by the others' inverse

	cameraOri = trackball.getQuat();

	// Try Umer's scribbles on the board to orbit the sphere
	// Step 1 - Move camera so sphere is at origin (subtract ball's position)
	cameraPos -= sphereA->pos;

	// Step 2 - Rotate around the sphere
	//cameraPos = QMath::rotate(cameraPos, cameraOri);
	cameraPos = QMath::rotate(cameraPos, changeInOrientation);

	// Step 3 - Move back
	cameraPos += sphereA->pos;

	//Think about Umer's car pictures for this next bit
	Matrix4 T = MMath::translate(cameraPos);
	Matrix4 R = MMath::toMatrix4(cameraOri);
	viewMatrix = MMath::inverse(R) * MMath::inverse(T);


	sphereA->GetModelMatrix();
}

void Scene2p::Render() const {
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
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphereA->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphereB->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, plane->GetModelMatrix());
	planeMesh->Render(GL_TRIANGLES);
	glUseProgram(0);

	// Added by Scott
	if (drawNormals == true) {
		DrawNormals(Vec4(1.0f, 1.0f, 0.0f, 0.5f));
	}
}

void Scene2p::DrawNormals(const Vec4 color) const {

	glUseProgram(drawNormalsShader->GetProgram());
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniform4fv(drawNormalsShader->GetUniformID("color"), 1, color);

	glUniformMatrix4fv(drawNormalsShader->GetUniformID("modelMatrix"), 1, GL_FALSE, plane->GetModelMatrix());
	planeMesh->Render(GL_TRIANGLES);

	glUseProgram(0);

}


	
