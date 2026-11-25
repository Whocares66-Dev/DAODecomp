#include "ECBase/ECString.h"

#include "AnimBase.h"


static __forceinline void SetNamedAnimation(AnimBase* self, int animId, float blend, const ECBase::ECString& name, const ECBase::ECString& treeName)
{
    self->SetCurrentAnimation(animId, 1.0f, blend, 0.0f, (void*)&name, (void*)&treeName, true);
}

// FUNCTION: 0x00A5FDA0
void AnimBase::ReapplyCurrentAnimation()
{
    int animId = currentAnimId;
    SetNamedAnimation(this, 0, 2.5f, L"", L"");
    SetNamedAnimation(this, animId, -1.0f, L"", L"");
}
