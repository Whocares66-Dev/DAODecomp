#include "RIMTreeManager.h"
#include "RIMTreeManager.h" // verified class header (tools/adopt.py)

namespace ECResMan
{
class ResMan
{
public:
    bool IsRimRegistered(void*);
    int GetRimLoadState(void*);
    bool ReleaseSource(void*);
    bool ReleaseRim(void*);
};
ResMan* __cdecl Manager();
}
namespace
{
struct RimPathMethods : RIMTree {
    ECBase::ECString GetRimPath(const ECBase::ECString&);
};
struct VectorAccess {
    template <class T> T* VectorAtOrEmpty(unsigned);
};
}

// From src/Resources/0x00A58510_RIMTree_MakeRimFileName.cpp
// FUNCTION: 0x00A58510
ECBase::ECString RIMTree::MakeRimFileName(const ECBase::ECString& name)
{
    ECBase::ECString result(name);
    if (!result.empty()) {
        result.append(L".rim");
    }
    return result;
}

// From src/Resources/0x00A58B00_RIMTree_UpdateUnload.cpp
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString>* names
        = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(reinterpret_cast<char*>(this) + 0x48);
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ECBase::ECString name
                = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
            if (ECResMan::Manager()->IsRimRegistered(&name) == true) {
                int state = ECResMan::Manager()->GetRimLoadState(&name);
                if (state == 2 || state == 1) {
                    (*reinterpret_cast<RIMTreeManager**>(pad5C))
                        ->SendRimUnloaded((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                    ECResMan::Manager()->ReleaseRim(&name);
                    result = false;
                } else if (state == 3)
                    result = false;
                else if (state == 0) {
                    ECBase::ECString path = static_cast<RimPathMethods*>(this)->GetRimPath(
                        *reinterpret_cast<VectorAccess*>(names)->VectorAtOrEmpty<ECBase::ECString>(i));
                    ECResMan::Manager()->ReleaseSource(&path);
                }
            } else {
                ECBase::ECString path = static_cast<RimPathMethods*>(this)->GetRimPath(
                    (*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                ECResMan::Manager()->ReleaseSource(&path);
            }
        } while (++i < count);
    }
    return result;
}
