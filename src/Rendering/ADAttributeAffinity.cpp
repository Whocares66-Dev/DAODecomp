#include "Renderer/ADAttributeAffinity.h"
#include "Graphics/IRenderableNode.h"

// From src/Rendering/0x0046E2F0_Renderer_ADAttributeAffinity_Merge.cpp
// FUNCTION: 0x0046E2F0
void Renderer::ADAttributeAffinity::Merge(void *other)
{
    Renderer::IAffinityDirective *p = (Renderer::IAffinityDirective *)other;
    if (p->GetKind() == 2)
    {
        unk4 |= ((Renderer::ADAttributeAffinity *)other)->unk4;
    }
}

// From src/Rendering/0x0046E9F0_Renderer_ADAttributeAffinity_Matches.cpp
// FUNCTION: 0x0046E9F0
bool Renderer::ADAttributeAffinity::Matches(void *node)
{
    return (unk4 & ((Graphics::IRenderableNode *)node)->flags) ? true : false;
}

Renderer::ADAttributeAffinity *CreateADAttributeAffinityForVerification()
{
    return new Renderer::ADAttributeAffinity;
}
