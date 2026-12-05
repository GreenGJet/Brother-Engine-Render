// Brother-Engine-Render Unified HLSL Shader (Compatible with SM 3.0 DX9 & SM 4.0 DX10)
cbuffer PerFrame : register(b0) {
    float4x4 gViewProj;
    float3 gCamPos;
    float gPad0;
    float3 gLightDir;
    float gPad1;
    float3 gLightColor;
    float gPad2;
};

cbuffer PerMaterial : register(b1) {
    float4 gBaseColor;
    float gMetallic;
    float gRoughness;
    float gLightBands;
    float gShadowBands;
};

struct VS_INPUT {
    float3 Pos : POSITION;
    float3 Normal : NORMAL;
    float2 UV : TEXCOORD0;
};

struct PS_INPUT {
    float4 Pos : SV_POSITION;
    float3 WorldPos : TEXCOORD0;
    float3 Normal : TEXCOORD1;
    float2 UV : TEXCOORD2;
};

PS_INPUT VSMain(VS_INPUT input) {
    PS_INPUT output;
    output.WorldPos = input.Pos;
    output.Pos = mul(float4(input.Pos, 1.0f), gViewProj);
    output.Normal = input.Normal;
    output.UV = input.UV;
    return output;
}

float4 PSMain(PS_INPUT input) : SV_TARGET {
    float3 N = normalize(input.Normal);
    float3 L = normalize(-gLightDir);
    float NdotL = saturate(dot(N, L));

#ifdef SHADING_STYLIZED_CEL
    float bands = max(1.0f, gLightBands + gShadowBands);
    float q = floor(NdotL * bands) / bands;
    return float4(gBaseColor.rgb * lerp(float3(0.2f, 0.2f, 0.3f), gLightColor, q), gBaseColor.a);
#else
    float3 diffuse = gBaseColor.rgb * (1.0f - gMetallic) * NdotL * gLightColor;
    return float4(diffuse, gBaseColor.a);
#endif
}
