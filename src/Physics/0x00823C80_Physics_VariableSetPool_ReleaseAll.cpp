#include "VC8VectorAccess.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Physics {
class PhysicsNxActorVariableSet_Unknown16;
}





namespace Multithreading {

}

namespace Physics {
class VariableSetPool {
public:
    void Release(void **slot);
    void ReleaseAll();
private:
    std::vector<void*> unk00;
    ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet_Unknown16*> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x00823C80
void Physics::VariableSetPool::ReleaseAll()
{
    unsigned int i = 0;
    if (unk20 > 0) {
        do {
            Physics::PhysicsNxActorVariableSet_Unknown16** ref;
            if (i < unk10.size()) {
                ref = VC8VectorFirst(unk10) + i;
            } else {
                ref = &ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet_Unknown16*>::s_default;
            }
            Release((void**)ref);
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}
