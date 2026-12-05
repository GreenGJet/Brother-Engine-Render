#include "Brother/Renderer/Camera.hpp"

namespace Brother {

    void Camera::SetPerspective(float fovDegrees, float aspect, float nearClip, float farClip) {
        m_Fov = fovDegrees;
        m_Aspect = aspect;
        m_Near = nearClip;
        m_Far = farClip;
        float f = 1.0f / std::tan((fovDegrees * 0.5f) * 3.14159265f / 180.0f);
        m_Projection.m[0] = f / aspect;
        m_Projection.m[5] = f;
        m_Projection.m[10] = (farClip + nearClip) / (nearClip - farClip);
        m_Projection.m[11] = -1.0f;
        m_Projection.m[14] = (2.0f * farClip * nearClip) / (nearClip - farClip);
        m_Projection.m[15] = 0.0f;
        UpdateFrustum();
    }

    void Camera::SetTransform(const Vec3& position, const Vec3& target, const Vec3& up) {
        m_Position = position;
        m_Target = target;
        m_Up = up;
        UpdateFrustum();
    }

    void Camera::UpdateFrustum() {
        m_FrustumPlanes[0] = {{ 1.0f, 0.0f, 0.0f}, m_Far};
        m_FrustumPlanes[1] = {{-1.0f, 0.0f, 0.0f}, m_Far};
        m_FrustumPlanes[2] = {{ 0.0f, 1.0f, 0.0f}, m_Far};
        m_FrustumPlanes[3] = {{ 0.0f,-1.0f, 0.0f}, m_Far};
        m_FrustumPlanes[4] = {{ 0.0f, 0.0f, 1.0f}, -m_Near};
        m_FrustumPlanes[5] = {{ 0.0f, 0.0f,-1.0f}, m_Far};
    }

    bool Camera::IsSphereInFrustum(const Vec3& center, float radius) const {
        float dx = center.x - m_Position.x;
        float dy = center.y - m_Position.y;
        float dz = center.z - m_Position.z;
        float distSq = dx * dx + dy * dy + dz * dz;
        float maxRange = m_Far + radius;
        return distSq <= (maxRange * maxRange);
    }
}
