# Arquitetura Técnica - Brother-Engine-Render

## 1. Camada de Abstração e Compatibilidade de Hardware
- `GPUCapabilities`: Consulta capacidades do dispositivo (Shader Model 2.0/3.0 no DX9, Shader Model 4.0 no DX10, GLSL 3.3+ no OpenGL), suporte a MRT (Multiple Render Targets), texturas flutuantes (HDR) e instancing.
- **Fallbacks Graciosos**: Quando recursos avançados como Forward+, HBAO ou TAA não são suportados (ex.: hardware legado DirectX 9), o motor comuta automaticamente para Forward Rendering, SSAO básico/Baked AO e FXAA.

## 2. Pipelines de Renderização
- **Deferred & Forward / Forward+**: G-Buffer configurável para PBR complexo e passo Forward para transparências e materiais estilizados híbridos.
- **Pipeline Estilizado**: Integrado diretamente no fluxo de iluminação, permitindo combinar sombras suaves/PCF ou IBL com quantização de bandas (Cel/Toon), contornos Inverted Hull ou Screen-Space Sobel/Depth, e texturas procedural/cross-hatching.

## 3. Ferramentas de Depuração e Perfilamento
- Modos de visualização: `Lit`, `Wireframe`, `Normals`, `Depth`, `ShadowMaps`, `MetallicRoughness`, `LightingOnly`, `ToonBands`.
- Telemetria integrada: FPS, Frame-time (ms), contagem de Draw Calls, triângulos submetidos e triângulos descartados via Frustum/Backface culling.
