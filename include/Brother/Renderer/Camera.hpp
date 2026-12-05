#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    struct FrustumPlane {
        Vec3 normal;
        float distance = 0.0f;
    };

    class BROTHER_API Camera {
    public:
        void SetPerspective(float fovDegrees, float aspect, float nearClip, float farClip);
        void SetTransform(const Vec3& position, const Vec3& target, const Vec3& up);
        bool IsSphereInFrustum(const Vec3& center, float radius) const;

        const Vec3& GetPosition() const { return m_Position; }
        float GetNearClip() const { return m_Near; }
        float GetFarClip() const { return m_Far; }
        const Mat4& GetViewMatrix() const { return m_View; }
        const Mat4& GetProjectionMatrix() const { return m_Projection; }

    private:
        void UpdateFrustum();

        Vec3 m_Position{0.0f, 1.5f, 5.0f};
        Vec3 m_Target{0.0f, 0.0f, 0.0f};
        Vec3 m_Up{0.0f, 1.0f, 0.0f};
        float m_Fov = 60.0f;
        float m_Aspect = 16.0f / 9.0f;
        float m_Near = 0.1f;
        float m_Far = 1000.0f;
        Mat4 m_View;
        Mat4 m_Projection;
        std::array<FrustumPlane, 6> m_FrustumPlanes;
    };
}
