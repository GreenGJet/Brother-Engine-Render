#include "Brother/Renderer/StylizedPipeline.hpp"
#include <algorithm>

namespace Brother {

    float StylizedPipeline::QuantizeLighting(float ndotl, uint32_t lightBands, uint32_t shadowBands, float smoothness) {
        float clamped = std::max(0.0f, std::min(1.0f, ndotl));
        uint32_t totalBands = std::max<uint32_t>(1, lightBands + shadowBands);
        float scaled = clamped * static_cast<float>(totalBands);
        float bandIndex = std::floor(scaled);
        float frac = scaled - bandIndex;

        float edge = std::max(0.001f, smoothness);
        float smoothStep = std::min(1.0f, frac / edge);
        return (bandIndex + smoothStep) / static_cast<float>(totalBands);
    }

    Vec3 StylizedPipeline::EvaluateStylizedShading(
        const Vec3& normal,
        const Vec3& viewDir,
        const Vec3& lightDir,
        const Vec3& lightColor,
        const Material& material)
    {
        const auto& sty = material.Stylized();
        const auto& pbr = material.PBR();

        float ndotl = normal.x * lightDir.x + normal.y * lightDir.y + normal.z * lightDir.z;
        float ndotv = std::max(0.0f, normal.x * viewDir.x + normal.y * viewDir.y + normal.z * viewDir.z);

        float q = QuantizeLighting((ndotl + 1.0f) * 0.5f, sty.lightBands, sty.shadowBands, sty.bandSmoothness);

        // Rim light for stylized separation
        float rim = std::pow(1.0f - ndotv, sty.rimLightPower) * sty.rimLightIntensity;

        Vec3 result;
        result.x = pbr.baseColor.x * (sty.shadowTint.x * (1.0f - q) + sty.highlightTint.x * q * lightColor.x) + rim * lightColor.x;
        result.y = pbr.baseColor.y * (sty.shadowTint.y * (1.0f - q) + sty.highlightTint.y * q * lightColor.y) + rim * lightColor.y;
        result.z = pbr.baseColor.z * (sty.shadowTint.z * (1.0f - q) + sty.highlightTint.z * q * lightColor.z) + rim * lightColor.z;

        if (sty.enablePosterization && sty.posterizeLevels > 1) {
            float levels = static_cast<float>(sty.posterizeLevels);
            result.x = std::floor(result.x * levels) / levels;
            result.y = std::floor(result.y * levels) / levels;
            result.z = std::floor(result.z * levels) / levels;
        }

        return result;
    }
}
