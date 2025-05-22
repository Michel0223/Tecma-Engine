#version 450

layout(location = 0) in vec3 TecmaVertexPosition;
layout(location = 1) in vec3 TecmaVertexNormal;
layout(location = 2) in vec2 TecmaVertexTextureUv;

layout(set = 0, binding = 0) uniform TecmaCameraUniformBuffer {
    mat4 model;
    mat4 view;
    mat4 projection;
    
} camera_ubo;

layout(location = 0) out vec3 fragColor;

const vec3 triangle[] = {
    {1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0},
    {1.0, 1.0, 0.0}
};

void main() {
    gl_Position = vec4(triangle[gl_VertexIndex], 1.0);
    fragColor = vec3(1.0, 0.0, 0.0);

}