#include "Brother/Core/ResourceManager.hpp"

namespace Brother {

    uint32_t ResourceManager::LoadTexture(const std::string& path, bool sRGB) {
        auto it = m_Textures.find(path);
        if (it != m_Textures.end()) {
            return it->second.id;
        }
        TextureResource res;
        res.id = m_NextTextureId++;
        res.name = path;
        res.width = 1024;
        res.height = 1024;
        res.sRGB = sRGB;
        res.mipmaps = true;
        m_Textures[path] = res;
        return res.id;
    }

    void ResourceManager::CacheShaderBinary(const std::string& key, const std::vector<uint8_t>& bytecode) {
        m_ShaderCache[key] = bytecode;
    }

    bool ResourceManager::HasCachedShader(const std::string& key) const {
        return m_ShaderCache.find(key) != m_ShaderCache.end();
    }

    void ResourceManager::ClearAll() {
        m_Textures.clear();
        m_ShaderCache.clear();
    }
}
