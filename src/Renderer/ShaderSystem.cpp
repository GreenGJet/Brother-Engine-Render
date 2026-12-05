#include "Brother/Renderer/ShaderSystem.hpp"
#include <sstream>

namespace Brother {

    std::string ShaderSystem::InjectDefines(const std::string& source, const std::vector<std::string>& defines) const {
        std::ostringstream oss;
        for (const auto& def : defines) {
            oss << "#define " << def << "\n";
        }
        oss << source;
        return oss.str();
    }

    ShaderCompileResult ShaderSystem::CompileShader(
        const std::string& name,
        GraphicsAPI api,
        const std::string& vertexSrc,
        const std::string& fragmentSrc,
        const std::vector<std::string>& defines)
    {
        ShaderCompileResult res;
        if (vertexSrc.empty() || fragmentSrc.empty()) {
            res.success = false;
            res.errorLog = "[ShaderSystem] Error in '" + name + "': Empty shader source.";
            m_LastErrorReport = res.errorLog;
            return res;
        }

        std::string processedVS = InjectDefines(vertexSrc, defines);
        std::string processedFS = InjectDefines(fragmentSrc, defines);
        (void)processedVS;
        (void)processedFS;

        switch (api) {
            case GraphicsAPI::OpenGL:    res.targetProfile = "GLSL 330/430 Core"; break;
            case GraphicsAPI::DirectX9:  res.targetProfile = "HLSL vs_3_0 / ps_3_0"; break;
            case GraphicsAPI::DirectX10: res.targetProfile = "HLSL vs_4_0 / ps_4_0"; break;
            default:                     res.targetProfile = "Unknown"; break;
        }

        res.success = true;
        return res;
    }
}
