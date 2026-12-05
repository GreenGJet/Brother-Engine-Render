#pragma once
#include "Brother/Core/Base.hpp"

namespace Brother {

    struct TextureResource {
        uint32_t id = 0;
        std::string name;
        uint32_t width = 0;
        uint32_t height = 0;
        bool sRGB = true;
        bool mipmaps = true;
    };

    class BROTHER_API ResourceManager {
    public:
        uint32_t LoadTexture(const std::string& path, bool sRGB = true);
        void CacheShaderBinary(const std::string& key, const std::vector<uint8_t>& bytecode);
        bool HasCachedShader(const std::string& key) const;
        void ClearAll();
        size_t GetTextureCount() const { return m_Textures.size(); }
        size_t GetCachedShaderCount() const { return m_ShaderCache.size(); }

    private:
        uint32_t m_NextTextureId = 1;
        std::unordered_map<std::string, TextureResource> m_Textures;
        std::unordered_map<std::string, std::vector<uint8_t>> m_ShaderCache;
    };
}
