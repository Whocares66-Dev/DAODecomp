#include "../../include/Renderer/ADIncludesSemanticAffinity.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)

// The VC8 typedef and the material header both use the name wstring.
#define wstring NativeWideString
#include <string>
#undef wstring

namespace std {
template<> NativeWideString::basic_string(const wchar_t*);
template<> NativeWideString::~basic_string();
}

namespace Graphics {
class MaterialObjectInstance {
public:
    bool HasSemanticAffinity(int affinity);
};
}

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

// From src/Rendering/0x0046E380_Renderer_ADIncludesSemanticAffinity_Matches.cpp
// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(void* node)
{
    bool result = false;
    MaterialObjectRef* ref = ((ADNodeBase*)node)->GetMaterial();
    if (ref != 0) {
        typedef int (MaterialObjectRef::*SlotQuery)();
        SlotQuery query = reinterpret_cast<SlotQuery>(&MaterialObjectRef::CallShaderSlot3);
        int v = (ref->*query)();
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
    std::NativeWideString s(name);
    affinity = Graphics::MaterialSemantic::NameToId(&s);
}
