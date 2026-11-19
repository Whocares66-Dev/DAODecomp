namespace Core {
template <class K, class V> struct Map {
    void* TryFind(void* out, K* key);
};
}

namespace Graphics {
struct MaterialParameterNames {
    static void* Get();
    unsigned int GetOrAddId(void* name);
};

struct MaterialObject {
    char pad0[0xf8];
    Core::Map<unsigned int, void*> matrixDefaults;
    bool HasMatrixParameter(void* name);
};
}

// FUNCTION: 0x004FF430
bool Graphics::MaterialObject::HasMatrixParameter(void* name)
{
    unsigned int id = ((MaterialParameterNames*)MaterialParameterNames::Get())->GetOrAddId(name);
    int buf[3];
    void* p = matrixDefaults.TryFind(buf, &id);
    return *((bool*)((char*)p + 8));
}
