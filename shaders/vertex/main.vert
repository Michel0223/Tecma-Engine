#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;

layout(set = 0, binding = 0) uniform uniform_buffer {
    mat4 model;
    mat4 view;
    mat4 projection;
} camera_ubo;

layout(location = 0) out vec3 fragColor;

void main() {
    vec3 positions[3] = vec3[](vec3(0.0, 0.5, 0.0), vec3(0.0, -0.5, 0.0), vec3(0.0, 0.0, 0.0));
    gl_Position = vec4(positions[gl_VertexIndex], 1.0);    
    fragColor = vec3(1.0, 1.0, 0.0);

}