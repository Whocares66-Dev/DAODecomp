namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* size, int unused);
};
}

class Footprint {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(int x);
};

namespace FacialAnimation {
struct PoseVector : public std::vector<void*> {
    void Clear(bool release);
};

class FacialAnimationPlayer : public Graphics::IMemoryFootprint {
public:
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int* size, int unused);
    virtual bool SetAnimatable(void* animatable, bool bind);
    virtual bool BindBone(void* name, void* node, int level);
    virtual bool SetPoseStore(void* store);
    virtual bool UnbindBones();
    virtual void PlayAnimation();
    virtual void StopAnimation();
    virtual bool CancelFadeOut();
    virtual bool IsPlaying();
    virtual float GetAnimDuration();
    virtual bool SeekAnimation(void* group, void* anim, double time, int level);
    virtual void GetString_BC();
    Footprint* actor;
    char pad8[0x4];
    char pad0C[0x4];
    void* soundInstance;
    PoseVector poses;
    char pad24[0x60];
    std::wstring animationGroupName;
    std::wstring animationName;
    std::wstring unkBC;
    std::wstring poseStoreKey;
};
}

// FUNCTION: 0x00850AF0
FacialAnimation::FacialAnimationPlayer::~FacialAnimationPlayer()
{
    if (actor != 0) {
        actor->Slot2(1);
    }
    poses.Clear(false);
}
