#include "FacialAnimation/IFaceAnimatable.h" // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Clip.h"
#include "OC3Ent/Face/FxActorInstance.h"
#include "SoundEventInstance.h"

// The destructor calls the folded vector _Tidy 0x0046C760 out of line (docs/compiler_tips.md).
template<> __declspec(noinline) void std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::_Tidy() throw();

namespace FacialAnimation
{
class PlayerState
{
public:
    char pad0[0x34];
    int state;
};

}

namespace FacialAnimation
{

class Holder
{
public:
    char pad0[0x18];
    Clip* clip;
};

}

namespace
{
// BoneArray::At 0x0084E960, inlined at these call sites: out of range returns the zeroed s_default.
__forceinline FacialAnimation::FacialAnimationPlayer::PoseEntry* PoseAt(
    FacialAnimation::FacialAnimationPlayer::BoneArray& a, unsigned int i)
{
    if (i < a.size())
        return &a[i];
    return &FacialAnimation::FacialAnimationPlayer::BoneArray::s_default;
}
// The pose entry's vector groups are assigned as units: one At for each side.
__forceinline void Copy3(float* d, const float* s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
__forceinline void Copy4(float* d, const float* s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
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
        typedef bool(__thiscall * BindPlayerFunction)(IFaceAnimatable*, FacialAnimationPlayer*);
        return reinterpret_cast<BindPlayerFunction>((*reinterpret_cast<void***>(this->animatable))[3])(
            this->animatable, this);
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

// From src/Animation/0x0084E890_FacialAnimation_FacialAnimationPlayer_IsPlaying.cpp
// FUNCTION: 0x0084E890
bool FacialAnimation::FacialAnimationPlayer::IsPlaying()
{
    PlayerState* s = (FacialAnimation::PlayerState*)(actorInstance);
    if (s == 0) {
        return false;
    }
    return s->state != 2;
}

// From src/Animation/0x0084E8B0_FacialAnimation_FacialAnimationPlayer_GetAnimDuration.cpp
// FUNCTION: 0x0084E8B0
float FacialAnimation::FacialAnimationPlayer::GetAnimDuration()
{
    Holder* h = (FacialAnimation::Holder*)(this->actorInstance);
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

// FUNCTION: 0x0084EB70
bool FacialAnimation::FacialAnimationPlayer::UnbindBones()
{
    for (unsigned int i = 0; i < poses.size(); ++i) {
        PoseAt(poses, i)->unk00 = 0;
        PoseAt(poses, i)->unk54 = 2;
    }
    poseStore = 0;
    return true;
}

// FUNCTION: 0x0084EC40
bool FacialAnimation::FacialAnimationPlayer::StopAnimation(bool fade, bool stopSound)
{
    fadingOut = fade;
    if (!actorInstance || actorInstance->state == 2)
        return false;
    actorInstance->StopAnim();
    fadeOutStartTime = currentTime;
    v28.Math::VectorUA4f::VectorUA4f((const void*)&v48);
    v38.Math::VectorUA4f::VectorUA4f((const void*)&v58);
    for (unsigned int i = 0; i < poses.size(); ++i) {
        Copy3(&PoseAt(poses, i)->unk14, &PoseAt(poses, i)->unk3C);
        Copy4(&PoseAt(poses, i)->unk04, &PoseAt(poses, i)->unk2C);
        Copy3(&PoseAt(poses, i)->unk20, &PoseAt(poses, i)->unk48);
    }
    if (soundInstance && stopSound)
        soundInstance->Stop(0);
    soundInstance = 0;
    return true;
}

// FUNCTION: 0x00850AE0
int* FacialAnimation::FacialAnimationPlayer::GetString_BC()
{
    return (int*)(&unkBC);
}

// FUNCTION: 0x00850AF0
FacialAnimation::FacialAnimationPlayer::~FacialAnimationPlayer()
{
    delete actorInstance;
    poses.Clear(false);
}
