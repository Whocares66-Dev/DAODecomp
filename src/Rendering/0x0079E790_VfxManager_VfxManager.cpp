#include "CCVisualEffectPool.h"  // verified class header (tools/adopt.py)

namespace ECBase {
// The pool header does not declare the owning array operations used here.
template<> struct ECDynArray<unsigned int> : Core::Core {
    ECDynArray(unsigned int n);
    void Reserve(unsigned int n);
    ~ECDynArray();
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    static unsigned int s_default;
};
}

struct ObjectId {
    unsigned int id;
};

class VfxManager {
public:
    VfxManager();
    CCVisualEffectPool pool;
    std::vector<unsigned int> list44;
    std::vector<ObjectId> pendingLoads;
    ECBase::ECDynArray<unsigned int> kept;
    unsigned int keptCap;
    bool flag78;
};

// FUNCTION: 0x0079E790
VfxManager::VfxManager()
    : pool(0x14), list44(0), pendingLoads(0), kept(0)
{
    flag78 = false;
    keptCap = 0x10;
    kept.Reserve(0x10);
}
