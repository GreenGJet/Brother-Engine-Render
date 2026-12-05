#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    struct FramebufferSpec {
        uint32_t width = 1280;
        uint32_t height = 720;
        uint32_t colorAttachments = 1;
        bool hdr = true;
        bool hasDepthStencil = true;
        uint32_t samples = 1;
    };

    class BROTHER_API Framebuffer {
    public:
        explicit Framebuffer(const FramebufferSpec& spec);
        void Resize(uint32_t width, uint32_t height);
        const FramebufferSpec& GetSpec() const { return m_Spec; }
        uint32_t GetHandle() const { return m_Handle; }

    private:
        FramebufferSpec m_Spec;
        uint32_t m_Handle = 1;
    };
}
