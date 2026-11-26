#include "ECBase/ECString.h"

namespace RimRefCount {
void Acquire(void* slot);
}

namespace FormPackage {
extern char s_slots[1];
void AcquireForAbility(int ability);
}

namespace RimRefCount {
void Release(void* slot);
}

namespace FormPackage {
extern char s_slots[1];
}

// From src/Game/0x00706E70_FormPackage_AcquireForAbility.cpp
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

// From src/Game/0x00706F30_FormPackage_ReleaseForCreatureTemplate.cpp
// FUNCTION: 0x00706F30
void __cdecl ReleaseForCreatureTemplate(void* creature)
{
    ECBase::ECString local(*(ECBase::ECString*)((char*)creature + 0x1cc));
    if (local.size() != 0) {
        unsigned i = 0;
        ECBase::ECString* p = (ECBase::ECString*)(FormPackage::s_slots + 0x1c);
        do {
            if (*((char*)p + 0x1c) != 0 && p->EqualsNoCase((ECBase::ECString*)&local)) {
                RimRefCount::Release(FormPackage::s_slots + i * 0x40);
                break;
            }
            ++i;
            p = (ECBase::ECString*)((char*)p + 0x40);
        } while (i < 9);
    }
}
