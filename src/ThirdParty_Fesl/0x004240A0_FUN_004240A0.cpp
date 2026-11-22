#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
void operator delete(void*);

__forceinline Physics::ISimulatable::~ISimulatable() {}

// FUNCTION: 0x004240A0
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
