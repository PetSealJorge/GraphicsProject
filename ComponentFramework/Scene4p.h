#ifndef Scene4p_H
#define Scene4p_H
#include "Scene.h"
#include "Vector.h"
#include <Matrix.h>
#include "Trackball.h"
#include <vector>
#include <Triangle.h>
#include "Plane.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;

class Scene4p : public Scene {
private:
	Body* sphere;
	// Don't need the modelMatrices I talked about in the assignment doc

	Shader* shader;
	Trackball trackball;
	// Don't tell Scott about this
	// but lets believe in cameras for a little bit
	Vec3	   cameraPos;
	Quaternion cameraOri;

	Body* triangleBody;
	MATHEX::Triangle* triangleShape;
	Mesh* triangleMesh;

	Mesh* projectionMesh;
	
	/// Added by Scott
	Shader* drawNormalsShader;
	bool drawNormals;

	Mesh* mesh;
	Matrix4 projectionMatrix;
	Matrix4 viewMatrix;
	bool drawInWireMode;

	Body* pointOnPlane;
	Body* pointOnLine01;
	Body* pointOnLine12;
	Body* pointOnLine20;

	Body* collisionPoint;

public:
	explicit Scene4p();
	virtual ~Scene4p();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event& sdlEvent) override;
	/// The w component holds the scale of the normal
	void DrawNormals(const Vec4 color) const;
};


#endif // Scene4p_H