#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Clip.h"

namespace FacialAnimation {
class PlayerState {
public:
    char pad0[0x34];
    int state;
};

}

namespace FacialAnimation {

class Holder {
public:
    char pad0[0x18];
    Clip* clip;
};

}

#define startOf(c) (*(float*)((char*)(c) + 0x18))
#define endOf(c) (*(float*)((char*)(c) + 0x1c))

// From src/Animation/0x0084E750_FacialAnimation_FacialAnimationPlayer_SetAnimatable.cpp
// FUNCTION: 0x0084E750
bool FacialAnimation::FacialAnimationPlayer::SetAnimatable(void* animatable, bool bind)
{
    if (this->animatable != 0) {
        this->UnbindBones();
    }
    this->animatable = (IFaceAnimatable*)animatable;
    if (bind) {
        // vfunction3's binding call takes the player and returns a bool here.
        typedef bool (__thiscall *BindPlayerFunction)(IFaceAnimatable*, FacialAnimationPlayer*);
        return reinterpret_cast<BindPlayerFunction>(
            (*reinterpret_cast<void***>(this->animatable))[3])(this->animatable, this);
    }
    return true;
}

// From src/Animation/0x0084E780_FacialAnimation_FacialAnimationPlayer_SetPoseStore.cpp
// FUNCTION: 0x0084E780
bool FacialAnimation::FacialAnimationPlayer::SetPoseStore(void* store)
{
    poseStore = store;
    return true;
}

// From src/Animation/0x0084E790_FacialAnimation_FacialAnimationPlayer_CancelFadeOut.cpp
// FUNCTION: 0x0084E790
bool FacialAnimation::FacialAnimationPlayer::CancelFadeOut()
{
    this->fadeOutStartTime = -1.0;
    return true;
}

// From src/Animation/0x00850AE0_FacialAnimation_FacialAnimationPlayer_GetString_BC.cpp
// FUNCTION: 0x00850AE0
int* FacialAnimation::FacialAnimationPlayer::GetString_BC()
{
    return (int *)(&unkBC);
}

// From src/Animation/0x0084E890_FacialAnimation_FacialAnimationPlayer_IsPlaying.cpp
// FUNCTION: 0x0084E890
bool FacialAnimation::FacialAnimationPlayer::IsPlaying()
{
    PlayerState* s = (FacialAnimation::PlayerState *)(actorInstance);
    if (s == 0) {
        return false;
    }
    return s->state != 2;
}

// From src/Animation/0x0084E8B0_FacialAnimation_FacialAnimationPlayer_GetAnimDuration.cpp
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
