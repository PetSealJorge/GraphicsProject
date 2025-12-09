#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 vVertex;

layout(location = 1) uniform mat4 projectionMatrix;
layout(location = 2) uniform mat4 viewMatrix;

out vec3 uvwCoords;

void main() {
    uvwCoords = vec3(vVertex);
    uvwCoords.x *= -1.0;
    gl_Position = projectionMatrix * viewMatrix * vVertex;
}