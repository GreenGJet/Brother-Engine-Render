#pragma once
#include "Brother/Core/Base.hpp"
#include "Brother/Core/GPUCapabilities.hpp"

namespace Brother {

    enum class AntiAliasingMode {
        None = 0,
        FXAA = 1,
        MSAA_4X = 2,
        TAA = 3
    };

    enum class ToneMappingOperator {
        Reinhard = 0,
        ACES_Filmic = 1,
        Uncharted2 = 2,
        Stylized_Artistic = 3
    };

    struct PostProcessSettings {
        bool enableBloom = true;
        float bloomThreshold = 1.0f;
        float bloomIntensity = 0.35f;

        bool enableDepthOfField = false;
        float focusDistance = 10.0f;
        float aperture = 2.8f;

        bool enableMotionBlur = false;
        float motionBlurStrength = 0.5f;

        bool enableVolumetricLightShafts = true;
        float lightShaftDensity = 0.85f;

        bool enableAtmosphericFog = true;
        Vec3 fogColor{0.65f, 0.75f, 0.88f};
        float fogDensity = 0.015f;

        ToneMappingOperator toneMapper = ToneMappingOperator::ACES_Filmic;
        float exposure = 1.0f;
        float saturation = 1.0f;
        float contrast = 1.0f;

        AntiAliasingMode aaMode = AntiAliasingMode::TAA;
    };

    class BROTHER_API PostProcessingPipeline {
    public:
        void Configure(const PostProcessSettings& settings, const GPUDeviceInfo& gpu);
        const PostProcessSettings& GetSettings() const { return m_Settings; }

    private:
        PostProcessSettings m_Settings;
    };
}
