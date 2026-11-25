#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationPlayer.h"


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
