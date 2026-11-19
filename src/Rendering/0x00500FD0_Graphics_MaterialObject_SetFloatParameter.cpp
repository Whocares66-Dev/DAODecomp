namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};
}

namespace Core {
template<class K, class V>
struct Map {
    V* FUN_005007F0(K* key);
};
}

namespace Graphics {
struct MaterialObject {
    char pad0[0xd0];
    Core::Map<unsigned int, float> floatDefaults;
    void SetFloatParameter(void* name, float value);
};
}

// FUNCTION: 0x00500FD0
void Graphics::MaterialObject::SetFloatParameter(void* name, float value)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    float* p = floatDefaults.FUN_005007F0((unsigned int*)&name);
    *p = value;
}
