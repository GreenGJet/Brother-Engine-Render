#include "Brother/Renderer/MaterialSystem.hpp"

namespace Brother {

    Material::Material(const std::string& name, MaterialShadingModel model)
        : m_Name(name), m_Model(model) {}

    std::vector<std::string> Material::BuildShaderDefines() const {
        std::vector<std::string> defs;
        switch (m_Model) {
            case MaterialShadingModel::PBR_MetallicRoughness:  defs.push_back("SHADING_PBR_METALLIC"); break;
            case MaterialShadingModel::PBR_SpecularGlossiness: defs.push_back("SHADING_PBR_SPECULAR"); break;
            case MaterialShadingModel::Stylized_CelToon:       defs.push_back("SHADING_STYLIZED_CEL"); break;
            case MaterialShadingModel::Stylized_GraphicNovel:  defs.push_back("SHADING_GRAPHIC_NOVEL"); break;
            case MaterialShadingModel::Stylized_HandPainted:   defs.push_back("SHADING_HAND_PAINTED"); break;
            case MaterialShadingModel::Hybrid_StylizedPBR:     defs.push_back("SHADING_HYBRID_STYLIZED_PBR"); break;
        }
        if (m_Textures.normalMap != 0) defs.push_back("USE_NORMAL_MAP");
        if (m_Textures.heightParallaxMap != 0) defs.push_back("USE_PARALLAX_MAP");
        if (m_Textures.shadingRampMap != 0) defs.push_back("USE_SHADING_RAMP");
        if (m_Stylized.enableCrossHatching) defs.push_back("USE_CROSS_HATCHING");
        if (m_Stylized.enablePosterization) defs.push_back("USE_POSTERIZATION");
        if (m_Stylized.flatShading) defs.push_back("USE_FLAT_SHADING");
        return defs;
    }
}
