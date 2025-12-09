#ifndef BODY_H
#define BODY_H
#include <Vector.h> /// This is in GameDev
#include <Quaternion.h>
#include <QMath.h>
using namespace MATH; 

/// Just forward declair these classes so I can define a pointer to them
/// Used later in the course
class Mesh;
class Texture;

class Body {
public:
    Body();
    ~Body();
	void StraightLineConstraint(float slope, float y_intercept, float deltaTime);
private: /// Physics stuff
public:
	Vec3 pos;
	Vec3 vel;
	Vec3 accel;
	float mass = 1.0;
	float scale = 1.0;
	// New stuff for physics 2
	Vec3 angularVel; // rad/s - Points along rotn axis. Magnitude is angular speed.
	Vec3 angularAcc;
	Matrix3 rotationalInertia; // aka rotation inertia
	Quaternion orientation;
	float radius = 1.0f;
	bool rolling = false;


private: /// Graphics stuff 
	Mesh *mesh;
	Texture *texture;
	
public:
	bool OnCreate();
	void OnDestroy();
	void Update(float deltaTime);
	void Render() const;
	void ApplyForce(Vec3 force); // <- is directional motion
	void ApplyTorque(Vec3 torque); // <- is rotational motion
	//void setAccel(const Vec3 &accel_) { accel = accel_;}
	void UpdateAngularVel(float deltaTime); // Updates angular velocity using rotational equations of motion
	void UpdateOrientation(float deltaTime); // Updates orientation quaternion using the angular velocity
	void UpdatePos(float deltaTime); // Update position or velocity using the equations of motion. It's handy
	//later on with constraints to have these as separate methods
	void UpdateVel(float deltaTime);

	void UpdateLinearVel(Vec3 planeNormal);

	const Matrix4 GetModelMatrix() const; // Build a model matrix to send to the GPU

	void QuadraticConstraint(float a, float b, float c, float deltaTime);
	void CircleConstraint(float r, Vec3 circleCenterPos, float deltaTime);
};

struct Plane {
	Vec3 normal;
	float d = 0.0f;
};

#endif
