#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene3p.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include <QMath.h>
#include "Collision.h"

Scene3p::Scene3p()
	: jellyfishHead{ nullptr }
	, shader{ nullptr }
	, mesh{ nullptr }
	, drawInWireMode{ true }
	, drawNormals{ true }
{
	Debug::Info("Created Scene3p: ", __FILE__, __LINE__);
}

Scene3p::~Scene3p() {
	Debug::Info("Deleted Scene3p: ", __FILE__, __LINE__);
}

bool Scene3p::OnCreate() {
	// Warning from Umer
	// Switch off all rolling before starting assignment 2
	Debug::Info("Loading assets Scene3p: ", __FILE__, __LINE__);
	jellyfishHead = new Body();
	jellyfishHead->OnCreate();
	jellyfishHead->radius = 6;
	jellyfishHead->pos.set(-1.5, 4, -25);
	jellyfishHead->mass = 1;

	mesh = new Mesh("meshes/Sphere.obj");
	mesh->OnCreate();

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
	// Let's set the pos and orientation of the camera instead of lookAt
	cameraPos = jellyfishHead->pos + Vec3(0, -5, 35);


	const int numAnchors = 10;
	Vec3 anchorPos(-6.0f, 0.0f, -25);
	for (int i = 0; i < numAnchors; i++) {
		anchors.push_back(new Body());
		anchors[i]->pos = anchorPos;
		anchors[i]->radius = 0.5f;
		// Move the anchor position for the next swing through this loop 
		anchorPos += Vec3(spacing, 0, 0);
	}
	// Lets set up the first tentacle (Umer will do this in a not so great way)
	/*for (int i = 0; i < numSpheresPerAnchor; i++) {
		tentacleSpheres.push_back(new Body());
		tentacleSpheres[i]->mass = 1.0f;
		tentacleSpheres[i]->radius = 0.2f;
		tentacleSpheres[i]->pos = anchors[0]->pos - Vec3(0, spacing * i, 0);
	}*/

	for (int i = 0; i < numAnchors; i++) {
		for (int j = 0; j < numSpheresPerAnchor; j++) {
			// Create a new sphere
			tentacleSpheres.push_back(new Body());
			tentacleSpheres.back()->mass = 1.0f;
			tentacleSpheres.back()->radius = 0.2f;
			// Calculate the sphere's position based on the anchor
			tentacleSpheres.back()->pos = anchors[i]->pos - Vec3(0, spacing * j, 0);
		}
	}
	
	return true;
}

void Scene3p::OnDestroy() {
	Debug::Info("Deleting assets Scene3p: ", __FILE__, __LINE__);
	jellyfishHead->OnDestroy();
	delete jellyfishHead;

	mesh->OnDestroy();
	delete mesh;

	shader->OnDestroy();
	delete shader;

	for (auto anchor : anchors) {
		anchor->OnDestroy();
		delete anchor;
	}

	for (auto tentacleSphere : tentacleSpheres) {
		tentacleSphere->OnDestroy();
		delete tentacleSphere;
	}
}

