#include "Brother/Renderer/ShadowSystem.hpp"
#include "Brother/Core/GPUCapabilities.hpp"

namespace Brother {

    void ShadowSystem::Configure(const ShadowSettings& settings, const GPUDeviceInfo& gpu) {
        m_Settings = settings;
        if (gpu.shaderModelMajor < 3) {
            m_Settings.cascadeCount = 1;
            m_Settings.resolution = 1024;
            m_Settings.enableContactShadows = false;
        } else if (gpu.shaderModelMajor == 3) {
            m_Settings.cascadeCount = std::min<uint32_t>(settings.cascadeCount, 2);
            m_Settings.resolution = std::min<uint32_t>(settings.resolution, 1024);
        }
    }

    void ShadowSystem::ComputeCascadeSplits(float nearClip, float farClip) {
        m_CascadeSplits.resize(m_Settings.cascadeCount);
        float range = farClip - nearClip;
        float ratio = farClip / std::max(nearClip, 0.001f);

        for (uint32_t i = 0; i < m_Settings.cascadeCount; ++i) {
            float p = static_cast<float>(i + 1) / static_cast<float>(m_Settings.cascadeCount);
            float logSplit = nearClip * std::pow(ratio, p);
            float uniformSplit = nearClip + range * p;
            float d = m_Settings.splitLambda * (logSplit - uniformSplit) + uniformSplit;
            m_CascadeSplits[i] = (d - nearClip) / range;
        }
    }
}
