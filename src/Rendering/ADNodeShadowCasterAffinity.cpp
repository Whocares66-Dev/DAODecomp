#include "Renderer/ADNodeShadowCasterAffinity.h"

namespace Renderer
{
namespace ShadowMaps
{
unsigned int __cdecl GetPartitionMask(int index);
}
} // namespace Renderer

struct ADNodeShadowCasterNode
{
    int unk0;
    unsigned unk4;
};

// From src/Rendering/0x0046E3D0_Renderer_ADNodeShadowCasterAffinity_Merge.cpp
// FUNCTION: 0x0046E3D0
void Renderer::ADNodeShadowCasterAffinity::Merge(void *other)
{
    Renderer::IAffinityDirective *o = (Renderer::IAffinityDirective *)other;
    if (o->GetKind() == 7)
        unk4 |= ((Renderer::ADNodeShadowCasterAffinity *)other)->unk4;
}

// From
// src/Rendering/0x0046E690_Renderer_ADNodeShadowCasterAffinity_ADNodeShadowCasterAffinity.cpp
// FUNCTION: 0x0046E690
Renderer::ADNodeShadowCasterAffinity::ADNodeShadowCasterAffinity(int partition)
{
    unk4 = Renderer::ShadowMaps::GetPartitionMask(partition);
}

// From src/Rendering/0x0046E6F0_Renderer_ADNodeShadowCasterAffinity_Matches.cpp
// FUNCTION: 0x0046E6F0
bool Renderer::ADNodeShadowCasterAffinity::Matches(void *node) const
{
    if (unk4 & ((ADNodeShadowCasterNode *)node)->unk4)
        return true;
    return false;
}
