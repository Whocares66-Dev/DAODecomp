#include "CCVisualEffectPool.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace ECBase {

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
    static VfxManager* Get();
};

// FUNCTION: 0x0079E820
VfxManager* VfxManager::Get()
{
    static VfxManager* s_instance;
    if (s_instance == 0) {
        s_instance = new VfxManager();
    }
    return s_instance;
}
