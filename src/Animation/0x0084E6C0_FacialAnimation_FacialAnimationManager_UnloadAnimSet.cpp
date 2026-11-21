// Candidate for 0x0084E6C0 FacialAnimation::FacialAnimationManager::UnloadAnimSet.

#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xa8 / 4];
    int mutex;
    bool UnloadAnimSetInternal(void* name);
    bool UnloadAnimSet(void* name);
};
}

// FUNCTION: 0x0084E6C0
bool FacialAnimation::FacialAnimationManager::UnloadAnimSet(void* name)
{
    Multithreading::ScopedLock lock(&this->mutex, false);
    lock.Lock(-1);
    return UnloadAnimSetInternal(name);
}
