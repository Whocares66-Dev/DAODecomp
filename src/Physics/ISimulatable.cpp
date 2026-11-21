#include "../../include/Physics/ISimulatable.h"

void operator delete(void*);

// From src/Physics/0x0052D120_Physics_ISimulatable_ISimulatable.cpp
// FUNCTION: 0x0052D120
__forceinline Physics::ISimulatable::~ISimulatable() {}

// From src/Physics/0x0052D130_Physics_ISimulatable_scalardeletingdestructor.cpp
// FUNCTION: 0x0052D130
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

