#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int* size, int unused);
    virtual bool SetAnimatable(void* animatable, bool bind);
    virtual bool BindBone(void* name, void* node, int level);
    virtual bool SetPoseStore(void* store);
    virtual bool UnbindBones();
    char pad0[0x8];
    IFaceAnimatable* animatable;
};
}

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
