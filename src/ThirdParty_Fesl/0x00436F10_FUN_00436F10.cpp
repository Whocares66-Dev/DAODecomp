#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
void operator delete(void*);

namespace Physics {
__forceinline ISimulatable::~ISimulatable() {}
}

// FUNCTION: 0x00436F10
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
