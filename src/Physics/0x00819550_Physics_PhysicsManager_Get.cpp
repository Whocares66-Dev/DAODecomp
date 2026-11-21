#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    PhysicsManager();
    ~PhysicsManager();
    static PhysicsManager* Get();
private:
    int unk0;
    Multithreading::Mutex IMemoryFootprint_data;
};
}

// FUNCTION: 0x00819550
Physics::PhysicsManager* Physics::PhysicsManager::Get() {
    static Physics::PhysicsManager s_instance;
    return &s_instance;
}