void Scene3p::HandleEvents(const SDL_Event& sdlEvent) {
	trackball.HandleEvents(sdlEvent);
	switch (sdlEvent.type) {
	case SDL_KEYDOWN:
		switch (sdlEvent.key.keysym.scancode) {
		case SDL_SCANCODE_W:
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

		case SDL_SCANCODE_A:
			jellyfishHead->pos.x += -0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.x += -0.5;
			}
			tentacleSpheres[0]->pos.x += -0.5;
			tentacleSpheres[10]->pos.x += -0.5;
			tentacleSpheres[20]->pos.x += -0.5;
			tentacleSpheres[30]->pos.x += -0.5;
			tentacleSpheres[40]->pos.x += -0.5;
			tentacleSpheres[50]->pos.x += -0.5;
			tentacleSpheres[60]->pos.x += -0.5;
			tentacleSpheres[70]->pos.x += -0.5;
			tentacleSpheres[80]->pos.x += -0.5;
			tentacleSpheres[90]->pos.x += -0.5;
			break;

		case SDL_SCANCODE_D:
			jellyfishHead->pos.x += 0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.x += 0.5;
			}
			tentacleSpheres[0]->pos.x += 0.5;
			tentacleSpheres[10]->pos.x += 0.5;
			tentacleSpheres[20]->pos.x += 0.5;
			tentacleSpheres[30]->pos.x += 0.5;
			tentacleSpheres[40]->pos.x += 0.5;
			tentacleSpheres[50]->pos.x += 0.5;
			tentacleSpheres[60]->pos.x += 0.5;
			tentacleSpheres[70]->pos.x += 0.5;
			tentacleSpheres[80]->pos.x += 0.5;
			tentacleSpheres[90]->pos.x += 0.5;
			break;

		case SDL_SCANCODE_Z:
			jellyfishHead->pos.y += -0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.y += -0.5;
			}
			tentacleSpheres[0]->pos.y += -0.5;
			tentacleSpheres[10]->pos.y += -0.5;
			tentacleSpheres[20]->pos.y += -0.5;
			tentacleSpheres[30]->pos.y += -0.5;
			tentacleSpheres[40]->pos.y += -0.5;
			tentacleSpheres[50]->pos.y += -0.5;
			tentacleSpheres[60]->pos.y += -0.5;
			tentacleSpheres[70]->pos.y += -0.5;
			tentacleSpheres[80]->pos.y += -0.5;
			tentacleSpheres[90]->pos.y += -0.5;
			break;

		case SDL_SCANCODE_X:
			jellyfishHead->pos.y += 0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.y += 0.5;
			}
			tentacleSpheres[0]->pos.y += 0.5;
			tentacleSpheres[10]->pos.y += 0.5;
			tentacleSpheres[20]->pos.y += 0.5;
			tentacleSpheres[30]->pos.y += 0.5;
			tentacleSpheres[40]->pos.y += 0.5;
			tentacleSpheres[50]->pos.y += 0.5;
			tentacleSpheres[60]->pos.y += 0.5;
			tentacleSpheres[70]->pos.y += 0.5;
			tentacleSpheres[80]->pos.y += 0.5;
			tentacleSpheres[90]->pos.y += 0.5;
			break;
		case SDL_SCANCODE_H:
			jellyfishHead->pos.z += 0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.z += 0.5;
			}
			tentacleSpheres[0]->pos.z += 0.5;
			tentacleSpheres[10]->pos.z += 0.5;
			tentacleSpheres[20]->pos.z += 0.5;
			tentacleSpheres[30]->pos.z += 0.5;
			tentacleSpheres[40]->pos.z += 0.5;
			tentacleSpheres[50]->pos.z += 0.5;
			tentacleSpheres[60]->pos.z += 0.5;
			tentacleSpheres[70]->pos.z += 0.5;
			tentacleSpheres[80]->pos.z += 0.5;
			tentacleSpheres[90]->pos.z += 0.5;
			break;
		case SDL_SCANCODE_J:
			jellyfishHead->pos.z += -0.5;
			for (int i = 0; i < 10; i++) {
				anchors[i]->pos.z += -0.5;
			}
			tentacleSpheres[0]->pos.z += -0.5;
			tentacleSpheres[10]->pos.z += -0.5;
			tentacleSpheres[20]->pos.z += -0.5;
			tentacleSpheres[30]->pos.z += -0.5;
			tentacleSpheres[40]->pos.z += -0.5;
			tentacleSpheres[50]->pos.z += -0.5;
			tentacleSpheres[60]->pos.z += -0.5;
			tentacleSpheres[70]->pos.z += -0.5;
			tentacleSpheres[80]->pos.z += -0.5;
			tentacleSpheres[90]->pos.z += -0.5;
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

