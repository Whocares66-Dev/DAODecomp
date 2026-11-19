// best attempt, score 4 (0 = match), Claude Sonnet 5.5: Bytes MATCH (0 differ). Fix was a __forceinline helper HasId(unsigned id){Core::Iter it; return *((bool*)floatDefaults.MapTryFind(&it,&id)+8);} called as HasId(Get()->GetOrAddId(name)), which puts the name load after sub esp. NAME: 0x004F2F00 Core::MapTryFind<unsigned int,?> cannot be right as a member of Core::Map<K,V>: the code is thiscall (ecx = map, ret 8, 2 stack args), so it must be a member of Map (checker wants last two name parts Core::MapTryFind; a free thiscall function is a compile error C3865, a Core::Map<>::MapTryFind member gives Map::MapTryFind). Probably the library name is really Core::Map<K,V>::TryFind or similar.
namespace Core {
struct Iter { int a; int b; int c; };
template<class K, class V> struct Map {
    Iter* MapTryFind(Iter* out, const K* key);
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
        return *((bool*)floatDefaults.MapTryFind(&it, &id) + 8);
    }
};
}

// FUNCTION: 0x004FF3F0
bool Graphics::MaterialObject::HasFloatParameter(void* name)
{
    return HasId(MaterialParameterNames::Get()->GetOrAddId(name));
}
