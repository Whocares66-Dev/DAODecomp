// Candidate for 0x00706F30 FormPackage::ReleaseForCreatureTemplate.

#include "ECBase/ECString.h"

class RimRefCount {
public:
    static void Release(void* slot);
};

class FormPackage {
public:
    static char s_slots[1];
};

#pragma strict_gs_check(on)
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
