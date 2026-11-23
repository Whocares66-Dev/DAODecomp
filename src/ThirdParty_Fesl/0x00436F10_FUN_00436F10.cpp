#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
void operator delete(void*);

// FUNCTION: 0x00436F10
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
