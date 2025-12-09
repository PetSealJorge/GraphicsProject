#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene4p.h"
#include <MMath.h>
#include "Debug.h"
#include "Mesh.h"
#include "Shader.h"
#include "Body.h"
#include <QMath.h>
#include "Collision.h"
#include <Plane.h> 
#include <DualQuat.h>
#include <TMath.h>
#include "Dot.h"

using namespace MATHEX; // Saves us from writing MATHEX all the time

Scene4p::Scene4p()
	: sphere{ nullptr }
	, triangleBody { nullptr }
	, triangleShape { nullptr }
	, triangleMesh { nullptr }
	, shader{ nullptr }
	, mesh{ nullptr }
	, drawInWireMode{ true }
	, drawNormals{ true }
	, pointOnPlane { nullptr }
	, pointOnLine01 {nullptr}
	, pointOnLine12{ nullptr }
	, pointOnLine20{ nullptr }
	, collisionPoint { nullptr }
{
	Debug::Info("Created Scene4p: ", __FILE__, __LINE__);
}

Scene4p::~Scene4p() {
	Debug::Info("Deleted Scene4p: ", __FILE__, __LINE__);
}

bool Scene4p::OnCreate() {
	// Warning from Umer
	// Switch off all rolling before starting assignment 2
	Debug::Info("Loading assets Scene4p: ", __FILE__, __LINE__);
	sphere = new Body();
	sphere->OnCreate();
	sphere->radius = 1;
	sphere->pos.set(0, 0, 13);

	triangleBody = new Body();
	triangleBody->OnCreate();
	
	pointOnPlane = new Body();
	pointOnPlane->OnCreate();
	pointOnPlane->radius = 0.2;

	pointOnLine01 = new Body();
	pointOnLine01->OnCreate();
	pointOnLine01->radius = 0.2;

	pointOnLine12 = new Body();
	pointOnLine12->OnCreate();
	pointOnLine12->radius = 0.2;

	pointOnLine20 = new Body();
	pointOnLine20->OnCreate();
	pointOnLine20->radius = 0.2;

	collisionPoint = new Body();
	collisionPoint->OnCreate();
	collisionPoint->radius = 0.5;

	triangleShape = new Triangle(
		Vec3(-2.0, -1.0, 0.0),
		Vec3(2.0, -1.0, 0.0),
		Vec3(0.0, 3.0, 0.0)
	);

	mesh = new Mesh("meshes/Sphere.obj");
	mesh->OnCreate();

	// New stuff Umer messed with in the Mesh files
	triangleMesh = new Mesh();
	triangleMesh->OnCreate(triangleShape);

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
	cameraPos = sphere->pos + Vec3(0, 0, 15);

	return true;
}

void Scene4p::OnDestroy() {
	Debug::Info("Deleting assets Scene4p: ", __FILE__, __LINE__);
	sphere->OnDestroy();
	delete sphere;

	triangleBody->OnDestroy();
	delete triangleBody;

	mesh->OnDestroy();
	delete mesh;

	shader->OnDestroy();
	delete shader;

	delete triangleShape;

	triangleMesh->OnDestroy();
	delete triangleMesh;

	pointOnPlane->OnDestroy();
	delete pointOnPlane;

	pointOnLine01->OnDestroy();
	delete pointOnLine01;

	pointOnLine12->OnDestroy();
	delete pointOnLine12;

	pointOnLine20->OnDestroy();
	delete pointOnLine20;

	collisionPoint->OnDestroy();
	delete collisionPoint;
}

