# Brother Engine 2 — Fase 0: Auditoria (Brother-Engine-Render)

Data: 2026-12-05. Código auditado: `greengjet-brother-engine-render` (reconstruído a partir do .txt enviado).
Ambiente: Ubuntu 24.04, g++ 13.3, C++17. **CMake não estava disponível**, então compilei os mesmos arquivos da lista `ENGINE_SOURCES` do `CMakeLists.txt` direto com `g++ -Wall -Wextra`.

## 1. Repositórios
- **Brother-Engine-2**: só um README de uma linha. Não há código.
- **Brother-Engine-Render**: ~50 arquivos (Core + Renderer, 3 backends, 2 shaders, 1 demo).

## 2. Resultado do build (real)
| Alvo | Resultado |
|---|---|
| Lib + `BrotherSandbox` (arquivos da lista do CMake) | Compila **sem erros e sem warnings**; executa e sai com código 0 |
| `OpenGLContext.cpp`, `DX9Context.cpp`, `DX10Context.cpp` | **Erro de compilação** (ver abaixo) — mas não estão no CMake, então não quebram o build oficial |

Erro: `DrawIndexed(uint32_t count) override` não bate com `RendererAPI::DrawIndexed(uint32_t, uint32_t = 1)`. Além disso essas classes não implementam `Shutdown`, `SetWireframeMode`, `GetAPI`, `GetDeviceInfo`, então seriam abstratas. São **código morto duplicado** dos `*Backend`.

## 3. Estado de cada sistema
| Sistema | Classificação |
|---|---|
| Estrutura Core/Renderer, CMake, demo | Implementado e verificado (compila e roda) |
| `RendererAPI::Create` (falha com erro claro para API inválida) | Implementado e verificado |
| `GPUCapabilities` | **Mock**: valores fixos por API, não consulta GPU/driver |
| Backends OpenGL / DX9 / DX10 (`*Backend`) | **Stub**: só guardam estado e imprimem texto; nenhuma chamada `gl*` ou `D3D*` |
| `ShaderSystem::CompileShader` | **Stub**: injeta `#define`s, descarta o resultado e retorna `success = true` sem compilar |
| Framebuffer | Só guarda tamanho; sem recurso de GPU |
| `MeshRenderer` (seleção de LOD) | Parcial: lógica de escolha de LOD funciona; não desenha |
| Shaders `.frag` / `.hlsl` | Existem como texto; nunca foram compilados nem carregados |
| PBR, toon, SSAO, SSR, sombras, pós-processamento, IBL | **Não verificado / provavelmente só estruturas de dados**; nada renderiza |
| Janela / contexto gráfico / input | Ausente |

**Conclusão importante:** a saída do demo ("Active GPU", "Frame Stats… Triangles: 2040") é calculada em CPU com valores fixos. O README descreve recursos como se existissem, mas **nenhum pixel é renderizado hoje**. Isto é um esqueleto de arquitetura, não um renderer.

## 4. Problemas encontrados
1. Três arquivos `*Context` quebrados e duplicados (acima).
2. README promete PBR/SSR/TAA/etc. sem implementação — enganoso (a regra do prompt mestre proíbe isso).
3. `GPUCapabilities` diz que DX9/DX10 estão "disponíveis" em qualquer sistema, inclusive Linux.
4. Sem testes, sem BUILDING.md, sem KNOWN_LIMITATIONS.md.
5. Licença zlib presente; `THIRD_PARTY_LICENSES.md` existe mas sem dependências reais (ainda não há nenhuma).

## 5. Roadmap sugerido (ordem)
1. **Corrigir/limpar** os `*Context` (corrigir assinaturas ou remover — pedir sua confirmação antes de apagar).
2. Adicionar janela + contexto OpenGL real (ex.: GLFW + glad, ambos com licença permissiva) e um teste que limpa a tela com cor.
3. Compilar um shader GLSL de verdade com relatório de erro real.
4. Desenhar um triângulo/cubo com câmera (primeiro pixel real).
5. Só então: materiais PBR, luzes, sombras. DX9/DX10 só depois de OpenGL funcionando (exigem Windows).

## 6. Primeira tarefa recomendada
Tarefa 1 + 2 acima: deixar o repo sem código quebrado e abrir uma janela OpenGL limpando a tela. É pequena, verificável e destrava todo o resto.

## 7. Limitações desta auditoria
- Não rodei CMake (não instalado aqui); não testei Windows/DirectX.
- Não tenho acesso ao Git real nem ao repositório Brother-Engine-2 além do README.
- Este chat não é o Claude Code: aqui eu audito e corrijo arquivos pequenos; o desenvolvimento por fases deve ser feito no Claude Code com o `MASTER_PROMPT_CLAUDE_V2.md`.
