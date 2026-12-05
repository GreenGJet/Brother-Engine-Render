#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    enum class ShaderStage {
        Vertex,
        FragmentPixel,
        Geometry
    };

    struct ShaderCompileResult {
        bool success = false;
        std::string errorLog;
        std::string targetProfile;
    };

    class BROTHER_API ShaderSystem {
    public:
        ShaderCompileResult CompileShader(
            const std::string& name,
            GraphicsAPI api,
            const std::string& vertexSrc,
            const std::string& fragmentSrc,
            const std::vector<std::string>& defines = {}
        );

        std::string InjectDefines(const std::string& source, const std::vector<std::string>& defines) const;
        std::string GetLastErrorReport() const { return m_LastErrorReport; }

    private:
        std::string m_LastErrorReport;
    };
}
