#include "../../include/Renderer/ADIncludesSemanticAffinity.h"

namespace Graphics {
class MaterialObjectInstance {
public:
    bool HasSemanticAffinity(int affinity);
};
}

class MaterialObjectRef {
public:
    int CallShaderSlot3();
};

class ADNodeBase {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectRef* GetMaterial();
};

namespace std {
struct wstring {
    wchar_t buf[8];
    int size;
    int res;
    int extra;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialSemantic {
public:
    static int NameToId(const std::wstring& name);
};
}

// From src/Rendering/0x0046E380_Renderer_ADIncludesSemanticAffinity_Matches.cpp
// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(void* node)
{
    bool result = false;
    MaterialObjectRef* ref = ((ADNodeBase*)node)->GetMaterial();
    if (ref != 0) {
        int v = ref->CallShaderSlot3();
        if (v != cachedSlot) {
            cachedSlot = v;
            cachedResult = ((Graphics::MaterialObjectInstance*)ref)->HasSemanticAffinity(affinity);
        }
        result = cachedResult;
    }
    return result;
}

// From src/Rendering/0x0046E5A0_Renderer_ADIncludesSemanticAffinity_ADIncludesSemanticAffinity.cpp
// FUNCTION: 0x0046E5A0
Renderer::ADIncludesSemanticAffinity::ADIncludesSemanticAffinity(const wchar_t* name)
    : cachedSlot(-1)
    , cachedResult(false)
{
    std::wstring s(name);
    affinity = Graphics::MaterialSemantic::NameToId(s);
}
