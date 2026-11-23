#pragma inline_depth(0)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
typedef std::wstring (__cdecl *StandardConcatWide)(const std::wstring&, const wchar_t*);
typedef std::wstring (ECBase::ECString::*MemberConcatWide)(const wchar_t*);
// The executable's LTCG concatenation entry takes an ECString in ecx,
// but returns a standard-allocator wstring (destroyed at 0x004C0DB0).
// Preserve that entry convention while using the real string declarations.
__forceinline MemberConcatWide ConcatEntry()
{
    union Entry { StandardConcatWide standard; MemberConcatWide member; } entry;
    entry.standard = &std::operator+<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >;
    return entry.member;
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class AddInRecord;

class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
    int unk0;
    int begin4;
    int end8;
    void ResolveAddInImageName(int index);
};

// FUNCTION: 0x005F1350
void AddInsManager::ResolveAddInImageName(int index)
{
    if (index >= 0) {
        int count = begin4;
        if (begin4 != 0) {
            count = (end8 - begin4) / 0x2a4;
        }
        if (index < count) {
            bool failed = !ECResMan::Manager()->HasResource((((ECBase::ECString*)((char*)At(index) + 0x70))->*ConcatEntry())(L".dds"));
            if (failed) {
                failed = !ECResMan::Manager()->HasResource((((ECBase::ECString*)((char*)At(index) + 0x70))->*ConcatEntry())(L".png"));
                if (failed) {
                    ((ECBase::ECString*)((char*)At(index) + 0x70))->Assign(L"DefaultAddIn");
                }
            }
        }
    }
}
