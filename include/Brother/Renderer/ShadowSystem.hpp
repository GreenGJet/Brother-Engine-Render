#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    struct ShadowSettings {
        uint32_t cascadeCount = 4;
        uint32_t resolution = 2048;
        float splitLambda = 0.65f;
        bool enablePCF = true;
        uint32_t pcfKernelSize = 3;
        bool enableContactShadows = true;
        float contactShadowLength = 0.15f;
        float bias = 0.0025f;
    };

    class BROTHER_API ShadowSystem {
    public:
        void Configure(const ShadowSettings& settings, const struct GPUDeviceInfo& gpu);
        void ComputeCascadeSplits(float nearClip, float farClip);
        const std::vector<float>& GetCascadeSplits() const { return m_CascadeSplits; }
        const ShadowSettings& GetSettings() const { return m_Settings; }

    private:
        ShadowSettings m_Settings;
        std::vector<float> m_CascadeSplits;
    };
}
