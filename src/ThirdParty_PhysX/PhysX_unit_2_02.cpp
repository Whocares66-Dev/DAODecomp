#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// Candidate for 0x0089E680 NXU::EnumToString. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace NXU
{
const char *EnumToString(NxFluidFlag value);
}

// From src/ThirdParty_PhysX/0x0089E680_NXU_EnumToString.cpp
// FUNCTION: 0x0089E680 NXU::EnumToString
const char *NXU::EnumToString(NxFluidFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_FF_VISUALIZATION";
    case 2:
        return "NX_FF_DISABLE_GRAVITY";
    case 4:
        return "NX_FF_COLLISION_TWOWAY";
    case 8:
        return "NX_FF_ENABLED";
    case 0x10:
        return "NX_FF_HARDWARE";
    case 0x20:
        return "NX_FF_PRIORITY_MODE";
    case 0x40:
        return "NX_FF_PROJECT_TO_PLANE";
    case 0x80:
        result = "NX_FF_FORCE_STRICT_COOKING_FORMAT";
        break;
    }
    return result;
}

#ifndef WIN32
#define WIN32
#endif
#include <NxCapsuleController.h>
// Resets the capsule controller descriptor to its defaults.
// From src/ThirdParty_PhysX/0x00820F10_FUN_00820F10.cpp
// FUNCTION: 0x00820F10 NxCapsuleControllerDesc::setToDefault
void force()
{
    NxCapsuleControllerDesc d;
}
