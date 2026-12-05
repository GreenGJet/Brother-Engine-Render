#pragma once
#include "Brother/Renderer/RendererAPI.hpp"

namespace Brother {
    class DX10Backend : public RendererAPI {
    public:
        void Init() override;
        void Shutdown() override;
        void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
        void SetClearColor(float r, float g, float b, float a) override;
        void Clear() override;
        void SetWireframeMode(bool enabled) override;
        void DrawIndexed(uint32_t indexCount, uint32_t instanceCount = 1) override;

        GraphicsAPI GetAPI() const override { return GraphicsAPI::DirectX10; }
        GPUDeviceInfo GetDeviceInfo() const override { return m_DeviceInfo; }

    private:
        GPUDeviceInfo m_DeviceInfo;
        Vec4 m_ClearColor{0.1f, 0.1f, 0.12f, 1.0f};
        bool m_Wireframe = false;
    };
}
