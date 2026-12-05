#include "Brother/Renderer/MeshRenderer.hpp"

namespace Brother {

    uint32_t MeshRenderer::SelectLODIndexCount(const Mesh& mesh, float distanceToCamera) {
        if (mesh.lods.empty()) {
            return static_cast<uint32_t>(mesh.indices.size());
        }
        for (const auto& lod : mesh.lods) {
            if (distanceToCamera <= lod.maxDistance) {
                return lod.indexCount;
            }
        }
        return mesh.lods.back().indexCount;
    }
}
