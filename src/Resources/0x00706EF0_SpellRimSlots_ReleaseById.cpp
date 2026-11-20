class RimRefCount {
public:
    static void __cdecl Release(void *name);
};

class FormPackage {
public:
    static char s_slots[1];
};

extern char DAT_00c06408[];

class SpellRimSlots {
public:
    static void __cdecl ReleaseById(unsigned int id);
};

// FUNCTION: 0x00706EF0
void __cdecl SpellRimSlots::ReleaseById(unsigned int id)
{
    unsigned int i;
    char *p = FormPackage::s_slots + 0x28;
    for (i = 0; i < 9; ++i) {
        if (*(int *)(p - 0x2c) == (int)id && *(int *)(p + 8) == 0 && p[0x10] != 0) {
            RimRefCount::Release(FormPackage::s_slots + i * 0x40);
            return;
        }
        p = p + 0x40;
    }
}

