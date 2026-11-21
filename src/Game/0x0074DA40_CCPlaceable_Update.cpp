#include "ObjectTimer.h"  // verified class header (tools/adopt.py)


class Stub {
public:
    void* GetAddress_0xC();
};

class Clock {
public:
    static unsigned __int64 Microseconds();
};

class CCObject {
public:
    void UpdateRoom();
    void StepCommands(int lo, int hi);
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void UpdateEffects();
};

class Sub {
public:
    virtual void vf00();
    virtual void Invoke();
    unsigned char flag;
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    char pad0[0x70];
    SEffectsHolder effects;
    char pad1[0x150 - 0x74];
    int roomId;
    char pad2[0x2B8 - 0x154];
    ObjectTimer* objectTimer;
    char pad3[0x678 - 0x2BC];
    Stub inventory;
    void Update();
};

// FUNCTION: 0x0074DA40
void CCPlaceable::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    objectTimer->Update();
    if (roomId == -1)
        reinterpret_cast<CCObject*>(this)->UpdateRoom();
    effects.UpdateEffects();
    reinterpret_cast<CCObject*>(this)->StepCommands((int)t, (int)(t >> 32));
    char* base = *(char**)inventory.GetAddress_0xC();
    Sub* s = (Sub*)(base + 0x48);
    if (s->flag)
        s->Invoke();
}
