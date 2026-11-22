#include "../../include/NXU/NxSpringDesc.h"

// From src/ThirdParty_PhysX/0x008A0AE0_NXU_NxSpringDesc_copyFrom.cpp
// FUNCTION: 0x008A0AE0
void NXU::NxSpringDesc::copyFrom(const NxSpringDesc& other, int unknown) {
    spring = other.spring;
    damper = other.damper;
    targetValue = other.targetValue;
}
