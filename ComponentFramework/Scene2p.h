#ifndef SCENE2P_H
#define SCENE2P_H
#include "Scene.h"
#include "Vector.h"
#include <Matrix.h>
#include "Body.h"
#include "trackball.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;

class Scene2p : public Scene {
private:
	Body* sphereA;
	Body* sphereB;
	Shader* shader;
	Trackball trackball;
	Vec3 cameraPos;
	Quaternion cameraOri; //Orientation

	Mesh* mesh;
	Matrix4 projectionMatrix;
	Matrix4 viewMatrix;
	Matrix4 modelMatrix;
	bool drawInWireMode;
	Body* plane;
	Mesh* planeMesh;
	float planeAngleRadians;
	Vec3 planeNormal;
	Plane* planeShape;


	/// Added by Scott
	Shader* drawNormalsShader;
	bool drawNormals;

public:
	explicit Scene2p();
	virtual ~Scene2p();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
	void DrawNormals(const Vec4 color) const;
};


#endif // SCENE2P_H