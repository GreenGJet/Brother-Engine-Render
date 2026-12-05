#include "Brother/Renderer/Framebuffer.hpp"

namespace Brother {

    Framebuffer::Framebuffer(const FramebufferSpec& spec) : m_Spec(spec) {}

    void Framebuffer::Resize(uint32_t width, uint32_t height) {
        if (width == 0 || height == 0) return;
        m_Spec.width = width;
        m_Spec.height = height;
    }
}
