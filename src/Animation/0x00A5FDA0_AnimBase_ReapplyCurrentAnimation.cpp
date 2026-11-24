#include "ECBase/ECString.h"

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0x13c - 4];
    int currentAnimId;

    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
    void ReapplyCurrentAnimation();
};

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
