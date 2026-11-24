// The shared declaration lacks the member defined in 0x00A58590_RIMTree_GetRimPath.cpp.
#define AreAllRimsLoaded() AreAllRimsLoaded(); ECBase::ECString GetRimPath(const ECBase::ECString& name)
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

// FUNCTION: 0x00A588F0
bool RIMTree::Load() {
    ECBase::ECDynArray<ECBase::ECString>* names = (ECBase::ECDynArray<ECBase::ECString>*)((char*)this + 0x48);
    bool result = true;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ECBase::ECString name = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1) {
                ECBase::ECString path = GetRimPath((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                ECResMan::Manager()->AddSource(&path, 1, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                (*(RIMTreeManager**)pad5C)->SendRimLoaded((void*)&(*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
            }
        } while (++i < count);
    }
    return result;
}

