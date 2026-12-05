#pragma once
#include "Brother/Core/Base.hpp"
#include "Brother/Renderer/MaterialSystem.hpp"

namespace Brother {

    struct Vertex {
        Vec3 position;
        Vec3 normal;
        Vec3 tangent;
        Vec2 texCoord;
    };

    struct LODLevel {
        uint32_t indexCount = 0;
        float maxDistance = 50.0f;
    };

    struct Mesh {
        std::string name;
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
        std::vector<LODLevel> lods;
        Vec3 boundingCenter{0.0f, 0.0f, 0.0f};
        float boundingRadius = 1.0f;
    };

    struct RenderCommand {
        const Mesh* mesh = nullptr;
        const Material* material = nullptr;
        Mat4 transform;
        uint32_t instanceCount = 1;
    };

    class BROTHER_API MeshRenderer {
    public:
        static uint32_t SelectLODIndexCount(const Mesh& mesh, float distanceToCamera);
    };
}
