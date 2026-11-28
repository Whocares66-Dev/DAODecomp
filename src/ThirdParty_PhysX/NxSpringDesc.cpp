#include "NXU/NxSpringDesc.h"

// From src/ThirdParty_PhysX/0x008A0AE0_NXU_NxSpringDesc_copyFrom.cpp
// FUNCTION: 0x008A0AE0
void NXU::NxSpringDesc::copyFrom(const NxSpringDesc &other, int unknown)
{
    spring = other.spring;
    damper = other.damper;
    targetValue = other.targetValue;
}

#ifndef WIN32
#define WIN32
#endif
#include <Nxp.h>

namespace NXU
{
const char *EnumToString(NxPulleyJointFlag value);
}
// From src/ThirdParty_PhysX/0x0089E530_NXU_EnumToString.cpp
// FUNCTION: 0x0089E530 NXU::EnumToString
const char *NXU::EnumToString(NxPulleyJointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_PJF_IS_RIGID";
        break;
    case 2:
        return "NX_PJF_MOTOR_ENABLED";
    }
    return result;
}
