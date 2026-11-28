#include "Renderer/ADClassAffinity.h"

namespace Graphics
{
class MaterialObjectInstance
{
  public:
    unsigned long long GetCategories();
};
} // namespace Graphics

class ADNodeBase
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual Graphics::MaterialObjectInstance *GetMaterial();
};

// From src/Rendering/0x0046E290_Renderer_ADClassAffinity_Matches.cpp
// FUNCTION: 0x0046E290
bool Renderer::ADClassAffinity::Matches(void *node)
{
    Graphics::MaterialObjectInstance *m = ((ADNodeBase *)node)->GetMaterial();
    if (m != 0)
    {
        if ((m->GetCategories() & mask) != 0)
            return true;
    }
    return false;
}

// From src/Rendering/0x0046E2C0_Renderer_ADClassAffinity_Merge.cpp
// FUNCTION: 0x0046E2C0
void Renderer::ADClassAffinity::Merge(void *other)
{
    Renderer::IAffinityDirective *p = (Renderer::IAffinityDirective *)other;
    if (p->GetKind() == 1)
    {
        unk8 |= ((Renderer::ADClassAffinity *)other)->unk8;
        unkC |= ((Renderer::ADClassAffinity *)other)->unkC;
    }
}

Renderer::ADClassAffinity *CreateADClassAffinityForVerification()
{
    return new Renderer::ADClassAffinity;
}
