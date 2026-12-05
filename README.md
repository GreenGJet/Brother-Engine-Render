# Brother-Engine-Render
o render da engine

## Visão Geral
**Brother-Engine-Render** é um motor de renderização de jogos modular e de alto desempenho desenvolvido em C++ moderno. Projetado para atuar tanto como biblioteca integrável em motores externos quanto em modo *standalone*, oferece suporte completo a pipelines visuais duplos:
1. **Physically Based Rendering (PBR):** Metallic/Roughness, Specular, GGX BRDF, Fresnel-Schlick, IBL, HDR, Tone Mapping Filmic, SSAO/HBAO, SSR, SSGI, Cascaded Shadow Maps, Volumetric Lighting e TAA/FXAA/MSAA.
2. **Stylized & Cartoon Rendering:** Cel Shading, Toon Shading, bandas configuráveis de luz e sombra, Outlines (Inverted Hull e Screen-Space), iluminação quantizada, Flat Shading, Cross-Hatching, Posterização e estilo Graphic Novel.

Tudo implementado sem exigir hardware Ray Tracing, com backends nativos e detecção de capacidades de GPU para **OpenGL**, **DirectX 9** e **DirectX 10**.

## Como Compilar
```bash
mkdir build
cd build
cmake .. -DBROTHER_BUILD_DEMOS=ON
cmake --build .
```
