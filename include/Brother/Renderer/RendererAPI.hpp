#pragma once

#include "Brother/Core/Base.hpp"
#include "Brother/Core/GPUCapabilities.hpp"

namespace Brother {

    class BROTHER_API RendererAPI {
    public:
        virtual ~RendererAPI() = default;

        virtual void Init() = 0;
        virtual void Shutdown() = 0;
        virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
        virtual void SetClearColor(float r, float g, float b, float a) = 0;
        virtual void Clear() = 0;
        virtual void SetWireframeMode(bool enabled) = 0;
        virtual void DrawIndexed(uint32_t indexCount, uint32_t instanceCount = 1) = 0;

        virtual GraphicsAPI GetAPI() const = 0;
        virtual GPUDeviceInfo GetDeviceInfo() const = 0;

        static std::unique_ptr<RendererAPI> Create(GraphicsAPI api);
    };
}
