#include <iostream>
#include "Brother/Renderer/RenderEngine.hpp"

int main() {
    std::cout << "=== Brother-Engine-Render Standalone Demo ===\n";

    Brother::EngineConfig cfg;
    cfg.api = Brother::GraphicsAPI::OpenGL; // Switchable: OpenGL, DirectX9, DirectX10
    cfg.preferredRenderPath = Brother::RenderPath::ForwardPlus;
    cfg.quality = Brother::QualityLevel::Ultra;
    cfg.viewportWidth = 1920;
    cfg.viewportHeight = 1080;

    Brother::RenderEngine engine;
    if (!engine.Initialize(cfg)) {
        std::cerr << "Failed to initialize Brother-Engine-Render.\n";
        return 1;
    }

    std::cout << "Active GPU: " << engine.GetGPUInfo().deviceName << "\n";
    std::cout << "Selected Render Path: " << static_cast<int>(engine.GetActiveRenderPath()) << "\n";

    // Setup Camera
    Brother::Camera camera;
    camera.SetPerspective(60.0f, 16.0f / 9.0f, 0.1f, 500.0f);
    camera.SetTransform({0.0f, 2.0f, 6.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});

    // Setup Directional Sun Light
    Brother::Light sun;
    sun.type = Brother::LightType::Directional;
    sun.direction = {-0.5f, -1.0f, -0.3f};
    sun.color = {1.0f, 0.96f, 0.90f};
    sun.intensity = 3.2f;
    engine.Lighting().AddLight(sun);

    // 1. Realistic PBR Material
    Brother::Material pbrMetal("BrushedTitanium", Brother::MaterialShadingModel::PBR_MetallicRoughness);
    pbrMetal.PBR().baseColor = {0.78f, 0.80f, 0.84f, 1.0f};
    pbrMetal.PBR().metallic = 0.92f;
    pbrMetal.PBR().roughness = 0.24f;

    // 2. Stylized Cel-Shaded Material
    Brother::Material toonHero("CelHeroShader", Brother::MaterialShadingModel::Stylized_CelToon);
    toonHero.PBR().baseColor = {0.95f, 0.35f, 0.25f, 1.0f};
    toonHero.Stylized().lightBands = 3;
    toonHero.Stylized().shadowBands = 2;
    toonHero.Stylized().enableInvertedHullOutline = true;
    toonHero.Stylized().enableCrossHatching = true;

    // Create Test Mesh with LODs
    Brother::Mesh sampleCube;
    sampleCube.name = "HeroAsset";
    sampleCube.indices.resize(360, 0);
    sampleCube.lods = {{360, 25.0f}, {180, 75.0f}, {60, 250.0f}};

    // Render Frame
    engine.BeginFrame(camera);
    engine.Submit({&sampleCube, &pbrMetal, Brother::Mat4{}, 1});
    engine.Submit({&sampleCube, &toonHero, Brother::Mat4{}, 16}); // Instanced batch
    engine.EndFrame();

    const auto& stats = engine.GetStats();
    std::cout << "Frame Stats -> DrawCalls: " << stats.drawCalls
              << " | Triangles: " << stats.submittedTriangles
              << " | Instanced Batches: " << stats.instancedBatches << "\n";

    engine.Shutdown();
    return 0;
}
