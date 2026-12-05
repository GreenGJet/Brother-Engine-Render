#include "Brother/Renderer/DirectX9/DX9Context.hpp"
#include <iostream>

namespace Brother {
    void DX9Context::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::DirectX9);
        std::cout << "[DirectX 9 Context] STUB: nenhum dispositivo real criado.\n";
    }
    void DX9Context::Shutdown() {}
    void DX9Context::SetViewport(uint32_t, uint32_t, uint32_t, uint32_t) {}
    void DX9Context::SetClearColor(float, float, float, float) {}
    void DX9Context::Clear() {}
    void DX9Context::SetWireframeMode(bool) {}
    void DX9Context::DrawIndexed(uint32_t, uint32_t) {}
}
