// FLAGS: /O2 /Ob0 /Oy /GS /EHsc /Gy /GF /MT /GR
// best attempt, score 8 (0 = match), Claude Haiku 5.5: NAME: 0x004C3420 std::operator+ cannot be right because the original calls it thiscall with ecx = &AddInItem.name (ECString at +0x118), pushes a hidden wstring return buffer and a L".dds"/L".png" literal (ret 8), and the result is the wstring passed to HasResource; that is ECString::operator+ returning std::wstring by value, not a std free function. Bytes: 0 differ (score 8 = only the two name-check refs at +0x76 and +0xc4). Matching shape: `count = first == 0 ? 0 : (last-first)/0x1d0` (the ternary was the lever), notFound = !Manager()->HasResource(At(index)->name + L".dds") with the temp via the direct expression, Assign tail.
#include <windows.h>
#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline

// Isolate the legacy dependency declarations carried by AddInItem's header.
#define std AddInStd
#define ECBase AddInECBase
#include "Legacy/AddInItemStandIns.h"
#undef ECBase
#undef std

// Member-call view of the game's concatenation entry point.
class StringConcat {
public:
    std::wstring FUN_004C3420(const wchar_t*) const;
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    int first;
    int last;
    int unkC;
    AddInItem* At(unsigned int index);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class OfferManager {
public:
    ECBase::ECDynArray<AddInItem> addIns0;  // +0x00
    void ResolveAddInImage(unsigned int index);
};

// FUNCTION: 0x0049A7C0
void OfferManager::ResolveAddInImage(unsigned int index)
{
    bool notFound;
    if ((int)index < 0) {
        return;
    }
    int count = addIns0.first == 0 ? 0 : (addIns0.last - addIns0.first) / 0x1d0;
    if ((int)index >= count) {
        return;
    }
    notFound = !ECResMan::Manager()->HasResource(((const StringConcat&)addIns0.At(index)->w118).FUN_004C3420(L".dds"));
    if (!notFound) {
        return;
    }
    notFound = !ECResMan::Manager()->HasResource(((const StringConcat&)addIns0.At(index)->w118).FUN_004C3420(L".png"));
    if (!notFound) {
        return;
    }
    ((ECBase::ECString&)addIns0.At(index)->w118).Assign(L"DefaultAddIn");
}
