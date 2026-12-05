#include "Brother/Renderer/OpenGL/OpenGLContext.hpp"
#include <iostream>

namespace Brother {
    void OpenGLContext::Init() {
        std::cout << "[OpenGL Backend] Initializing OpenGL Rendering Context...\n";
    }

    void OpenGLContext::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        // glViewport(x, y, width, height);
    }

    void OpenGLContext::SetClearColor(float r, float g, float b, float a) {
        // glClearColor(r, g, b, a);
    }

    void OpenGLContext::Clear() {
        // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLContext::DrawIndexed(uint32_t count) {
        // glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
    }
}
