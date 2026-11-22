#include "ObjectTimer.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

class Inventory {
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

class Sub {
public:
    virtual void vf00();
    virtual void Invoke();
    unsigned char flag;
};

// The effects subobject is accessed through its verified abstract interface.
class CCPlaceable {
public:
    char pad0[0x70];
    char effects[4];
    char pad1[0x150 - 0x74];
    int roomId;
    char pad2[0x2B8 - 0x154];
    ObjectTimer* objectTimer;
    char pad3[0x678 - 0x2BC];
    Inventory inventory;
    void Update();
};

// FUNCTION: 0x0074DA40
void CCPlaceable::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    objectTimer->Update();
    if (roomId == -1)
        reinterpret_cast<CCObject*>(this)->UpdateRoom();
    reinterpret_cast<SEffectsHolder*>(effects)->UpdateEffects();
    reinterpret_cast<CCObject*>(this)->StepCommands((int)t, (int)(t >> 32));
    char* base = *(char**)inventory.GetAddress_0xC();
    Sub* s = (Sub*)(base + 0x48);
    if (s->flag)
        s->Invoke();
}
