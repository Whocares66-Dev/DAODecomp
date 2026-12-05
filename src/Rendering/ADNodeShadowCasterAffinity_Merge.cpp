// The original translation unit of the object 0x0046E3D0..0x0046E500 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ADNodeShadowCasterAffinity.h"
#include "ECBase/ECString.h"
#include "Renderer/ADMaterialNameAffinity.h"
#include "MaterialObjectRef.h"

namespace Renderer
{
namespace ShadowMaps
{
unsigned int __cdecl GetPartitionMask(int index);

}

} // namespace Renderer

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

// From src/Rendering/0x0046E3D0_Renderer_ADNodeShadowCasterAffinity_Merge.cpp
// FUNCTION: 0x0046E3D0
void Renderer::ADNodeShadowCasterAffinity::Merge(void *other)
{
    Renderer::IAffinityDirective *o = (Renderer::IAffinityDirective *)other;
    if (o->GetKind() == 7)
        partitionMask |= ((Renderer::ADNodeShadowCasterAffinity *)other)->partitionMask;
}

// From
// src/Rendering/0x0046E410_Renderer_ADMaterialNameAffinity_ADMaterialNameAffinity.cpp
// FUNCTION: 0x0046E400 Renderer::IAffinityDirective::~IAffinityDirective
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

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADMaterialNameAffinity::vf08()
{
    return false;
}
