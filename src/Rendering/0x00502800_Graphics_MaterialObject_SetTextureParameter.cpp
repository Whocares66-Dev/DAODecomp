namespace std {
template<class K, class V> struct map {
    V& operator[](const K& key);
};
}

namespace Multithreading {
struct SynchSafePointer {
    void operator=(void* texture);
};
}

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

struct MaterialObject {
    char pad0[0x78];
    std::map<unsigned int, Multithreading::SynchSafePointer> textureDefaults;
    void SetTextureParameter(unsigned int name, void* texture);
};
}

// FUNCTION: 0x00502800
void Graphics::MaterialObject::SetTextureParameter(unsigned int name, void* texture)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = names->GetOrAddId((void*)name);
    Multithreading::SynchSafePointer& h = textureDefaults[name];
    h = texture;
}
