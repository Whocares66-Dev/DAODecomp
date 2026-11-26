#include "Physics/PhysicsScene.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsManager.h"

// FUNCTION: 0x00819900
namespace Physics {
bool PhysicsScene::Lock(bool wait)
{
    mutex.Lock(-1);
    return PhysicsManager::Get()->Lock(wait);
}
}
