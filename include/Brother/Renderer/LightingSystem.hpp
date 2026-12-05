#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    enum class LightType {
        Directional = 0,
        Point = 1,
        Spot = 2
    };

    struct Light {
        LightType type = LightType::Directional;
        Vec3 position{0.0f, 5.0f, 0.0f};
        Vec3 direction{0.0f, -1.0f, 0.0f};
        Vec3 color{1.0f, 1.0f, 1.0f};
        float intensity = 1.0f;
        float range = 20.0f;
        float innerConeAngle = 15.0f;
        float outerConeAngle = 35.0f;
        bool castShadows = true;
    };

    struct IBLProbe {
        uint32_t irradianceCubemap = 0;
        uint32_t prefilteredEnvMap = 0;
        uint32_t brdfLUT = 0;
        float intensity = 1.0f;
        Vec3 boxMin{-50.0f, -50.0f, -50.0f};
        Vec3 boxMax{ 50.0f,  50.0f,  50.0f};
    };

    class BROTHER_API LightingSystem {
    public:
        void AddLight(const Light& light);
        void ClearLights();
        void SetAmbientLight(const Vec3& skyColor, const Vec3& groundColor, float intensity);
        void SetGlobalIBL(const IBLProbe& probe);

        // Evaluates GGX Microfacet + Fresnel-Schlick direct specular & diffuse term
        Vec3 EvaluatePBRDirect(const Vec3& N, const Vec3& V, const Vec3& L, const Vec3& albedo, float metallic, float roughness, const Vec3& lightRadiance) const;

        const std::vector<Light>& GetLights() const { return m_Lights; }
        const IBLProbe& GetIBL() const { return m_GlobalIBL; }

    private:
        std::vector<Light> m_Lights;
        Vec3 m_SkyAmbient{0.25f, 0.32f, 0.45f};
        Vec3 m_GroundAmbient{0.12f, 0.10f, 0.09f};
        float m_AmbientIntensity = 0.35f;
        IBLProbe m_GlobalIBL;
    };
}
