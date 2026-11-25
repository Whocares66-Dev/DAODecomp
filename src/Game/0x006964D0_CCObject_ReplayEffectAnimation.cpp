#include "CCObject.h"
// Candidate for 0x006964D0 CCObject::ReplayEffectAnimation.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)


class GdaTables {
public:
    static int GetAnimTransitionTo(unsigned int animId);
};


// FUNCTION: 0x006964D0
void CCObject::ReplayEffectAnimation(unsigned char playPause)
{
    unsigned int animId = GetTopEffectAnimation();
    if (animId != 0) {
        unsigned char looping = IsAnimationLooping(animId);
        for (int i = 5; looping == 0 && i > 0; --i) {
            animId = GdaTables::GetAnimTransitionTo(animId);
            looping = IsAnimationLooping(animId);
        }
        if (animId != 0 && IsAnimationLooping(animId) != 0) {
            Play(animId, 1.0f, -1.0f, 1);
            SetNextAnimation(animId);
        }
        return;
    }
    if (playPause != 0) {
        Play(1, 1.0f, -1.0f, 1);
        SetNextAnimation(1);
    }
}
