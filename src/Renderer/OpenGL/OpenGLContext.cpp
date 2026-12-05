#include "Brother/Renderer/OpenGL/OpenGLContext.hpp"
#include <iostream>

namespace Brother {
    void OpenGLContext::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::OpenGL);
        std::cout << "[OpenGL Context] STUB: nenhum dispositivo real criado.\n";
    }
    void OpenGLContext::Shutdown() {}
    void OpenGLContext::SetViewport(uint32_t, uint32_t, uint32_t, uint32_t) {}
    void OpenGLContext::SetClearColor(float, float, float, float) {}
    void OpenGLContext::Clear() {}
    void OpenGLContext::SetWireframeMode(bool) {}
    void OpenGLContext::DrawIndexed(uint32_t, uint32_t) {}
}
