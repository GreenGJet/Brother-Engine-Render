#include "Brother/Renderer/DirectX9/DX9Context.hpp"
#include <iostream>

namespace Brother {
    void DX9Context::Init() {
        std::cout << "[DirectX 9 Backend] Initializing IDirect3D9 device & fixed-function/shader fallback pipeline...\n";
    }

    void DX9Context::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        // D3DVIEWPORT9 vp = { x, y, width, height, 0.0f, 1.0f };
        // m_pd3dDevice->SetViewport(&vp);
    }

    void DX9Context::SetClearColor(float r, float g, float b, float a) {
        // Store clear color for BeginScene/Clear
    }

    void DX9Context::Clear() {
        // m_pd3dDevice->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, color, 1.0f, 0);
    }

    void DX9Context::DrawIndexed(uint32_t count) {
        // m_pd3dDevice->DrawIndexedPrimitive(...)
    }
}
