#include "Physics/PhysicsWorld.h"  // verified class header (tools/adopt.py)
struct PhysicsDebugSettings;

namespace Physics {


class PhysicsManager {
public:
    PhysicsWorld* CreateWorld();
private:
    int unk0;
    int unk4[9];
    PhysicsDebugSettings* debugSettings;
};
}

// FUNCTION: 0x00818CF0
Physics::PhysicsWorld* Physics::PhysicsManager::CreateWorld() {
    return new PhysicsWorld(debugSettings);
}
