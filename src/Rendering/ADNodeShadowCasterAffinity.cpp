// The original translation unit of the object 0x0046E670..0x0046E770 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ADMultiPassAffinity.h"

class ADMultiPassNode
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual char vslot15();
};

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
    int vtable;
    unsigned partitionMask;
};

#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"

struct ADNodeInvisibleShadowCasterNode
{
    int vtable;
    unsigned partitionMask;
    int pad8[7];
    unsigned flags24;
};

// From
// src/Rendering/0x0046E720_Renderer_ADNodeInvisibleShadowCasterAffinity_ADNodeInvisibleShadowCasterAffinity.cpp

// From src/Rendering/0x0046E670_Renderer_ADMultiPassAffinity_Matches.cpp
// FUNCTION: 0x0046E670
bool Renderer::ADMultiPassAffinity::Matches(void *node)
{
    char c = ((ADMultiPassNode *)node)->vslot15();
    return c == multiPass;
}

inline Renderer::ADMultiPassAffinity::ADMultiPassAffinity()
{
}

// From
// src/Rendering/0x0046E690_Renderer_ADNodeShadowCasterAffinity_ADNodeShadowCasterAffinity.cpp
// FUNCTION: 0x0046E690
Renderer::ADNodeShadowCasterAffinity::ADNodeShadowCasterAffinity(int partition)
{
    partitionMask = Renderer::ShadowMaps::GetPartitionMask(partition);
}

// From src/Rendering/0x0046E6F0_Renderer_ADNodeShadowCasterAffinity_Matches.cpp
// FUNCTION: 0x0046E6F0
bool Renderer::ADNodeShadowCasterAffinity::Matches(void *node)
{
    if (partitionMask & ((ADNodeShadowCasterNode *)node)->partitionMask)
        return true;
    return false;
}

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
bool Renderer::ADNodeInvisibleShadowCasterAffinity::Matches(void *node)
{
    if (partitionMask & ((ADNodeInvisibleShadowCasterNode *)node)->partitionMask)
    {
        if (((ADNodeInvisibleShadowCasterNode *)node)->flags24 & 0x10000)
            return true;
    }
    return false;
}

int Renderer::ADMultiPassAffinity::GetKind()
{
    return 9;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Renderer::ADNodeShadowCasterAffinity::vf08()
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADNodeInvisibleShadowCasterAffinity::vf08()
{
    return false;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ADNodeInvisibleShadowCasterAffinity::Merge(void *)
{
}
