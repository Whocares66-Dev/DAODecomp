#include <string>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Multithreading {
void __cdecl Yield();
}

namespace ECResMan {
struct ResMan {
    int GetRimLoadState(void* name);
};
ResMan* __cdecl Manager();
void __cdecl GpuRimName(void* name);
}

namespace SpellRimSlots {
void __cdecl ReleaseById(unsigned int id);
void __cdecl OnScriptEvent(void *event);
void __cdecl WaitUntilLoaded(void *name);
void __cdecl WaitForTemplateRim(void *name);
}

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

namespace RimRefCount {
void __cdecl Release(void *name);
}

namespace FormPackage {
extern char s_slots[1];
}

extern char DAT_00c06408[];

namespace SpellRimSlots {
void __cdecl ReleaseById(unsigned int id);
}

struct CDataArrays {
    int GetInteger(int index);
};

namespace SpellRimSlots {
void __cdecl ReleaseById(unsigned int id);
void __cdecl OnScriptEvent(void *event);
}

struct ScriptEvent {
    int pad0[8];
    int type;
};

// From src/Resources/0x00706390_SpellRimSlots_WaitUntilLoaded.cpp
// FUNCTION: 0x00706390
void __cdecl SpellRimSlots::WaitUntilLoaded(void *name)
{
    ECResMan::ResMan* mgr = ECResMan::Manager();
    while (mgr->GetRimLoadState(name) == 1) {
        Multithreading::Yield();
    }
    std::wstring s(*(std::wstring*)name);
    ECResMan::GpuRimName(&s);
    while (mgr->GetRimLoadState(&s) == 1) {
        Multithreading::Yield();
    }
}

// From src/Resources/0x007064F0_SpellRimSlots_WaitForTemplateRim.cpp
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

// From src/Resources/0x00706EF0_SpellRimSlots_ReleaseById.cpp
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

// From src/Resources/0x00707000_SpellRimSlots_OnScriptEvent.cpp
// FUNCTION: 0x00707000
void __cdecl SpellRimSlots::OnScriptEvent(void *event)
{
    ScriptEvent *e = (ScriptEvent *)event;
    if (e->type == 0x3f0) {
        unsigned int id = ((CDataArrays *)e)->GetInteger(0);
        ReleaseById(id);
    }
}
