#pragma once
#include "Brother/Core/Base.hpp"
#include "Brother/Core/GPUCapabilities.hpp"

namespace Brother {

    enum class AOTechnique {
        None = 0,
        SSAO = 1,
        HBAO = 2
    };

    struct ScreenSpaceConfig {
        bool enableSSR = true;
        uint32_t ssrMaxSteps = 32;
        float ssrRoughnessCutoff = 0.6f;

        AOTechnique aoTechnique = AOTechnique::HBAO;
        float aoRadius = 0.5f;
        float aoIntensity = 1.2f;

        bool enableScreenSpaceShadows = true;
        bool enableSSGI = false;
        bool enableScreenSpaceOutlines = true;
        float outlineDepthThreshold = 0.15f;
        float outlineNormalThreshold = 0.35f;
    };

    class BROTHER_API ScreenSpaceEffects {
    public:
        void Configure(const ScreenSpaceConfig& config, const GPUDeviceInfo& gpu, QualityLevel quality);
        const ScreenSpaceConfig& GetActiveConfig() const { return m_Config; }

    private:
        ScreenSpaceConfig m_Config;
    };
}
