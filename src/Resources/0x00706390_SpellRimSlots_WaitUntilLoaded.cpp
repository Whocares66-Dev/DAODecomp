#include <string>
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

class SpellRimSlots {
public:
    static void __cdecl ReleaseById(unsigned int id);
    static void __cdecl OnScriptEvent(void *event);
    static void __cdecl WaitUntilLoaded(void *name);
    static void __cdecl WaitForTemplateRim(void *name);
};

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
