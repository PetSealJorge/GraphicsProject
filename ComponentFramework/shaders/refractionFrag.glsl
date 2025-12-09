#version 450
#extension GL_ARB_separate_shader_objects : enable

// Grab the skybox texture from the CPUs
uniform samplerCube skybox;

layout(location = 0) out vec4 fragColor;

layout(location = 0) in vec3 eyeDir;
layout(location = 1) in vec3 normal;

void main() {
// Grab the color from the skybox texture
// Point in a random direction
    vec3 dir = vec3 (1,1,0);

// instead of a random direction, use the reflcetion vector
    vec3 P = (dot(-eyeDir, normal)) * normal;
    vec3 reflectionVector = eyeDir + 2.0 * P;

    // Now let's try refraction
    float etaRatio = 1.0 / 1.53; // eta_1 / eta_2, ratio of refractino indicies
    // In Umer's scribbles, he used the word incoming
    vec3 incoming = eyeDir;
    float cosTheta = dot(-incoming, normal);
    vec3 incoming_parallel = incoming + cosTheta * normal;
    vec3 refraction_parallel = etaRatio * incoming_parallel;
    float refraction_parallel_squared = length(refraction_parallel) * length(refraction_parallel);
    vec3 refraction_perp = -sqrt(1 - refraction_parallel_squared) * normal;// Refraction perpendicular
    vec3 refractionVector = refraction_parallel + refraction_perp;

    vec4 colorFromSkyboxRefl = texture(skybox, reflectionVector); // reflection
    vec4 colorFromSkyboxRefr = texture(skybox, refractionVector); // refraction

    //vec3 dir = vec3(1,0,0);
    //vec4 colorFromSkybox = texture(skybox, dir);
    
    fragColor = mix(colorFromSkyboxRefl, colorFromSkyboxRefr, 1);
    
    //fragColor = vec4(1.0,0.4,0.4,0.0);
}