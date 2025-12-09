#ifndef SCENE5_H
#define SCENE5_H
#include "Scene.h"
#include "Vector.h"
#include <Matrix.h>
#include "Texture.h"
#include "Trackball.h"
#include "Camera.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;
class Texture;

class Scene5g : public Scene {
private:
	//Camera* camera;
	Camera camera;
	Body* sphere;
	Trackball trackball;

	Texture* texture;

	Shader* shader;
	Mesh* mesh;
	Mesh* sphereMesh;
	
	Matrix4 projectionMatrix;
	Matrix4 viewMatrix;
	Matrix4 modelMatrix;
	
	bool drawInWireMode;
	float tessLevelOuter = 1.0f;
	float tessLevelInner = 1.0f;
	Vec3 lightPos;

	Body* terrain; 
	Mesh* terrainMesh;
	Texture* terrainTexture;
	Matrix4 terrainModelMatrix;
	Shader* tessShader;

	Texture* heightMap;
	Texture* diffuseMap;
	Texture* normalMap;

	Texture* sphereTexture;
	Matrix4 sphereModelMatrix;

	int i; // for the vector below
	std::vector<Vec3 > lightPositions;
	Vec3 lightPos1;
	Vec3 lightPos2;

public:
	explicit Scene5g();
	virtual ~Scene5g();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
};


#endif // SCENE1_H