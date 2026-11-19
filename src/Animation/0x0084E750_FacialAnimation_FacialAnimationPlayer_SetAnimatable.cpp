namespace FacialAnimation {
class IFaceAnimatable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool BindPlayer(void* player);
};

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
        return this->animatable->BindPlayer(this);
    }
    return true;
}
