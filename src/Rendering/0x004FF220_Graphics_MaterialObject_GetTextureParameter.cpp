struct RefHandle;
template<class K, class V> struct Map {
    void* GetOrDefault(K* key);
};

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int FindId(unsigned int name);
};
typedef Map<unsigned int, RefHandle> TextureParameterMap;
struct MaterialObject {
    char pad0[0x78];
    TextureParameterMap textureDefaults;
    void* GetTextureParameter(unsigned int name);
};
}

// FUNCTION: 0x004FF220
void* Graphics::MaterialObject::GetTextureParameter(unsigned int name)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = names->FindId(name);
    return textureDefaults.GetOrDefault(&name);
}
