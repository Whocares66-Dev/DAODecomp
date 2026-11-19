// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ, bytes match. Only remaining issue is the reference name: call to 0x004F2F00 is library name Core::MapTryFind<unsigned int,?> (a free-standing template-style name, __thiscall with ecx=&matrixDefaults), but I declared it as member Core::Map<K,V>::MapTryFind. NAME: 0x004FF430 callee 0x004F2F00 'Core::MapTryFind<unsigned int,?>' may not be the right form for a member of Map; cannot declare it under that name truthfully without faking a free function. Code: MaterialParameterNames::Get() ->GetOrAddId(name) (name pushed before Get call); MapTryFind(buf int[3], &id); return *(bool*)((char*)p+8). Note bool return needs `*((bool*)((char*)p + 8))` (not != 0).
namespace Core {
template <class K, class V> struct Map {
    void* MapTryFind(void* out, K* key);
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
    void* p = matrixDefaults.MapTryFind(buf, &id);
    return *((bool*)((char*)p + 8));
}
