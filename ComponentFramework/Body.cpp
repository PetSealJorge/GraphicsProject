#include "Body.h"
#include <QMath.h>
#include <MMath.h>
Body::Body(): pos{}, vel{}, accel{}, mass{0.0f}, mesh{nullptr},texture{nullptr} {
}

Body::~Body() {}

void Body::StraightLineConstraint(float slope, float y_intercept, float deltaTime) {
	float positionConstraint = pos.y - slope * pos.x - y_intercept;
	float JV = vel.y - slope * vel.x; // this is the velocity constraint

	float baumgarteStabilizationParameter = 0.1;
	float bias = baumgarteStabilizationParameter * positionConstraint / deltaTime;
	float JJT = slope * slope + 1;
	float lagrangianMultiplier = (-JV - bias) / ((1 / mass) * JJT); // this is lambda
	Vec3 JT = Vec3(-slope, 1, 0); // Jacobian transposed
	Vec3 changeInVel = (1 / mass) * JT * lagrangianMultiplier;
	vel += changeInVel;
}

/*void Body::Update(float deltaTime) {
	/// From 1st semester physics class
	pos += vel * deltaTime + 0.5f * accel * deltaTime * deltaTime;
	//vel += accel * deltaTime;
}*/

const Matrix4 Body::GetModelMatrix() const
{
	Matrix4 R = MMath::toMatrix4(orientation);
	Matrix4 T = MMath::translate(pos);
	Matrix4 S = MMath::scale(Vec3(radius, radius, radius));
	return T * R * S;
}

void Body::QuadraticConstraint(float a, float b, float c, float deltaTime) {
	float positionConstraint = a * pos.x * pos.x + b * pos.x + c - pos.y;
	float JV = 2 * a * pos.x * vel.x + b * vel.x - vel.y;
	Vec3 JT = Vec3(2 * a * pos.x + b, -1, 0);
	float baumgarteStabilizationParameter = 0.1; 
	float bias = baumgarteStabilizationParameter * positionConstraint / deltaTime; 
	float JJT = 4 * a * a * pos.x * pos.x
		+ 4 * a * b * pos.x
		+ b * b
		+ 1;
	float lagrangianMultiplier = (-JV - bias) / ((1 / mass) * JJT); // this is lambda
	Vec3 changeInVel = (1 / mass) * JT * lagrangianMultiplier;
	vel += changeInVel;
}

void Body::CircleConstraint(float r, Vec3 circleCentrePos, float deltaTime) {
	float positionConstraint = 
		(pos.x - circleCentrePos.x) * (pos.x - circleCentrePos.x) 
		+ (pos.y - circleCentrePos.y) * (pos.y - circleCentrePos.y) 
		+ (pos.z - circleCentrePos.z) * (pos.z - circleCentrePos.z)
		- r * r;

	float JV = 
		(2 * pos.x - 2 * circleCentrePos.x) * vel.x 
		+ (2 * pos.y - 2 * circleCentrePos.y) * vel.y
		+ (2 * pos.z - 2 * circleCentrePos.z) * vel.z;

	Vec3 JT = Vec3(2 * pos.x - 2 * circleCentrePos.x, 2 * pos.y - 2 * circleCentrePos.y, 2 * pos.z - 2 * circleCentrePos.z);

	float baumgarteStabilizationParameter = 0.1;
	float bias = baumgarteStabilizationParameter * positionConstraint / deltaTime;

	float JJT = (2 * pos.x - 2 * circleCentrePos.x) * (2 * pos.x - 2 * circleCentrePos.x) +
		(2 * pos.y - 2 * circleCentrePos.y) * (2 * pos.y - 2 * circleCentrePos.y) +
		(2 * pos.z - 2 * circleCentrePos.z) * (2 * pos.z - 2 * circleCentrePos.z);
	float lagrangianMultiplier = (-JV - bias) / ((1 / mass) * JJT); // this is lambda
	Vec3 changeInVel = (1 / mass) * JT * lagrangianMultiplier;
	vel += changeInVel;
}

void Body::ApplyForce(Vec3 force) {
	accel = force / mass;
}

void Body::ApplyTorque(Vec3 torque) {
	//angularAcc = torque / rotationalInertia;
	//angularAcc = inverse rotationalInertia * torque P.S. (MMath::inverse);
	rotationalInertia[0] = 0.4 * (mass * (radius * radius));
	rotationalInertia[4] = 0.4 * (mass * (radius * radius));
	rotationalInertia[8] = 0.4 * (mass * (radius * radius));
	angularAcc = MMath::inverse(rotationalInertia) * torque;
}

void Body::UpdateOrientation(float deltaTime) {
	if (VMath::mag(angularVel) < VERY_SMALL) { // BEWARE! Don't use == here for floats
	// If angle is zero, get outta here
	return;
	}
	Vec3 axis = VMath::normalize(angularVel);
	float angularVelMag = VMath::mag(angularVel);// * radius; // <- magnitude of angular vel * deltaTime
	float angleRadians = angularVelMag * deltaTime;
	if (angleRadians < VERY_SMALL) { // BEWARE! Don't use == here for floats
		// If angle is zero, get outta here
		return;
	}
	float angleDegrees = angleRadians * RADIANS_TO_DEGREES;
	Quaternion rotation = QMath::angleAxisRotation(angleDegrees, axis);
	orientation = rotation * orientation; //Yep, order matters;
}

void Body::UpdateAngularVel(float deltaTime) {
	// Remember vf = vi + at
	// Do same but with angular vel and angular 
	// omega_final = omega_init + angAcc * deltaTime

	angularVel += angularAcc * deltaTime;
	//angularVel = vel / radius; 
}


//Only update pos for now
// We will use vf = vi + at in assignment 3
void Body::UpdatePos(float deltaTime) {
	pos += vel * deltaTime + 0.5f * accel * deltaTime * deltaTime;

}

void Body::UpdateVel(float deltaTime) {
	//if (VMath::mag(angularVel) < VERY_SMALL) { // BEWARE! Don't use == here for floats
	//	// If angle is zero, get outta here
	//	return;
	//}
	//float speed = VMath::mag(angularVel) * radius;
	//Vec3 cross = VMath::cross(angularVel, angularAcc);
	//angularVel = cross * speed; 

	vel += accel * deltaTime;
}

void Body::UpdateLinearVel(Vec3 planeNormal) {
	Vec3 r = planeNormal * radius;
	vel = VMath::cross(angularVel, r);
}

bool Body::OnCreate() {
	return true;
}

void Body::OnDestroy() {
}

void Body::Render() const {
}



// Use DOT to find angle, use Cross to find axis. That's for ball rolling down the plane.