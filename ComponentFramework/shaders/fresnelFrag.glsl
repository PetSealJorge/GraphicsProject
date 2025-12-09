#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 fragColor;
uniform samplerCube skybox;
layout(location = 0) in vec3 vertNormal;
layout(location = 1) in vec3 eyeDir; 

void main() {
    vec3 reflection = reflect(-eyeDir, vertNormal);
	vec4 reflectColor = texture(skybox, reflection);
	vec3 refraction = refract(-eyeDir, vertNormal, 1.0/1.52);
	vec4 refractColor = texture(skybox,refraction);


	fragColor = mix(reflectColor,refractColor);
}