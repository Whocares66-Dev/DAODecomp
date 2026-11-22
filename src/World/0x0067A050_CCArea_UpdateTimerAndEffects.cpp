#include "ObjectTimer.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)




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
