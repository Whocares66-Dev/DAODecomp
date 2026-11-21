#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;   // +0x04
    bool Lock(bool wait);
};
}

// FUNCTION: 0x00819900
namespace Physics {
bool PhysicsScene::Lock(bool wait)
{
    mutex.Lock(-1);
    return PhysicsManager::Get()->Lock(wait);
}
}
