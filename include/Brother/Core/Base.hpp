#pragma once

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <cmath>
#include <array>

#ifdef BROTHER_PLATFORM_WINDOWS
    #define BROTHER_API __declspec(dllexport)
#else
    #define BROTHER_API
#endif

namespace Brother {

    struct Vec2 { float x = 0.0f, y = 0.0f; };
    struct Vec3 { float x = 0.0f, y = 0.0f, z = 0.0f; };
    struct Vec4 { float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f; };

    struct Mat4 {
        float m[16] = {
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,0,1
        };
    };

    enum class GraphicsAPI {
        None = 0,
        OpenGL = 1,
        DirectX9 = 2,
        DirectX10 = 3
    };

    enum class QualityLevel {
        Low = 0,
        Medium = 1,
        High = 2,
        Ultra = 3
    };

    enum class RenderPath {
        Forward = 0,
        Deferred = 1,
        ForwardPlus = 2
    };

    enum class DebugViewMode {
        None = 0,
        Wireframe,
        Normals,
        Depth,
        ShadowMap,
        Albedo,
        MetallicRoughness,
        LightingOnly,
        StylizedOutlines
    };

    struct RenderStats {
        float fps = 0.0f;
        float frameTimeMs = 0.0f;
        uint32_t drawCalls = 0;
        uint32_t submittedTriangles = 0;
        uint32_t culledMeshes = 0;
        uint32_t instancedBatches = 0;
    };
}
