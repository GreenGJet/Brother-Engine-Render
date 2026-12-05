#include "Brother/Renderer/PostProcessing.hpp"

namespace Brother {

    void PostProcessingPipeline::Configure(const PostProcessSettings& settings, const GPUDeviceInfo& gpu) {
        m_Settings = settings;
        if (m_Settings.aaMode == AntiAliasingMode::TAA && !gpu.supportsTAA) {
            m_Settings.aaMode = AntiAliasingMode::FXAA;
        }
        if (!gpu.supportsHDR) {
            m_Settings.enableBloom = false;
        }
    }
}