void Scene3p::Update(const float deltaTime) {
	jellyfishHead->UpdatePos(deltaTime);

	// This code went in my nested loop. Looping over all the anchors and then looping 
	// over all the spheres per anchor

	for (int strandNum = 0; strandNum < 10; strandNum++) {

		for (int sphereIndex = strandNum * 10; sphereIndex < (strandNum + 1) * 10; sphereIndex++) {
			float dragCoeff = 10.0f;
			// Start off with laminar flow, so drag force = -cv 
			Vec3 dragForce = -dragCoeff * tentacleSpheres[sphereIndex]->vel;

			Vec3 gravityForce = tentacleSpheres[sphereIndex]->mass * Vec3(0, -10.0, 0);
			Vec3 windForce = Vec3(0, 0, 0);
			tentacleSpheres[sphereIndex]->ApplyForce(gravityForce + dragForce + windForce);
			// calculate a first approximation of velocity based on acceleration 
			tentacleSpheres[sphereIndex]->UpdateVel(deltaTime);

			float slope = 5;
			float y_intercept = 0;
			float a = 0.1;
			float b = 0;
			float d = -5;
			float r = 1;

			for (int j = strandNum * 10; j < (strandNum + 1) * 10 - 1; j++) {
				Vec3 circleCentrePos = tentacleSpheres[j]->pos;
				tentacleSpheres[j + 1]->CircleConstraint(r, circleCentrePos, deltaTime);
			}

			//for (int j = 0; j < 9; j++) {
			//	Vec3 circleCentrePos = tentacleSpheres[j]->pos;
			//	tentacleSpheres[j + 1]->CircleConstraint(r, circleCentrePos, deltaTime);
			//}

			for (int i = strandNum * 10 + 1; i < (strandNum + 1) * 10; i++) {
				tentacleSpheres[i]->UpdatePos(deltaTime);
			}

			// update position using corrected velocities based on rod constraint 
			/*for (int i = 1; i < 10; i++) {
				tentacleSpheres[i]->UpdatePos(deltaTime);
			}*/
		}
	}

	// Making a orbit camera
	// Visualizing Quaternions book says divide quaternions to get the change 
	Quaternion start = cameraOri;
	Quaternion end = trackball.getQuat();
	// Quaternion changeInOrientation = end / start;
	Quaternion changeInOrientation = end * QMath::inverse(start);

	cameraOri = trackball.getQuat();

	// Try Umer's scribbles on the board to orbit the sphere
	// Step 1 - Move camera so sphere is at origin
	cameraPos -= jellyfishHead->pos;
	// Step 2 - Rotate around the sphere
	cameraPos = QMath::rotate(cameraPos, changeInOrientation);
	// Step 3 - Move back
	cameraPos += jellyfishHead->pos;

	// Think about Umer's cat pictures for this next bit
	Matrix4 T = MMath::translate(cameraPos);
	Matrix4 R = MMath::toMatrix4(cameraOri);
	viewMatrix = MMath::inverse(R) * MMath::inverse(T);
}

void Scene3p::Render() const {
	/// Set the background color then clear the screen
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if (drawInWireMode) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
	glUseProgram(shader->GetProgram());
	glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, jellyfishHead->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	for (Body* anchor : anchors) {
		glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, anchor->GetModelMatrix());
		mesh->Render(GL_TRIANGLES);
	}

	for (Body* tentacleSphere : tentacleSpheres) {
		glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, tentacleSphere->GetModelMatrix());
		mesh->Render(GL_TRIANGLES);
	}

	/// Added by Scott
	if (drawNormals == true) {
		DrawNormals(Vec4(1.0f, 1.0f, 0.0f, 0.5f));
	}
}

/// Added by Scott
void Scene3p::DrawNormals(const Vec4 color) const {

	glUseProgram(drawNormalsShader->GetProgram());
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniform4fv(drawNormalsShader->GetUniformID("color"), 1, color);

	//	glUniformMatrix4fv(drawNormalsShader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	//	mesh->Render(GL_TRIANGLES);
	glUseProgram(0);

}

