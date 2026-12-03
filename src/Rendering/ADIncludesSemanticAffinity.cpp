#include "ECBase/ECString.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialObjectInstance.h"
#include "MaterialObjectRef.h" // verified class header (tools/adopt.py)

class ADNodeBase
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectRef *GetMaterial();
};

// From
// src/Rendering/0x0046E5A0_Renderer_ADIncludesSemanticAffinity_ADIncludesSemanticAffinity.cpp
// FUNCTION: 0x0046E5A0
Renderer::ADIncludesSemanticAffinity::ADIncludesSemanticAffinity(const wchar_t *name)
    : cachedSlot(-1), cachedResult(false)
{
    ECBase::ECString s(name);
    affinity = Graphics::MaterialSemantic::NameToId(&s);
}

int Renderer::ADIncludesSemanticAffinity::GetKind()
{
    return 5;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADIncludesSemanticAffinity::vf08()
{
    return false;
}
