#version 450
#extension GL_ARB_separate_shader_objects : enable


layout(location = 0) in vec3 inVertex;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inUVCoord;

layout(location = 0) uniform mat4 projectionMatrix;
layout(location = 1) uniform mat4 viewMatrix;
layout(location = 2) uniform mat4 modelMatrix;

// Need a vector going from the eye to the vertex
layout(location = 0) out vec3 eyeDir;
layout(location = 1) out vec3 normal;

void main() {
// Camera does not exist!
// Stick in camera space

    vec4 vertexPosCameraSpace = viewMatrix * modelMatrix * vec4(inVertex, 1.0);
    eyeDir = vec3(vertexPosCameraSpace);
    eyeDir = normalize(eyeDir);

// Send over the normal direction
// Umer doesn't have time for the whole inverse transpose business
// The inverse transpose fixes non-uniform scaling but we don't have that
// So just make sure there's no translation
// Switch off translations by setting 'w = 0'
    
    vec4 inNormal4d = vec4(inNormal.x, inNormal.y, inNormal.z, 0);

    //grab camera space normal
    normal = vec3(viewMatrix * modelMatrix * inNormal4d);
    normal = normalize(normal);

    //normal = inNormal;

    //vec3 vertDir = normalize(vec3(viewMatrix * modelMatrix * inVertex));
   
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(inVertex, 1.0);

    // gl_Position = projectionMatrix * viewMatrix * modelMatrix * inVertex;
}