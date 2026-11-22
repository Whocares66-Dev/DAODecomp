// best attempt, score 4 (0 = match), Claude Sonnet (subscription): 0 bytes differ (score 4, only a name reference problem). NAME: 0x004C3420 std::operator+ cannot be right as a free function because the original calls it with lhs in ecx and a hidden return pointer plus rhs on the stack (thiscall, ret 8); VC8 rejects __thiscall on a free function (C3865), so it can only be declared as member std::wstring::operator+(const wchar_t*) const. Key to the byte match: the structure is `if (mode==0){ os=GetRimSize(rn,true); gs+=GetRimSize(&gpu,true);} else if (mode==1){ os=GetRimSize(rn,mode); gs+=GetRimSize(&gpu,true);}` (no gpu add when mode is neither; the earlier 'tail shared' layout was wrong). GetRimSize declared (void*, int).
#include <windows.h>
#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
// Call views for entry points absent from the verified string declaration.
struct StringSearch {
    unsigned FUN_004C10F0(const wchar_t* s, int n);
};
struct StringConcat {
    std::wstring FUN_004C3420(const wchar_t* s) const;
};

namespace ECResMan {
class ResMan {
public:
    int GetRimSize(void* name, int zeroIfMissing);
};
ResMan* __cdecl Manager();
}

#pragma inline_depth(0)
#pragma strict_gs_check(on)
namespace EC {
// FUNCTION: 0x005D1FF0
void __cdecl GetRoomResourceSizes(int mode, void* resourceName, bool flag, int* outSize, int* outGpuSize)
{
    ECBase::ECString* rn = (ECBase::ECString*)resourceName;
    int& os = *outSize;
    int& gs = *outGpuSize;
    os = 0;
    gs = 0;
    ECResMan::ResMan* rm = ECResMan::Manager();
    unsigned dot = reinterpret_cast<StringSearch*>(rn)->FUN_004C10F0(L".", -1);
    typedef std::wstring (ECBase::ECString::*LeftString)(unsigned);
    std::wstring gpu = reinterpret_cast<const StringConcat&>((rn->*reinterpret_cast<LeftString>(&ECBase::ECString::Left))(dot)).FUN_004C3420(L".gpu.rim");
    if (mode == 0) {
        os = rm->GetRimSize(rn, true);
        gs += rm->GetRimSize(&gpu, true);
    } else if (mode == 1) {
        os = rm->GetRimSize(rn, mode);
        gs += rm->GetRimSize(&gpu, true);
    }
}
}
