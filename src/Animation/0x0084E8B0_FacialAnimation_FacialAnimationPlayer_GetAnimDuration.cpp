#include "Clip.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
namespace FacialAnimation {

class Holder {
public:
    char pad0[0x18];
    Clip* clip;
};

}

#define startOf(c) (*(float*)((char*)(c) + 0x18))
#define endOf(c) (*(float*)((char*)(c) + 0x1c))

// FUNCTION: 0x0084E8B0
float FacialAnimation::FacialAnimationPlayer::GetAnimDuration()
{
    Holder* h = (FacialAnimation::Holder *)(this->actorInstance);
    if (h == 0) {
        return 0.0f;
    }
    Clip* c = h->clip;
    if (c == 0) {
        return 0.0f;
    }
    float r;
    if (*(volatile float*)&endOf(c) > (float)(endOf(c) - startOf(c))) {
        r = endOf(c);
    } else {
        volatile float d = endOf(c) - startOf(c);
        r = d;
    }
    return r;
}
