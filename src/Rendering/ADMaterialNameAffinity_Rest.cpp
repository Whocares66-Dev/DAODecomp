#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Renderer/ADMaterialNameAffinity.h"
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
// src/Rendering/0x0046E410_Renderer_ADMaterialNameAffinity_ADMaterialNameAffinity.cpp
// FUNCTION: 0x0046E410
Renderer::ADMaterialNameAffinity::ADMaterialNameAffinity(const wchar_t *n)
{
    name.Assign(n);
}

// From
// src/Rendering/0x0046E480_Renderer_ADMaterialNameAffinity_ADMaterialNameAffinity.cpp
// FUNCTION: 0x0046E480
Renderer::ADMaterialNameAffinity::~ADMaterialNameAffinity()
{
}

// the exe folds this trivial body with Stub::ReturnThree (0x004CE240)
int Renderer::ADMaterialNameAffinity::GetKind()
{
    return 3;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
void Renderer::ADMaterialNameAffinity::vf08()
{}
