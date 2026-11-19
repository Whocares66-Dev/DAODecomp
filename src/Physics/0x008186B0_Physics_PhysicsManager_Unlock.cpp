// Candidate for 0x008186B0 Physics::PhysicsManager::Unlock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class Mutex {
public:
    bool Unlock();
};
}

namespace Physics {
class PhysicsManager {
public:
    void Unlock();
private:
    int unk0;
    Multithreading::Mutex IMemoryFootprint_data;
};
}

// FUNCTION: 0x008186B0
void Physics::PhysicsManager::Unlock() {
    IMemoryFootprint_data.Unlock();
}
