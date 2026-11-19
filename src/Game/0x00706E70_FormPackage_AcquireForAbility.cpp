// Candidate for 0x00706E70 FormPackage::AcquireForAbility.

class RimRefCount {
public:
    static void Acquire(void* slot);
};

class FormPackage {
public:
    static char s_slots[1];
    static void AcquireForAbility(int ability);
};

// FUNCTION: 0x00706E70
void FormPackage::AcquireForAbility(int ability)
{
    unsigned i = 0;
    char* p = &FormPackage::s_slots[0] + 0x38;
    while (*(int*)(p - 0x3c) != ability || *p == 0) {
        i = i + 1;
        p = p + 0x40;
        if (i >= 9) {
            return;
        }
    }
    RimRefCount::Acquire(&FormPackage::s_slots[0] + i * 0x40);
}
