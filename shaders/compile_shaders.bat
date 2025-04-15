@echo off
setlocal

:: Set Vulkan SDK path
set VULKAN_SDK=C:\VulkanSDK\1.4.309.0\Bin

:: Ensure the Vulkan SDK is available
if not exist "%VULKAN_SDK%\glslc.exe" (
    echo Vulkan SDK not found in %VULKAN_SDK%.
    pause
    exit /b 1
)

:: Compile vertex shader
echo Compiling vertex shader...
%VULKAN_SDK%\glslc vertex/main.vert -o vertex/main.vert.spv
if %errorlevel% neq 0 (
    echo Vertex shader compilation failed!
    pause
    exit /b 1
)

:: Compile fragment shader
echo Compiling fragment shader...
%VULKAN_SDK%\glslc fragment/main.frag -o fragment/main.frag.spv
if %errorlevel% neq 0 (
    echo Fragment shader compilation failed!
    pause
    exit /b 1
)

echo Compilation complete!
pause