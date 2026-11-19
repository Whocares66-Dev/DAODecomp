namespace ECResMan {
struct ResMan {
    bool IsRimRegistered(void* name);
};
ResMan* __cdecl Manager();
}

namespace FormPackage {
extern char s_slots[];
}

namespace SpellRimSlots {
// FUNCTION: 0x00706360
void __cdecl Refresh(void)
{
    unsigned int off = 0;
    do {
        void* name = &FormPackage::s_slots[off];
        FormPackage::s_slots[off + 0x38] = ECResMan::Manager()->IsRimRegistered(name);
        off += 0x40;
    } while (off < 0x240);
}
}
