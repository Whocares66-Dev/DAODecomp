namespace Core {
struct Iter { int a; int b; int c; };
template<class K, class V> struct Map {
    Iter* TryFind(Iter* out, const K* key);
};
}

namespace Graphics {
struct MaterialParameterNames {
    unsigned int GetOrAddId(void* name);
    static MaterialParameterNames* Get();
};

struct MaterialObject {
    char pad0[0xd0];
    Core::Map<unsigned int, float> floatDefaults;
    bool HasFloatParameter(void* name);
    __forceinline bool HasId(unsigned int id) {
        Core::Iter it;
        return *((bool*)floatDefaults.TryFind(&it, &id) + 8);
    }
};
}

// FUNCTION: 0x004FF3F0
bool Graphics::MaterialObject::HasFloatParameter(void* name)
{
    return HasId(Graphics::MaterialParameterNames::Get()->GetOrAddId(name));
}
