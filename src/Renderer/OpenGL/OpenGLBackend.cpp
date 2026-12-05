#include "Brother/Renderer/OpenGL/OpenGLBackend.hpp"
#include <iostream>

namespace Brother {
    void OpenGLBackend::Init() {
        m_DeviceInfo = GPUCapabilities::QueryForAPI(GraphicsAPI::OpenGL);
        std::cout << "[OpenGL Backend] Initialized (" << m_DeviceInfo.apiVersion << ")\n";
    }

    void OpenGLBackend::Shutdown() {
        std::cout << "[OpenGL Backend] Context released.\n";
    }

    void OpenGLBackend::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        (void)x; (void)y; (void)width; (void)height;
    }

    void OpenGLBackend::SetClearColor(float r, float g, float b, float a) {
        m_ClearColor = {r, g, b, a};
    }

    void OpenGLBackend::Clear() {
    }

    void OpenGLBackend::SetWireframeMode(bool enabled) {
        m_Wireframe = enabled;
    }

    void OpenGLBackend::DrawIndexed(uint32_t indexCount, uint32_t instanceCount) {
        (void)indexCount; (void)instanceCount;
    }
}
