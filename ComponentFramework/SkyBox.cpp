#include <glew.h>
#include "SkyBox.h"
#include "Texture.h"
#include <SDL_image.h>


SkyBox::SkyBox(const char* posXFileName_, const char* posYFileName_,
	const char* posZFileName_, const char* negXFileName_,
	const char* negYFileName_, const char* negZFileName_) {

	posXFileName = posXFileName_;
	posYFileName = posYFileName_;
	posZFileName = posZFileName_;
	negXFileName = negXFileName_;
	negYFileName = negYFileName_;
	negZFileName = negZFileName_;
}

bool SkyBox::OnCreate() {
	cubeMesh = new Mesh("meshes/Cube.obj");
	bool status = cubeMesh->OnCreate();
	if (status == false) return false;

	cubeShader = new Shader("shaders/skyBoxVert.glsl", "shaders/skyBoxFrag.glsl");
	status = cubeShader->OnCreate();
	if (status == false) return false;

	status = LoadImages();
	if (status == false) return false;
	/*
	sphere = new Mesh("meshes/Sphere.obj");
	status = sphere->OnCreate();
	if (status == false) return false;

	sphereShader = new Shader("shaders/reflectionVert.glsl", "shaders/reflectionFrag.glsl");
	status = sphereShader->OnCreate();
	if (status == false) return false;
	*/
	return true;
}

void SkyBox::OnDestroy() {
	cubeMesh->OnDestroy();
	delete cubeMesh;
	cubeShader->OnDestroy();
	delete cubeShader;
	glDeleteTextures(1, &textureID);
	//glDeleteTextures(GL_TEXTURE_CUBE_MAP, &textureID);
}

bool SkyBox::LoadImages()
{
	SDL_Surface* textureSurface;// = nullptr;
	int mode;

	glGenTextures(1, &textureID); // generate a singular ID for the texture
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID); // bind texture to the ID

	textureSurface = IMG_Load(posXFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	textureSurface = IMG_Load(negXFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	textureSurface = IMG_Load(posYFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	textureSurface = IMG_Load(negYFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	textureSurface = IMG_Load(posZFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	textureSurface = IMG_Load(negZFileName);
	if (textureSurface == nullptr) {
		return false;
	}
	mode = (textureSurface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, mode, textureSurface->w, textureSurface->h, 0, mode, GL_UNSIGNED_BYTE, textureSurface->pixels);
	SDL_FreeSurface(textureSurface);

	/// Wrapping and filtering options
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

	return true;
}

void SkyBox::Render() const {
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
	cubeMesh->Render();
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

SkyBox::~SkyBox() {}