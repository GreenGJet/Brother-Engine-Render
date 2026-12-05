#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    struct GPUDeviceInfo {
        std::string deviceName = "Generic GPU";
        std::string apiVersion = "Unknown";
        uint32_t maxRenderTargets = 1;
        uint32_t maxTextureSize = 2048;
        bool supportsHDR = false;
        bool supportsInstancing = false;
        bool supportsComputeOrForwardPlus = false;
        bool supportsHBAO = false;
        bool supportsTAA = false;
        bool supportsDeferred = false;
        uint32_t shaderModelMajor = 2;
        uint32_t shaderModelMinor = 0;
    };

    class BROTHER_API GPUCapabilities {
    public:
        static GPUDeviceInfo QueryForAPI(GraphicsAPI api);
        static RenderPath SelectOptimalRenderPath(const GPUDeviceInfo& info, RenderPath requested);
        static QualityLevel ClampQualityToHardware(const GPUDeviceInfo& info, QualityLevel requested);
    };
}
