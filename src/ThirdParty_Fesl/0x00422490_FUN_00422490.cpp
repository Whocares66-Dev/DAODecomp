#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Physics {

}

// FUNCTION: 0x00422490
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
