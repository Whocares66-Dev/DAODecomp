class SoundEventInstance;

class ECMemory {
public:
    static void __cdecl Free(void*);
};

namespace std {
class string {
public:
    int pad0;
    union {
        char buf[16];
        char* ptr;
    };
    unsigned size;
    unsigned res;

    const char* c_str() const { return res >= 16 ? ptr : buf; }

    ~string() {
        if (res >= 16)
            ECMemory::Free(ptr);
        res = 15;
        size = 0;
        buf[0] = 0;
    }
};

class wstring {
public:
    wstring& operator=(const wstring& other);
    string FUN_004C3AE0();

    int pad0[5];
    int size;
    int pad18;
};
}

namespace OC3Ent { namespace Face {
class FxName {
public:
    explicit FxName(const char*);
    ~FxName();

    struct Entry;
    Entry** name;
};

class FxActorInstance {
public:
    bool PlayAnim(const FxName& group, const FxName& animation, bool);
};
} }

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int);
};
}

namespace FacialAnimation {
class FacialAnimationBlueprint;
class IFaceAnimatable;

class FacialAnimationPlayer : public Graphics::IMemoryFootprint {
public:
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int*, int);
    virtual bool SetAnimatable(void*, bool);
    virtual bool BindBone(void*, void*, int);
    virtual bool SetPoseStore(void*);
    virtual bool UnbindBones();
    virtual bool PlayAnimation(std::wstring*, std::wstring*, SoundEventInstance*, int, bool);
    virtual bool StopAnimation(bool fadeOut, bool);

    OC3Ent::Face::FxActorInstance* actorInstance;
    FacialAnimationBlueprint* blueprint;
    IFaceAnimatable* animatable;
    SoundEventInstance* soundInstance;
    int pad14[(0x7c - 0x14) / 4];
    bool looping;
    bool fadingOut;
    char pad7E[2];
    int field80;
    std::wstring animationGroupName;
    std::wstring animationName;
};
}

// Keep VC8 from reusing these argument slots for the two local FxNames.
template<class T>
static __forceinline T ReadInput(T const volatile& input) {
    return input;
}

// FUNCTION: 0x0084EEF0
bool FacialAnimation::FacialAnimationPlayer::PlayAnimation(
    std::wstring* inputName, std::wstring* inputGroup, SoundEventInstance* sound,
    int level, bool loop)
{
    StopAnimation(false, true);

    std::wstring* name = ReadInput(inputName);
    if (!name->size)
        return false;

    std::wstring* group = ReadInput(inputGroup);
    if (group->size) {
        soundInstance = sound;
        looping = ReadInput(loop);
        fadingOut = false;
        field80 = ReadInput(level);
        animationGroupName = *group;
        animationName = *name;

        if (actorInstance) {
            OC3Ent::Face::FxName faceAnimation(name->FUN_004C3AE0().c_str());
            OC3Ent::Face::FxName faceGroup(group->FUN_004C3AE0().c_str());
            return actorInstance->PlayAnim(faceGroup, faceAnimation, false);
        }
    }
    return false;
}
