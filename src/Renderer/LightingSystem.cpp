#include "Brother/Renderer/LightingSystem.hpp"
#include <algorithm>

namespace Brother {

    void LightingSystem::AddLight(const Light& light) {
        m_Lights.push_back(light);
    }

    void LightingSystem::ClearLights() {
        m_Lights.clear();
    }

    void LightingSystem::SetAmbientLight(const Vec3& skyColor, const Vec3& groundColor, float intensity) {
        m_SkyAmbient = skyColor;
        m_GroundAmbient = groundColor;
        m_AmbientIntensity = intensity;
    }

    void LightingSystem::SetGlobalIBL(const IBLProbe& probe) {
        m_GlobalIBL = probe;
    }

    Vec3 LightingSystem::EvaluatePBRDirect(
        const Vec3& N, const Vec3& V, const Vec3& L,
        const Vec3& albedo, float metallic, float roughness,
        const Vec3& lightRadiance) const
    {
        auto dot3 = [](const Vec3& a, const Vec3& b) {
            return std::max(0.0f, a.x * b.x + a.y * b.y + a.z * b.z);
        };
        Vec3 H{V.x + L.x, V.y + L.y, V.z + L.z};
        float lenH = std::sqrt(H.x * H.x + H.y * H.y + H.z * H.z);
        if (lenH > 1e-5f) { H.x /= lenH; H.y /= lenH; H.z /= lenH; }

        float NdotL = dot3(N, L);
        float NdotV = std::max(dot3(N, V), 1e-4f);
        float NdotH = dot3(N, H);
        float HdotV = dot3(H, V);

        // GGX Normal Distribution Function
        float a = roughness * roughness;
        float a2 = a * a;
        float denom = (NdotH * NdotH * (a2 - 1.0f) + 1.0f);
        float D = a2 / (3.14159265f * denom * denom + 1e-5f);

        // Schlick-GGX Geometry Function
        float k = ((roughness + 1.0f) * (roughness + 1.0f)) / 8.0f;
        float G = (NdotV / (NdotV * (1.0f - k) + k)) * (NdotL / (NdotL * (1.0f - k) + k));

        // Fresnel-Schlick Approximation
        float fresnelFactor = std::pow(1.0f - HdotV, 5.0f);
        auto fresnel = [&](float f0, float alb) {
            float baseF0 = f0 * (1.0f - metallic) + alb * metallic;
            return baseF0 + (1.0f - baseF0) * fresnelFactor;
        };

        Vec3 F{fresnel(0.04f, albedo.x), fresnel(0.04f, albedo.y), fresnel(0.04f, albedo.z)};
        float specDenom = 4.0f * NdotV * NdotL + 1e-4f;
        float invPi = 1.0f / 3.14159265f;

        Vec3 out;
        out.x = (((1.0f - F.x) * (1.0f - metallic) * albedo.x * invPi) + (D * G * F.x / specDenom)) * lightRadiance.x * NdotL;
        out.y = (((1.0f - F.y) * (1.0f - metallic) * albedo.y * invPi) + (D * G * F.y / specDenom)) * lightRadiance.y * NdotL;
        out.z = (((1.0f - F.z) * (1.0f - metallic) * albedo.z * invPi) + (D * G * F.z / specDenom)) * lightRadiance.z * NdotL;
        return out;
    }
}
