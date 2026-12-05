#include "Brother/Core/GPUCapabilities.hpp"

namespace Brother {

    GPUDeviceInfo GPUCapabilities::QueryForAPI(GraphicsAPI api) {
        GPUDeviceInfo info;
        switch (api) {
            case GraphicsAPI::DirectX9:
                info.deviceName = "DirectX 9 Compatible Adapter";
                info.apiVersion = "Direct3D 9.0c (SM 3.0)";
                info.maxRenderTargets = 4;
                info.maxTextureSize = 4096;
                info.supportsHDR = true;
                info.supportsInstancing = true;
                info.supportsComputeOrForwardPlus = false;
                info.supportsHBAO = false;
                info.supportsTAA = false;
                info.supportsDeferred = true;
                info.shaderModelMajor = 3;
                info.shaderModelMinor = 0;
                break;

            case GraphicsAPI::DirectX10:
                info.deviceName = "DirectX 10 Compatible Adapter";
                info.apiVersion = "Direct3D 10.0 / 10.1 (SM 4.0)";
                info.maxRenderTargets = 8;
                info.maxTextureSize = 8192;
                info.supportsHDR = true;
                info.supportsInstancing = true;
                info.supportsComputeOrForwardPlus = false;
                info.supportsHBAO = true;
                info.supportsTAA = true;
                info.supportsDeferred = true;
                info.shaderModelMajor = 4;
                info.shaderModelMinor = 0;
                break;

            case GraphicsAPI::OpenGL:
            default:
                info.deviceName = "OpenGL Core Profile Adapter";
                info.apiVersion = "OpenGL 3.3 / 4.3 Core";
                info.maxRenderTargets = 8;
                info.maxTextureSize = 16384;
                info.supportsHDR = true;
                info.supportsInstancing = true;
                info.supportsComputeOrForwardPlus = true;
                info.supportsHBAO = true;
                info.supportsTAA = true;
                info.supportsDeferred = true;
                info.shaderModelMajor = 4;
                info.shaderModelMinor = 3;
                break;
        }
        return info;
    }

    RenderPath GPUCapabilities::SelectOptimalRenderPath(const GPUDeviceInfo& info, RenderPath requested) {
        if (requested == RenderPath::ForwardPlus && !info.supportsComputeOrForwardPlus) {
            return info.supportsDeferred ? RenderPath::Deferred : RenderPath::Forward;
        }
        if (requested == RenderPath::Deferred && (!info.supportsDeferred || info.maxRenderTargets < 4)) {
            return RenderPath::Forward;
        }
        return requested;
    }

    QualityLevel GPUCapabilities::ClampQualityToHardware(const GPUDeviceInfo& info, QualityLevel requested) {
        if (info.shaderModelMajor < 3 && requested > QualityLevel::Low) {
            return QualityLevel::Low;
        }
        if (info.shaderModelMajor == 3 && requested > QualityLevel::Medium) {
            return QualityLevel::Medium;
        }
        return requested;
    }
}
