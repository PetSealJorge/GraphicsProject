#pragma once
#include "Shader.h"
#include "Mesh.h"

class SkyBox {
private:
	unsigned int textureID;
	const char* posXFileName, * posYFileName, * posZFileName,
		* negXFileName, * negYFileName, * negZFileName;

	Shader* cubeShader;
	Shader* sphereShader;
	Mesh* cubeMesh;
	Mesh* sphere;

public:
	SkyBox(const char* posXFileName_, const char* posYFileName_,
		const char* posZFileName_, const char* negXFileName_,
		const char* negYFileName_, const char* negZfileName_);

	~SkyBox();

	bool OnCreate();
	void OnDestroy();
	//inline Shader* GetShader()const { return cubeShader; }
	Shader* GetShader()const { return cubeShader; }
	bool LoadImages();
	void Render() const;
	unsigned int GetTextureID()const { return textureID; }
};