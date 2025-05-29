#version 450

layout(location = 0) in vec3 TecmaVertexPosition;
layout(location = 1) in vec3 TecmaVertexNormal;
layout(location = 2) in vec2 TecmaVertexTextureUv;

layout(push_constant) uniform TecmaCameraUniformBuffer {
    mat4 TecmaCameraModelMatrix;
    mat4 TecmaCameraViewMatrix;
    mat4 TecmaCameraProjectionMatrix;
    
} camera_ubo;

layout(location = 0) out vec3 fragColor;

void main() {
    mat4 MVP = 
        camera_ubo.TecmaCameraModelMatrix  *
        camera_ubo.TecmaCameraViewMatrix   *
        camera_ubo.TecmaCameraProjectionMatrix;

    gl_Position = MVP * vec4(
        TecmaVertexPosition,
        1.0
    );
    fragColor = vec3(
        camera_ubo.TecmaCameraViewMatrix[2][0], 
        camera_ubo.TecmaCameraViewMatrix[2][1], 
        camera_ubo.TecmaCameraViewMatrix[2][2]
    );

}