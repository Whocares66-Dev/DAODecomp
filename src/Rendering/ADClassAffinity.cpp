#include "Renderer/ADClassAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"

// From src/Rendering/0x0046E290_Renderer_ADClassAffinity_Matches.cpp
// FUNCTION: 0x0046E290
bool Renderer::ADClassAffinity::Matches(void *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)node)->GetMaterialInstance();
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
        maskLow |= ((Renderer::ADClassAffinity *)other)->maskLow;
        maskHigh |= ((Renderer::ADClassAffinity *)other)->maskHigh;
    }
}

Renderer::ADClassAffinity *CreateADClassAffinityForVerification()
{
    return new Renderer::ADClassAffinity;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::ADClassAffinity::GetKind()
{
    return 1;
}

bool Renderer::ADClassAffinity::vf08()
{
    return true;
}
