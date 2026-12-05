#include "Brother/Renderer/DirectX10/DX10Backend.hpp"
#include <iostream>

namespace Brother {
    void DX10Backend::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::DirectX10);
        std::cout << "[DirectX 10 Backend] Initialized (" << m_DeviceInfo.apiVersion << ").\n";
    }

    void DX10Backend::Shutdown() {
        std::cout << "[DirectX 10 Backend] ID3D10Device released.\n";
    }

    void DX10Backend::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        (void)x; (void)y; (void)width; (void)height;
    }

    void DX10Backend::SetClearColor(float r, float g, float b, float a) {
        m_ClearColor = {r, g, b, a};
    }

    void DX10Backend::Clear() {
    }

    void DX10Backend::SetWireframeMode(bool enabled) {
        m_Wireframe = enabled;
    }

    void DX10Backend::DrawIndexed(uint32_t indexCount, uint32_t instanceCount) {
        (void)indexCount; (void)instanceCount;
    }
}
