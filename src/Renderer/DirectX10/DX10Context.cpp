#include "Brother/Renderer/DirectX10/DX10Context.hpp"
#include <iostream>

namespace Brother {
    void DX10Context::Init() {
        std::cout << "[DirectX 10 Backend] Initializing ID3D10Device with modern HLSL pipeline support...\n";
    }

    void DX10Context::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        // D3D10_VIEWPORT vp; ... m_d3d10Device->RSSetViewports(1, &vp);
    }

    void DX10Context::SetClearColor(float r, float g, float b, float a) {
        // Store clear color RGBA array
    }

    void DX10Context::Clear() {
        // m_d3d10Device->ClearRenderTargetView(...);
    }

    void DX10Context::DrawIndexed(uint32_t count) {
        // m_d3d10Device->DrawIndexed(count, 0, 0);
    }
}
