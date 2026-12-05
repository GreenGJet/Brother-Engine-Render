#include "Brother/Renderer/DirectX9/DX9Backend.hpp"
#include <iostream>

namespace Brother {
    void DX9Backend::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::DirectX9);
        std::cout << "[DirectX 9 Backend] Initialized (" << m_DeviceInfo.apiVersion << ") with legacy fallbacks.\n";
    }

    void DX9Backend::Shutdown() {
        std::cout << "[DirectX 9 Backend] IDirect3DDevice9 released.\n";
    }

    void DX9Backend::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        (void)x; (void)y; (void)width; (void)height;
    }

    void DX9Backend::SetClearColor(float r, float g, float b, float a) {
        m_ClearColor = {r, g, b, a};
    }

    void DX9Backend::Clear() {
    }

    void DX9Backend::SetWireframeMode(bool enabled) {
        m_Wireframe = enabled;
    }

    void DX9Backend::DrawIndexed(uint32_t indexCount, uint32_t instanceCount) {
        (void)indexCount; (void)instanceCount;
    }
}
