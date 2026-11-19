struct PhysicsDebugSettings;

namespace Physics {
class PhysicsWorld {
public:
    PhysicsWorld(PhysicsDebugSettings* settings);
private:
    int unk0[9];
};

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
