#include "Brother/Renderer/ScreenSpaceEffects.hpp"

namespace Brother {

    void ScreenSpaceEffects::Configure(const ScreenSpaceConfig& config, const GPUDeviceInfo& gpu, QualityLevel quality) {
        m_Config = config;

        // Graceful fallback for HBAO -> SSAO on older GPUs (e.g., DirectX 9)
        if (m_Config.aoTechnique == AOTechnique::HBAO && !gpu.supportsHBAO) {
            m_Config.aoTechnique = AOTechnique::SSAO;
        }

        if (quality == QualityLevel::Low) {
            m_Config.enableSSR = false;
            m_Config.enableSSGI = false;
            m_Config.ssrMaxSteps = 0;
        } else if (quality == QualityLevel::Medium) {
            m_Config.ssrMaxSteps = 16;
            m_Config.enableSSGI = false;
        } else if (quality == QualityLevel::High) {
            m_Config.ssrMaxSteps = 32;
        } else {
            m_Config.ssrMaxSteps = 64;
        }
    }
}
