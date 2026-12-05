#include "Brother/Renderer/RenderEngine.hpp"
#include <chrono>

namespace Brother {

    bool RenderEngine::Initialize(const EngineConfig& config) {
        m_Backend = RendererAPI::Create(config.api);
        m_Backend->Init();
        m_GPUInfo = m_Backend->GetDeviceInfo();

        m_ActiveRenderPath = GPUCapabilities::SelectOptimalRenderPath(m_GPUInfo, config.preferredRenderPath);
        m_ActiveQuality = GPUCapabilities::ClampQualityToHardware(m_GPUInfo, config.quality);

        FramebufferSpec fbSpec;
        fbSpec.width = config.viewportWidth;
        fbSpec.height = config.viewportHeight;
        fbSpec.colorAttachments = (m_ActiveRenderPath == RenderPath::Deferred) ? 4 : 1;
        fbSpec.hdr = m_GPUInfo.supportsHDR;
        m_MainFramebuffer = std::make_unique<Framebuffer>(fbSpec);

        m_Backend->SetViewport(0, 0, config.viewportWidth, config.viewportHeight);
        m_Backend->SetClearColor(0.08f, 0.09f, 0.11f, 1.0f);

        m_Shadows.Configure(ShadowSettings{}, m_GPUInfo);
        m_ScreenSpace.Configure(ScreenSpaceConfig{}, m_GPUInfo, m_ActiveQuality);
        m_PostProcess.Configure(PostProcessSettings{}, m_GPUInfo);

        return true;
    }

    void RenderEngine::Shutdown() {
        m_Resources.ClearAll();
        if (m_Backend) {
            m_Backend->Shutdown();
            m_Backend.reset();
        }
    }

    void RenderEngine::BeginFrame(const Camera& camera) {
        m_CurrentCamera = camera;
        m_CommandQueue.clear();
        m_Stats = RenderStats{};
        m_Shadows.ComputeCascadeSplits(camera.GetNearClip(), camera.GetFarClip());
    }

    void RenderEngine::Submit(const RenderCommand& command) {
        if (!command.mesh || !command.material) return;

        // Frustum culling check
        if (!m_CurrentCamera.IsSphereInFrustum(command.mesh->boundingCenter, command.mesh->boundingRadius)) {
            m_Stats.culledMeshes++;
            return;
        }
        m_CommandQueue.push_back(command);
    }

    void RenderEngine::EndFrame() {
        auto start = std::chrono::high_resolution_clock::now();

        m_Backend->SetWireframeMode(m_DebugMode == DebugViewMode::Wireframe);
        m_Backend->Clear();

        for (const auto& cmd : m_CommandQueue) {
            float dx = cmd.mesh->boundingCenter.x - m_CurrentCamera.GetPosition().x;
            float dy = cmd.mesh->boundingCenter.y - m_CurrentCamera.GetPosition().y;
            float dz = cmd.mesh->boundingCenter.z - m_CurrentCamera.GetPosition().z;
            float dist = std::sqrt(dx * dx + dy * dy + dz * dz);

            uint32_t indexCount = MeshRenderer::SelectLODIndexCount(*cmd.mesh, dist);
            uint32_t instances = m_GPUInfo.supportsInstancing ? cmd.instanceCount : 1;

            m_Backend->DrawIndexed(indexCount, instances);

            m_Stats.drawCalls++;
            m_Stats.submittedTriangles += (indexCount / 3) * instances;
            if (instances > 1) m_Stats.instancedBatches++;
        }

        auto end = std::chrono::high_resolution_clock::now();
        float ms = std::chrono::duration<float, std::milli>(end - start).count();
        m_Stats.frameTimeMs = std::max(ms, 0.01f);
        m_Stats.fps = 1000.0f / m_Stats.frameTimeMs;
    }

    void RenderEngine::SetDebugViewMode(DebugViewMode mode) {
        m_DebugMode = mode;
    }
}
