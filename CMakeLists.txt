cmake_minimum_required(VERSION 3.20)
project(BrotherEngineRender VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BROTHER_BUILD_DEMOS "Build standalone demonstration application" ON)
option(BROTHER_BUILD_SHARED "Build BrotherEngine as a shared library" OFF)

set(ENGINE_SOURCES
    src/Core/GPUCapabilities.cpp
    src/Core/ResourceManager.cpp
    src/Renderer/RendererAPI.cpp
    src/Renderer/RenderEngine.cpp
    src/Renderer/ShaderSystem.cpp
    src/Renderer/MaterialSystem.cpp
    src/Renderer/LightingSystem.cpp
    src/Renderer/ShadowSystem.cpp
    src/Renderer/ScreenSpaceEffects.cpp
    src/Renderer/PostProcessing.cpp
    src/Renderer/StylizedPipeline.cpp
    src/Renderer/MeshRenderer.cpp
    src/Renderer/Camera.cpp
    src/Renderer/Framebuffer.cpp
    src/Renderer/OpenGL/OpenGLBackend.cpp
    src/Renderer/DirectX9/DX9Backend.cpp
    src/Renderer/DirectX10/DX10Backend.cpp
)

if(BROTHER_BUILD_SHARED)
    add_library(BrotherEngine SHARED ${ENGINE_SOURCES})
else()
    add_library(BrotherEngine STATIC ${ENGINE_SOURCES})
endif()

target_include_directories(BrotherEngine PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(WIN32)
    target_compile_definitions(BrotherEngine PRIVATE BROTHER_PLATFORM_WINDOWS)
else()
    target_compile_definitions(BrotherEngine PRIVATE BROTHER_PLATFORM_LINUX)
endif()

if(BROTHER_BUILD_DEMOS)
    add_executable(BrotherSandbox demos/Sandbox/main.cpp)
    target_link_libraries(BrotherSandbox PRIVATE BrotherEngine)
endif()
