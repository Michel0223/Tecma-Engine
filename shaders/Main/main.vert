#version 450

layout(location = 0) in vec3 TecmaVertexPosition;
layout(location = 1) in vec3 TecmaVertexNormal;
layout(location = 2) in vec2 TecmaVertexTextureUv;

layout(set = 0, binding = 0) uniform TecmaCameraUniformBuffer {
    mat4 TecmaCameraModelMatrix;
    mat4 TecmaCameraViewMatrix;
    mat4 TecmaCameraProjectionMatrix;
    
} camera_ubo;

layout(location = 0) out vec3 fragColor;

void main() {
    gl_Position = vec4(TecmaVertexPosition, 1.0);
    fragColor = vec3(0.0, 0.0, 1.0);

}