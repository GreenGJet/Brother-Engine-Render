#pragma once
#include "Brother/Core/Base.hpp"
#include "Brother/Core/ResourceManager.hpp"
#include "Brother/Renderer/RendererAPI.hpp"
#include "Brother/Renderer/Camera.hpp"
#include "Brother/Renderer/Framebuffer.hpp"
#include "Brother/Renderer/ShaderSystem.hpp"
#include "Brother/Renderer/LightingSystem.hpp"
#include "Brother/Renderer/ShadowSystem.hpp"
#include "Brother/Renderer/ScreenSpaceEffects.hpp"
#include "Brother/Renderer/PostProcessing.hpp"
#include "Brother/Renderer/StylizedPipeline.hpp"
#include "Brother/Renderer/MeshRenderer.hpp"

namespace Brother {

    struct EngineConfig {
        GraphicsAPI api = GraphicsAPI::OpenGL;
        RenderPath preferredRenderPath = RenderPath::Deferred;
        QualityLevel quality = QualityLevel::High;
        uint32_t viewportWidth = 1280;
        uint32_t viewportHeight = 720;
    };

    class BROTHER_API RenderEngine {
    public:
        bool Initialize(const EngineConfig& config);
        void Shutdown();

        void BeginFrame(const Camera& camera);
        void Submit(const RenderCommand& command);
        void EndFrame();

        void SetDebugViewMode(DebugViewMode mode);
        DebugViewMode GetDebugViewMode() const { return m_DebugMode; }

        LightingSystem& Lighting() { return m_Lighting; }
        ShadowSystem& Shadows() { return m_Shadows; }
        ScreenSpaceEffects& ScreenSpace() { return m_ScreenSpace; }
        PostProcessingPipeline& PostProcess() { return m_PostProcess; }
        ResourceManager& Resources() { return m_Resources; }
        ShaderSystem& Shaders() { return m_Shaders; }

        const RenderStats& GetStats() const { return m_Stats; }
        RenderPath GetActiveRenderPath() const { return m_ActiveRenderPath; }
        GPUDeviceInfo GetGPUInfo() const { return m_GPUInfo; }

    private:
        std::unique_ptr<RendererAPI> m_Backend;
        std::unique_ptr<Framebuffer> m_MainFramebuffer;
        GPUDeviceInfo m_GPUInfo;
        RenderPath m_ActiveRenderPath = RenderPath::Forward;
        QualityLevel m_ActiveQuality = QualityLevel::Medium;
        DebugViewMode m_DebugMode = DebugViewMode::None;

        Camera m_CurrentCamera;
        std::vector<RenderCommand> m_CommandQueue;
        RenderStats m_Stats;

        ResourceManager m_Resources;
        ShaderSystem m_Shaders;
        LightingSystem m_Lighting;
        ShadowSystem m_Shadows;
        ScreenSpaceEffects m_ScreenSpace;
        PostProcessingPipeline m_PostProcess;
    };
}
