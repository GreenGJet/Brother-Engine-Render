#pragma once
#include "Brother/Core/Base.hpp"
#include "Brother/Renderer/MaterialSystem.hpp"

namespace Brother {

    class BROTHER_API StylizedPipeline {
    public:
        // Quantizes continuous lighting intensity into discrete cel/toon bands
        static float QuantizeLighting(float ndotl, uint32_t lightBands, uint32_t shadowBands, float smoothness);

        // Evaluates complete stylized shading output combining artistic controls and optional realistic light
        static Vec3 EvaluateStylizedShading(
            const Vec3& normal,
            const Vec3& viewDir,
            const Vec3& lightDir,
            const Vec3& lightColor,
            const Material& material
        );
    };
}
