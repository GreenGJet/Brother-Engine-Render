# Limitações conhecidas (2026-12-05)
- Nenhum backend (OpenGL, DX9, DX10) faz chamadas reais de GPU: são stubs. Nada é renderizado.
- `GPUCapabilities` retorna valores fixos por API; não consulta driver nem hardware.
- `ShaderSystem::CompileShader` não compila: injeta defines e retorna sucesso.
- Shaders `.frag` e `.hlsl` nunca foram compilados nem carregados.
- PBR, toon, SSAO, SSR, sombras, pós-processamento e IBL: apenas estruturas de dados, sem verificação.
- Não há janela, contexto gráfico, input nem testes automatizados.
- DirectX 9/10 só podem ser verificados em Windows.
- `*Context.cpp` (OpenGL, DX9, DX10) são duplicatas stub dos `*Backend`; compilam mas ficam fora do CMake.