void Scene4p::HandleEvents(const SDL_Event& sdlEvent) {
	trackball.HandleEvents(sdlEvent);
	float deltaPos = 0.1;
	switch (sdlEvent.type) {
	case SDL_KEYDOWN:
		switch (sdlEvent.key.keysym.scancode) {
		case SDL_SCANCODE_W:
			sphere->pos.y += deltaPos;
			break;

		case SDL_SCANCODE_A:
			sphere->pos.x -= deltaPos;
			break;

		case SDL_SCANCODE_S:
			sphere->pos.y -= deltaPos;
			break;

		case SDL_SCANCODE_D:
			sphere->pos.x += deltaPos;
			break;

		case SDL_SCANCODE_O:
			sphere->pos.z -= deltaPos;
			break;

		case SDL_SCANCODE_P:
			sphere->pos.z += deltaPos;
			break;

		case SDL_SCANCODE_N:
			if (drawNormals == false) {
				drawNormals = true;
			}
			else {
				drawNormals = false;
			}
			break;
		case SDL_SCANCODE_SPACE:
			//whack the cue ball along the direction we are looking;
			// Scott says we always look down the -Z. Umer believes!!!

			// Make velocity a direction (w = 0)
			Vec4 changeInVelCameraSpace = Vec4(0, 0, -1, 0);
			//Vec3 changeInVelCameraSpace = Vec3(0, 0, -1);
			Matrix4 worldToCamera = viewMatrix;
			Matrix4 cameraToWorld = MMath::inverse(worldToCamera);
			//Vec3 changeInVelWorldSpace = cameraToWorld * changeInVelCameraSpace;
			Vec4 changeInVelWorldSpace = cameraToWorld * changeInVelCameraSpace;
			sphere->vel += changeInVelWorldSpace * 5;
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

void Scene4p::Update(const float deltaTime) {


	//TODO for me
	// Step 1
	// Find the plane of the triangle
	//Plane trianglePlane; // = ... Use TMath's getPlane function
	MATHEX::Plane trianglePlane = TMath::getPlane(*triangleShape);

	// STEP 2
	// Project the centre of the ball onto the triangle's plane
	// Use the project method in Dot.h
	// We need a 4D vector to do this 
	Vec4 pointOnPlane4d = project(sphere->pos, trianglePlane);
	// Ensure w is one by dividing it out. Then we can store this in a 3D vector 
	pointOnPlane->pos = VMath::perspectiveDivide(pointOnPlane4d);

	// STEP 3
	// Make line going through the first two vertices of the triangle
	DualQuat line01 = triangleShape->getV0() & triangleShape->getV1(); // join vertex0 & vertex1 from the triangle
	DualQuat line12 = triangleShape->getV1() & triangleShape->getV2();
	DualQuat line20 = triangleShape->getV2() & triangleShape->getV0();

	// STEP 4 
	// Project the point on the plane onto line01
	Vec4 pointOnLine01_4d = project(sphere->pos, line01); // instead of 0001 = project()
	pointOnLine01->pos = VMath::perspectiveDivide(pointOnLine01_4d);

	// STEP 5
	// Do the same thing for the other line edges
	Vec4 pointOnLine12_4d = project(sphere->pos, line12);
	pointOnLine12->pos = VMath::perspectiveDivide(pointOnLine12_4d);

	Vec4 pointOnLine20_4d = project(sphere->pos, line20);
	pointOnLine20->pos = VMath::perspectiveDivide(pointOnLine20_4d);


	// STEP 6
	// Check if hte point on the plane is in the triangle
	if (TMath::isPointInsideTriangle(pointOnPlane->pos, *triangleShape)) {
	    collisionPoint->pos = pointOnPlane->pos;
	}

	// STEP 7
	// Even if hte point on the plane is outside of the triangle
	// we might want to bump into an edge
	// Umer has some dodgy code for that case (whic hwill fail sometimes)
	// Paste in page 12 of the assignment
	else {
		// What are the two closest edges to the point on the plane?
		float dist01 = fabs(DQMath::orientedDist(pointOnPlane->pos, line01));
		float dist12 = fabs(DQMath::orientedDist(pointOnPlane->pos, line12));
		float dist20 = fabs(DQMath::orientedDist(pointOnPlane->pos, line20));
		if (dist01 <= dist12 && dist01 <= dist20) {
			// If line01 is the closest line, then use that projected position
			collisionPoint->pos = pointOnLine01->pos;
			// Hold on, what if that position is outide the triangle?
			if (!TMath::isPointInsideTriangle(collisionPoint->pos, *triangleShape)) {
				if (dist12 <= dist20) {
					collisionPoint->pos = pointOnLine12->pos;
				}
				else {
					collisionPoint->pos = pointOnLine20->pos;
				}
			}
		}
		else if (dist12 <= dist01 && dist12 <= dist20) {
			// In this case, line12 is the closest line
			collisionPoint->pos = pointOnLine12->pos;
			// But wait! What if that is not inside the triangle?
			if (!TMath::isPointInsideTriangle(collisionPoint->pos, *triangleShape)) {
				if (dist01 <= dist20) {
					collisionPoint->pos = pointOnLine01->pos;
				}
				else {
					collisionPoint->pos = pointOnLine20->pos;
				}
			}
		}
		else {
			// Final case is where line20 is the closest line
			collisionPoint->pos = pointOnLine20->pos;
			// Hold your horses! What if that is not inside the triangle?
			if (!TMath::isPointInsideTriangle(collisionPoint->pos, *triangleShape)) {
				if (dist01 <= dist12) {
					collisionPoint->pos = pointOnLine01->pos;
				}
				else if (dist12 <= dist20) {
					collisionPoint->pos = pointOnLine12->pos;
				}
				else if (dist20 <= dist01) {
					collisionPoint->pos = pointOnLine20->pos;
				}
			}
		}
	}

	// STEP 7.5
	// I forget to mention this in the assignment doc
	// The second closest line point might also be outside the triangle
	// In that case choose the closest triangle vertex position
	//if (!TMath::isPointInsideTriangle(collisionPoint->pos, *triangleShape)) {
	//	//set collisionPoint->pos to the closest vertex | v0, v1 or v2 in triangleShape
	//	collisionPoint->pos = 
	//}

	// STEP 8
	//Give some wiggle room to the isPointInsideTriangle method
	// as mentioned in the assignment doc
	
	// STEP 9 (final part)
	// Bounce off the triangle
	// You cna steal my code on page 15 of the assignment doc
	// I stole it from Scott anyways
	if (VMath::distance(sphere->pos, collisionPoint->pos) <= sphere->radius) {
		// Find the collision normal vector
		Vec3 collisionNormal = VMath::normalize(sphere->pos - collisionPoint->pos);
		// Reflect the sphere off the triangle
		// Scott to the rescue again with his reflect method
		sphere->vel = VMath::reflect(sphere->vel, collisionNormal);
	}


	sphere->UpdatePos(deltaTime);

	// Making a orbit camera
	// Visualizing Quaternions book says divide quaternions to get the change 
	Quaternion start = cameraOri;
	Quaternion end = trackball.getQuat();
	// Quaternion changeInOrientation = end / start;
	Quaternion changeInOrientation = end * QMath::inverse(start);

	cameraOri = trackball.getQuat();

	// Try Umer's scribbles on the board to orbit the sphere
	// Step 1 - Move camera so sphere is at origin
	cameraPos -= sphere->pos;
	// Step 2 - Rotate around the sphere
	cameraPos = QMath::rotate(cameraPos, changeInOrientation);
	// Step 3 - Move back
	cameraPos += sphere->pos;

	// Think about Umer's cat pictures for this next bit
	Matrix4 T = MMath::translate(cameraPos);
	Matrix4 R = MMath::toMatrix4(cameraOri);
	viewMatrix = MMath::inverse(R) * MMath::inverse(T);

}

void Scene4p::Render() const {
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
	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, triangleBody->GetModelMatrix());
	triangleMesh->Render(GL_TRIANGLES);

	//TODO
	// Render all those point AKA pointOnLine & CollisionPoint;

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, pointOnPlane->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, pointOnLine01->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, pointOnLine12->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, pointOnLine20->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);

	glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, collisionPoint->GetModelMatrix());
	mesh->Render(GL_TRIANGLES);


	/// Added by Scott
	if (drawNormals == true) {
		DrawNormals(Vec4(1.0f, 1.0f, 0.0f, 0.5f));
	}
}

/// Added by Scott
void Scene4p::DrawNormals(const Vec4 color) const {

	glUseProgram(drawNormalsShader->GetProgram());
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("projectionMatrix"), 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(drawNormalsShader->GetUniformID("viewMatrix"), 1, GL_FALSE, viewMatrix);
	glUniform4fv(drawNormalsShader->GetUniformID("color"), 1, color);

	//	glUniformMatrix4fv(drawNormalsShader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
	//	mesh->Render(GL_TRIANGLES);
	glUseProgram(0);

}

