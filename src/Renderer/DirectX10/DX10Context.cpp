#include "Brother/Renderer/DirectX10/DX10Context.hpp"
#include <iostream>

namespace Brother {
    void DX10Context::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::DirectX10);
        std::cout << "[DirectX 10 Context] STUB: nenhum dispositivo real criado.\n";
    }
    void DX10Context::Shutdown() {}
    void DX10Context::SetViewport(uint32_t, uint32_t, uint32_t, uint32_t) {}
    void DX10Context::SetClearColor(float, float, float, float) {}
    void DX10Context::Clear() {}
    void DX10Context::SetWireframeMode(bool) {}
    void DX10Context::DrawIndexed(uint32_t, uint32_t) {}
}
