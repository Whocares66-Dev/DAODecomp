// Candidate for 0x007064B0 FormPackage::WaitLoadedForAbility.

class SpellRimSlots {
public:
    static void __cdecl WaitUntilLoaded(void* name);
};

struct FormSlot {
    char pad0[0x38];
    char loaded;
    char pad1[7];
};

class FormPackage {
public:
    static FormSlot s_slots[9];
    static void __cdecl WaitLoadedForAbility(int ability);
};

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
