#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace FormPackage {
extern char s_slots[1];
}

extern char DAT_00c06408[];

namespace SpellRimSlots {
void __cdecl ReleaseById(unsigned int id);
void __cdecl OnScriptEvent(void *event);
void __cdecl WaitUntilLoaded(void *name);
void __cdecl WaitForTemplateRim(void *name);
}

// FUNCTION: 0x007064F0
void __cdecl SpellRimSlots::WaitForTemplateRim(void *name)
{
    if (((int *)name)[5] == 0) {
        return;
    }
    unsigned int i = 0;
    char *p = DAT_00c06408;
    for (; i < 9; ++i) {
        if (p[0x1c] != 0 && ((ECBase::ECString *)p)->EqualsNoCase((ECBase::ECString *)name)) {
            WaitUntilLoaded(FormPackage::s_slots + i * 0x40);
            return;
        }
        p = p + 0x40;
    }
}
