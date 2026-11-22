// Candidate for 0x007E9AB0 CCVisualEffect::AddToScene.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
};

class CCVisualEffect {
public:
    char pad0[0x70];
    char holder[4]; // SEffectsHolder subobject begins at +0x70.
    void AddToScene(void* scene);
};

// FUNCTION: 0x007E9AB0
void CCVisualEffect::AddToScene(void* scene)
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(holder)->GetAnimation());
    if (anim != 0) {
        anim->AddToScene(scene);
    }
}
