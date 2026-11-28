#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxFluidCollisionMethod value);
}
// From src/ThirdParty_PhysX/0x0089E660_NXU_EnumToString.cpp
// FUNCTION: 0x0089E660 NXU::EnumToString
const char *NXU::EnumToString(NxFluidCollisionMethod value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_F_STATIC";
        break;
    case 2:
        return "NX_F_DYNAMIC";
    }
    return result;
}

#ifndef WIN32
#define WIN32
#endif
#include <NxController.h>
#include <NxBoxController.h>
// Resets the controller descriptor to SDK defaults.
// From src/ThirdParty_PhysX/0x00820EA0_FUN_00820EA0.cpp
// FUNCTION: 0x00820EA0 NxControllerDesc::setToDefault
NxBoxControllerDesc controllerDesc;
