class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void vf04();
    virtual void vf08();
    virtual void GetDefaultEffectFlags();
    virtual void UpdateEffects();
};

class ObjectTimer {
public:
    void Update();
};

class CCArea {
public:
    char pad0[0xCC];
    void* effectsHolderVptr;
    char pad1[0x400 - 0xD0];
    ObjectTimer* objectTimer;
    int UpdateTimerAndEffects();
};

// FUNCTION: 0x0067A050
int CCArea::UpdateTimerAndEffects()
{
    objectTimer->Update();
    reinterpret_cast<SEffectsHolder*>(&effectsHolderVptr)->UpdateEffects();
    return 1;
}
