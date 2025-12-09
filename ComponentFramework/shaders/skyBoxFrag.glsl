#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) out vec4 fragColor;
uniform samplerCube skybox;
in vec3 uvwCoords;

void main() {
    fragColor = texture(skybox, uvwCoords);
    //fragColor = vec4(1,1,1,1);
}