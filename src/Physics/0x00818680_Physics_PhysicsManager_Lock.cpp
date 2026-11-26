#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    bool Lock(bool wait);
private:
    int unk0;
    Multithreading::Mutex IMemoryFootprint_data;
};
}

// FUNCTION: 0x00818680
bool Physics::PhysicsManager::Lock(bool wait) {
    if (wait == true) {
        return IMemoryFootprint_data.Lock(-1);
    }
    return IMemoryFootprint_data.Lock(0);
}
