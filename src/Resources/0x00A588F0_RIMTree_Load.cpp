// The shared declaration lacks the member defined in 0x00A58590_RIMTree_GetRimPath.cpp.
#define AreAllRimsLoaded() AreAllRimsLoaded(); std::wstring GetRimPath(const std::wstring& name)
#include "RIMTreeManager.h"
#undef AreAllRimsLoaded

namespace ECResMan {
class ResMan {
public:
    int GetRimLoadState(void* name);
    void AddSource(void* name, int a, int b, int c, int d, int e, int f);
    bool LoadRim(void* name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* __cdecl Manager();
}

__forceinline const std::wstring& ElemName(ECBase::ECDynArray<ECBase::ECString>* names, unsigned i, int off) {
 unsigned n=names->first ? names->last-names->first : 0;
 if (i < n) return *(std::wstring*)((char*)*(ECBase::ECString* volatile*)&names->first+off);
 return ECBase::ECDynArray<ECBase::ECString>::s_default;
}
// FUNCTION: 0x00A588F0
bool RIMTree::Load() {
    ECBase::ECDynArray<ECBase::ECString>* names = (ECBase::ECDynArray<ECBase::ECString>*)((char*)this + 0x48);
    bool result = true;
    unsigned count;
    if (names->first == 0)
        count = 0;
    else
        count = (unsigned)(((int)((char*)names->last - (char*)names->first)) / 28);
    unsigned i = 0;
    if (count > 0) {
        do {
            std::wstring name = MakeRimFileName(ElemName(names, i, i * 28));
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1) {
                std::wstring path = GetRimPath(ElemName(names, i, i * 28));
                ECResMan::Manager()->AddSource(&path, 1, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                (*(RIMTreeManager**)pad5C)->SendRimLoaded((void*)&ElemName(names, i, i * 28));
            }
        } while (++i < count);
    }
    return result;
}

