// Candidate for 0x0084CB60 FacialAnimation::FacialAnimationManager::Update.

#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xa8 / 4];
    int mutexA8;
    bool UpdatePlayers(double dt);
    bool Update(double dt);
};
}

// FUNCTION: 0x0084CB60
bool FacialAnimation::FacialAnimationManager::Update(double dt)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UpdatePlayers(dt);
}
