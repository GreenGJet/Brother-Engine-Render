#include "Brother/Renderer/RendererAPI.hpp"
#include "Brother/Renderer/OpenGL/OpenGLBackend.hpp"
#include "Brother/Renderer/DirectX9/DX9Backend.hpp"
#include "Brother/Renderer/DirectX10/DX10Backend.hpp"
#include <stdexcept>

namespace Brother {

    std::unique_ptr<RendererAPI> RendererAPI::Create(GraphicsAPI api) {
        switch (api) {
            case GraphicsAPI::OpenGL:    return std::make_unique<OpenGLBackend>();
            case GraphicsAPI::DirectX9:  return std::make_unique<DX9Backend>();
            case GraphicsAPI::DirectX10: return std::make_unique<DX10Backend>();
            case GraphicsAPI::None:
            default:
                throw std::runtime_error("[Brother-Engine-Render] Unsupported GraphicsAPI requested.");
        }
    }
}
