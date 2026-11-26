#include "StringMap.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Multithreading/ScopedLock.h"

namespace OC3Ent { namespace Face { void FxSDKShutdown(); } }

template<class T, class K>
static __forceinline void BeginIter(StringMap<T, K>& m, typename StringMap<T, K>::Iterator& out)
{
    if (!m.map.empty()) {
        out.it = m.map.begin();
        out.valid = true;
    } else {
        out.valid = false;
    }
}

// FUNCTION: 0x0084DDB0
bool FacialAnimation::FacialAnimationManager::Shutdown()
{
    if (flag5 != 0) {
        Multithreading::ScopedLock lock(&mutexA8, false);
        lock.Lock(-1);
        flag5 = 0;
        typedef StringMap<OC3Ent::Face::FxAnimSet*, ECBase::ECString> AnimSetMap;
        AnimSetMap::Iterator it((AnimSetMap::Iterator::UninitTag()));
        BeginIter(unk8, it);
        while (it.valid) {
            void* key = (void*)&it.it->first;
            UnloadAnimSet(key);
            BeginIter(unk8, it);
        }
        DeleteAllBlueprints(unk60.map);
        players.DeleteAll(false);
        OC3Ent::Face::FxSDKShutdown();
        flag4 = 1;
    }
    return true;
}
