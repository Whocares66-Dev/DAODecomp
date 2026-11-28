#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"

struct ADNodeInvisibleShadowCasterNode
{
    int unk0;
    unsigned unk4;
    int pad8[7];
    unsigned flags24;
};

// From
// src/Rendering/0x0046E720_Renderer_ADNodeInvisibleShadowCasterAffinity_ADNodeInvisibleShadowCasterAffinity.cpp
namespace Renderer
{
// FUNCTION: 0x0046E720
ADNodeInvisibleShadowCasterAffinity::ADNodeInvisibleShadowCasterAffinity(int partition)
    : ADNodeShadowCasterAffinity(partition)
{
}

} // namespace Renderer

// From
// src/Rendering/0x0046E750_Renderer_ADNodeInvisibleShadowCasterAffinity_Matches.cpp
// FUNCTION: 0x0046E750
bool Renderer::ADNodeInvisibleShadowCasterAffinity::Matches(void *node) const
{
    if (unk4 & ((ADNodeInvisibleShadowCasterNode *)node)->unk4)
    {
        if (((ADNodeInvisibleShadowCasterNode *)node)->flags24 & 0x10000)
            return true;
    }
    return false;
}
