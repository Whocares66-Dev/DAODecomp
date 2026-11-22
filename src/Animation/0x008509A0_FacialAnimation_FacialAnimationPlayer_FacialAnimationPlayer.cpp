#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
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
    PoseVector(unsigned int count);
    void Clear(bool release);
};

class FacialAnimationPlayer : public Graphics::IMemoryFootprint {
public:
    FacialAnimationPlayer();
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int* size, int* unused);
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
    int unk4;
    int unk8;
    int unkC;
    void* soundInstance;
    PoseVector poses;
    void* poseStore;
    int v28Storage[sizeof(Math::VectorUA4f) / sizeof(int)];
    int v38Storage[sizeof(Math::VectorUA4f) / sizeof(int)];
    int v48Storage[sizeof(Math::VectorUA4f) / sizeof(int)];
    int v58Storage[sizeof(Math::VectorUA4f) / sizeof(int)];
    double fadeOutStartTime;
    double currentTime;
    int pad78;
    bool looping;
    bool fadingOut;
    char pad7E[2];
    int field80;
    std::wstring animationGroupName;
    std::wstring animationName;
    std::wstring unkBC;
    std::wstring poseStoreKey;
};
}

// FUNCTION: 0x008509A0
FacialAnimation::FacialAnimationPlayer::FacialAnimationPlayer()
    : unk8(0), unkC(0), soundInstance(0), poses(0), poseStore(0),
      fadeOutStartTime(-1.0), currentTime(0.0), looping(false), fadingOut(false), field80(2)
{
    unk4 = 0;
    reinterpret_cast<Math::VectorUA4f*>(v28Storage)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f*>(v38Storage)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f*>(v48Storage)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f*>(v58Storage)->Set(0.0f, 0.0f, 0.0f, 0.0f);
}
