#ifndef SCENE1_H
#define SCENE1_H
#include "Scene.h"
#include "Vector.h"
#include <Matrix.h>
#include <vector>
#include "trackball.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;
class Texture;

class Scene1g : public Scene {
private:
	Body* sphere;
	Body* mario;
	Body* skull;

	Shader* shader;

	Mesh* mesh;
	Mesh* skullMesh;

	Texture* texture;
	Texture* eye1Texture;
	Texture* eye2Texture;
	Texture* skullTexture;

	Matrix4 projectionMatrix;
	Matrix4 viewMatrix;
	Matrix4 modelMatrix;
	Matrix4 eye1ModelMatrix;
	Matrix4 eye2ModelMatrix;
	Matrix4 moonModelMatrix;
	Matrix4 skullModelMatrix;

	bool drawInWireMode;
	int i; // for the vector below
	std::vector<Vec3 > lightPositions;
	Vec3 lightPos1;
	Vec3 lightPos2;

	Trackball trackball;

public:
	explicit Scene1g();
	virtual ~Scene1g();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
};


#endif // SCENE1_H