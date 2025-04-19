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
    gl_Position = camera_ubo.projection * camera_ubo.view * camera_ubo.model * vec4(position, 1.0);
    fragColor = color;
}