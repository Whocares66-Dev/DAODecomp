#include "Renderer/ADNoShadowCastAffinity.h"

class ADNoShadowCastNode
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
    virtual bool vslot8();
};

// From src/Rendering/0x0046E650_Renderer_ADNoShadowCastAffinity_Matches.cpp
// FUNCTION: 0x0046E650
bool Renderer::ADNoShadowCastAffinity::Matches(void *node) const
{
    return !((ADNoShadowCastNode *)node)->vslot8();
}

Renderer::ADNoShadowCastAffinity *CreateADNoShadowCastAffinityForVerification()
{
    return new Renderer::ADNoShadowCastAffinity;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::ADNoShadowCastAffinity::GetKind()
{
    return 6;
}

bool Renderer::ADNoShadowCastAffinity::vf08()
{
    return true;
}
