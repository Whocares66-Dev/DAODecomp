namespace FacialAnimation {
class Clip {
public:
    char pad0[0x18];
    float start;
    float end;
};

class Holder {
public:
    char pad0[0x18];
    Clip* clip;
};

class FacialAnimationPlayer {
public:
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int* size, int unused);
    virtual bool SetAnimatable(void* animatable, bool bind);
    virtual bool BindBone(void* name, void* node, int level);
    virtual bool SetPoseStore(void* store);
    virtual bool UnbindBones();
    Holder* holder;
    float GetAnimDuration();
};
}

// FUNCTION: 0x0084E8B0
float FacialAnimation::FacialAnimationPlayer::GetAnimDuration()
{
    Holder* h = this->holder;
    if (h == 0) {
        return 0.0f;
    }
    Clip* c = h->clip;
    if (c == 0) {
        return 0.0f;
    }
    float r;
    if (*(volatile float*)&c->end > (float)(c->end - c->start)) {
        r = c->end;
    } else {
        volatile float d = c->end - c->start;
        r = d;
    }
    return r;
}
