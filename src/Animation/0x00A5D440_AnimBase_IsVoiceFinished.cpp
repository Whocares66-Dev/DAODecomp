class SoundEventInstance {
public:
    bool IsPlaying(int arg);
};

class VoiceB {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual char IsDone();
};

class VoiceA {
public:
    virtual void vf00();
    virtual void vf04();
    virtual VoiceB* GetB();
};

class SceneChild {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual VoiceA* GetA();
};

class AnimModelLods {
public:
    char pad0[4];
    SceneChild* child;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x1ac - 0x1c];
    SoundEventInstance* voiceEvent;
    bool IsVoiceFinished();
};

// FUNCTION: 0x00A5D440
bool AnimBase::IsVoiceFinished()
{
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1))
            return false;
    }
    AnimModelLods* lods = modelLods;
    SceneChild* child = lods->child;
    if (child != 0) {
        VoiceA* a = child->GetA();
        if (a != 0) {
            VoiceB* b = a->GetB();
            if (b != 0)
                return b->IsDone() == 0;
        }
    }
    return true;
}
