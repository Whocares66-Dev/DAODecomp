#include "Physics/PhysicsScene.h"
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

}

// FUNCTION: 0x00819900
namespace Physics {
bool PhysicsScene::Lock(bool wait)
{
    mutex.Lock(-1);
    return PhysicsManager::Get()->Lock(wait);
}
}
