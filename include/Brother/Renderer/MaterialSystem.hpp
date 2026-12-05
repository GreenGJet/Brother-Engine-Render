#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    enum class MaterialShadingModel {
        PBR_MetallicRoughness = 0,
        PBR_SpecularGlossiness = 1,
        Stylized_CelToon = 2,
        Stylized_GraphicNovel = 3,
        Stylized_HandPainted = 4,
        Hybrid_StylizedPBR = 5
    };

    struct PBRParameters {
        Vec4 baseColor{1.0f, 1.0f, 1.0f, 1.0f};
        float metallic = 0.0f;
        float roughness = 0.5f;
        Vec3 specularColor{0.04f, 0.04f, 0.04f};
        float glossiness = 0.5f;
        float aoStrength = 1.0f;
        float normalScale = 1.0f;
        float parallaxHeightScale = 0.02f;
        Vec3 emissiveColor{0.0f, 0.0f, 0.0f};
        float emissiveIntensity = 0.0f;
    };

    struct StylizedParameters {
        uint32_t lightBands = 3;
        uint32_t shadowBands = 2;
        float bandSmoothness = 0.05f;
        Vec3 shadowTint{0.18f, 0.16f, 0.28f};
        Vec3 highlightTint{1.0f, 0.98f, 0.92f};
        float rimLightIntensity = 0.45f;
        float rimLightPower = 3.0f;
        bool enableInvertedHullOutline = true;
        float outlineThickness = 0.025f;
        Vec4 outlineColor{0.05f, 0.05f, 0.05f, 1.0f};
        bool enableCrossHatching = false;
        float crossHatchDensity = 12.0f;
        bool enablePosterization = false;
        uint32_t posterizeLevels = 6;
        bool flatShading = false;
    };

    struct MaterialTextures {
        uint32_t albedoMap = 0;
        uint32_t normalMap = 0;
        uint32_t metallicRoughnessMap = 0;
        uint32_t aoMap = 0;
        uint32_t heightParallaxMap = 0;
        uint32_t shadingRampMap = 0;
        uint32_t crossHatchMap = 0;
    };

    class BROTHER_API Material {
    public:
        Material(const std::string& name, MaterialShadingModel model = MaterialShadingModel::PBR_MetallicRoughness);

        const std::string& GetName() const { return m_Name; }
        MaterialShadingModel GetShadingModel() const { return m_Model; }
        void SetShadingModel(MaterialShadingModel model) { m_Model = model; }

        PBRParameters& PBR() { return m_PBR; }
        const PBRParameters& PBR() const { return m_PBR; }

        StylizedParameters& Stylized() { return m_Stylized; }
        const StylizedParameters& Stylized() const { return m_Stylized; }

        MaterialTextures& Textures() { return m_Textures; }
        const MaterialTextures& Textures() const { return m_Textures; }

        std::vector<std::string> BuildShaderDefines() const;

    private:
        std::string m_Name;
        MaterialShadingModel m_Model;
        PBRParameters m_PBR;
        StylizedParameters m_Stylized;
        MaterialTextures m_Textures;
    };
}
