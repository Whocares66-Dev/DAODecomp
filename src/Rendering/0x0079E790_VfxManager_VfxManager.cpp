#include "CCVisualEffectPool.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include <utility>

typedef std::pair<unsigned int, CCVisualEffect*> VfxKept;

namespace ECBase {
template<> void ECDynArray<VfxKept>::Reserve(unsigned int n);
}

struct ObjectId {
    unsigned int id;
};

class VfxManager {
public:
    VfxManager();
    CCVisualEffectPool pool;
    ECBase::ECDynArray<unsigned int> list44;
    ECBase::ECDynArray<ObjectId> pendingLoads;
    ECBase::ECDynArray<VfxKept> kept;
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
