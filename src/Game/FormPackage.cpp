#include "FormSlot.h"

namespace SpellRimSlots {
void __cdecl WaitUntilLoaded(void* name);
}


namespace FormPackage {
extern FormSlot s_slots[9];
}


namespace FormPackage {
void __cdecl WaitLoadedForAbility(int ability);
}


namespace RimRefCount {
void __cdecl Release(void* name);
}


namespace FormPackage {
void __cdecl ReleaseForAbility(int ability);
}


// FUNCTION: 0x007064B0
void __cdecl FormPackage::WaitLoadedForAbility(int ability)
{
    unsigned i = 0;
    char* p = &s_slots[0].loaded;
    while (*(int*)(p - 0x3c) != ability || *p == 0) {
        ++i;
        p += 0x40;
        if (i >= 9) {
            return;
        }
    }
    SpellRimSlots::WaitUntilLoaded(&s_slots[i]);
}

// FUNCTION: 0x00706EB0
void __cdecl FormPackage::ReleaseForAbility(int ability)
{
    unsigned i = 0;
    char* p = &s_slots[0].loaded;
    while (*(int*)(p - 0x3c) != ability || *p == 0) {
        ++i;
        p += 0x40;
        if (i >= 9) {
            return;
        }
    }
    RimRefCount::Release(&s_slots[i]);
}
