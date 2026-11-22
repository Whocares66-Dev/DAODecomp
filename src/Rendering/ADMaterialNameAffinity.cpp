#define wstring NativeWideString
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "../../include/Renderer/ADMaterialNameAffinity.h"
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)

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

// From src/Rendering/0x0046E320_Renderer_ADMaterialNameAffinity_Matches.cpp
// FUNCTION: 0x0046E320
bool Renderer::ADMaterialNameAffinity::Matches(void* node)
{
    char r = ((ECBase::ECString*)((ADNodeBase*)node)->GetMaterial()->GetName())->EqualsNoCase(reinterpret_cast<ECBase::ECString*>(&name));
    if (r == 1) return true;
    return false;
}

// From src/Rendering/0x0046E410_Renderer_ADMaterialNameAffinity_ADMaterialNameAffinity.cpp
// FUNCTION: 0x0046E410
Renderer::ADMaterialNameAffinity::ADMaterialNameAffinity(const wchar_t* n)
{
    reinterpret_cast<ECBase::ECString*>(&name)->Assign(n);
}

// From src/Rendering/0x0046E480_Renderer_ADMaterialNameAffinity_ADMaterialNameAffinity.cpp
// FUNCTION: 0x0046E480
Renderer::ADMaterialNameAffinity::~ADMaterialNameAffinity() {}
