#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoord;

out vec4 FragColor;

uniform vec3 uCamPos;
uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform vec4 uBaseColor;
uniform float uMetallic;
uniform float uRoughness;
uniform int uLightBands;
uniform int uShadowBands;
uniform float uBandSmoothness;

const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float denom = (NdotH * NdotH * (a2 - 1.0) + 1.0);
    return a2 / (PI * denom * denom);
}

vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

float QuantizeBands(float val, int lightB, int shadowB, float smoothEdge) {
    float total = float(max(1, lightB + shadowB));
    float scaled = clamp(val, 0.0, 1.0) * total;
    float idx = floor(scaled);
    float f = smoothstep(0.0, max(0.001, smoothEdge), fract(scaled));
    return (idx + f) / total;
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCamPos - vWorldPos);
    vec3 L = normalize(-uLightDir);
    vec3 H = normalize(V + L);

#if defined(SHADING_STYLIZED_CEL) || defined(SHADING_GRAPHIC_NOVEL)
    float ndotl = dot(N, L) * 0.5 + 0.5;
    float q = QuantizeBands(ndotl, uLightBands, uShadowBands, uBandSmoothness);
    float rim = pow(1.0 - max(dot(N, V), 0.0), 3.0) * 0.35;
    vec3 color = uBaseColor.rgb * mix(vec3(0.2, 0.18, 0.3), uLightColor, q) + rim * uLightColor;
    FragColor = vec4(color, uBaseColor.a);
#else
    vec3 F0 = mix(vec3(0.04), uBaseColor.rgb, uMetallic);
    float D = DistributionGGX(N, H, uRoughness);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);
    float NdotL = max(dot(N, L), 0.0);
    vec3 kD = (vec3(1.0) - F) * (1.0 - uMetallic);
    vec3 Lo = (kD * uBaseColor.rgb / PI + D * F * 0.25) * uLightColor * NdotL;
    FragColor = vec4(Lo, uBaseColor.a);
#endif
}
